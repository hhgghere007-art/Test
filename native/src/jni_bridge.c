#include <jni.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <math.h>
#include "mem_engine.h"
#include "esp.h"
#include "aim.h"
#include "config.h"
#include "hook.h"

static cfg_t     g_cfg;
static uintptr_t g_game_base = 0;
static int       g_ready = 0;

static jclass    g_player_cls = NULL;
static jfieldID  f_sx, f_sy, f_sw, f_sh, f_dist, f_hp, f_team, f_vis, f_name;

static void cache_fields(JNIEnv *env) {
    if (g_player_cls) return;
    g_player_cls = (*env)->FindClass(env, "com/ffpanel/EspPlayer");
    g_player_cls = (jclass)(*env)->NewGlobalRef(env, g_player_cls);
    f_sx   = (*env)->GetFieldID(env, g_player_cls, "sx",       "F");
    f_sy   = (*env)->GetFieldID(env, g_player_cls, "sy",       "F");
    f_sw   = (*env)->GetFieldID(env, g_player_cls, "sw",       "F");
    f_sh   = (*env)->GetFieldID(env, g_player_cls, "sh",       "F");
    f_dist = (*env)->GetFieldID(env, g_player_cls, "distance", "F");
    f_hp   = (*env)->GetFieldID(env, g_player_cls, "health",   "I");
    f_team = (*env)->GetFieldID(env, g_player_cls, "team",     "I");
    f_vis  = (*env)->GetFieldID(env, g_player_cls, "visible",  "I");
    f_name = (*env)->GetFieldID(env, g_player_cls, "name",     "Ljava/lang/String;");
}

static uintptr_t resolve_chain(uintptr_t base, const char *chain) {
    char buf[256];
    strncpy(buf, chain, sizeof(buf) - 1);
    buf[sizeof(buf) - 1] = 0;
    uintptr_t addr = base;
    char *tok = strtok(buf, ",");
    while (tok) {
        uint32_t off = (uint32_t)strtoul(tok, NULL, 0);
        uintptr_t next = 0;
        if (mem_read(addr + off, &next, sizeof(next)) != 0) return 0;
        addr = next;
        tok = strtok(NULL, ",");
    }
    return addr;
}

JNIEXPORT jint JNICALL Java_com_ffpanel_NativeBridge_init(JNIEnv *env, jclass cls) {
    cfg_init(&g_cfg);
    g_ready = 0;
    g_game_base = 0;
    return 0;
}

JNIEXPORT jint JNICALL Java_com_ffpanel_NativeBridge_findAndOpen(
        JNIEnv *env, jclass cls, jstring name) {
    const char *n = (*env)->GetStringUTFChars(env, name, NULL);
    pid_t pid = mem_find_process(n);
    (*env)->ReleaseStringUTFChars(env, name, n);
    if (pid < 0) return -1;
    if (mem_open(pid) != 0) return -2;
    g_game_base = mem_find_module(g_cfg.module);
    g_ready = (g_game_base != 0);
    return (jint)pid;
}

JNIEXPORT void JNICALL Java_com_ffpanel_NativeBridge_setOffset(
        JNIEnv *env, jclass cls, jstring key, jlong value) {
    const char *k = (*env)->GetStringUTFChars(env, key, NULL);
    cfg_set_num(&g_cfg, k, (uint32_t)value);
    (*env)->ReleaseStringUTFChars(env, key, k);
}

JNIEXPORT void JNICALL Java_com_ffpanel_NativeBridge_setOffsetStr(
        JNIEnv *env, jclass cls, jstring key, jstring value) {
    const char *k = (*env)->GetStringUTFChars(env, key, NULL);
    const char *v = (*env)->GetStringUTFChars(env, value, NULL);
    cfg_set_str(&g_cfg, k, v);
    (*env)->ReleaseStringUTFChars(env, key, k);
    (*env)->ReleaseStringUTFChars(env, value, v);
}

JNIEXPORT void JNICALL Java_com_ffpanel_NativeBridge_setAim(
        JNIEnv *env, jclass cls, jfloat sens, jfloat smooth,
        jfloat fov, jfloat bullet) {
    g_cfg.aim_sens = sens;
    g_cfg.aim_smooth = smooth;
    g_cfg.aim_fov = fov;
    g_cfg.bullet_speed = bullet;
}

