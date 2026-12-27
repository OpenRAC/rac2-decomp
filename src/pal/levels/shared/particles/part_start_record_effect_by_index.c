#include "common.h"
#include "structs/cuboid.h"
#include "structs/hero.h"
#include "game/hero.h"
#include "game/camera.h"

extern Cuboid *g_cuboids_l02 __attribute__((section(".sdata")));
extern void part_start_record_effect_by_level_kind(char *arg0, char *arg1, int arg2);

/* Index -1 means "no record". */
void part_start_record_effect_by_index_pal(int index, int param) {
    Cuboid *record;

    if (index != -1) {
        record = &g_cuboids_l02[index];
        part_start_record_effect_by_level_kind(record->position, record->rotation, param);
    }
}


/* Starts an effect whose variant depends on the current setting, then runs an optional follow-up. */
void part_start_record_effect_by_level_kind_pal(char *first, char *second, int extra) {
    int variant = 0;

    switch (g_hero.vehicle_mode) {
    case HERO_AS_CLANK:
        variant = 0x3F;
        break;
    case HERO_AS_GIANT_CLANK:
        variant = 0x56;
        break;
    }
    hero_reset_position_and_direction((int)first, (int)second, variant, 1);
    if (extra != -1)
        cam_reset_entry(extra);
}
