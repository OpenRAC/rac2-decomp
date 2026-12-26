#include "names.h"
/* State update of a level 18 object. Its own unit for two profile reasons: -G8 for the $gp
 * limit below and -frac2-gcse-unsplit-edges, because the repeated object+0x10 and state+0x700
 * are shared by PRE (no locals): retail's saved s4/s5 and the copy after case 6's qcopy are
 * its reaching registers. D_L18_001A8F20 is sda so its address is one insn for the scheduler.
 */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern int flag_set_first_pending(u8 *);
extern int math_random_int_below(int);
extern void anim_start_blended(u8 *, int, int, int);
extern void moby_set_state(u8 *, int, int);
extern void moby_set_controller_speed_limits(u8 *, float, float, float, float);
extern int path_measure_moby_against_entry(u8 *, int, float);
/* Defined in L18_003F8EA8-qcopy.c; the float takes its place among the integers here. */
extern int path_advance_waypoint_index(u8 *, u8 *, int, float, s16 *, int);
extern int point_in_path_xy_by_id(u8 *, int, int);
extern int protopet_try_use_counter(int);
extern void protopet_increment_counter(int);
extern float vec_distance_squared_xy(u8 *, u8 *);
extern void moby_copy_saved_point_below(u8 *, u8 *);
extern void vec_scale_to_length(u8 *, u8 *, float);
extern void FastVecAdd(u8 *, u8 *, u8 *);
extern int moby_is_state_two(u8 *);
extern s32 moby_enter_hit_state(u8 *, int);
extern int moby_dispatch_action_by_kind(u8 *, u8 *);
extern void SetDeathBits(u8 *, int, int);
extern void SpawnExplosionEffects(void *, void *, void *, float, float, int, int, int, float, float, float, float, int, float, int, int, int, int, int);
extern void DeleteMoby(u8 *);
extern void protopet_reset_to_start_anim(u8 *);
extern u8 g_explosion_effect_desc[] __attribute__((sda));
extern u16 *g_condition_target_lists[];
extern u8 *g_moby_l18_table[] __attribute__((sda));
extern int g_max_l18_group_index __attribute__((sda));
extern u8 *g_waypoint_table[] __attribute__((sda));

typedef struct { u8 pad[0x30]; u8 pos[0x10]; u8 rest[0x40]; } TargetRecord;


