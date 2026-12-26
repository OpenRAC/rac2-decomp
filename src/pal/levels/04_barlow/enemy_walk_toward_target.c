#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct BarlowEnemyWalkVars {
    /* 0x00 */ u8 pad_00[0x28C];
    /* 0x28C */ f32 brake;
    /* 0x290 */ u8 pad_290[0x2B0];
    /* 0x540 */ s32 collision;
    /* 0x544 */ u8 pad_544[0x14];
    /* 0x558 */ f32 unk_558;
    /* 0x55C */ s32 unk_55C;
} BarlowEnemyWalkVars;

extern u8 g_barlow_trigger_started;
extern u8 g_barlow_start_trigger_data;
extern u8 g_inventory_have_flags[] __attribute__((sda));
extern u8 g_game_flag_table[];
extern u8 *g_linked_record_table[] __attribute__((sda));
extern u8 g_moby_group_flags[];
extern u8 g_request_l04_queue[];
extern u8 g_camera_l04_position[];
extern f32 fast_vec_dist(void *, void *);
extern f32 IntToFloat(int);
extern f32 math_fabs(f32);
extern u8 g_str_linked_groups_debug_a[];
extern u8 g_str_linked_groups_debug_b[];
extern u8 g_barlow_l04_path_points_a[] __attribute__((sda));
extern u8 g_barlow_l04_path_points_b[] __attribute__((sda));
extern u8 g_barlow_path_points_c[] __attribute__((sda));
extern u8 g_barlow_path_points_d[] __attribute__((sda));
extern u8 g_barlow_path_points_e[] __attribute__((sda));
extern u8 g_barlow_l04_path_vectors_b[] __attribute__((sda));
extern u8 g_barlow_l04_path_vectors_d[] __attribute__((sda));
extern u8 g_barlow_path_vectors_e[] __attribute__((sda));
extern u8 g_barlow_path_lengths_a[] __attribute__((sda));
extern u8 g_barlow_path_lengths_b[] __attribute__((sda));
extern u8 g_barlow_path_lengths_c[] __attribute__((sda));
extern u8 g_barlow_path_lengths_d[] __attribute__((sda));
extern u8 g_barlow_path_lengths_e[] __attribute__((sda));
extern u8 g_barlow_path_lengths_f[] __attribute__((sda));
extern u8 g_barlow_path_lengths_g[] __attribute__((sda));
extern u8 g_barlow_path_starts_a[] __attribute__((sda));
extern u8 g_barlow_path_starts_b[] __attribute__((sda));
extern u8 g_barlow_path_starts_c[] __attribute__((sda));
extern u8 g_barlow_path_starts_d[] __attribute__((sda));
extern u8 g_barlow_path_starts_e[] __attribute__((sda));
extern u8 g_barlow_path_starts_f[] __attribute__((sda));
extern u8 g_barlow_path_starts_g[] __attribute__((sda));
extern u8 g_barlow_path_total_a[] __attribute__((sda));
extern u8 g_barlow_path_total_b[] __attribute__((sda));
extern u8 g_barlow_path_total_c[] __attribute__((sda));
extern u8 g_barlow_path_total_d[] __attribute__((sda));
extern u8 g_barlow_path_total_e[] __attribute__((sda));
extern u8 g_barlow_path_total_f[] __attribute__((sda));
extern u8 g_barlow_path_total_g[] __attribute__((sda));
extern u8 g_barlow_path_vectors_a[];
extern u8 g_barlow_l04_path_vectors_b_2[];
extern u8 g_barlow_path_vectors_c[];
extern u8 g_barlow_l04_path_vectors_d_2[];
extern u8 g_barlow_l04_path_points_a_2[];
extern u8 g_barlow_l04_path_points_b_2[];
extern f32 func_30F468(f32 a, f32 b);
extern f32 func_30FE88(f32 a, f32 b);
extern f32 func_30FE40(f32 a, f32 b);
extern float FastVecLength(void *);
extern void FastVecSub(void *, void *, void *);
extern int ComputeRegionRouteHeading(void *, void *, void *, void *, int, void *, void *, f32, f32);
extern f32 math_approach_target_with_direction_mode(void *, f32, f32, f32, f32, void *, int);
extern f32 FastDiffRots(f32, f32);
extern float math_step_value_toward_target(void *, void *, f32, f32, f32, f32);
extern f32 ApproachValue(f32 *, f32, f32);
extern void vec_scale_to_length(void *, void *, f32);
extern void FastVecAdd(void *, void *, void *);
extern int moby_move_over_ground(void *, void *, void *, f32, f32, f32, f32, int);

