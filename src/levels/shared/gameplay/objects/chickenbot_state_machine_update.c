#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ChickenbotStateVars {
    /* 0x00 */ u8 pad_00[0x34];
    /* 0x34 */ u8 unk_34;
    /* 0x35 */ u8 pad_35[0xEF];
    /* 0x124 */ f32 unk_124;
    /* 0x128 */ u8 pad_128[0xC];
    /* 0x134 */ f32 unk_134;
    /* 0x138 */ s32 unk_138;
    /* 0x13C */ u8 pad_13C[0x54];
    /* 0x190 */ f32 unk_190;
    /* 0x194 */ u8 pad_194[0xC];
    /* 0x1A0 */ f32 unk_1A0[4];
    /* 0x1B0 */ u8 pad_1B0[0xC];
    /* 0x1BC */ s32 unk_1BC;
    /* 0x1C0 */ u8 pad_1C0[0xC];
    /* 0x1CC */ f32 unk_1CC;
    /* 0x1D0 */ f32 unk_1D0;
    /* 0x1D4 */ u8 pad_1D4[0x1C];
    /* 0x1F0 */ f32 unk_1F0;
    /* 0x1F4 */ f32 unk_1F4;
    /* 0x1F8 */ u8 pad_1F8[0x20];
    /* 0x218 */ s32 path;
    /* 0x21C */ u8 pad_21C[0xC4];
    /* 0x2E0 */ f32 unk_2E0[4];
    /* 0x2F0 */ f32 target[4];
    /* 0x300 */ f32 unk_300[4];
    /* 0x310 */ s16 unk_310;
    /* 0x312 */ s16 unk_312;
    /* 0x314 */ s16 unk_314;
    /* 0x316 */ s16 unk_316;
    /* 0x318 */ u8 pad_318[0x4];
    /* 0x31C */ f32 unk_31C;
    /* 0x320 */ f32 unk_320;
    /* 0x324 */ u8 pad_324[0x10];
    /* 0x334 */ f32 unk_334;
    /* 0x338 */ s16 unk_338;
    /* 0x33A */ s16 timer;
} ChickenbotStateVars;

typedef int Quad __attribute__((mode(TI)));


extern int g_frame_l02_counter;

/* The distance bound is read absolutely in state 3 and through GP in state 4.
 * Both symbols resolve to the same word in each of the three programs. */
extern float g_chickenbot_wait_min __attribute__((sda));
extern float D_L02_001B00F8_abs MACRO_ADDR;
/* State 4 snapshots the upper bound before reading the lower bound. */
extern volatile float g_chickenbot_wait_max MACRO_ADDR;

extern void enemy_init(void *);
extern void moby_l02_explode_and_remove(void *);
extern void moby_reset_turn_place(void *);
extern void chickenbot_update_group_pulse_color(void *);
extern void turret_clamp_aim_yaw_pitch(void *);
extern void part_spawn_two_puffs(void *);
extern int flag_set_second_pending(void *);
extern int flag_set_first_pending(void *);
extern int math_random_int_below(int);
extern int math_random_int_range(int, int);
extern int FastDecTimer(void *);
extern int moby_dispatch_action_by_kind(void *, void *);
extern int moby_run_entry_hook_by_mode(void *, void *, int);
extern int moby_count_group_side_from_object(void *, int, int);
extern int math_is_value_within_step(void *, float);
extern float math_random_angle(void);
extern float math_random_float_range(float, float);
extern float FastCos(float);
extern float FastSin(float);
extern float FastVecDot(void *, void *);
extern float fast_vec_dist(void *, void *);
extern float vec_distance_xy(void *, void *);
extern float fast_arc_tan(float, float);
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern void moby_set_state(void *, int, int);
extern void anim_start_blended(void *, int, int, int);
extern void FastVecAdd(void *, void *, void *);
extern void path_clamp_move_to_area(void *, void *, void *, int, float);
extern int moby_start_effect_from_entry(void *, float);
extern void vec_scale_to_length(void *, void *, float);
extern int coll_test_hit_at_bone(void *, int, int, int, int, int, float, float, float);
extern int moby_check_target_point_from_offset(char *, void *);
/* The integer and floating argument banks retain their independent order. */
extern int coll_sweep_from_object(void *, float, float *, int, float, float, int, int, int);

