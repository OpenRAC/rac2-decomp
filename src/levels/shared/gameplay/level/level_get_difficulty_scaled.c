#include "common.h"
#include "structs/moby_blocks.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "game/moby.h"

extern unsigned char g_extras_unlocked_flag;

extern int g_current_map_index __attribute__((sda));

extern int math_sum_weighted_table_taps(int, int);

/* Works out a level from the current difficulty and the given value, giving 3 when the mode flag is set. */
int level_get_difficulty_scaled(int amount)
{
    int mode = g_extras_unlocked_flag;
    int steps;
    int v;

    if (mode == 0) {
        steps = math_sum_weighted_table_taps(g_current_map_index, amount) / 100;
        v = 3 - steps;
        return mode < v ? v : 1;
    }
    return 3;
}

extern int g_current_map_index_word;
extern float g_map_difficulty_scales[][3];


/* Scales the health and glow of a spawned object by a per-level factor, except for crates. */
void moby_scale_by_difficulty(Moby *object)
{
    TargetInfo *glow;

    if (g_extras_unlocked_flag == 0)
        return;
    {
        short classId = object->oclass;

        if (classId == MOBY_CLASS_CRATE || classId == MOBY_CLASS_METAL_CRATE || classId == MOBY_CLASS_EXPLOSIVE_CRATE || classId == MOBY_CLASS_PURPLE_NANOTECH_CRATE)
            return;
    }
    if (g_current_map_index >= 0x1C)
        return;
    object->full_bolts = (int)(object->full_bolts * g_map_difficulty_scales[g_current_map_index][0]);
    if (object->full_bolts < 0)
        object->full_bolts = 0x7FFF;
    glow = moby_get_target_info(object);
    if ((char *)glow != 0) {
        int i = g_current_map_index;
        float size = glow->max_health;
        float red = (unsigned char)(char)glow->damage;
        float green = (unsigned char)(char)glow->attack_damage[0];
        float blue = (unsigned char)(char)glow->attack_damage[1];
        int v;

        glow->max_health = (int)(g_map_difficulty_scales[i][0] * size);
        glow->health = glow->max_health;
        v = (int)(g_map_difficulty_scales[i][2] * red);
        if (v > 0xFF)
            v = 0xFF;
        glow->damage = v;
        v = (int)(g_map_difficulty_scales[g_current_map_index_word][2] * green);
        if (v > 0xFF)
            v = 0xFF;
        glow->attack_damage[0] = v;
        v = (int)(g_map_difficulty_scales[g_current_map_index_word][2] * blue);
        if (v > 0xFF)
            v = 0xFF;
        glow->attack_damage[1] = v;
    }
}