/* Walks the object toward a target while turning to face it. Returns 1 when it has arrived and finished turning, or when it has been stuck for too long (PAL: 50 Hz timings). */
int enemy_walk_toward_target_pal(Moby *moby, void *target, f32 desired_heading, f32 speed, f32 stop_distance, f32 margin) {
    f32 delta[4], displacement[4], destination[4];
    f32 angle, frame_speed = 0.0f;
    BarlowEnemyWalkVars *vars = moby->pvars;
    int done = 0;
    f32 distance, acceleration;
    FastVecSub(delta, target, moby->position);
    delta[2] = 0.0f;
    distance = FastVecLength(delta);
    acceleration = speed * 0.0012f;
    if (stop_distance < distance) {
        int collision = vars->collision;
        angle = 0.0f;
        ComputeRegionRouteHeading(moby->position, target, &angle, (u8 *)vars + 0x340, collision, (u8 *)vars + 0x550, (u8 *)vars + 0x554, margin, 0.4f);
        math_approach_target_with_direction_mode(&moby->rot[2], angle, 0.010053098f, 0.005026549f, 0.25132746f, &vars->brake, 0);
        if (FastDiffRots(moby->rot[2], angle) < 0.523598849773407f) {
            math_step_value_toward_target(&frame_speed, &vars->unk_558, distance, acceleration, acceleration, speed * 0.020000001f);
        } else {
            vars->unk_558 = 0.0f;
        }
    } else {
        math_approach_target_with_direction_mode(&moby->rot[2], desired_heading, 0.010053098f, 0.28800002f, 0.25132746f, &vars->brake, 0);
        ApproachValue(&vars->unk_558, 0.0f, acceleration);
        if (vars->unk_558 == 0.0f && FastDiffRots(moby->rot[2], desired_heading) < 0.0872664749622345f) {
            vars->brake = 0.0f;
            done = 1;
        }
    }
    vec_scale_to_length(displacement, moby->rot_rows, vars->unk_558);
    FastVecAdd(destination, displacement, moby->position);
    if (!moby_move_over_ground(moby, moby->position, destination, 0.75f, 0.75f, 0.4f, 0.523598849773407f, 0))
        vars->unk_55C += 1;
    if (vars->unk_55C >= 30) {
        vars->unk_55C = 0;
        done = 1;
    }
    return done;
}


extern int FastDecTimer(void *moby);
extern void gfx_update_color_fade_pal(void *moby, void *a1);
extern void moby_update_eased_node(void *moby, void *a1, s32 a2, f32 f12, f32 f13);
extern void value_set_and_smooth_pal(void *moby, void *a1, s32 a2, s32 a3, f32 f12);
extern s32 g_game_tick_counter[] __attribute__((sda));
extern s32 func_342228(void *moby, void *a1);
extern s32 req_push_queue(u8 *moby, s32 a1);
extern s32 req_launch_queued(void *moby);
extern u16 *g_moby_l04_group_lists[];

/* Counts down the object's timers, ages the object by one tick and updates its animation blending (PAL: rates for 50 Hz). */
void enemy_tick_timers_blend_pal(Moby *moby) {
    char *vars = moby->pvars;
    u16 timer_value;

    gfx_update_color_fade_pal(moby, vars + 0x50);
    FastDecTimer(vars + 0x270);
    FastDecTimer(vars + 0x272);
    FastDecTimer(vars + 0x26);
    timer_value = moby->state_time;
    if (timer_value <= 0xFFFE) {
        moby->state_time = timer_value + 1;
    }
    vars += 0x2C0;
    moby_update_eased_node(moby, vars, 4, 0.0432f, 0.43200004f);
    value_set_and_smooth_pal(moby, vars, 4, 1, 2.5f);
}

