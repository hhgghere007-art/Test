#ifndef AIM_H
#define AIM_H

#include "esp.h"

typedef struct { float x, y; } vec2_t;

void    aim_smooth(vec2_t from, vec2_t to, vec2_t *out, float smooth);
vec3_t  aim_predict(vec3_t pos, vec3_t vel, float bullet_speed, float dist);

#endif
