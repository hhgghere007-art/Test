#include "config.h"
#include <string.h>
#include <stdlib.h>

void cfg_init(cfg_t *c) {
    memset(c, 0, sizeof(*c));
    strcpy(c->module, "libil2cpp.so");
    c->aim_sens = 0.5f;
    c->aim_smooth = 0.3f;
    c->aim_fov = 180.0f;
    c->bullet_speed = 800.0f;
}

void cfg_set_num(cfg_t *c, const char *key, uint32_t v) {
    if      (!strcmp(key, "count_off"))        c->count_off = v;
    else if (!strcmp(key, "stride"))           c->stride = v;
    else if (!strcmp(key, "pos_off"))          c->pos_off = v;
    else if (!strcmp(key, "health_off"))       c->health_off = v;
    else if (!strcmp(key, "team_off"))         c->team_off = v;
    else if (!strcmp(key, "name_off"))         c->name_off = v;
    else if (!strcmp(key, "view_matrix_off"))  c->view_matrix_off = v;
    else if (!strcmp(key, "magic_bullet_off")) c->magic_bullet_off = v;
}

void cfg_set_str(cfg_t *c, const char *key, const char *v) {
    if      (!strcmp(key, "module"))        strncpy(c->module, v, sizeof(c->module) - 1);
    else if (!strcmp(key, "list_chain"))    strncpy(c->list_chain, v, sizeof(c->list_chain) - 1);
    else if (!strcmp(key, "func_sig"))      strncpy(c->func_sig, v, sizeof(c->func_sig) - 1);
    else if (!strcmp(key, "func_mask"))     strncpy(c->func_mask, v, sizeof(c->func_mask) - 1);
}
