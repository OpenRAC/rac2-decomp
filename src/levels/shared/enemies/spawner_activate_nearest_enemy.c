#include "common.h"
#include "structs/moby.h"
#include "pvars/receiver_bot.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SpawnerActivateVars {
    /* 0x00 */ u8 pad_00[0x360];
    /* 0x360 */ s32 unk_360;
    /* 0x364 */ s32 unk_364;
    /* 0x368 */ s32 path_id;
    /* 0x36C */ s32 unk_36C;
    /* 0x370 */ s32 unk_370;
    /* 0x374 */ s32 unk_374;
    /* 0x378 */ s32 unk_378;
} SpawnerActivateVars;

/* func_L18_004273F0 is a unit of its own: it needs the opt-in quadword-copy profile
   (-frac2-qcopy, #262), which gives retail's grouped `lq`/`sq` with register addresses. It reads $gp data, hence -G8. */

typedef int TI128 __attribute__((mode(TI)));

extern unsigned int g_condition_target_lists[];
extern char *g_moby_l18_table;
extern char *D_L18_001B281C_sda __attribute__((sda));
extern int g_max_l18_group_index __attribute__((sda));
extern const unsigned short g_enemy_timer_max __attribute__((sda));
extern int g_frame_l18_counter;
extern char g_str_spawner_debug[];
extern char *g_path_pointer_table[];

extern void STUB_printf(char *fmt, int a1, int a2);
extern float path_find_best_point_by_id(void *a0, void *a1, void *a2, int a3, float f12);
extern void moby_set_state(u8 *a0, int a1, int a2);
extern void moby_wake_linked_enemy(u8 *a0);
extern float vec_distance_xy(void *a0, void *a1);

/* Picks the closest idle enemy to this spawner's target point and wakes it up with the spawner's settings. */
void spawner_activate_nearest_enemy(Moby *obj)
{
    SpawnerActivateVars *vars = obj->pvars;
    Moby *bestObject = 0;
    int foundPoint = 0;
    float bestDistance = 100000.0f;
    float targetPoint[4];
    u16 *listEntry;
    Moby *candidate;
    u8 *candidateState;
    float distance;

    if (vars->unk_378 == -1) {
        if (vars->path_id == -1) {
            STUB_printf(g_str_spawner_debug, obj->uid, g_frame_l18_counter);
        } else {
            path_find_best_point_by_id(targetPoint, obj->position, &g_hero.motion, vars->path_id, 0.0f);
            foundPoint = 1;
        }
    } else {
        *(TI128 *)targetPoint = *(TI128 *)(g_path_pointer_table[vars->unk_378] + 0x10);
    }

    listEntry = (u16 *)g_condition_target_lists[obj->group];
    while (obj->group != MOBY_NO_GROUP && obj->group <= g_max_l18_group_index && listEntry != 0 &&
           ((listEntry != 0 && (s16)listEntry[-1] >= 0) || listEntry == (u16 *)g_condition_target_lists[obj->group])) {
        candidate = (u8 *)(g_moby_l18_table + ((*listEntry & 0x7FFF) << 8));
        if (candidate == 0)
            break;
        candidateState = candidate->pvars;
        distance = vec_distance_xy(candidate->position, targetPoint);
        if (candidateState != 0 && (candidateState[0x399] & 1) != 0 && distance < bestDistance) {
            bestDistance = distance;
            bestObject = candidate;
        }
        listEntry++;
    }

    if (bestObject != 0) {
        u8 *bestState;
        u16 timerValue;
        bestObject->in_view = 1;
        bestObject->flags &= ~MOBY_HIDDEN;
        bestState = bestObject->pvars;
        timerValue = g_enemy_timer_max;
        *(int *)(bestState + 0x36C) = vars->unk_36C;
        *(int *)(bestState + 0x370) = vars->unk_370;
        *(int *)(bestState + 0x374) = vars->unk_374;
        *(int *)(bestState + 0x378) = vars->unk_378;
        *(int *)(bestState + 0x360) = vars->unk_360;
        *(int *)(bestState + 0x364) = vars->unk_364;
        *(u16 *)(bestState + 0x390) = timerValue;
        *(int *)(bestState + 0x38C) = vars->unk_378;
        bestState[0x39A] = 1;
        bestState[0x399] = 2;
        *(u16 *)(bestState + 0x392) = ((u8 *)vars)[0x398];
        if (foundPoint) {
            moby_set_state(bestObject, 0, 4);
        } else if (bestState[0x3EA] != 0 && *(int *)(bestState + 0x3B4) != -1 &&
                   ((u8 *)((*(int *)(bestState + 0x3B4) << 8) + (int)D_L18_001B281C_sda))[0x20] != 0xFE &&
                   ((u8 *)((*(int *)(bestState + 0x3B4) << 8) + (int)D_L18_001B281C_sda))[0x20] != 0xFD) {
            moby_wake_linked_enemy(bestObject);
        } else {
            moby_set_state(bestObject, 0, 3);
        }
    }
}
