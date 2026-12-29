#include "esp.h"

int world_to_screen(vec3_t w, vec3_t cam, float *m,
                    float *ox, float *oy) {
    float vx = w.x - cam.x, vy = w.y - cam.y, vz = w.z - cam.z;
    float cx = vx * m[0] + vy * m[4] + vz * m[8]  + m[12];
    float cy = vx * m[1] + vy * m[5] + vz * m[9]  + m[13];
    float cw = vx * m[3] + vy * m[7] + vz * m[11] + m[15];
    if (cw < 0.01f) return 0;
    *ox = (cx / cw) * 0.5f + 0.5f;
    *oy = 0.5f - (cy / cw) * 0.5f;
    return 1;
}