JNIEXPORT void JNICALL Java_com_ffpanel_NativeBridge_setFeature(
        JNIEnv *env, jclass cls, jstring key, jboolean on) {
    const char *k = (*env)->GetStringUTFChars(env, key, NULL);
    int v = on ? 1 : 0;
    if      (!strcmp(k, "esp_players")) g_cfg.feat_esp_players = v;
    else if (!strcmp(k, "esp_items"))   g_cfg.feat_esp_items   = v;
    else if (!strcmp(k, "aim"))         g_cfg.feat_aim         = v;
    else if (!strcmp(k, "magic"))       g_cfg.feat_magic       = v;
    (*env)->ReleaseStringUTFChars(env, key, k);
}

JNIEXPORT jint JNICALL Java_com_ffpanel_NativeBridge_pollPlayers(
        JNIEnv *env, jclass cls, jobjectArray out) {
    if (!g_ready) return 0;
    cache_fields(env);

    uintptr_t list = resolve_chain(g_game_base, g_cfg.list_chain);
    if (!list) return 0;

    int count = 0;
    if (mem_read(list + g_cfg.count_off, &count, sizeof(count)) != 0) return 0;
    if (count <= 0 || count > 64) return 0;

    float view_m[16];
    if (mem_read(g_game_base + g_cfg.view_matrix_off, view_m, sizeof(view_m)) != 0)
        return 0;

    float cam[3] = { 0, 0, 0 };
    int written = 0;
    jsize cap = (*env)->GetArrayLength(env, out);

    for (int i = 0; i < count && written < cap; i++) {
        uintptr_t p = list + (uintptr_t)(i * g_cfg.stride);
        float pos[3];
        if (mem_read(p + g_cfg.pos_off, pos, sizeof(pos)) != 0) continue;
        vec3_t w = { pos[0], pos[1], pos[2] };
        float sx, sy;
        if (!world_to_screen(w, (vec3_t){cam[0], cam[1], cam[2]},
                             view_m, &sx, &sy)) continue;

        float dx = pos[0] - cam[0], dy = pos[1] - cam[1], dz = pos[2] - cam[2];
        float dist = (float)sqrt(dx * dx + dy * dy + dz * dz);

        int health = 100;
        mem_read(p + g_cfg.health_off, &health, sizeof(health));
        int team = 0;
        mem_read(p + g_cfg.team_off, &team, sizeof(team));

        jobject obj = (*env)->GetObjectArrayElement(env, out, written);
        (*env)->SetFloatField(env, obj, f_sx,   sx);
        (*env)->SetFloatField(env, obj, f_sy,   sy);
        (*env)->SetFloatField(env, obj, f_sw,   0.06f);
        (*env)->SetFloatField(env, obj, f_sh,   0.18f);
        (*env)->SetFloatField(env, obj, f_dist, dist);
        (*env)->SetIntField  (env, obj, f_hp,   health);
        (*env)->SetIntField  (env, obj, f_team, team);
        (*env)->SetIntField  (env, obj, f_vis,  1);
        (*env)->SetObjectField(env, obj, f_name,
            (*env)->NewStringUTF(env, "player"));
        (*env)->DeleteLocalRef(env, obj);
        written++;
    }
    return written;
}

JNIEXPORT void JNICALL Java_com_ffpanel_NativeBridge_applyAim(
        JNIEnv *env, jclass cls, jfloat cx, jfloat cy) {
    (void)cx; (void)cy;
    /* Aim/write path: use g_cfg.magic_bullet_off to write the target vector.
       Implementation depends on your game's ballistics struct. */
}

JNIEXPORT jstring JNICALL Java_com_ffpanel_NativeBridge_status(
        JNIEnv *env, jclass cls) {
    char buf[256];
    snprintf(buf, sizeof(buf),
             "ready=%d base=0x%llx players=%d aim=%.2f smooth=%.2f",
             g_ready, (unsigned long long)g_game_base,
             g_cfg.feat_esp_players, g_cfg.aim_sens, g_cfg.aim_smooth);
    return (*env)->NewStringUTF(env, buf);
}

JNIEXPORT void JNICALL Java_com_ffpanel_NativeBridge_shutdown(
        JNIEnv *env, jclass cls) {
    mem_close();
    g_ready = 0;
}