/* Per-frame update of a creature with a state machine. It picks animations, wanders, turns toward the hero and runs, then checks the object's own state to move or attack. */
void chickenbot_state_machine_update(Moby *object)
{
    ChickenbotStateVars *vars = object->pvars;
    float angle, speed;
    int r;
    Quad temp;

    enemy_init(object);
    switch (object->behavior) {
    case 0:
        if (flag_set_second_pending(object)) {
            moby_set_controller_speed_limits(object, 0.005f, 0.06666667f, 0.006981317885220051f,
                         0.41887909173965454f);
            vars->unk_1D0 = 0.06666667f;
            vars->unk_124 = 0.006666666828095913f;
            vars->unk_134 = 0.5f;
            vars->timer = math_random_int_range(0, 30);
        }
        if (vars->unk_314 == 1) {
            if (FastDecTimer(&vars->timer)) {
                if (math_random_int_below(3))
                    moby_set_state(object, 9, 2);
                else
                    moby_set_state(object, 8, 2);
                break;
            }
        }
        if (vars->unk_316) {
            if (math_random_int_below(2))
                moby_set_state(object, 7, 1);
            else
                moby_set_state(object, 6, 1);
            vars->unk_316 = 0;
            if (vars->unk_310 < 300)
                vars->unk_310 = math_random_int_range(480, 600);
        }
        break;
    case 1:
        if (flag_set_second_pending(object)) {
            moby_set_controller_speed_limits(object, 0.005f, 0.06666667f, 0.01745329424738884f,
                         1.047197699546814f);
            vars->unk_1D0 = 0.06666667f;
            vars->unk_134 = 0.05f;
        }
        if (vars->unk_314 == 1) {
            moby_set_state(object, 9, 2);
        } else if (vars->unk_310 == 0)
            moby_set_state(object, 1, 0);
        break;
    case 2:
        if (flag_set_second_pending(object)) {
            moby_set_controller_speed_limits(object, 0.005f, 0.06666667f, 0.01745329424738884f,
                         1.047197699546814f);
            vars->unk_1D0 = 0.06666667f;
            vars->unk_124 = 0.006666666828095913f;
            vars->unk_134 = 0.05f;
            vars->timer = math_random_int_range(0, 30);
        }
        if (vars->unk_314 != 1 && FastDecTimer(&vars->timer)) {
            moby_set_state(object, 3, 1);
            vars->unk_310 = math_random_int_range(580, 600);
        }
        break;
    case 3: {
        unsigned int flags;
        flags = moby_dispatch_action_by_kind(object, (char *)vars + 0x50);
        if (flags & 1)
            moby_l02_explode_and_remove(object);
        else if (flags & 2) {
            if (vars->unk_314 == 1)
                moby_set_state(object, 9, 2);
            else {
                moby_set_state(object, 3, 1);
                vars->unk_310 = math_random_int_range(580, 600);
            }
        }
        break;
    }
    }
    switch (object->state) {
    case 1:
        if (object->in_view) {
            if (flag_set_first_pending(object)) {
                r = !math_random_int_below(4);
                if (object->next_seq != r)
                    anim_start_blended(object, r, 0, 10);
                vars->unk_312 = math_random_int_range(60, 120);
            }
            if (object->next_seq == 1) {
                if (object->anim_flags & MOBY_ANIM_ENDED)
                    anim_start_blended(object, 0, 0, 20);
            } else if (!vars->unk_312 &&
                       (!vars->unk_338 || FastVecDot(vars->unk_300, g_hero.gravity_dir) > 0.8f))
                moby_set_state(object, 2, -1);
        }
        break;
    case 2:
        if (flag_set_first_pending(object)) {
            if (object->next_seq != 6)
                anim_start_blended(object, 6, 0, 20);
            angle = math_random_angle();
            speed = math_random_float_range(2, 5);
            vars->target[0] = FastCos(angle) * speed;
            vars->target[1] = FastSin(angle) * speed;
            vars->target[2] = 0;
            FastVecAdd(vars->target, vars->target, vars->unk_2E0);
            if (*(int *)((char *)vars + 0x218) != -1) {
                temp = *(Quad *)vars->unk_2E0;
                path_clamp_move_to_area(&temp, vars->target, vars->target, *(int *)((char *)vars + 0x218), 1.5f);
            }
        }
        moby_run_entry_hook_by_mode(object, vars->target, 0);
        if (object->state_time > 30 && (vars->unk_1CC <= 0.5f || object->state_time > 180))
            moby_set_state(object, 1, -1);
        break;
    case 3:
        if (flag_set_first_pending(object) && object->next_seq != math_random_int_below(2) + 4)
            anim_start_blended(object, math_random_int_below(2) + 4, 0, 10);
        if (fast_vec_dist(object->position, g_hero.motion.pos) < D_L02_001B00F8_abs)
            moby_set_state(object, 4, -1);
        else if (object->anim_flags & MOBY_ANIM_ENDED) {
            switch (math_random_int_below(3)) {
            case 0:
                moby_set_state(object, 6, -1);
                break;
            case 1:
                moby_set_state(object, 7, -1);
                break;
            case 2:
                moby_set_state(object, 5, -1);
                break;
            }
        }
        break;
    case 6:
        if (flag_set_first_pending(object) && object->next_seq != math_random_int_below(2) + 2)
            anim_start_blended(object, math_random_int_below(2) + 2, 0, 10);
        moby_check_target_point_from_offset(object, &vars->unk_1F0);
        if (object->anim_flags & MOBY_ANIM_ENDED)
            moby_set_state(object, 3, -1);
        break;
    case 7:
        if (flag_set_first_pending(object) && object->next_seq != 12)
            anim_start_blended(object, 12, 0, 10);
        moby_check_target_point_from_offset(object, &vars->unk_1F0);
        if (object->anim_flags & MOBY_ANIM_ENDED)
            moby_set_state(object, 3, -1);
        break;
    case 4:
        if (flag_set_first_pending(object)) {
            if (object->next_seq != 6)
                anim_start_blended(object, 6, 0, 10);
            {
                float upper = g_chickenbot_wait_max;
                vars->unk_334 = math_random_float_range(g_chickenbot_wait_min, upper) + 0.5f;
            }
        }
        if ((moby_run_entry_hook_by_mode(object, vars->unk_2E0, 0) & 0x80) ||
            vec_distance_xy(object->position, g_hero.motion.pos) > vars->unk_334) {
            if (math_random_int_below(2))
                moby_set_state(object, 6, -1);
            else
                moby_set_state(object, 7, -1);
        }
        break;
    case 5:
        if (flag_set_first_pending(object)) {
            if (object->next_seq != 6)
                anim_start_blended(object, 6, 0, 20);
            angle = math_random_angle();
            speed = math_random_float_range(2, 5);
            vars->target[0] = FastCos(angle) * speed;
            vars->target[1] = FastSin(angle) * speed;
            vars->target[2] = 0;
            FastVecAdd(vars->target, vars->target, vars->unk_2E0);
            if (vars->path != -1) {
                temp = *(Quad *)vars->unk_2E0;
                path_clamp_move_to_area(&temp, vars->target, vars->target, vars->path, 1.5f);
            }
        }
        moby_run_entry_hook_by_mode(object, vars->target, 0);
        if (object->state_time > 30 && (vars->unk_1CC <= 0.5f || object->state_time > 180))
            moby_set_state(object, 3, -1);
        break;
    case 8:
        if (flag_set_first_pending(object) && object->next_seq != math_random_int_below(2) + 2)
            anim_start_blended(object, math_random_int_below(2) + 2, 0, 10);
        if (object->anim_flags & MOBY_ANIM_ENDED)
            moby_set_state(object, 9, -1);
        break;
    case 9:
        if (flag_set_first_pending(object) && object->next_seq != 6)
            anim_start_blended(object, 6, 0, 5);
        if (!(object->state_time & 3))
            vars->unk_31C = moby_count_group_side_from_object(object, (int)g_hero.moby, -1) * 0.087266475f;
        moby_run_entry_hook_by_mode(object, &vars->unk_1F0, 1);
        turret_clamp_aim_yaw_pitch(object);
        if (vars->unk_1CC <= 1.25f)
            moby_set_state(object, 10, -1);
        break;
    case 10:
        if (flag_set_first_pending(object)) {
            vars->unk_320 = fast_arc_tan(vars->unk_1F0 - object->position[0],
                                       vars->unk_1F4 - object->position[1]);
            if (object->next_seq != 8)
                anim_start_blended(object, 8, 2, 10);
        }
        moby_start_effect_from_entry(object, vars->unk_320);
        if (math_is_value_within_step(object, 13))
            coll_test_hit_at_bone(object, 1, 0x4000001, 0, 1, 0, 0.75f, vars->unk_34, 1);
        if (object->anim_flags & MOBY_ANIM_ENDED)
            moby_set_state(object, 9, -1);
        break;
    case 14:
        if (flag_set_first_pending(object)) {
            if (object->next_seq != 10)
                anim_start_blended(object, 10, 0, 5);
            vars->unk_1BC = g_frame_l02_counter;
        }
        vec_scale_to_length(&temp, vars->unk_1A0, 1);
        moby_run_entry_hook_by_mode(object, &temp, 0);
        part_spawn_two_puffs(object);
        coll_sweep_from_object(object, 0.6f, object->position, 0x4000000, 1, 1, 0, 1, 0);
        if (vars->unk_190 >= object->position[2]) {
            if (vars->unk_314 == 1)
                moby_set_state(object, 8, 2);
            else
                moby_set_state(object, 2, 0);
            vars->unk_138 &= -18;
        }
        break;
    case 12:
        moby_l02_explode_and_remove(object);
        break;
    }
    moby_reset_turn_place(object);
    if (object->in_view)
        chickenbot_update_group_pulse_color(object);
}
