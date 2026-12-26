#include "common.h"
#include "structs/moby.h"
#include "pvars/receiver_bot.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"

/* spawner_activate_nearest_enemy is a unit of its own: it needs the opt-in quadword-copy profile
   (-frac2-qcopy, #262), which gives retail's grouped `lq`/`sq` with register addresses. It reads $gp data, hence -G8. */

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
extern void moby_wake_linked_enemy(u8 *a0);

/* Picks the closest idle enemy to this spawner's target point and wakes it up with the spawner's settings. */
void spawner_activate_nearest_enemy(Moby *obj)
{
    ReceiverBotVars *vars = obj->pvars;
    Moby *bestObject = 0;
    int foundPoint = 0;
    float bestDistance = 100000.0f;
    float targetPoint[4];
    u16 *listEntry;
    Moby *candidate;
    ReceiverBotVars *candidateState;
    float distance;

    if (*(s32 *)vars->path_index == -1) {
        if (vars->jump_points == -1) {
            STUB_printf(g_str_spawner_debug, obj->uid, g_frame_l18_counter);
        } else {
            path_find_best_point_by_id(targetPoint, obj->position, g_hero.motion.pos, vars->jump_points, 0.0f);
            foundPoint = 1;
        }
    } else {
        *(VecQuad *)targetPoint = *(VecQuad *)(g_path_pointer_table[*(s32 *)vars->path_index] + 0x10);
    }

    listEntry = (u16 *)g_condition_target_lists[obj->group];
    while (obj->group != MOBY_NO_GROUP && obj->group <= g_max_l18_group_index && listEntry != 0 &&
           ((listEntry != 0 && (s16)listEntry[-1] >= 0) || listEntry == (u16 *)g_condition_target_lists[obj->group])) {
        candidate = (u8 *)(g_moby_l18_table + ((*listEntry & 0x7FFF) << 8));
        if (candidate == 0)
            break;
        candidateState = candidate->pvars;
        distance = vec_distance_xy(candidate->position, targetPoint);
        if (candidateState != 0 && (candidateState->wake_flags & 1) != 0 && distance < bestDistance) {
            bestDistance = distance;
            bestObject = candidate;
        }
        listEntry++;
    }

    if (bestObject != 0) {
        ReceiverBotVars *bestState;
        u16 timerValue;
        bestObject->in_view = 1;
        bestObject->flags &= ~MOBY_HIDDEN;
        bestState = bestObject->pvars;
        timerValue = g_enemy_timer_max;
        bestState->start_path = vars->start_path;
        bestState->entry_path = vars->entry_path;
        bestState->fight_path = vars->fight_path;
        *(int *)((char *)bestState + 0x378) = *(s32 *)vars->path_index;
        bestState->sight_area = vars->sight_area;
        bestState->alert_sight_area = vars->alert_sight_area;
        bestState->alert_timer = timerValue;
        bestState->path = *(s32 *)vars->path_index;
        bestState->was_hit = 1;
        bestState->wake_flags = 2;
        bestState->state_timer = vars->notice_delay;
        if (foundPoint) {
            moby_set_state(bestObject, 0, 4);
        } else if ((*(u8 *)((char *)bestState + 0x3EA)) != 0 && bestState->carrier_slot != -1 &&
                   ((u8 *)((bestState->carrier_slot << 8) + (int)D_L18_001B281C_sda))[0x20] != 0xFE &&
                   ((u8 *)((bestState->carrier_slot << 8) + (int)D_L18_001B281C_sda))[0x20] != 0xFD) {
            moby_wake_linked_enemy(bestObject);
        } else {
            moby_set_state(bestObject, 0, 3);
        }
    }
}
