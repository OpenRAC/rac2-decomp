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
/* flying_enemy_update_state_l19_pal, the PAL copy of flying_enemy_update_state_l19: the same C at 50 Hz, where the last
 * argument of every anim_start_blended_pal call, 10, becomes 8, object[0xBC] is scaled by 5/6 and the
 * moby_set_controller_speed_limits floats change. */
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/damosel_robot.h"

extern void anim_start_blended_pal(u8 *, int, int, int);
/* Defined in path_advance_waypoint_index.c; the float takes its place among the integers here. */
extern int protopet_try_use_counter(Moby *);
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
void flying_enemy_update_state_l19_pal(Moby *object)
{
    u8 temp[16] __attribute__((aligned(16)));
    u8 saved_pos[16] __attribute__((aligned(16)));
    DamoselRobotVars *vars = object->pvars;
    Moby *entity;
    u16 *list_entry;
    float best, distance;
    int hit;
    switch (object->state) {
    case 0: break;
    case DAMOSEL_ROBOT_STANDS:
        if (moby_enters_state(object)) {
            if (object->next_seq != math_random_int_below(2))
                anim_start_blended_pal(object, math_random_int_below(2), 0, 8);
        }
        break;
    case DAMOSEL_ROBOT_STANDS_ALERT:
        if (moby_enters_state(object)) {
            moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(8)), PAL_SPEED(PER_SEC(4)), PAL_ACCEL(DEG(0.4f)), PAL_SPEED(PER_SEC(DEG(720))));
            if (object->next_seq != math_random_int_below(2))
                anim_start_blended_pal(object, math_random_int_below(2), 0, 8);
        } else if (vars->is_hostile) {
            moby_set_state(object, DAMOSEL_ROBOT_FOLLOWS_PATH, 2);
            moby_set_state(object, DAMOSEL_ROBOT_LOOKS_AROUND, -1);
        }
        break;
    case DAMOSEL_ROBOT_GESTURES:
        if (moby_enters_state(object)) {
            if (object->next_seq != math_random_int_below(2) + 4)
                anim_start_blended_pal(object, math_random_int_below(2) + 4, 0, 8);
            object->command = PAL_FRAMES(math_random_int_below(180) + 120);
        } else if (object->state_time > object->command)
            moby_set_state(object, object->prev_state, -1);
        break;
    case DAMOSEL_ROBOT_LOOKS_AROUND:
        if (moby_enters_state(object)) {
            if (object->next_seq != math_random_int_below(2) + 2)
                anim_start_blended_pal(object, math_random_int_below(2) + 2, 0, 8);
        } else if (object->anim_flags & MOBY_ANIM_ENDED)
            moby_set_state(object, object->prev_state, -1);
        break;
    case DAMOSEL_ROBOT_FOLLOWS_PATH:
        if (moby_enters_state(object)) {
            if (vars->patrol_path == -1 || g_hero.state.current == HERO_STATE_STAND_STILL) {
                goto enter_pause;
            }
            object->command = 0;
            moby_set_controller_speed_limits(object, 0.006f, 0.15f, PAL_ACCEL(DEG(0.4f)), PAL_SPEED(PER_SEC(DEG(720))));
            if (object->next_seq != math_random_int_below(2) + 6)
                anim_start_blended_pal(object, math_random_int_below(2) + 6, 0, 8);
            vars->patrol_point = path_measure_moby_against_entry(object->position, vars->patrol_path, 0.0f);
        } else if (object->command == 0) {
            path_advance_waypoint_index(object, vars->goal, vars->patrol_path, 4.0f, (s16 *)(&vars->patrol_point), vars->patrols_backwards);
            if (g_hero.state.current == HERO_STATE_STAND_STILL || (object->state_time % 180 == 0 && math_random_int_below(4) == 0)) {
enter_pause:
                object->command = 1;
                if (object->next_seq != math_random_int_below(2) + 4)
                    anim_start_blended_pal(object, math_random_int_below(2)+4, 0, 8);
            }
        } else if (object->command == 1 && (object->anim_flags & MOBY_ANIM_ENDED)) {
            moby_set_state(object, DAMOSEL_ROBOT_FOLLOWS_PATH, -1);
            moby_set_state(object, DAMOSEL_ROBOT_LOOKS_AROUND, -1);
        }
        if (!vars->is_hostile) {
            if (vars->prey) moby_set_state(object, DAMOSEL_ROBOT_WALKS_TO_ENTITY, -1);
            else if (vars->home_point != -1) moby_set_state(object, DAMOSEL_ROBOT_WALKS_TO_GOAL, -1);
            else moby_set_state(object, DAMOSEL_ROBOT_STANDS_ALERT, -1);
        } else if (vars->guard_path != -1) {
            if (point_in_path_xy_by_id(object->position, vars->guard_path, 0) &&
                point_in_path_xy_by_id(g_hero.motion.pos, vars->guard_path, 0) &&
                protopet_try_use_counter(object->parent))
                moby_set_state(object, DAMOSEL_ROBOT_WAITS_FOR_AREA, -1);
        } else if (protopet_try_use_counter(object->parent))
            moby_set_state(object, DAMOSEL_ROBOT_WAITS_FOR_AREA, -1);
        break;
    case DAMOSEL_ROBOT_WAITS_FOR_AREA:
        if (moby_enters_state(object)) {
            object->command = 0;
            if (object->next_seq != math_random_int_below(2)+2)
                anim_start_blended_pal(object, math_random_int_below(2)+2, 0, 8);
        } else if (object->command == 0 && (object->anim_flags & MOBY_ANIM_ENDED)) {
            object->command = 1;
            moby_set_controller_speed_limits(object, 0.006f, 0.15f, PAL_ACCEL(DEG(0.4f)), PAL_SPEED(PER_SEC(DEG(720))));
            if (object->next_seq != math_random_int_below(2)+6)
                anim_start_blended_pal(object, math_random_int_below(2)+6, 0, 8);
        } else if (object->command == 1) {
            qcopy(vars->goal, g_hero.motion.pos);
            vars->has_goal = 1;
            if (vars->guard_path != -1 &&
                (!point_in_path_xy_by_id(object->position, vars->guard_path, 0) ||
                 !point_in_path_xy_by_id(g_hero.motion.pos, vars->guard_path, 0))) {
                protopet_increment_counter(object->parent);
                moby_set_state(object, DAMOSEL_ROBOT_FOLLOWS_PATH, -1);
            } else if (vec_distance_squared_xy(object->position, vars->goal) < vars->attack_range*vars->attack_range) {
                object->command = 2;
                if (object->next_seq != math_random_int_below(2)+4)
                    anim_start_blended_pal(object, math_random_int_below(2)+4, 0, 8);
            }
        } else if (object->command == 2 && (object->anim_flags & MOBY_ANIM_ENDED))
            moby_set_state(object, DAMOSEL_ROBOT_WAITS_FOR_AREA, -1);
        if (!vars->is_hostile) {
            protopet_increment_counter(object->parent);
            if (vars->prey) moby_set_state(object, DAMOSEL_ROBOT_WALKS_TO_ENTITY, -1);
            else if (vars->home_point != -1) moby_set_state(object, DAMOSEL_ROBOT_WALKS_TO_GOAL, -1);
            else moby_set_state(object, DAMOSEL_ROBOT_STANDS_ALERT, -1);
        }
        break;
    case DAMOSEL_ROBOT_WALKS_TO_ENTITY:
        if (moby_enters_state(object)) {
            if (object->next_seq != math_random_int_below(2)+6)
                anim_start_blended_pal(object, math_random_int_below(2)+6, 0, 8);
            best = 1000.0f;
            for (list_entry=g_moby_group_lists_l19[vars->prey_group];
                 (vars->prey_group&255)!=255 && vars->prey_group<=g_moby_group_count_l19 && list_entry &&
                 ((list_entry != 0 && (s16)list_entry[-1]>=0) || list_entry==g_moby_group_lists_l19[vars->prey_group]); list_entry++) {
                entity=&g_moby_pool_start_l19[0][*list_entry&0x7FFF];
                if (!entity) break;
                distance=vec_distance_squared_xy(object->position, entity->position);
                if (distance<best) { vars->prey=entity; best=distance; }
            }
            moby_copy_saved_point_below(vars->prey, saved_pos);
            vec_scale_to_length(temp, *(u8 **)(((u8 *)vars) + 0x750)+0xD0, -1.0f);
            FastVecAdd(vars->goal, saved_pos, temp);
        }
        vars->has_goal=1;
        if (vec_distance_squared_xy(object->position, vars->goal)<0.25f) {
            if (vars->respawns>=5) DeleteMoby(object);
            else { vars->respawns++; protopet_reset_to_start_anim(object); }
        } else if (!moby_is_state_two(vars->prey)) {
            moby_copy_saved_point_below(vars->prey, temp);
            if (vec_distance_squared_xy(object->position, temp)<4.0f)
                moby_enter_hit_state_pal(vars->prey, 0);
        }
        break;
    case DAMOSEL_ROBOT_WALKS_TO_GOAL:
        if (moby_enters_state(object)) {
            if (object->next_seq != math_random_int_below(2)+6)
                anim_start_blended_pal(object, math_random_int_below(2)+6, 0, 8);
            qcopy(vars->goal, ((TargetRecord *)g_cuboids_l19[0])[vars->home_point].pos);
        }
        vars->has_goal=1;
        if (vec_distance_squared_xy(object->position, vars->goal)<0.25f)
            moby_set_state(object, DAMOSEL_ROBOT_STANDS_ALERT, -1);
        break;
    case DAMOSEL_ROBOT_IS_HIT:
        hit=moby_update_hit_reaction(object, &vars->reaction.fade.timer);
        if ((object->seq==9 && math_random_int_below(30)==0) || (hit&1)) {
                if (object->prev_state==6) protopet_increment_counter(object->parent);
                SetDeathBits_pal(object, 0, 3);
                SpawnExplosionEffects_pal(object, &g_zero_vector_l19, object->position, 0.0f, 0.0f, 20, 0, 10,
                             0.0f, 0.0f, 9.0f, 1.0f, -1, 3.0f, 1, 5, -1, 0, 0x810001);
                if (vars->respawns>=4) DeleteMoby(object);
                else { vars->respawns++; protopet_reset_to_start_anim(object); }
        } else if (hit&2) moby_set_state(object, object->prev_state, 2);
        break;
    }
}