/* Per-frame behaviour of the robot enemy by state: idle, hovering, picking a target, flying toward it and crashing into it, and falling apart when hit. */
void robot_update_behavior(Moby *object)
{
    u8 temp[16] __attribute__((aligned(16)));
    u8 position[16] __attribute__((aligned(16)));
    u8 *state = object->pvars;
    u8 *entity;
    u16 *target_id;
    float best, distance;
    int hit;
    switch (object->state) {
    case 0: break;
    case 1:
        if (flag_set_first_pending(object)) {
            if (object->next_seq != math_random_int_below(2))
                anim_start_blended(object, math_random_int_below(2), 0, 10);
        }
        break;
    case 2:
        if (flag_set_first_pending(object)) {
            moby_set_controller_speed_limits(object, 0.0022222223f, 0.06666667f, 0.006981317885220051f, 0.20943955f);
            if (object->next_seq != math_random_int_below(2))
                anim_start_blended(object, math_random_int_below(2), 0, 10);
        } else if (*(s16 *)(state + 0x768)) {
            moby_set_state(object, 5, 2);
            moby_set_state(object, 4, -1);
        }
        break;
    case 3:
        if (flag_set_first_pending(object)) {
            if (object->next_seq != math_random_int_below(2) + 4)
                anim_start_blended(object, math_random_int_below(2) + 4, 0, 10);
            object->command = math_random_int_below(180) + 120;
        } else if (object->state_time > object->command)
            moby_set_state(object, object->prev_state, -1);
        break;
    case 4:
        if (flag_set_first_pending(object)) {
            if (object->next_seq != math_random_int_below(2) + 2)
                anim_start_blended(object, math_random_int_below(2) + 2, 0, 10);
        } else if (object->anim_flags & 2)
            moby_set_state(object, object->prev_state, -1);
        break;
    case 5:
        if (flag_set_first_pending(object)) {
            if (*(int *)(state + 0x714) == -1 || g_hero.state.current == HERO_STATE_STAND_STILL) {
                goto enter_pause;
            }
            object->command = 0;
            moby_set_controller_speed_limits(object, 0.004166667f, 0.125f, 0.006981317885220051f, 0.20943955f);
            if (object->next_seq != math_random_int_below(2) + 6)
                anim_start_blended(object, math_random_int_below(2) + 6, 0, 10);
            *(s16 *)(state + 0x760) = path_measure_moby_against_entry(object->position, *(int *)(state + 0x714), 0.0f);
        } else if (object->command == 0) {
            path_advance_waypoint_index(object, state+0x700, *(int *)(state + 0x714), 4.0f, (s16 *)(state+0x760), *(s16 *)(state + 0x76C));
            if (g_hero.state.current == HERO_STATE_STAND_STILL || (object->state_time % 180 == 0 && math_random_int_below(4) == 0)) {
enter_pause:
                object->command = 1;
                if (object->next_seq != math_random_int_below(2) + 4)
                    anim_start_blended(object, math_random_int_below(2)+4, 0, 10);
            }
        } else if (object->command == 1 && (object->anim_flags & 2)) {
            moby_set_state(object, 5, -1);
            moby_set_state(object, 4, -1);
        }
        if (!*(s16 *)(state + 0x768)) {
            if (*(int *)(state + 0x750)) moby_set_state(object, 7, -1);
            else if (*(int *)(state + 0x744) != -1) moby_set_state(object, 8, -1);
            else moby_set_state(object, 2, -1);
        } else if (*(int *)(state + 0x754) != -1) {
            if (point_in_path_xy_by_id(object->position, *(int *)(state + 0x754), 0) &&
                point_in_path_xy_by_id(&g_hero.motion, *(int *)(state + 0x754), 0) &&
                protopet_try_use_counter((int)object->parent))
                moby_set_state(object, 6, -1);
        } else if (protopet_try_use_counter((int)object->parent))
            moby_set_state(object, 6, -1);
        break;
    case 6:
        if (flag_set_first_pending(object)) {
            object->command = 0;
            if (object->next_seq != math_random_int_below(2)+2)
                anim_start_blended(object, math_random_int_below(2)+2, 0, 10);
        } else if (object->command == 0 && (object->anim_flags & 2)) {
            object->command = 1;
            moby_set_controller_speed_limits(object, 0.004166667f, 0.125f, 0.006981317885220051f, 0.20943955f);
            if (object->next_seq != math_random_int_below(2)+6)
                anim_start_blended(object, math_random_int_below(2)+6, 0, 10);
        } else if (object->command == 1) {
            qcopy(state+0x700, g_hero.motion.pos);
            *(s16 *)(state + 0x76A) = 1;
            if (*(int *)(state + 0x754) != -1 &&
                (!point_in_path_xy_by_id(object->position, *(int *)(state + 0x754), 0) ||
                 !point_in_path_xy_by_id(&g_hero.motion, *(int *)(state + 0x754), 0))) {
                protopet_increment_counter((int)object->parent);
                moby_set_state(object, 5, -1);
            } else if (vec_distance_squared_xy(object->position, state+0x700) < *(float *)(state + 0x72C)**(float *)(state + 0x72C)) {
                object->command = 2;
                if (object->next_seq != math_random_int_below(2)+4)
                    anim_start_blended(object, math_random_int_below(2)+4, 0, 10);
            }
        } else if (object->command == 2 && (object->anim_flags & 2))
            moby_set_state(object, 6, -1);
        if (!*(s16 *)(state + 0x768)) {
            protopet_increment_counter((int)object->parent);
            if (*(int *)(state + 0x750)) moby_set_state(object, 7, -1);
            else if (*(int *)(state + 0x744) != -1) moby_set_state(object, 8, -1);
            else moby_set_state(object, 2, -1);
        }
        break;
    case 7:
        if (flag_set_first_pending(object)) {
            if (object->next_seq != math_random_int_below(2)+6)
                anim_start_blended(object, math_random_int_below(2)+6, 0, 10);
            best = 1000.0f;
            for (target_id=g_condition_target_lists[*(int *)(state + 0x74C)];
                 (*(int *)(state + 0x74C)&255)!=255 && *(int *)(state + 0x74C)<=g_max_l18_group_index && target_id &&
                 ((target_id != 0 && (s16)target_id[-1]>=0) || target_id==g_condition_target_lists[*(int *)(state + 0x74C)]); target_id++) {
                entity=g_moby_l18_table[0]+((*target_id&0x7FFF)<<8);
                if (!entity) break;
                distance=vec_distance_squared_xy(object->position, entity+0x10);
                if (distance<best) { *(u8 **)(state + 0x750)=entity; best=distance; }
            }
            moby_copy_saved_point_below(*(u8 **)(state + 0x750), position);
            vec_scale_to_length(temp, *(u8 **)(state + 0x750)+0xD0, -1.0f);
            FastVecAdd(state+0x700, position, temp);
        }
        *(s16 *)(state + 0x76A)=1;
        if (vec_distance_squared_xy(object->position, state+0x700)<0.25f) {
            if (*(s16 *)(state + 0x76E)>=5) DeleteMoby(object);
            else { (*(s16 *)(state + 0x76E))++; protopet_reset_to_start_anim(object); }
        } else if (!moby_is_state_two(*(u8 **)(state + 0x750))) {
            moby_copy_saved_point_below(*(u8 **)(state + 0x750), temp);
            if (vec_distance_squared_xy(object->position, temp)<4.0f)
                moby_enter_hit_state(*(u8 **)(state + 0x750), 0);
        }
        break;
    case 8:
        if (flag_set_first_pending(object)) {
            if (object->next_seq != math_random_int_below(2)+6)
                anim_start_blended(object, math_random_int_below(2)+6, 0, 10);
            qcopy(state+0x700, ((TargetRecord *)g_waypoint_table[0])[*(int *)(state + 0x744)].pos);
        }
        *(s16 *)(state + 0x76A)=1;
        if (vec_distance_squared_xy(object->position, state+0x700)<0.25f)
            moby_set_state(object, 2, -1);
        break;
    case 9:
        hit=moby_dispatch_action_by_kind(object, state+0x60);
        if ((object->seq==9 && math_random_int_below(30)==0) || (hit&1)) {
                if (object->prev_state==6) protopet_increment_counter((int)object->parent);
                SetDeathBits(object, 0, 3);
                SpawnExplosionEffects(object, g_explosion_effect_desc, object->position, 0.0f, 0.0f, 20, 0, 10,
                             0.0f, 0.0f, 9.0f, 1.0f, -1, 3.0f, 1, 5, -1, 0, 0x810001);
                if (*(s16 *)(state + 0x76E)>=4) DeleteMoby(object);
                else { (*(s16 *)(state + 0x76E))++; protopet_reset_to_start_anim(object); }
        } else if (hit&2) moby_set_state(object, object->prev_state, 2);
        break;
    }
}
