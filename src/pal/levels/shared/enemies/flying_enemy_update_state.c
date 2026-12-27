#include "common.h"
#include "structs/cuboid.h"
#include "structs/vector.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/hero.h"
/* flying_enemy_update_state_pal, the PAL copy of flying_enemy_update_state: the same C at 50 Hz, where the last
 * argument of every anim_start_blended_pal call, 10, becomes 8, object[0xBC] is scaled by 5/6 and the
 * moby_set_controller_speed_limits floats change. */
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/damosel_robot.h"

extern void anim_start_blended_pal(u8 *, int, int, int);
/* Defined in path_advance_waypoint_index.c; the float takes its place among the integers here. */
extern int path_advance_waypoint_index(u8 *, u8 *, int, float, s16 *, int);
extern int protopet_try_use_counter(int);
extern void protopet_increment_counter(int);
extern s32 moby_enter_hit_state_pal(u8 *, int);
extern void SetDeathBits_pal(u8 *, int, int);
extern void SpawnExplosionEffects_pal(void *, void *, void *, float, float, int, int, int, float, float, float, float, int, float, int, int, int, int, int);
extern Vec4 g_zero_vector_l19 __attribute__((sda));
extern u16 *g_moby_group_lists_l19[];
extern Moby *g_moby_pool_start_l19[] __attribute__((sda));
extern int g_moby_group_count_l19 __attribute__((sda));
extern Cuboid *g_cuboids_l19[] __attribute__((sda));

typedef struct { u8 pad[0x30]; u8 pos[0x10]; u8 rest[0x40]; } TargetRecord;


