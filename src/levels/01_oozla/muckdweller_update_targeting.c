#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct OozlaMuckdwellerVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 pad_24[0x168];
    /* 0x18C */ s32 unk_18C;
    /* 0x190 */ u8 pad_190[0x6C];
    /* 0x1FC */ s32 unk_1FC;
    /* 0x200 */ u8 pad_200[0xF0];
    /* 0x2F0 */ void *linked;
    /* 0x2F4 */ s32 unk_2F4;
    /* 0x2F8 */ u8 pad_2F8[0xC8];
    /* 0x3C0 */ s32 unk_3C0;
    /* 0x3C4 */ u8 pad_3C4[0x34];
    /* 0x3F8 */ s32 unk_3F8;
    /* 0x3FC */ s32 *unk_3FC;
    /* 0x400 */ s32 *unk_400;
    /* 0x404 */ u8 pad_404[0x4];
    /* 0x408 */ s32 unk_408;
    /* 0x40C */ u8 pad_40C[0x10];
    /* 0x41C */ s32 unk_41C;
} OozlaMuckdwellerVars;

typedef unsigned int Quadword __attribute__((mode(TI)));
typedef union { Quadword whole; float f[4]; } Vector;
extern Vector g_camera_l01_position;
extern int g_oozla_intro_stage __attribute__((sda));
extern char *g_moby_l01_table __attribute__((sda));
extern float fast_vec_dist(void *, void *), vec_distance_xy(void *, void *), level_get_water_height(void);
extern void moby_update_ground_check(void *), muckdweller_alert_group(int), part_spawn_moving_bubbles(void *);
extern int moby_apply_damage_to_object(void *, void *, int), math_random_int_below(int);
extern int weapon_select_aim_target(void *, int, void *, int, float, float);
extern int GetFirstMobyInGroup(char **, int, int, int), GetNextMobyInGroup(char **, char *, int, int);

/* Refresh linked targets and choose the nearest live member of the object's group. */
void muckdweller_update_targeting(Moby *object)
{
    OozlaMuckdwellerVars *state = object->pvars;
    char *linked;
    Moby *cursor;
    float nearest, distance, floor;
    object->scale = object->pclass->scale * 1.5f;
    if (object->in_view && fast_vec_dist(object->position, &g_camera_l01_position) < 24.0f) {
        moby_update_ground_check(object);
        object->shadow_range = 0x16;
    }
    if (moby_apply_damage_to_object(object, (char *)state + 0x110, 0)) {
        state->unk_18C = state->unk_20 <= 0 ? -1 : state->unk_1FC;
        muckdweller_alert_group((int)object);
    }
    weapon_select_aim_target(object, state->unk_3F8, 0, 0, 0, 0);
    if (state->unk_408 != -1) {
        linked = g_moby_l01_table + (state->unk_408 << 8);
        if (linked && *(unsigned char *)(linked + 0x20) != 0xfe && *(unsigned char *)(linked + 0x20) != 0xfd)
            state->linked = linked;
    }
    if (object->behavior >= 3 && (state->unk_2F4 == 1 || state->unk_408 != -1) && state->unk_1FC != -1) {
        if (state->unk_41C != -1) state->unk_3F8 = state->unk_41C;
        if (state->unk_3C0 != -1) state->unk_1FC = state->unk_3C0;
        ((Vector *)((char *)state + 0x390))->whole = ((Vector *)(((char *)state->linked) + 0x10))->whole;
    }
    if (object->group != MOBY_NO_GROUP && *((int *)state->unk_3FC) != g_oozla_intro_stage) {
        if (*((int *)state->unk_400) != -1 && g_oozla_intro_stage - 10 <= *((int *)state->unk_3FC)) goto ground;
        *state->unk_400 = -1;
        nearest = 100000.0f;
        GetFirstMobyInGroup(&cursor, object->group, 0, 0);
        while (cursor) {
            if (cursor->oclass == object->oclass) {
                distance = vec_distance_xy(cursor->position, (Vector *)g_hero.motion.pos);
                if (distance < nearest && cursor->behavior == 3 && cursor->state != 4) {
                    *state->unk_400 = cursor->uid;
                    nearest = distance;
                }
            }
            GetNextMobyInGroup(&cursor, cursor, 0, 0);
        }
        *state->unk_3FC = g_oozla_intro_stage;
    }
ground:
    if (object->in_view) {
        floor = level_get_water_height();
        if (object->position[2] <= floor - 0.3f && (object->behavior > 1 || math_random_int_below(9) == 0))
            part_spawn_moving_bubbles(object);
    }
}
