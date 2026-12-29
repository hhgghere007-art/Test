#include "aim.h"

void aim_smooth(vec2_t from, vec2_t to, vec2_t *out, float smooth) {
    if (smooth < 0.01f) smooth = 0.01f;
    if (smooth > 1.0f)  smooth = 1.0f;
    out->x = from.x + (to.x - from.x) * smooth;
    out->y = from.y + (to.y - from.y) * smooth;
}

vec3_t aim_predict(vec3_t pos, vec3_t vel, float bullet_speed, float dist) {
    vec3_t r = pos;
    if (bullet_speed > 1.0f) {
        float t = dist / bullet_speed;
        r.x += vel.x * t;
        r.y += vel.y * t;
        r.z += vel.z * t;
    }
    return r;
}
