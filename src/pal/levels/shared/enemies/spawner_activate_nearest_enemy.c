#include "common.h"
#include "pal_frames.h"
#include "structs/moby.h"
#include "pvars/receiver_bot.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"

/* spawner_activate_nearest_enemy_pal, the PAL copy of spawner_activate_nearest_enemy: unit of its own, -G8 and -frac2-qcopy as the template. */

extern unsigned int g_moby_group_lists_l18[];
extern Moby *g_moby_pool_start_l18;
extern char *D_L18_001B281C_sda __attribute__((sda));
extern int g_moby_group_count_l18 __attribute__((sda));
extern int g_enemy_timer_max __attribute__((sda));
extern int g_level_frame_count_l18;
extern char g_str_spawner_debug[];
extern char *g_paths_alt3[];

extern void STUB_printf(char *fmt, int a1, int a2);
extern float path_find_best_point_by_id(void *a0, void *a1, void *a2, int a3, float f12);
extern void moby_wake_linked_enemy_pal(u8 *a0);

/* Picks the closest idle enemy to this spawner's target point and wakes it up with the spawner's settings (PAL). */
void spawner_activate_nearest_enemy_pal(Moby *obj)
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
            STUB_printf(g_str_spawner_debug, obj->uid, g_level_frame_count_l18);
        } else {
            path_find_best_point_by_id(targetPoint, obj->position, g_hero.motion.pos, vars->jump_points, 0.0f);
            foundPoint = 1;
        }
    } else {
        vec_copy(targetPoint, g_paths_alt3[*(s32 *)vars->path_index] + 0x10);
    }

    listEntry = (u16 *)g_moby_group_lists_l18[obj->group];
    while (obj->group != MOBY_NO_GROUP && obj->group <= g_moby_group_count_l18 && listEntry != 0 &&
           ((listEntry != 0 && (s16)listEntry[-1] >= 0) || listEntry == (u16 *)g_moby_group_lists_l18[obj->group])) {
        candidate = &g_moby_pool_start_l18[*listEntry & 0x7FFF];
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
        int timer_max;
        bestObject->in_view = 1;
        timer_max = g_enemy_timer_max;
        bestObject->flags &= ~MOBY_HIDDEN;
        bestState = bestObject->pvars;
        bestState->start_path = vars->start_path;
        bestState->entry_path = vars->entry_path;
        bestState->fight_path = vars->fight_path;
        *(int *)((char *)bestState + 0x378) = *(s32 *)vars->path_index;
        bestState->sight_area = vars->sight_area;
        bestState->alert_sight_area = vars->alert_sight_area;
        bestState->alert_timer = PAL_FRAMES(timer_max);
        bestState->path = *(s32 *)vars->path_index;
        bestState->was_hit = 1;
        bestState->wake_flags = 2;
        bestState->state_timer = vars->notice_delay;
        if (foundPoint) {
            moby_set_state(bestObject, 0, 4);
        } else if ((bestState->unk_3EA[0]) != 0 && bestState->carrier_slot != -1 &&
                   ((u8 *)((bestState->carrier_slot << 8) + (int)D_L18_001B281C_sda))[0x20] != 0xFE &&
                   ((u8 *)((bestState->carrier_slot << 8) + (int)D_L18_001B281C_sda))[0x20] != 0xFD) {
            moby_wake_linked_enemy_pal(bestObject);
        } else {
            moby_set_state(bestObject, 0, 3);
        }
    }
}
