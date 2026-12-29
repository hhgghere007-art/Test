#ifndef CONFIG_H
#define CONFIG_H

#include <stdint.h>

typedef struct {
    char     module[64];
    char     list_chain[256];
    uint32_t count_off;
    uint32_t stride;
    uint32_t pos_off;
    uint32_t health_off;
    uint32_t team_off;
    uint32_t name_off;
    uint32_t view_matrix_off;
    char     func_sig[256];
    char     func_mask[256];
    uint32_t magic_bullet_off;
    int      feat_esp_players;
    int      feat_esp_items;
    int      feat_aim;
    int      feat_magic;
    float    aim_sens;
    float    aim_smooth;
    float    aim_fov;
    float    bullet_speed;
} cfg_t;

void cfg_init(cfg_t *c);
void cfg_set_num(cfg_t *c, const char *key, uint32_t v);
void cfg_set_str(cfg_t *c, const char *key, const char *v);

#endif
