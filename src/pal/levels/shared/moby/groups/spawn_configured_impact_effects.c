#include "common.h"
#include "pvars/moving_beam.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "enums/item_id.h"

extern u8 g_item_slot_to_record[];
extern WeaponRow g_weapon_l00_table[];
extern void gravity_get_up_direction(void *, void *, int);
extern void SpawnExplosionEffects_pal(void *, void *, void *, float, float, int, int, int, float, float, float, float, int, float, int, int, int, int, int);
extern void vec_scale_to_length(void *, void *, float);
extern int coll_process_hit(void *, int, float, void *, void *);
extern int math_random_int_range(int, int);
extern int math_random_int_below(int);
extern float math_random_signed_float_range(float, float);
extern void *part_spawn_ground_effect(void *, int, float, float, int, int, int, void *, float, int);

/* Emits impact effects using the current selection's effect configuration. */
void SpawnConfiguredImpactEffects_pal(Moby *object, void *point)
{
    float position[4];
    float normal[4];
    char query[48];
    MovingBeamVars *state = object->pvars;
    int i, effect, sign;
    *(VecQuad *)position = *(VecQuad *)point;
    if (g_weapon_l00_table[g_item_slot_to_record[ITEM_PULSE_RIFLE]].level) {
        gravity_get_up_direction(position, normal, 1);
        SpawnExplosionEffects_pal(object, normal, position, 0.0f, 0.0f, 10, 3, 16, 4.0f, 2.0f, 9.0f, 1.0f, -1, 15.0f, 1, 1, -1, 0, 0x810001);
        *(int *)(query + 0x14) = 0x810000;
        *(int *)(query + 0x20) = 1;
        *(char **)(query + 0x10) = object;
        *(float *)(query + 0x1C) = g_weapon_l00_table[g_item_slot_to_record[ITEM_PULSE_RIFLE]].damage_more[0];
        *(VecQuad *)query = *(VecQuad *)state->beam_start;
        vec_scale_to_length(query, query, 1.0f);
        *(float *)(query + 0xC) = HIT_PUSH_MARK;
        query[24] = 3;
        query[25] = 2;
        *(unsigned short *)(query + 0x1A) = (u16)object->oclass;
        coll_process_hit(position, 1, 2.0f, g_hero.moby, query);
    } else {
        int negative;
        char *spark;
        float *velocity;
        *(VecQuad *)normal = 0;
        negative = -1;
        spark = query;
        velocity = normal;
        i = 7;
        do {
            effect = math_random_int_range(6, 16);
            sign = 1;
            if (math_random_int_below(2))
                sign = negative;
            *(float *)(query + 0) = position[0] + math_random_signed_float_range(0.0f, 0.5f);
            *(float *)(query + 4) = position[1] + math_random_signed_float_range(0.0f, 0.5f);
            *(float *)(query + 8) = position[2] + math_random_signed_float_range(0.0f, 0.5f);
            part_spawn_ground_effect(spark, effect, 10.0f, 0.1f, 0x4010ff10, 2, sign, velocity, 0.0f, 1);
            part_spawn_ground_effect(spark, effect, 2.0f, 0.1f, 0xc0ffffff, 2, sign, velocity, 0.0f, 1);
        } while (--i >= 0);
    }
}
