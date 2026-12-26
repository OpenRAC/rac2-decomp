#include "common.h"
#include "structs/moby.h"
#include "pvars/receiver_bot.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"

/* spawner_activate_nearest_enemy_pal, the PAL copy of spawner_activate_nearest_enemy: unit of its own, -G8 and -frac2-qcopy as the template. */

extern unsigned int g_condition_target_lists[];
extern char *g_moby_l18_table;
extern char *D_L18_001B281C_sda __attribute__((sda));
extern int g_max_l18_group_index __attribute__((sda));
extern int g_enemy_timer_max __attribute__((sda));
extern int g_frame_l18_counter;
extern char g_str_spawner_debug[];
extern char *g_path_pointer_table[];

extern void STUB_printf(char *fmt, int a1, int a2);
extern float path_find_best_point_by_id(void *a0, void *a1, void *a2, int a3, float f12);
extern void moby_wake_linked_enemy_pal(u8 *a0);

/* Picks the closest idle enemy to this spawner's target point and wakes it up with the spawner's settings (PAL). */
void spawner_activate_nearest_enemy_pal(Moby *moby)
{
    ReceiverBotVars *vars = moby->pvars;
    Moby *best_moby = 0;
    int found_path_point = 0;
    float best_dist = 100000.0f;
    float target_pos[4];
    u16 *group_list;
    Moby *cand;
    ReceiverBotVars *cand_vars;
    float dist;

    if (*(s32 *)vars->path_index == -1) {
        if (vars->jump_points == -1) {
            STUB_printf(g_str_spawner_debug, moby->uid, g_frame_l18_counter);
        } else {
            path_find_best_point_by_id(target_pos, moby->position, g_hero.motion.pos, vars->jump_points, 0.0f);
            found_path_point = 1;
        }
    } else {
        *(VecQuad *)target_pos = *(VecQuad *)(g_path_pointer_table[*(s32 *)vars->path_index] + 0x10);
    }

    group_list = (u16 *)g_condition_target_lists[moby->group];
    while (moby->group != MOBY_NO_GROUP && moby->group <= g_max_l18_group_index && group_list != 0 &&
           ((group_list != 0 && (s16)group_list[-1] >= 0) || group_list == (u16 *)g_condition_target_lists[moby->group])) {
        cand = (u8 *)(g_moby_l18_table + ((*group_list & 0x7FFF) << 8));
        if (cand == 0)
            break;
        cand_vars = *(u8 **)(&cand->pvars);
        dist = vec_distance_xy(cand->position, target_pos);
        if (cand_vars != 0 && (cand_vars->wake_flags & 1) != 0 && dist < best_dist) {
            best_dist = dist;
            best_moby = cand;
        }
        group_list++;
    }

    if (best_moby != 0) {
        ReceiverBotVars *best_vars;
        int timer_max;
        best_moby->in_view = 1;
        timer_max = g_enemy_timer_max;
        best_moby->flags &= ~MOBY_HIDDEN;
        best_vars = best_moby->pvars;
        best_vars->start_path = vars->start_path;
        best_vars->entry_path = vars->entry_path;
        best_vars->fight_path = vars->fight_path;
        *(int *)((char *)best_vars + 0x378) = *(s32 *)vars->path_index;
        best_vars->sight_area = vars->sight_area;
        best_vars->alert_sight_area = vars->alert_sight_area;
        best_vars->alert_timer = ((s32)(timer_max) * 5 + 2) / 6;
        best_vars->path = *(s32 *)vars->path_index;
        best_vars->was_hit = 1;
        best_vars->wake_flags = 2;
        best_vars->state_timer = vars->notice_delay;
        if (found_path_point) {
            moby_set_state(best_moby, 0, 4);
        } else if ((*(u8 *)((char *)best_vars + 0x3EA)) != 0 && best_vars->carrier_slot != -1 &&
                   ((u8 *)((best_vars->carrier_slot << 8) + (int)D_L18_001B281C_sda))[0x20] != 0xFE &&
                   ((u8 *)((best_vars->carrier_slot << 8) + (int)D_L18_001B281C_sda))[0x20] != 0xFD) {
            moby_wake_linked_enemy_pal(best_moby);
        } else {
            moby_set_state(best_moby, 0, 3);
        }
    }
}