/* Updates a small flying enemy: it idles, patrols, chases a target, dives at a nearby object, and splits into pieces when hit (PAL: 50 Hz timings). */
void flying_enemy_update_state_pal(Moby *moby)
{
    u8 temp_vec[16] __attribute__((aligned(16)));
    u8 saved_pos[16] __attribute__((aligned(16)));
    DamoselRobotVars *vars = moby->pvars;
    Moby *target;
    u16 *group_list;
    float best_dist, dist;
    int hit;
    switch (moby->state) {
    case 0: break;
    case 1:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq != math_random_int_below(2))
                anim_start_blended_pal(moby, math_random_int_below(2), 0, 8);
        }
        break;
    case 2:
        if (flag_set_first_pending(moby)) {
            moby_set_controller_speed_limits(moby, PAL_ACCEL(PER_SEC_SQ(8)), PAL_SPEED(PER_SEC(4)), PAL_ACCEL(DEG(0.4f)), PAL_SPEED(PER_SEC(DEG(720))));
            if (moby->next_seq != math_random_int_below(2))
                anim_start_blended_pal(moby, math_random_int_below(2), 0, 8);
        } else if (vars->is_hostile) {
            moby_set_state(moby, 5, 2);
            moby_set_state(moby, 4, -1);
        }
        break;
    case 3:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq != math_random_int_below(2) + 4)
                anim_start_blended_pal(moby, math_random_int_below(2) + 4, 0, 8);
            moby->command = PAL_FRAMES(math_random_int_below(180) + 120);
        } else if (moby->state_time > moby->command)
            moby_set_state(moby, moby->prev_state, -1);
        break;
    case 4:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq != math_random_int_below(2) + 2)
                anim_start_blended_pal(moby, math_random_int_below(2) + 2, 0, 8);
        } else if (moby->anim_flags & 2)
            moby_set_state(moby, moby->prev_state, -1);
        break;
    case 5:
        if (flag_set_first_pending(moby)) {
            if (vars->patrol_path == -1 || g_hero.state.current == HERO_STATE_STAND_STILL) {
                goto enter_pause;
            }
            moby->command = 0;
            moby_set_controller_speed_limits(moby, 0.006f, 0.15f, PAL_ACCEL(DEG(0.4f)), PAL_SPEED(PER_SEC(DEG(720))));
            if (moby->next_seq != math_random_int_below(2) + 6)
                anim_start_blended_pal(moby, math_random_int_below(2) + 6, 0, 8);
            vars->patrol_point = path_measure_moby_against_entry(moby->position, vars->patrol_path, 0.0f);
        } else if (moby->command == 0) {
            path_advance_waypoint_index(moby, vars->goal, vars->patrol_path, 4.0f, (s16 *)(&vars->patrol_point), vars->patrols_backwards);
            if (g_hero.state.current == HERO_STATE_STAND_STILL || (moby->state_time % 180 == 0 && math_random_int_below(4) == 0)) {
enter_pause:
                moby->command = 1;
                if (moby->next_seq != math_random_int_below(2) + 4)
                    anim_start_blended_pal(moby, math_random_int_below(2)+4, 0, 8);
            }
        } else if (moby->command == 1 && (moby->anim_flags & 2)) {
            moby_set_state(moby, 5, -1);
            moby_set_state(moby, 4, -1);
        }
        if (!vars->is_hostile) {
            if (vars->prey) moby_set_state(moby, 7, -1);
            else if (vars->home_point != -1) moby_set_state(moby, 8, -1);
            else moby_set_state(moby, 2, -1);
        } else if (vars->guard_path != -1) {
            if (point_in_path_xy_by_id(moby->position, vars->guard_path, 0) &&
                point_in_path_xy_by_id(g_hero.motion.pos, vars->guard_path, 0) &&
                protopet_try_use_counter((int)moby->parent))
                moby_set_state(moby, 6, -1);
        } else if (protopet_try_use_counter((int)moby->parent))
            moby_set_state(moby, 6, -1);
        break;
    case 6:
        if (flag_set_first_pending(moby)) {
            moby->command = 0;
            if (moby->next_seq != math_random_int_below(2)+2)
                anim_start_blended_pal(moby, math_random_int_below(2)+2, 0, 8);
        } else if (moby->command == 0 && (moby->anim_flags & 2)) {
            moby->command = 1;
            moby_set_controller_speed_limits(moby, 0.006f, 0.15f, PAL_ACCEL(DEG(0.4f)), PAL_SPEED(PER_SEC(DEG(720))));
            if (moby->next_seq != math_random_int_below(2)+6)
                anim_start_blended_pal(moby, math_random_int_below(2)+6, 0, 8);
        } else if (moby->command == 1) {
            qcopy(vars->goal, g_hero.motion.pos);
            vars->has_goal = 1;
            if (vars->guard_path != -1 &&
                (!point_in_path_xy_by_id(moby->position, vars->guard_path, 0) ||
                 !point_in_path_xy_by_id(g_hero.motion.pos, vars->guard_path, 0))) {
                protopet_increment_counter((int)moby->parent);
                moby_set_state(moby, 5, -1);
            } else if (vec_distance_squared_xy(moby->position, vars->goal) < vars->attack_range*vars->attack_range) {
                moby->command = 2;
                if (moby->next_seq != math_random_int_below(2)+4)
                    anim_start_blended_pal(moby, math_random_int_below(2)+4, 0, 8);
            }
        } else if (moby->command == 2 && (moby->anim_flags & 2))
            moby_set_state(moby, 6, -1);
        if (!vars->is_hostile) {
            protopet_increment_counter((int)moby->parent);
            if (vars->prey) moby_set_state(moby, 7, -1);
            else if (vars->home_point != -1) moby_set_state(moby, 8, -1);
            else moby_set_state(moby, 2, -1);
        }
        break;
    case 7:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq != math_random_int_below(2)+6)
                anim_start_blended_pal(moby, math_random_int_below(2)+6, 0, 8);
            best_dist = 1000.0f;
            for (group_list=g_moby_group_lists_l19[vars->prey_group];
                 (vars->prey_group&255)!=255 && vars->prey_group<=g_moby_group_count_l19 && group_list &&
                 ((group_list != 0 && (s16)group_list[-1]>=0) || group_list==g_moby_group_lists_l19[vars->prey_group]); group_list++) {
                target=&g_moby_pool_start_l19[0][*group_list&0x7FFF];
                if (!target) break;
                dist=vec_distance_squared_xy(moby->position, target->position);
                if (dist<best_dist) { vars->prey=target; best_dist=dist; }
            }
            moby_copy_saved_point_below(vars->prey, saved_pos);
            vec_scale_to_length(temp_vec, *(u8 **)(((u8 *)vars) + 0x750)+0xD0, -1.0f);
            FastVecAdd(vars->goal, saved_pos, temp_vec);
        }
        vars->has_goal=1;
        if (vec_distance_squared_xy(moby->position, vars->goal)<0.25f) {
            if (vars->respawns>=5) DeleteMoby(moby);
            else { vars->respawns++; protopet_reset_to_start_anim(moby); }
        } else if (!moby_is_state_two(vars->prey)) {
            moby_copy_saved_point_below(vars->prey, temp_vec);
            if (vec_distance_squared_xy(moby->position, temp_vec)<4.0f)
                moby_enter_hit_state_pal(vars->prey, 0);
        }
        break;
    case 8:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq != math_random_int_below(2)+6)
                anim_start_blended_pal(moby, math_random_int_below(2)+6, 0, 8);
            qcopy(vars->goal, ((TargetRecord *)g_cuboids_l19[0])[vars->home_point].pos);
        }
        vars->has_goal=1;
        if (vec_distance_squared_xy(moby->position, vars->goal)<0.25f)
            moby_set_state(moby, 2, -1);
        break;
    case 9:
        hit=moby_dispatch_action_by_kind(moby, &vars->reaction.fade.timer);
        if ((moby->seq==9 && math_random_int_below(30)==0) || (hit&1)) {
                if (moby->prev_state==6) protopet_increment_counter((int)moby->parent);
                SetDeathBits_pal(moby, 0, 3);
                SpawnExplosionEffects_pal(moby, &g_zero_vector_l19, moby->position, 0.0f, 0.0f, 20, 0, 10,
                             0.0f, 0.0f, 9.0f, 1.0f, -1, 3.0f, 1, 5, -1, 0, 0x810001);
                if (vars->respawns>=4) DeleteMoby(moby);
                else { vars->respawns++; protopet_reset_to_start_anim(moby); }
        } else if (hit&2) moby_set_state(moby, moby->prev_state, 2);
        break;
    }
}
