#include "common.h"
#include "pvars/moving_beam.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/collision.h"

extern void SpawnExplosionEffects_pal(void *, void *, void *, float, float, int, int, int, float, float, float, float, int, float, int, int, int, int, int);
extern int coll_process_hit(void *, int, float, void *, void *);
extern void *part_spawn_ground_effect(void *, int, float, float, int, int, int, void *, float, int);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u8 *object;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 pad_18[0x2];
    /* 0x1A */ u16 oclass;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ s32 unk_20;
} SpawnConfiguredImpactEffectsQuery;

/* Emits impact effects using the current selection's effect configuration. */
void SpawnConfiguredImpactEffects_pal(Moby *object, void *point)
{
    float position[4];
    float normal[4];
    char query[48];
    MovingBeamVars *state = object->pvars;
    int i, effect, sign;
    vec_copy(position, point);
    if (g_weapon_table_l00[g_item_slot_to_record[ITEM_PULSE_RIFLE]].level) {
        gravity_get_up_direction(position, normal, 1);
        SpawnExplosionEffects_pal(object, normal, position, 0.0f, 0.0f, 10, 3, 16, 4.0f, 2.0f, 9.0f, 1.0f, -1, 15.0f, 1, 1, -1, 0, 0x810001);
        ((SpawnConfiguredImpactEffectsQuery *)query)->unk_14 = 0x810000;
        ((SpawnConfiguredImpactEffectsQuery *)query)->unk_20 = 1;
        ((SpawnConfiguredImpactEffectsQuery *)query)->object = object;
        ((SpawnConfiguredImpactEffectsQuery *)query)->unk_1C = g_weapon_table_l00[g_item_slot_to_record[ITEM_PULSE_RIFLE]].damage_more[0];
        vec_copy(query, state->beam_start);
        vec_scale_to_length(query, query, 1.0f);
        ((SpawnConfiguredImpactEffectsQuery *)query)->unk_0C = HIT_PUSH_MARK;
        query[24] = 3;
        query[25] = 2;
        ((SpawnConfiguredImpactEffectsQuery *)query)->oclass = (u16)object->oclass;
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
            *(float *)query = position[0] + math_random_signed_float_range(0.0f, 0.5f);
            ((SpawnConfiguredImpactEffectsQuery *)query)->unk_04 = position[1] + math_random_signed_float_range(0.0f, 0.5f);
            ((SpawnConfiguredImpactEffectsQuery *)query)->unk_08 = position[2] + math_random_signed_float_range(0.0f, 0.5f);
            part_spawn_ground_effect(spark, effect, 10.0f, 0.1f, 0x4010ff10, 2, sign, velocity, 0.0f, 1);
            part_spawn_ground_effect(spark, effect, 2.0f, 0.1f, 0xc0ffffff, 2, sign, velocity, 0.0f, 1);
        } while (--i >= 0);
    }
}
