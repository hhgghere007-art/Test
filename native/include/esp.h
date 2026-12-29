#ifndef ESP_H
#define ESP_H

typedef struct { float x, y, z; } vec3_t;

int world_to_screen(vec3_t w, vec3_t cam, float *m,
                    float *ox, float *oy);

#endif
