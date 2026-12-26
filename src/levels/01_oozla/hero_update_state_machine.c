#include "include_asm.h"
#include "names.h"

/* func_L01_002ADDC8 is defined in L01_002ADDC8-flags.c. */

/* func_L01_002B5218 is defined in L01_002ADDC8-ground-g8.c. */

/* func_L01_002B6390 is defined in L01_002ADDC8-motion.c. */

/* func_L01_002B7360 is defined in L01_002ADDC8-drive.c. */

/* func_L01_002BA1C0 (Oozla): the hero state handler, a switch on the state at 0x2294.
   One function: one prologue, one return.  It is func_L07_002B8618 (Siberius) with the states
   0x23, 0x24, 0x25, 0x2B, 0x37, 0x7C, 0x8A and 0x8B removed, the per-level symbols renamed and the
   locals laid out to retail's 0xF0 frame (the 0x20-byte structure at v20 takes the place of v10's
   extended structure, the old v30 vector is v20[4..6], v60 is a single vector).

   Flags (config/cflags.txt) are those of func_L07_002B8618 (the TI reload fix is unconditional). */

#include "common.h"
typedef int TI128 __attribute__((mode(TI)));
typedef union { u8 b[0x2600]; s8 c[0x2600]; s16 h[0x1300]; u16 uh[0x1300]; s32 i[0x980]; u32 u[0x980]; f32 f[0x980]; void *ptr[0x980]; s64 d[0x4C0]; TI128 q[0x260]; } HeroView;
#include "structs/record_2c.h"
#include "structs/hero.h"
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(d) (0)
extern char g_pad_state[];
extern u8 g_pad_pressed_flags[];
extern u8 g_hero_state_flags[];
extern u8 g_item_slot_to_record[];
extern u8 g_sound_state[];
extern char g_drive_velocity_view[];
extern char g_progress_statistics[];
extern u8 g_hero_state_machine_word[];
extern u32 g_frame_counter MACRO_ADDR;
extern s32 g_current_map_index MACRO_ADDR;
extern u8 g_status_flag_b[0x40] MACRO_ADDR;
extern u8 g_hero_override_flag MACRO_ADDR;
extern f32 g_hero_speed_param_table[][4] MACRO_ADDR;
extern s32 g_hero_input_lock MACRO_ADDR;
extern u8 g_hero_l01_state_machine_table[];
extern s32 g_str_swamp_monster_hold_debug MACRO_ADDR;
extern s32 g_level_word_unused MACRO_ADDR;
extern s32 g_level_word_unused_a MACRO_ADDR;
extern s32 g_level_word_unused_b MACRO_ADDR;
extern u8 g_camera_l01_state[];
extern u8 g_camera_l01_yaw[];
extern u8 g_view_l01_space_height[];
extern u8 g_contact_moby_list[];
extern u8 g_hero_l01_state_copy[];
extern u8 g_level_byte_buffer[];
extern u8 g_level_byte_data[];
extern Rec2C g_hero_anim_timing_table[];
extern s32 CollLine(s32, s32, s32, s32, s32);
extern s32 coll_process_hit(f32, s32, s32, s32, s32);
extern void FadeToBlack(s32);
extern s32 fast_dec_word_timer(s32);
extern s32 FastDecTimer(s32);
extern f32 square_root(f32);
extern f32 math_fabs(f32);
extern void vec_clear_128(s32);
extern void FastVecAdd(s32, s32, s32);
extern void FastVecSub(s32, s32, s32);
extern void FastVecScale(s32, s32, f32);
extern f32 FastVecDot(s32, s32);
extern void FastVecCross(s32, s32, s32);
extern f32 FastVecLength(s32);
extern f32 vec_length_xy(s32);
extern f32 fast_vec_dist(s32, s32);
extern f32 vec_distance_xy(s32, s32);
extern void vec_scale_to_length(s32, s32, f32);
extern void vec_set_length_xy(s32, s32, f32);
extern void matrix_mul_vec3(s32, s32, s32);
extern void transform_vector(s32, s32, s32);
extern f32 FastCos(f32);
extern f32 FastSin(f32);
extern f32 fast_arc_tan(f32, f32);
extern void euler_to_matrix(s32, s32);
extern void matrix_from_basis_rows(s32, s32);
extern f32 FastAddRotations(f32, f32);
extern f32 fast_subtract_rotations(f32, f32);
extern f32 FastDiffRots(f32, f32);
extern s32 FloatToInt(f32);
extern void gauge_popup_show(s32, s32, s32, f32);
extern char *CreateMoby(s32);
extern void moby_transform_joint_to_world(s32, s32, s32);
extern void func_002A0F48(s32);
extern s32 math_random_int_below(s32);
extern s32 math_random_int_range(s32, s32);
extern f32 math_random_float_range(f32, f32);
extern f32 math_random_signed_float_range(f32, f32);
extern s32 math_solve_quadratic(s32, s32, f32, f32, f32);
extern void make_hit_descriptor(s32, s32, s32, f32, s32);
extern int coll_sweep_from_object(s32, s32, s32, f32, f32, f32, s32, s32, s32);
extern void moby_queue_hit(s32, s32, s32, s32, s32, f32);
extern f32 ApproachValue(s32, f32, f32);
extern f32 math_spring_float_to_goal(s32, s32, f32, f32, f32, f32);
extern f32 vec_spring_to_target(s32, s32, s32, f32, f32, f32);
extern f32 math_shortest_angle_delta(s32, f32, f32);
extern void StepAngleTowardTarget(s32, s32, f32, f32);
extern f32 math_approach_with_velocity(s32, f32, s32, f32, f32, f32, s32);
extern s32 moby_is_in_special_class_range(s32);
extern void vec_clamp_length(s32, f32);
extern void vec_build_spherical_offset(s32, f32, f32, f32);
extern void part_spawn_white_flash(s32, s32, s32, f32);
extern void *part_spawn_bubble(s32, s32, f32, f32);
extern void snd_stop_voice(s32);
extern s32 PlayMobySound(s32, s32, s32);
extern void RippleDisturb(s32, s32, void *, f32, f32, f32, f32);
extern void pad_clamp_stick_to_unit_range(s32, s32, f32);
extern float AdjustHeroAnimationSpeedForTargetFrame(f32, f32, f32, f32);
extern f32 math_blend_table_entries_by_clock(s32, s32);
extern void hero_start_pose_offset(f32, f32, f32);
extern void part_spawn_jittered_after_delay(s32, s32);
extern void part_emit_hero_side_particles(s32, s32);
extern void part_emit_hero_trail_spark(s32, s32);
extern void EmitHeroRandomizedMotionEffects(s32, s32, s32);
extern void part_emit_hero_dust_and_debris(s32, s32, s32);
extern void EmitHeroTimedEffects(void);
extern void cam_set_limits_first(f32, f32);
extern void cam_set_limits_second(f32, f32);
extern void cam_set_limits_third(f32, f32);
extern void cam_set_limits_fourth(f32, f32);
extern void ProbeHeroAirborneWallContact(void);
extern s32 ProbeLedgeGrab(s32, s32, s32);
extern s32 hero_slot_item_id(s32);
extern void hero_update_turn_from_anim(void);
extern s32 math_is_below_plane_within_depth(f32);
extern void hero_resolve_stick_direction(f32, s32);
extern void hero_refresh_speed_from_timer(void);
extern void hero_rotate_matrix(f32, f32, f32);
extern void hero_steer_heading(s32, f32, f32, f32);
extern void hero_set_turn_rates(void);
extern void hero_approach_speed(f32, f32);
extern void hero_compute_push_direction(f32);
extern void hero_set_push_direction(s32);
extern void hero_cancel_velocity_into_wall(void);
extern void hero_build_move_impulse(f32, f32);
extern f32 hero_get_speed_along_forward(s32);
extern void hero_approach_velocity(f32);
extern void ApplyHeroGravityAndJumpMotion(void);
extern void UpdateHeroVelocityForState(void);
extern void hero_l00_select_aim_target(f32, f32, f32);
extern void hero_apply_mode_pose_offsets(void);
extern void hero_apply_mode_pose_offsets(void);
extern void UpdateHeroLeanAndSwayParameters(void);
extern void hero_apply_reference_tilt_rotation(s32, s32, s32, f32, f32, f32);
extern void hero_shrink_vector_by_amount(f32);
extern void hero_steer_reference_point(void);
extern f32 hero_get_direction_angle_delta(s32, s32);
extern s32 hero_play_sound(s32, s32);
extern void snd_update_slot_object(s32, s32, s32);
extern void hero_try_surface_push_response(f32, f32, f32);
extern void part_emit_effects_at_nearby_mobys(s32, s32);
extern void part_emit_hero_radial_particles(void);
extern void hero_setup_attached_object_transform(void);
extern void hero_update_height_offset(void);
extern s32 hero_try_start_grab(void);
extern void set_hero_animation(s32, s32, f32);
extern void hero_apply_mode_transform(s32, s32, f32);
extern void hero_build_relative_point(s32, s32, f32, f32, f32);
extern void hero_apply_mode_transform_reversed(s32, s32, f32);
extern void cam_offset_point_by_side_direction(s32, s32, f32);
extern void cam_offset_point_in_view_space(s32, s32, f32);
extern void cam_project_vector_onto_view_plane(s32, s32);
extern f32 cam_get_view_space_vector_length(s32);
extern f32 cam_get_view_space_height(s32);
extern void cam_set_view_space_height(s32, s32, f32);
extern void cam_set_view_space_vector_length(s32, s32, f32);
extern s32 actuator_play_pattern(s32);
extern s32 func_L00_002EE4D8(s32, s32, f32);
extern s32 math_lerp_int(s32, s32, f32);
extern void level_init_pending_slot(s32, s32);
extern void level_append_record_to_table(s32, s32, s32, f32);
extern void moby_update_transform_history_followers(s32, s32);
extern void vec_add_offset(s32, s32, f32, f32, f32);
extern s32 math_update_angle_and_blend(s32, s32, s32, f32);
extern f32 ReadPadFloatHistory(s32);
extern void *part_spawn_two_point_effect(s32, s32, f32);
extern s32 path_advance_index(s32, s32, s32, s32);
extern s32 Spline_AdvanceByDistance(s32, s32, s32, s32, s32, f32);
extern s32 find_nearest_path_point(s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void UpdateHeroAimTarget(f32, f32, f32);
extern void hero_update_held_grab(void);
extern s32 shooter_update_ranged_attack(s32);
extern s32 hero_get_weapon_anim_id(s32);
extern void hero_exit_vehicle_mode(s32);
extern void ClipHeroVelocityAgainstWall(s32);
extern s32 hero_l20_set_move_state(s32, s32);
/* Runs the hero's per-frame logic for whichever action the hero is in (idle, run, jump, swing and so on). */
void hero_l01_update_state_machine(void) {
    f32 speed_scale;
    s32 lim67;
    s32 *cnt32;
    Hero *hero;
    f32 work_vec0[4] __attribute__((aligned(16)));
    f32 work_vec1[4] __attribute__((aligned(16)));
    f32 work_vec2[8] __attribute__((aligned(16)));
    f32 hit_point[4] __attribute__((aligned(16)));
    f32 probe_point[4] __attribute__((aligned(16)));
    f32 work_vec5[4] __attribute__((aligned(16)));
    f32 stick_turn;
    f32 k03;
    s32 next_anim_id;
    s32 next_anim_blend;
    f32 accel;
    void *impulse_vec;
    void* var_v0_3_u2;
    void* velocity_9;
    f32 var_f12_16_u2;
    void* var_a1_5_u2;
    s32 var_a0_2_u2;
    void* var_s0_3_u2;
    s32 var_v0_8_u2;
    s32 var_v1_4_u2;
    void* var_a0_13_u2;
    s32 var_a0_2_u3;
    void* var_s0_3_u3;
    s32 early_frame;
    s32 late_frame;
    s32 middle_frame;
    s32 follower_mode;
    f32 k02;
    s32 cntA40;

    f32 spE0;
    f32 spE4;
    f32 spE8;
    f32 spEC;
    f32 spF0;
    f32 spF4;
    f32 vertical_speed;
    s32 spFC;
    f32 sp100;
    s32 sp104;
    f32 sp108;
    f32 sp10C;
    f32 glide_vertical_speed;
    s32 entry_state_counter;
    s32 entry_anim_id;
    s32 sp11C;
    f32 temp_f0;
    f32 temp_f0_10;
    f32 temp_f0_11;
    f32 temp_f0_12;
    f32 temp_f0_13;
    f32 target_range;
    f32 probe_y;
    f32 temp_f0_16;
    f32 probe_y_right;
    f32 temp_f0_18;
    f32 probe_y_left;
    f32 half_lean;
    f32 temp_f0_21;
    f32 fall_speed;
    f32 temp_f0_23;
    f32 temp_f0_24;
    f32 temp_f0_25;
    f32 temp_f0_26;
    f32 temp_f0_27;
    f32 temp_f0_28;
    f32 raised_z;
    f32 temp_f0_2;
    f32 target_distance;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f0_7;
    f32 temp_f0_8;
    f32 temp_f0_9;
    f32 temp_f12;
    f32 temp_f12_2;
    f32 temp_f12_3;
    f32 vertical_speed_2;
    f32 hero_z;
    f32 temp_f12_6;
    f32 temp_f12_7;
    f32 temp_f1;
    f32 temp_f1_10;
    f32 temp_f1_11;
    f32 sink_ratio_override;
    f32 temp_f1_13;
    f32 floor_z;
    f32 current_z;
    f32 temp_f1_16;
    f32 temp_f1_17;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 height_above_floor;
    f32 attack_clock;
    f32 abs_target_angle;
    f32 new_speed;
    f32 temp_f20;
    f32 temp_f20_10;
    f32 old_heading;
    f32 turn_lean;
    f32 temp_f20_13;
    f32 temp_f20_14;
    f32 temp_f20_15;
    f32 saved_move_speed;
    f32 temp_f20_17;
    f32 temp_f20_18;
    f32 temp_f20_19;
    f32 temp_f20_2;
    f32 temp_f20_3;
    f32 temp_f20_4;
    f32 temp_f20_5;
    f32 temp_f20_6;
    f32 temp_f20_7;
    f32 distance_gap;
    f32 recent_stick_angle;
    f32 temp_f21;
    f32 temp_f21_2;
    f32 temp_f21_3;
    f32 temp_f22;
    f32 probe_angle;
    f32 temp_f22_3;
    f32 temp_f24;
    f32 temp_f2;
    f32 abs_turn;
    f32 abs_turn_2;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 height_above_floor_2;
    f32 tracked_z;
    f32 temp_f3;
    f32 var_f0;
    f32 damping_scale;
    f32 var_f0_11;
    f32 slow_step;
    f32 var_f0_13;
    f32 var_f0_14;
    f32 var_f0_15;
    f32 var_f0_2;
    f32 abs_turn_to_target;
    f32 stop_distance;
    f32 angle_to_target;
    f32 var_f0_6;
    f32 var_f0_7;
    f32 var_f0_8;
    f32 var_f0_9;
    f32 rate_scale;
    f32 var_f12_10;
    f32 var_f12_11;
    f32 distance_to_target;
    f32 var_f12_14;
    f32 chase_scale;
    f32 var_f12_16;
    f32 var_f12_17;
    f32 var_f12_18;
    f32 approach_rate;
    f32 var_f12_20;
    f32 var_f12_21;
    f32 var_f12_22;
    f32 var_f12_4;
    f32 var_f12_5;
    f32 var_f12_6;
    f32 var_f12_7;
    f32 var_f12_8;
    f32 var_f12_9;
    f32 var_f14;
    f32 var_f14_2;
    f32 speed_ratio;
    f32 turn_factor;
    f32 speed_keep;
    f32 var_f1_4;
    f32 var_f1_5;
    f32 decel_rate;
    f32 var_f20_10;
    f32 var_f20_11;
    f32 var_f20_12;
    f32 horizontal_speed;
    f32 var_f20_2;
    f32 var_f20_3;
    f32 var_f20_4;
    f32 max_fall_speed;
    f32 signed_turn_to_target;
    f32 accel_scale;
    f32 decel;
    f32 var_f20_9;
    f32 rise_speed;
    f32 var_f21_2;
    f32 reach;
    f32 roll_step;
    f32 var_f21_5;
    f32 turn_step;
    f32 var_f21_7;
    f32 max_chase_scale;
    f32 glide_speed;
    f32 sink_ratio;
    f32 var_f2;
    f32 speed_cap;
    f32 lean;
    f32 var_f2_4;
    f32 var_f2_5;
    s16 launch_frame;
    s32 temp_v0_4;
    s16 temp_v0_8;
    s32 temp_v1_10;
    s32 temp_v1_9;
    s32 temp_a0_21;
    s32 turn_anim_id;
    s32 temp_a0_5;
    s32 temp_a0_7;
    s32 temp_a0_8;
    s32 temp_a0_9;
    s32 temp_a1_3;
    s32 target_moby;
    s32 lunge_target_moby;
    s32 temp_a1_7;
    s32 frames_in_state;
    s32 temp_a2;
    s32 temp_a2_2;
    s32 voice_index;
    s32 voice_index_2;
    s32 temp_s0_5;
    s32 temp_s0_9;
    s32 temp_s7;
    s32 temp_v0;
    s32 hit_count;
    s32 temp_v0_13;
    s32 temp_v0_14;
    s32 temp_v0_15;
    s32 temp_v0_16;
    s32 hit_count_2;
    s32 temp_v0_2;
    s32 temp_v1_12;
    s32 temp_v1_14;
    s32 temp_v1_16;
    s32 state_frames;
    s32 attack_kind;
    s32 attack_kind_2;
    s32 state_frames_2;
    s32 temp_v1_23;
    s32 state_frames_3;
    s32 map_index;
    s32 frames_state9;
    s32 frames_state10;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 temp_v1_7;
    s32 temp_v1_8;
    s32 var_a0;
    s32 var_a0_10;
    s32 var_a0_11;
    s32 button_held;
    s32 velocity_addr;
    s32 var_a0_4;
    s32 var_a0_5;
    s32 var_a0_8;
    s32 can_aim;
    s32 var_a1_2;
    s32 var_a2;
    s32 i;
    s32 j;
    s32 var_s1;
    s32 force_lunge_speed;
    s32 turn_within_limit;
    s32 var_s7;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_4;
    s32 var_v0_5;
    s32 map_index_2;
    s32 var_v0_7;
    s32 table_offset;
    s32 var_v1;
    s32 var_v1_2;
    s32 can_aim_2;
    s32 speed_table;
    s32* var_s1_4;
    s32* var_s1_6;
    u16 temp_v0_3;
    u16 temp_v1_11;
    u16 temp_v1_2;
    u32 temp_a0;
    u32 state;
    u32 temp_v1_13;
    u32 temp_v1_27;
    u32 temp_v1_28;
    u32 temp_v1_29;
    u32 temp_v1_30;
    u32 temp_v1_31;
    u32 state_2;
    u32 state_3;
    u32 state_4;
    u32 var_a1_3;
    u8 temp_a0_14;
    u8 anim_id;
    u8 temp_v1_25;
    u8 var_a0_6;
    void* temp_a0_10;
    void* temp_a0_11;
    void* velocity_2;
    void* temp_a0_13;
    void* velocity_3;
    void* voice;
    void* voice_2;
    void* hero_moby;
    void* temp_a0_6;
    void* temp_a1;
    void* mount_moby;
    void* temp_a1_6;
    void* entry_hero_moby;
    void* hero7C;
    f32 turn24;
    f32 gauge_angle;
    f32 min2B;
    void* heroA30;
    void* temp_s0;
    void* velocity_4;
    void* target_direction;
    void* trail_history;
    void* temp_s0_6;
    void* velocity_5;
    void* temp_s0_8;
    void* temp_s1;
    void* temp_s1_2;
    void* temp_s1_3;
    void* velocity_6;
    void* position;
    void* position_2;
    void* temp_s1_7;
    void* temp_s1_8;
    void* temp_s2;
    void* temp_s2_2;
    void* attack_timing;
    void* held_moby;
    void* temp_s2_5;
    void* temp_s4;
    void* temp_s4_2;
    void* temp_s5;
    void* temp_v0_10;
    void* temp_v0_5;
    void* temp_v0_6;
    void* temp_v0_7;
    void* temp_v0_9;
    void* current_hero_moby;
    void* temp_v1_17;
    void* temp_v1_32;
    void* temp_v1_37;
    void* temp_v1_38;
    void* temp_v1_39;
    void* var_a0_13;
    void* var_a0_7;
    void* var_a1_5;
    void* velocity_7;
    void* velocity_8;
    void* var_v0_3;

    entry_state_counter = g_hero.state.step;
    entry_hero_moby = g_hero.moby;
    entry_anim_id = (s32) M2C_FIELD(entry_hero_moby, u8*, 0x43);
    switch (g_hero.state.current) {                              /* switch 1 */
    case HERO_STATE_IDLE:                                       /* switch 1 */
    case HERO_STATE_LOOK:                                       /* switch 1 */
    case HERO_STATE_STOP:                                       /* switch 1 */
    case HERO_STATE_CROUCH:                                       /* switch 1 */
    case HERO_STATE_VISIBOMB:                                      /* switch 1 */
    case HERO_STATE_LOOK_WITH_WEAPON:                                      /* switch 1 */
    case HERO_STATE_STAND_STILL_30:                                      /* switch 1 */
    case HERO_STATE_DYING:                                      /* switch 1 */
    case HERO_STATE_MAGNET_ATTACK:                                      /* switch 1 */
    case HERO_STATE_STAND_STILL:                                      /* switch 1 */
    case HERO_STATE_ELECTRIC_DEATH:                                      /* switch 1 */
        hero_build_move_impulse(0.5f, 0.033333335f);
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        hero_resolve_stick_direction(1.0f, 0);
        state = g_hero.state.current;
        if ((state == 1) || (state == 0x1D)) {
            if (g_hero.hide_hero != 0) {
                (*(TI128*)work_vec0) = 0;
                work_vec0[0] = 1.0f;
                matrix_mul_vec3((s32) g_hero.motion.move_dir, (s32)((TI128*)work_vec0), (s32)&g_camera_l01_yaw[0x218]);
                g_hero.motion.move_yaw = ((HeroView *)g_camera_l01_yaw)->f[0];
                hero_steer_heading(0, 1.0f, 0.0f, 2.9088826f);
                if ((g_hero.item_hands != 0) && (g_hero.state_timer == 0x78)) {
                    if (((HeroView *)g_progress_statistics)->uh[0xD8/2] < 0xFFFF) {
                        ((HeroView *)g_progress_statistics)->uh[0xD8/2]++;
                    }
                    if (g_frame_counter > ((HeroView *)g_progress_statistics)->u[0xDC/4]) {
                        ((HeroView *)g_progress_statistics)->u[0xDC/4] = g_frame_counter;
                    }
                    ((HeroView *)g_progress_statistics)->u[0xE0/4] = ((HeroView *)g_progress_statistics)->u[0xE0/4] | (1 << g_current_map_index) | 0x80000000;
                }
            }
        }
        if (g_hero.state.current == HERO_STATE_STOP) {
            if (hero_try_start_grab() != 0) {
                break;
            }
        }
        if (g_hero.state.current == HERO_STATE_CROUCH) {
            if ((g_hero.stick_magnitude > 0.2f) || (anim_id = M2C_FIELD((char *)g_hero.moby, u8*, 0x43), (anim_id == 0xE)) || (anim_id == 0xF)) {
                if (g_hero.state.current == HERO_STATE_CROUCH) {
                    hero_steer_heading(0, 0.002f, 0.07f, 0.1163553f);
                }
                if (math_fabs(g_hero.motion.yaw_rate) > 0.0058177654f) {
                    turn_anim_id = g_hero.motion.yaw_rate < 0.0f;
                    turn_anim_id += 0xE;
                    if (M2C_FIELD((char *)g_hero.moby, u8*, 0x43) != turn_anim_id) {
                        set_hero_animation(turn_anim_id, 0, 5.0f);
                    }
                    temp_f0 = math_fabs(g_hero.motion.yaw_rate) * 18.093401f;
                    g_hero.anim_speed = temp_f0;
                    if (temp_f0 < 0.55f) {
                        g_hero.anim_speed = 0.55f;
                    }
                    if (g_hero.anim_speed > 2.5f) {
                        g_hero.anim_speed = 2.5f;
                    }
                } else if (g_hero.motion.yaw_rate == 0.0f) {
                    if (M2C_FIELD((char *)g_hero.moby, u8*, 0x43) != 0xD) {
                        set_hero_animation(0xD, 0, 7.0f);
                    }
                }
            }
        }
            state_4 = g_hero.state.current;
            g_hero.target_speed = 0.0f;
            if (state_4 == HERO_STATE_STOP) {
                rate_scale = g_hero.motion.move_slope + 1.0f;
                if (rate_scale > 1.0f) {
                    rate_scale = 1.0f;
                }
                hero_moby = g_hero.moby;
                decel_rate = rate_scale * 0.0075000003f;
                g_hero.stop_decel = decel_rate;
                if (M2C_FIELD(hero_moby, u8*, 0x42) == M2C_FIELD(hero_moby, u8*, 0x43)) {
                    speed_ratio = g_hero.motion.flat_speed / decel_rate;
                    if ((speed_ratio > 5.0f) && ((f32) M2C_FIELD(hero_moby, u8*, 0x41) < 5.5f)) {
                        AdjustHeroAnimationSpeedForTargetFrame(13.0f, speed_ratio, 0.5f, -1.0f);
                        if (g_hero.anim_speed > 1.1f) {
                            g_hero.anim_speed = 1.1f;
                        }
                    } else if ((f32) M2C_FIELD((char *)g_hero.moby, u8*, 0x41) > 6.5f) {
                        g_hero.anim_speed = 1.0f;
                    }
                }
            } else if (state_4 == HERO_STATE_CROUCH) {
                decel_rate = 0.0075000003f;
            } else {
                decel_rate = 0.004916667f;
            }
            hero_approach_speed(0.0f, decel_rate);
            vec_clear_128((s32)g_hero.motion.velocity);
            hero_shrink_vector_by_amount(decel_rate);
            if ((g_hero.on_magnet_ground != 0) && (g_status_flag_b[3] != 0)) {
                velocity_addr = (s32)g_hero.motion.velocity;
                if (g_hero.ground_distance > 0.2f) {
                    hero_apply_mode_transform(velocity_addr, velocity_addr + 0x30, 0.0061111115f);
                } else {
                    hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.015000001f);
                    if ((s32)g_hero.ground_moby != 0) {
                        qcopy(g_hero.motion.pos, g_hero.ground_point);
                        g_hero.ground_distance = 0.0f;
                        g_hero.air_frames = 0;
                    }
                }
            } else {
                ClipHeroVelocityAgainstWall(0);
                if (g_hero.air_frames == 0) {
                    hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.015000001f);
                } else {
                    hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.0069444445f);
                    hero_cancel_velocity_into_wall();
                }
            }
        break;
    case HERO_STATE_BIKE_85:                                      /* switch 1 */
        mount_moby = g_hero.ship_moby;
        qcopy(g_hero.motion.pos, (u8 *)mount_moby + 0x10);
        qcopy(g_hero.motion.rot, (u8 *)mount_moby + 0xF0);
        break;
    case HERO_STATE_WAIT_FOR_ITEM_RELEASE_THEN_IDLE:                                      /* switch 1 */
        next_anim_id = -1;
        next_anim_blend = 0;
        if (g_hero.on_ice_ground != 0) {
            hero_build_move_impulse(0.7f, 0.0f);
        } else {
            hero_build_move_impulse(0.5f, 0.033333335f);
        }
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        hero_resolve_stick_direction(1.0f, 0);
        hero_approach_speed(0.004916667f, 0.004916667f);
        vec_clear_128((s32)g_hero.motion.velocity);
        hero_shrink_vector_by_amount(0.004916667f);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32) (((void*)((char *)&g_hero + 0xF0)) + 0x20), 0.0069444445f);
            hero_cancel_velocity_into_wall();
        } else {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.015000001f);
        }
        if ((next_anim_id != -1) && (M2C_FIELD((char *)g_hero.moby, u8*, 0x42) != 0x36)) {
            set_hero_animation(next_anim_id, 0, (f32) next_anim_blend);
        } else {
            current_hero_moby = g_hero.moby;
            if ((M2C_FIELD(current_hero_moby, u8*, 0x60) & 2) && (M2C_FIELD(current_hero_moby, u8*, 0x42) == 0x36)) {
                set_hero_animation(hero_get_weapon_anim_id(0), 0, 5.0f);
            }
        }
        break;
    case HERO_STATE_WRENCH_SLAM:                                      /* switch 1 */
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_anim_timing_table[g_hero.attack_record].w[0x18/4])) {
            *(s8 *)((char *)&g_hero + 0x1239) = 2;
        }
        g_hero.target_speed = 0.0f;
        force_lunge_speed = 0;
        if ((*(s64 *)&g_hero.ground_type & (0xFFFFULL << 40)) || (g_hero.on_deadly_ground != 0) || (g_hero.ground_distance > 4.0f)) {
            force_lunge_speed = 1;
        }
        target_moby = (s32)g_hero.melee_target;
        if (target_moby != 0) {
            FastVecSub((s32)((TI128*)work_vec0), target_moby + 0x10, (s32) g_hero.motion.pos);
            target_range = cam_get_view_space_vector_length((s32)((TI128*)work_vec0));
            if (((target_range > 2.0f) && (target_range < 5.0f)) || (force_lunge_speed != 0)) {
                g_hero.target_speed = 0.075f;
            }
            hero_approach_speed(0.0069444445f, 0.0069444445f);
            vec_scale_to_length((s32) ((TI128*)work_vec1), (s32)((u8 *)&g_hero), g_hero.ground_speed);
            cam_set_view_space_vector_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0f);
            FastVecAdd((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, (s32) ((TI128*)work_vec1));
        } else {
            if ((force_lunge_speed != 0) && (g_hero.state_timer < 0x46)) {
                g_hero.target_speed = 0.075f;
            }
            hero_approach_speed(0.004166667f, 0.004166667f);
            cam_set_view_space_vector_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, g_hero.ground_speed);
        }
        if ((g_hero.heading_locked != 0) || ((s32)g_hero.melee_target != 0)) {
            g_hero.motion.move_yaw = g_hero.attack_target_yaw;
            qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
            hero_steer_heading(0, 0.05f, 0.2f, 0.2821616f);
        } else if (g_hero.anim_frame < 25.0f) {
            hero_l00_select_aim_target(8.0f, 1.0471977f, 1.0471977f);
        }
        height_above_floor = g_hero.ground_distance;
        rise_speed = 0.12833333f;
        if (height_above_floor > 2.25f) {
            rise_speed = 0.064166665f;
        } else if (height_above_floor > 1.8f) {
            rise_speed = 0.08983333f;
        }
        if ((g_hero.anim_changing == 0) && (g_hero.anim_frame > 23.5f) && (g_hero.motion.displacement[2] < 0.0f) && (g_hero.air_frames != 0)) {
            qcopy(work_vec0, g_hero.motion.pos);
            hero_apply_mode_transform_reversed((s32)((TI128*)work_vec0), (s32)((TI128*)work_vec0), -0.5f);
            vec_scale_to_length((s32) (TI128*)work_vec1, (s32)((u8 *)&g_hero), 2.0f);
            make_hit_descriptor((s32) ((TI128*)work_vec2), (s32) g_hero.moby, 0x10000, 2.0f, (s32) (TI128*)work_vec1);
            work_vec2[3] = 5627.925f;
            (*(u8*)((u8*)work_vec2+0x19)) = 1;
            (*(u16*)((u8*)work_vec2+0x1A)) = 0x47;
            (*(u8*)((u8*)work_vec2+0x18)) = 0;
            coll_process_hit(0.4f, (s32)((TI128*)work_vec0), 0x10, (s32) g_hero.moby, (s32) ((TI128*)work_vec2));
        }
        if (math_is_below_plane_within_depth(25.7f) != 0) {
            actuator_play_pattern(0x19);
            g_hero.item_hold_up_timer = 0x32;
            if (g_hero_override_flag != 0) {
                ((HeroView *)g_camera_l01_state)->f[0x180/4] = 0.1f;
                ((HeroView *)g_camera_l01_state)->i[0x188/4] = 0x1E;
                g_hero.charge_hit_timer = 0x23;
                ((HeroView *)g_camera_l01_state)->i[0x16C/4] = 0;
            }
        }
        state_frames = g_hero.state_timer;
        middle_frame = 0xE;
        if (state_frames < 9) {
            velocity_4 = g_hero.motion.velocity;
            vertical_speed = cam_get_view_space_height((s32) velocity_4);
            ApproachValue((s32) &vertical_speed, rise_speed, 0.041666668f);
            cam_set_view_space_height((s32) velocity_4, (s32) velocity_4, vertical_speed);
        } else if (state_frames > middle_frame) {
            velocity_6 = g_hero.motion.velocity;
            hero_apply_mode_transform((s32) velocity_6, (s32) velocity_6, 0.036111113f);
            if (cam_get_view_space_height((s32) velocity_6) < 0.0f) {
                g_hero.slam_descending = 1.0f;
            }
            max_fall_speed = -0.6166667f;
            if (g_hero_input_lock != 0) {
                max_fall_speed = -1.1666667f;
            }
            if (cam_get_view_space_height((s32) velocity_6) < max_fall_speed) {
                cam_set_view_space_height((s32) velocity_6, (s32) velocity_6, max_fall_speed);
            }
        }
        break;
    case HERO_STATE_WRENCH_THROW:                                      /* switch 1 */
    case HERO_STATE_AIMED_ATTACK:                                      /* switch 1 */
        g_hero.target_speed = 0.0f;
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_anim_timing_table[g_hero.attack_record].w[0x18/4])) {
            *(s8 *)((char *)&g_hero + 0x1239) = 2;
        }
        var_a0_8 = (g_hero.state.prev == HERO_STATE_LOOK) && (g_hero.state.prev_timer >= 0x15);
        if (var_a0_8 == 0) {
            if ((g_hero.heading_locked != 0) || ((s32)g_hero.melee_target != 0)) {
                turn_within_limit = 0;
                if (g_hero.gravity_mode != HERO_GRAVITY_WORLD_DOWN) {
                    target_direction = g_hero.melee_target_dir;
                    signed_turn_to_target = hero_get_direction_angle_delta((s32) target_direction, 0);
                    abs_turn_to_target = hero_get_direction_angle_delta((s32) target_direction, 1);
                } else {
                    signed_turn_to_target = fast_subtract_rotations(g_hero.attack_target_yaw, g_hero.motion.rot[2]);
                    abs_turn_to_target = math_shortest_angle_delta(1, g_hero.attack_target_yaw, g_hero.motion.rot[2]);
                }
                if (abs_turn_to_target < 4.3633237f) {
                    turn_within_limit = 1;
                }
                if (signed_turn_to_target > 0.0f) {
                    g_hero.anim_speed = (f32) (1.0f / (abs_turn_to_target + 1.0f));
                }
                g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
                qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
                if (turn_within_limit != 0) {
                    hero_steer_heading(1, 0.057f, 0.2f, 0.2821616f);
                } else {
                    hero_steer_heading(0, 0.057f, 0.2f, 0.2821616f);
                }
            } else {
                    can_aim = 1;
                    if ((g_hero.state.current == HERO_STATE_AIMED_ATTACK) && (g_hero.state_timer >= 0xC)) {
                        can_aim = 0;
                    } else if ((g_hero.anim_changing == 0) && (g_hero.anim_frame > 6.0f)) {
                        can_aim = 0;
                    }
                    if (can_aim != 0) {
                        if (g_hero.state.current == HERO_STATE_WRENCH_THROW) {
                            hero_l00_select_aim_target(14.0f, 0.52359885f, 0.78539824f);
                        } else {
                            UpdateHeroAimTarget(64.0f, 0.17453295f, 0.3490659f);
                        }
                    }
                }
        }
        if ((g_hero.anim_changing == 0) && (M2C_FIELD((char *)g_hero.moby, u8*, 0x43) == 0x1A) && (math_is_below_plane_within_depth(33.0f) != 0)) {
            if (g_hero.state.current == HERO_STATE_WRENCH_THROW) {
                hero_setup_attached_object_transform();
            }
        }
        hero_approach_speed(0.010277778f, 0.007777778f);
        hero_compute_push_direction(99999.0f);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.0069444445f);
        } else {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.015000001f);
            break;
        }
        break;
    case HERO_STATE_WRENCH_COMBO:                                      /* switch 1 */
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_anim_timing_table[g_hero.attack_record].w[0x20/4])) {
            *(s8 *)((char *)&g_hero + 0x1239) = 2;
        }
        lunge_target_moby = (s32)g_hero.melee_target;
        g_hero.target_speed = 0.0f;
        attack_timing = (g_hero.attack_record * 0x2C) + (s32)g_hero_anim_timing_table;
        if ((lunge_target_moby != 0) && (g_hero.state_timer < 4)) {
            position = &g_hero.motion;
            distance_to_target = vec_distance_xy(lunge_target_moby + 0x10, (s32) position);
            if ((*(s32*)&g_hero_input_lock) != 0) {
                distance_to_target = fast_vec_dist((s32)g_hero.melee_target + 0x10, (s32) position);
            }
            distance_to_target = distance_to_target - 0.5f;
            if (distance_to_target < 0.0f) {
                distance_to_target = 0.0f;
            }
            attack_kind = M2C_FIELD(attack_timing, s32*, 4);
            if (attack_kind == 0) {
                stop_distance = 0.75f;
                reach = 0.8f;
                max_chase_scale = 4.0f;
            } else if (attack_kind == 1) {
                stop_distance = 0.6f;
                reach = 1.7f;
                max_chase_scale = 4.0f;
            } else {
                stop_distance = 1.3f;
                reach = 1.7f;
                max_chase_scale = 1.9f;
            }
            distance_gap = distance_to_target - stop_distance;
            if (math_fabs(distance_gap) < (reach + 3.0f)) {
                chase_scale = distance_gap * 1.1111112f;
                if (max_chase_scale < chase_scale) {
                    chase_scale = max_chase_scale;
                }
                if (chase_scale > 1.0f) {
                    g_hero.speed_scale = chase_scale;
                }
            }
        }
        attack_kind_2 = M2C_FIELD(attack_timing, s32*, 4);
        switch (attack_kind_2) {
        case 0:
            if (g_hero.anim_frame < 18.0f) {
                g_hero.target_speed = g_hero.speed_scale * 0.07333334f;
            }
            break;
        case 1:
            attack_clock = g_hero.anim_frame;
            if ((g_hero.anim_changing != 0) || (attack_clock < 9.0f)) {
                if (attack_clock > 8.0f) {
                    g_hero.target_speed = g_hero.speed_scale * 0.050000004f;
                } else if (attack_clock > 7.0f) {
                    g_hero.target_speed = g_hero.speed_scale * 0.075f;
                } else {
                    g_hero.target_speed = g_hero.speed_scale * 0.095f;
                }
            }
            break;
        case 2:
            if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < 12.0f)) {
                g_hero.target_speed = g_hero.speed_scale * 0.06166667f;
            }
            break;
        }
        ApproachValue((s32)&g_hero.anim_speed, 1.0f, 0.2f);
        if ((g_hero.heading_locked != 0) || ((s32)g_hero.melee_target != 0)) {
        if (g_hero.gravity_mode != HERO_GRAVITY_WORLD_DOWN) {
            angle_to_target = hero_get_direction_angle_delta((s32)g_hero.melee_target_dir, 0);
        } else {
            angle_to_target = fast_subtract_rotations(g_hero.attack_target_yaw, g_hero.motion.rot[2]);
        }
        abs_target_angle = math_fabs(angle_to_target);
        if ((M2C_FIELD(attack_timing, s32*, 4) == 1) && (angle_to_target > 0.0f)) {
            g_hero.anim_speed = (f32) (1.0f / (abs_target_angle + 1.0f));
        }
        g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
        qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
        hero_steer_heading(0, 0.05f, 0.2f, 0.2821616f);
    } else {
        can_aim_2 = 1;
        if ((M2C_FIELD(attack_timing, s32*, 4) == 1) && (g_hero.anim_changing == 0) && (g_hero.anim_frame > 7.0f)) {
            can_aim_2 = 0;
        }
        if (can_aim_2 != 0) {
            hero_l00_select_aim_target(5.0f, 0.78539824f, 0.78539824f);
        }
    }
        hero_approach_speed(0.010277778f, 0.007777778f);
        if (g_hero.heading_locked != 0) {
            if (g_hero.gravity_mode != HERO_GRAVITY_WORLD_DOWN) {
                hero_set_push_direction((s32) g_hero.melee_target_dir);
            } else {
                hero_compute_push_direction(g_hero.attack_target_yaw);
            }
        } else {
            hero_compute_push_direction(99999.0f);
        }
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.0069444445f);
        } else {
            velocity_2 = g_hero.motion.velocity;
            hero_apply_mode_transform((s32) velocity_2, (s32) velocity_2, 0.015000001f);
        }
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
            break;
    case HERO_STATE_WALL_BONK:                                      /* switch 1 */
        ApproachValue((s32)&g_hero.ground_speed, 0.0f, 0.006666667f);
        if ((*(s32*)&g_hero_input_lock) != 0) {
            vec_scale_to_length((s32)g_hero.motion.velocity, (s32)g_hero.unk_BD0, g_hero.ground_speed);
            if (g_hero.ground_distance > 0.0f) {
                hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.resolved_velocity_z, 0.0069444445f);
            } else {
                cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0f);
            }
            FastVecScale((s32)g_hero.motion.move_dir, (s32)g_hero.unk_BD0, -1.0f);
        } else {
            g_hero.motion.velocity[0] = (f32) (FastCos(g_hero.pushback_yaw) * g_hero.ground_speed);
            g_hero.motion.velocity[1] = (f32) (FastSin(g_hero.pushback_yaw) * g_hero.ground_speed);
            if (g_hero.ground_distance > 0.0f) {
                g_hero.motion.velocity[2] = (f32) (g_hero.motion.resolved_velocity[2] - 0.0069444445f);
            } else {
                g_hero.motion.velocity[2] = 0.0f;
            }
            g_hero.motion.move_yaw = FastAddRotations(g_hero.pushback_yaw, 3.1415927f);
        }
        hero_steer_heading(0, 0.05f, 0.2f, 0.2821616f);
        break;
    case HERO_STATE_WALLOPER_ATTACK:                                      /* switch 1 */
        if ((g_hero.heading_locked != 0) || ((s32)g_hero.melee_target != 0)) {
            g_hero.motion.move_yaw = g_hero.attack_target_yaw;
            hero_steer_heading(0, 0.05f, 0.2f, 0.2821616f);
        } else if (g_hero.state_timer < 4) {
            hero_l00_select_aim_target(11.0f, 0.8726647f, -1.0f);
        }
        early_frame = 0xA;
        late_frame = 0x12;
        state_frames_2 = g_hero.state_timer;
        g_hero.target_speed = 0.0f;
        if (state_frames_2 > early_frame) {
            if (state_frames_2 < 0x12) {
                g_hero.target_speed = 0.3f;
            }
        }
        if ((g_hero.state_timer == 8) && (g_hero.motion.platform_speed < 0.33333334f)) {
            trail_history = (char *)&g_hero + 0x18E0;
            level_init_pending_slot((s32) g_hero.moby, (s32) trail_history);
            level_append_record_to_table((s32) trail_history, 0x30, 2, 0.0f);
            level_append_record_to_table((s32) trail_history, 0x17, 4, 0.0f);
            level_append_record_to_table((s32) trail_history, 0xC, 6, 0.0f);
        }
        follower_mode = (g_hero.state_timer > late_frame) ? 5 : 0;
        moby_update_transform_history_followers((s32) ((char *)&g_hero + 0x18E0), follower_mode);
        if (g_hero.state_timer > early_frame) {
            hero_approach_speed(0.05277778f, 0.025f);
        }
        if (g_hero.heading_locked != 0) {
            hero_compute_push_direction(g_hero.attack_target_yaw);
        } else {
            hero_compute_push_direction(99999.0f);
        }
        if (g_hero.state.current == HERO_STATE_WALLOPER_ATTACK) {
            state_frames_3 = g_hero.state_timer;
            if ((state_frames_3 > early_frame) && (state_frames_3 < 0x16)) {
                held_moby = g_hero.items[0].moby;
                if (held_moby != 0) {
                    position_2 = &g_hero.motion;
                    work_vec2[4] = 2.0f * FastCos(g_hero.motion.rot[2]);
                    work_vec2[5] = 2.0f * FastSin(g_hero.motion.rot[2]);
                    work_vec2[6] = 1.3f;
                    make_hit_descriptor((s32)((TI128*)work_vec0), (s32) g_hero.moby, 0x30000, 3.0f, (s32) ((TI128*)&work_vec2[4]));
                    (*(u8*)((u8*)work_vec1+9)) = 3;
                    work_vec0[3] = 5627.925f;
                    (*(u8*)((u8*)work_vec1+8)) = 0;
                    probe_angle = g_hero.motion.rot[2];
                    (*(u16*)((u8*)work_vec1+10)) = M2C_FIELD(held_moby, u16*, 0xAA);
                    hit_point[0] = FastCos(probe_angle) * 0.8f;
                    probe_y = FastSin(probe_angle) * 0.8f;
                    hit_point[2] = 0.55f;
                    hit_point[1] = probe_y;
                    FastVecAdd((s32) &hit_point[0], (s32) &hit_point[0], (s32) position_2);
                    part_emit_effects_at_nearby_mobys((s32) held_moby, coll_process_hit(0.8f, (s32) &hit_point[0], 0, (s32) held_moby, (s32)((TI128*)work_vec0)));
                    probe_angle = FastAddRotations(g_hero.motion.rot[2], -0.8726647f);
                    hit_point[0] = FastCos(probe_angle) * 0.8f;
                    probe_y_right = FastSin(probe_angle) * 0.8f;
                    hit_point[2] = 0.55f;
                    hit_point[1] = probe_y_right;
                    FastVecAdd((s32) &hit_point[0], (s32) &hit_point[0], (s32) position_2);
                    part_emit_effects_at_nearby_mobys((s32) held_moby, coll_process_hit(0.8f, (s32) &hit_point[0], 0, (s32) g_hero.moby, (s32)((TI128*)work_vec0)));
                    probe_angle = FastAddRotations(g_hero.motion.rot[2], 0.8726647f);
                    hit_point[0] = FastCos(probe_angle) * 0.8f;
                    probe_y_left = FastSin(probe_angle) * 0.8f;
                    hit_point[2] = 0.55f;
                    hit_point[1] = probe_y_left;
                    FastVecAdd((s32) &hit_point[0], (s32) &hit_point[0], (s32) position_2);
                    part_emit_effects_at_nearby_mobys((s32) held_moby, coll_process_hit(0.8f, (s32) &hit_point[0], 0, (s32) held_moby, (s32)((TI128*)work_vec0)));
                }
            }
        }
        if (g_hero.state_timer >= 0xB) {
            hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        }
        ClipHeroVelocityAgainstWall(1);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity, 0.0061111115f);
            hero_cancel_velocity_into_wall();
            break;
        }
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.015000001f);
        break;
    case HERO_STATE_GLOVE_THROW:                                      /* switch 1 */
        g_hero.target_speed = 0.0f;
        if (g_hero.heading_locked != 0) {
            g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
            qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
            hero_steer_heading(0, 0.04f, 0.2f, 0.2821616f);
        } else {
            hero_l00_select_aim_target(11.0f, 0.8726647f, -1.0f);
        }
        hero_approach_speed(0.008333334f, 0.009722223f);
        hero_compute_push_direction(99999.0f);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.displacement, 0.015000001f);
            hero_cancel_velocity_into_wall();
            break;
        }
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.015000001f);
        break;
    case HERO_STATE_RUN:                                       /* switch 1 */
    case HERO_STATE_WADE:                                      /* switch 1 */
        if (g_hero.locked_on == 0) {
            if (g_hero.motion.flat_speed < 0.028333336f) {
                g_hero.run_turning = 1U;
                if ((math_fabs(g_hero.motion.yaw_error) > 2.0943954f) && (g_hero.stick_magnitude == 1.0f)) {
                    g_hero.run_quick_turn = 1U;
                }
            }
            recent_stick_angle = ReadPadFloatHistory(1);
            if ((FastDiffRots(recent_stick_angle, ReadPadFloatHistory(7)) > 1.9198624f) && (math_fabs(g_hero.motion.yaw_error) > 1.2217306f) && (g_hero.stick_magnitude == 1.0f)) {
                g_hero.run_quick_turn = 1U;
                g_hero.run_turning = 1U;
            }
            if (math_fabs(g_hero.motion.yaw_error) < 0.087266475f) {
                g_hero.run_turning = 0U;
            }
        }
        if ((g_hero.run_quick_turn != 0) && (math_fabs(g_hero.motion.yaw_error) < 0.06981318f)) {
            g_hero.run_quick_turn = 0U;
        }
        if (g_hero.stick_magnitude < 0.2f) {
            if (g_hero.unk_410 != 0) {
                g_hero.run_quick_turn = 1U;
            }
            g_hero.target_speed = 0.0f;
            qcopy(g_hero.motion.move_dir, g_hero.run_start_dir);
            g_hero.motion.move_yaw = (f32) g_hero.run_yaw;
        } else {
            hero_refresh_speed_from_timer();
            if ((hero_slot_item_id(0) == 0xA) && ((g_hero.raw_stick_magnitude == 1.0f) || (g_hero.unk_410 != 0)) && (g_hero.item_anim_held == 0)) {
                qcopy(g_hero.run_start_dir, g_hero.motion.move_dir);
                g_hero.unk_410 = 1;
                g_hero.run_yaw = g_hero.motion.move_yaw;
            } else {
                qcopy(g_hero.run_start_dir, g_hero.rot_matrix);
                g_hero.run_yaw = g_hero.motion.rot[2];
            }
        }
        if (g_hero.impulse_speed > 0.0f) {
            impulse_vec = g_hero.move_impulse;
            hero_build_move_impulse(0.7f, 0.0f);
            (*(TI128*)work_vec0) = *(TI128 *)g_hero.move_impulse;
            new_speed = g_hero.target_speed + hero_get_speed_along_forward((s32)((TI128*)work_vec0));
            g_hero.target_speed = new_speed;
            if (new_speed < 0.011666667f) {
                g_hero.target_speed = 0.011666667f;
            }
            vec_clear_128((s32) impulse_vec);
        }
        accel_scale = 1.0f;
        if (g_hero.locked_on != 0) {
            hero_update_turn_from_anim();
        } else {
            g_hero.lock_yaw = (f32) g_hero.motion.rot[2];
            qcopy(g_hero.items[6].lock_dir, g_hero.rot_matrix);
            if ((g_hero.state.step == 1) && (g_hero.run_quick_turn == 0) && (g_hero.item_anim_held == 0)) {
                hero_steer_heading(0, 0.02f, 0.17f, 0.16580631f);
            } else {
                abs_turn = math_fabs(g_hero.motion.yaw_error);
                if (((g_hero.stick_magnitude < 0.9f) || ((g_hero.item_anim_held != 0) && (g_hero.run_quick_turn == 0))) && (abs_turn > 0.78539824f)) {
                    accel_scale = 0.0f;
                }
                hero_set_turn_rates();
            }
        }
        hero_apply_mode_pose_offsets();
        UpdateHeroLeanAndSwayParameters();
        if (g_hero.run_quick_turn != 0) {
            speed_cap = 0.09916667f - (math_fabs(g_hero.motion.yaw_error) * 0.029178405f);
            if (speed_cap < 0.0f) {
                speed_cap = 0.0f;
            }
            if (speed_cap < g_hero.target_speed) {
                g_hero.target_speed = speed_cap;
            }
        }
        accel = accel_scale * 0.005f;
        decel = 0.0055555557f;
        if (g_hero.run_quick_turn != 0) {
            turn_factor = 2.617994f - g_hero.motion.yaw_error;
            if (turn_factor > 1.0f) {
                turn_factor = 1.0f;
            }
            if (turn_factor < 0.2f) {
                turn_factor = 0.2f;
            }
            decel = 0.004722222f;
            g_hero.target_speed = (f32) (g_hero.target_speed * turn_factor);
        }
        abs_turn_2 = math_fabs(g_hero.motion.yaw_error);
        if ((g_hero.stick_magnitude < 0.75f) && (abs_turn_2 > 0.6108653f)) {
            speed_keep = 1.0f - (abs_turn_2 * 0.4f);
            if (speed_keep < 0.0f) {
                speed_keep = 0.0f;
            }
            g_hero.target_speed = (f32) (g_hero.target_speed * speed_keep);
        }
        hero_approach_speed(accel, decel);
        if ((g_hero.run_turning != 0) || (g_hero.locked_on != 0)) {
            if (g_hero.gravity_mode == HERO_GRAVITY_WORLD_DOWN) {
                if (g_hero.locked_on != 0) {
                    hero_compute_push_direction(g_hero.lock_yaw);
                } else {
                    hero_compute_push_direction(g_hero.motion.move_yaw);
                }
            } else if (g_hero.locked_on != 0) {
                hero_set_push_direction((s32) g_hero.items[6].lock_dir);
            } else {
                hero_set_push_direction((s32) g_hero.motion.move_dir);
            }
        } else {
            hero_compute_push_direction(99999.0f);
        }
        ClipHeroVelocityAgainstWall(1);
        if (g_hero.carried_timer != 0) {
            hero_try_surface_push_response(5.0f, 0.2f, 0.35f);
        }
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.0069444445f);
            hero_cancel_velocity_into_wall();
            break;
        }
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.015000001f);
        break;
    case HERO_STATE_CHARGE_BOOTS:                                      /* switch 1 */
        snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        hero_resolve_stick_direction(1.0f, 0);
        g_hero.target_speed = 0.19166668f;
        pad_clamp_stick_to_unit_range((s32)((TI128*)work_vec0), (s32) ((char *)&g_hero + 0x9F0), 0.17f);
        roll_step = (g_hero.stick_magnitude * 0.020362178f) * work_vec0[0];
        if ((*(s32*)&g_hero_input_lock) == 0) {
            if (g_hero.state_timer < 0x3C) {
                roll_step *= 0.1f;
                g_hero.target_speed = 0.5f;
            }
        }
        if (g_hero.stick_magnitude > 0.2f) {
            hero_rotate_matrix(0.0f, 0.0f, roll_step);
        }
        hero_approach_speed(0.027777778f, 0.004166667f);
        hero_compute_push_direction(99999.0f);
        if ((*(s32*)&g_hero_input_lock) != 0) {
            qcopy(work_vec1, g_hero.ground_point);
            hero_apply_mode_transform_reversed((s32) ((TI128*)work_vec1), (s32) ((TI128*)work_vec1), 0.17f);
            vec_spring_to_target((s32) g_hero.motion.pos, (s32) ((TI128*)work_vec1), (s32) ((char *)&g_hero + 0xA00), 0.04f, 0.3f, 0.125f);
        } else {
            math_spring_float_to_goal((s32) &g_hero.motion.pos[2], (s32) ((char *)&g_hero + 0xA00), g_hero.ground_z + 0.17f, 0.04f, 0.3f, 0.125f);
        }
        FastVecScale((s32) ((TI128*)work_vec1), (s32)g_hero.motion.displacement, 3.0f);
        FastVecAdd((s32) ((TI128*)work_vec1), (s32) ((TI128*)work_vec1), (s32)g_hero.motion.body_center);
        hit_count = coll_process_hit(0.57f, (s32) ((TI128*)work_vec1), 0, (s32) g_hero.moby, 0);
        if (hit_count != 0) {
            FastVecScale((s32) ((TI128*)work_vec2), (s32)g_hero.motion.displacement, 7.0f);
            for (i = 0; i < hit_count; i++) {
                if (moby_is_in_special_class_range(((s32 *)g_contact_moby_list)[i]) != 0) {
                    moby_queue_hit(((s32 *)g_contact_moby_list)[i], (s32) g_hero.moby, 0x10000, (s32) &g_hero.motion, (s32) ((TI128*)work_vec2), 1.0f);
                }
            }
        }
        cam_set_limits_first(0.017f, 0.3f);
        cam_set_limits_third(0.025f, 0.3f);
        cam_set_limits_fourth(0.03f, 0.27f);
        lean = roll_step * 27.0f;
        if (lean > 1.7f) {
            lean = 1.7f;
        } else if (lean < -1.7f) {
            lean = -1.7f;
        }
        half_lean = lean * 0.5f;
        ((HeroView *)g_hero_l01_state_copy)->f[0x60/4] = (f32) -lean;
        ((HeroView *)g_hero_l01_state_copy)->f[0x278/4] = half_lean;
        ((HeroView *)g_hero_l01_state_copy)->f[0x1C8/4] = half_lean;
        break;
    case HERO_STATE_SLIDE:                                      /* switch 1 */
        map_index = (*(s32*)&g_current_map_index);
        if (map_index == 0) {
            snd_update_slot_object(2, (s32) g_hero.moby, 0x13);
            map_index_2 = g_current_map_index;
        } else {
            if (map_index != 1) {
                snd_update_slot_object(2, (s32) g_hero.moby, 6);
            }
            map_index_2 = (*(s32*)&g_current_map_index);
        }
        if ((u32) map_index_2 < 2U) {
            EmitHeroRandomizedMotionEffects(4, 2, 1);
        } else {
            EmitHeroRandomizedMotionEffects(4, 2, 0);
            work_vec0[0] = g_hero.motion.pos[0] + math_random_float_range(-0.25f, 0.25f);
            work_vec0[1] = g_hero.motion.pos[1] + math_random_float_range(-0.25f, 0.25f);
            work_vec0[2] = g_hero.motion.pos[2] + math_random_float_range(-0.1f, 0.4f);
            FastVecScale((s32) ((TI128*)work_vec1), (s32) g_hero.motion.displacement, 0.9f);
            work_vec1[0] += math_random_float_range(-0.011666667f, 0.011666667f);
            work_vec1[1] += math_random_float_range(-0.011666667f, 0.011666667f);
            work_vec1[2] = M2C_BITWISE(f32, work_vec1[2]) + math_random_float_range(0.016666668f, 0.033333335f);
            part_spawn_two_point_effect((s32)((TI128*)work_vec0), (s32) ((TI128*)work_vec1), math_random_float_range(37800.0f, 75600.0f));
        }
        g_hero.motion.move_yaw = (f32) g_hero.slide_yaw;
        old_heading = g_hero.motion.rot[2];
        hero_steer_heading(0, 0.033f, 0.3f, 0.069813184f);
        turn_step = FastDiffRots(g_hero.motion.rot[2], old_heading);
        vec_clear_128((s32) g_hero.motion.velocity);
        hero_shrink_vector_by_amount(0.0019444445f);
        fall_speed = g_hero.motion.displacement[2] - 0.013888889f;
        g_hero.motion.velocity[2] = fall_speed;
        if (fall_speed > -0.011111111f) {
            g_hero.motion.velocity[2] = -0.011111111f;
        }
        if (turn_step > 0.023271061f) {
            turn_step = 0.023271061f;
        }
        turn_lean = turn_step * 9.0f;
        math_approach_with_velocity((s32) g_hero.motion.rot, turn_lean * 0.5f, (s32) &g_hero.roll_spring_velocity, 0.007f, 0.17f, 0.020362178f, 0);
        math_approach_with_velocity((s32) &g_hero.motion.rot[1], -g_hero.slide_pitch, (s32) &g_hero.slide_pitch_vel, 0.035f, 0.3f, 0.031997707f, 0);
        cam_set_limits_second(0.009f, 0.22f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        ((HeroView *)g_hero_l01_state_copy)->f[0x118/4] = (f32) (turn_lean * 2.1f);
        ((HeroView *)g_hero_l01_state_copy)->f[0x110/4] = (f32) (turn_lean * 3.5f);
        break;
    case HERO_STATE_LEDGE_HANG_ENTRY:                                      /* switch 1 */
    case HERO_STATE_LEDGE_HANG:                                      /* switch 1 */
        FastVecSub((s32)g_hero.motion.move_dir, (s32)g_hero.ledge_hang_pos, (s32)g_hero.unk_550);
        g_hero.motion.move_yaw = fast_arc_tan(g_hero.motion.move_dir[0], g_hero.motion.move_dir[1]);
        hero_steer_heading(0, 0.04f, 0.2f, 0.10471977f);
        if (g_hero.gravity_mode != HERO_GRAVITY_TOWARD_REFERENCE_POINT) {
            StepAngleTowardTarget((s32)&g_hero.motion.rot[1], 0, 0.0f, 0.078539826f);
        }
        FastVecSub((s32)g_hero.motion.velocity, (s32)g_hero.unk_550, (s32)g_hero.motion.pos);
        vec_clamp_length((s32)g_hero.motion.velocity, 0.06666667f);
        ApproachValue((s32)&g_hero.ledge_smoothed_z, g_hero.motion.pos[2], 0.050000004f);
        break;
    case HERO_STATE_LEDGE_SHIMMY_POSITIVE_YAW:                                      /* switch 1 */
    case HERO_STATE_LEDGE_SHIMMY_NEGATIVE_YAW:                                      /* switch 1 */
        FastVecSub((s32)g_hero.motion.move_dir, (s32)g_hero.ledge_hang_pos, (s32)g_hero.unk_550);
        g_hero.motion.move_yaw = fast_arc_tan(g_hero.motion.move_dir[0], g_hero.motion.move_dir[1]);
        hero_steer_heading(0, 0.02f, 0.2f, 0.078539826f);
        FastVecSub((s32) ((TI128*)work_vec5), (s32)g_hero.ledge_hang_pos, (s32)g_hero.unk_550);
        vec_clear_128((s32)g_hero.motion.velocity);
        if (g_hero.state.current == HERO_STATE_LEDGE_SHIMMY_POSITIVE_YAW) {
            FastVecCross((s32) &hit_point[0], (s32)g_hero.gravity_dir, (s32) ((TI128*)work_vec5));
        } else {
            FastVecCross((s32) &hit_point[0], (s32) ((TI128*)work_vec5), (s32)g_hero.gravity_dir);
        }
        vec_scale_to_length((s32) &hit_point[0], (s32) &hit_point[0], 0.2f);
        FastVecAdd((s32) &probe_point[0], (s32)g_hero.motion.pos, (s32) &hit_point[0]);
        if ((ProbeLedgeGrab((s32)&g_hero.motion, (s32)g_hero.motion.rot, 0) != 0) && (ProbeLedgeGrab((s32) &probe_point[0], (s32)g_hero.motion.rot, (s32)((TI128*)work_vec0)) != 0)) {
            FastVecSub((s32)g_hero.motion.velocity, (s32)((TI128*)work_vec0), (s32)g_hero.motion.pos);
            table_offset = FloatToInt(g_hero.anim_frame) * 4;
            speed_table = (s32)g_hero_l01_state_machine_table;
            vec_scale_to_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, *(f32*)(table_offset + speed_table) * 0.5f);
        }
        break;
    case HERO_STATE_SLIP:                                      /* switch 1 */
        g_hero.motion.move_yaw = g_hero.downhill_yaw;
        g_hero.target_speed = 0.09166667f;
        hero_approach_velocity(0.0069444445f);
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.005f);
        break;
    case HERO_STATE_FALL:                                       /* switch 1 */
    case HERO_STATE_GRAPPLE_SWING_FALL:                                      /* switch 1 */
        hero_refresh_speed_from_timer();
        if (g_hero.move_lock_timer == 0) {
            UpdateHeroVelocityForState();
        }
        velocity_8 = g_hero.motion.velocity;
        hero_apply_mode_pose_offsets();
        hero_build_move_impulse(0.7f, 0.0f);
        hero_apply_mode_transform((s32) velocity_8, (s32) velocity_8, g_hero.fall_state_gravity);
        if (cam_get_view_space_height((s32) velocity_8) < -0.8333334f) {
            cam_set_view_space_height((s32) velocity_8, (s32) velocity_8, -0.8333334f);
        }
        break;
    case HERO_STATE_FATAL_FALL:                                      /* switch 1 */
        g_hero.item_use_locked = 1;
        velocity_9 = g_hero.motion.velocity;
        ApproachValue((s32) &g_hero.fatal_fall_roll_rate, g_hero.pivot_rot_x_target, 0.0024240687f);
        ApproachValue((s32) &g_hero.fixed_pivot_rot_y, g_hero.fatal_fall_tumble_target_y, 0.0024240687f);
        hero_start_pose_offset(g_hero.fatal_fall_roll_rate, g_hero.fixed_pivot_rot_y, 0.0f);
        func_L00_002EE4D8((s32) velocity_9, (s32) velocity_9, vec_length_xy((s32) velocity_9) * 0.9f);
        hero_apply_mode_transform((s32) velocity_9, (s32) velocity_9, g_hero.fall_state_gravity);
        if (cam_get_view_space_height((s32) velocity_9) < -0.8333334f) {
            cam_set_view_space_height((s32) velocity_9, (s32) velocity_9, -0.8333334f);
        }
        break;
    case HERO_STATE_LEVITATOR:                                      /* switch 1 */
        snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        gauge_angle = (f32) math_lerp_int(0x2D0, 0xB4, g_hero.levitator_power * 0.02f) * 0.00029088825f;
        gauge_popup_show(2, math_update_angle_and_blend((s32) ((char *)&g_hero + 0x5A0), 0x60FFFFFF, 0x40FFC0A0, gauge_angle), 0, 1.0f - (g_hero.levitator_power * 0.02f));
        button_held = (s32) ((HeroView *)g_pad_state)->d[0x1A0/8] & 0x40;
        if (g_hero.levitator_power == 0.0f) {
            button_held = 0;
        }
        if (button_held != 0) {
            ApproachValue((s32) &g_hero.levitator_power, 0.0f, 0.1f);
            velocity_3 = g_hero.motion.velocity;
            cam_offset_point_in_view_space((s32) velocity_3, (s32) velocity_3, 0.025f);
        } else {
            ApproachValue((s32) &g_hero.levitator_power, 0.0f, 0.02f);
        }
        if (((HeroView *)g_pad_state)->i[0x1A4/4] & 0x40) {
            ApproachValue((s32)&g_hero.levitator_power, 0.0f, 0.5f);
        }
        hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0075000003f);
        if (cam_get_view_space_height((s32)g_hero.motion.velocity) > 0.10000001f) {
            cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.10000001f);
        }
        if (cam_get_view_space_height((s32)g_hero.motion.velocity) < -0.20000002f) {
            cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, -0.20000002f);
        }
        vertical_speed_2 = cam_get_view_space_height((s32)g_hero.motion.velocity);
        if ((g_hero.levitator_power > 25.0f) && (g_hero.levitator_low_frames < 0x5A) && (vertical_speed_2 < 0.0f) && (height_above_floor_2 = g_hero.ground_distance, (height_above_floor_2 < 1.2f))) {
            damping_scale = (height_above_floor_2 - 0.25f) * 1.0526315f;
            g_hero.levitator_low_frames = (s16) ((u16) g_hero.levitator_low_frames + 1);
            if (damping_scale < 0.0f) {
                damping_scale = 0.0f;
            }
            cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, vertical_speed_2 * damping_scale);
            if (g_hero.ground_distance < 0.25f) {
                math_spring_float_to_goal((s32)&g_hero.motion.pos[2], (s32)&g_hero.levitator_power_vel, g_hero.ground_z + 0.25f, 0.027f, 0.3f, 0.083333336f);
            }
        } else if (vertical_speed_2 > 0.0f) {
            g_hero.levitator_low_frames = 0;
        }
        (*(f32*)&g_view_l01_space_height) = cam_get_view_space_height((s32)g_hero.motion.velocity);
        hero_apply_mode_pose_offsets();
        hero_resolve_stick_direction(g_hero.stick_magnitude * 0.20000002f, 0);
        if (g_hero.stick_magnitude < 0.2f) {
            g_hero.motion.move_yaw = (f32) g_hero.motion.rot[2];
        }
        hero_steer_heading(0, 0.027f, 0.3f, g_hero.stick_magnitude * 0.087266475f);
        approach_rate = 0.0013888889f;
        if (g_hero.stick_magnitude < 0.2f) {
            approach_rate = 0.00055555557f;
        }
        hero_approach_velocity(approach_rate);
        break;
    case HERO_STATE_PACK_GLIDE:                                       /* switch 1 */
        if (hero_slot_item_id(3) == 2) {
            voice_index = g_hero.sound_slots[4];
            if (voice_index != -1) {
                voice = (voice_index * 0x70) + (s32)g_sound_state;
                if ((M2C_FIELD(voice, s32*, 0x88) == g_hero.moby) && (M2C_FIELD(voice, u8*, 0x74) != 0)) {
                    snd_stop_voice(voice_index);
                }
            }
            g_hero.sound_slots[4] = -1;
            snd_update_slot_object(3, (s32) g_hero.moby, 2);
        } else {
            voice_index_2 = g_hero.sound_slots[3];
            if (voice_index_2 != -1) {
                voice_2 = (voice_index_2 * 0x70) + (s32)g_sound_state;
                if ((M2C_FIELD(voice_2, s32*, 0x88) == g_hero.moby) && (M2C_FIELD(voice_2, u8*, 0x74) != 0)) {
                    snd_stop_voice(voice_index_2);
                }
            }
            g_hero.sound_slots[3] = -1;
            snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        }
        glide_speed = 0.050000004f;
        if (g_hero.items[3].item_id == 3) {
            glide_speed = 0.083333336f;
        }
        sink_ratio = 0.72f;
        sink_ratio_override = g_hero.glide_boost;
        if (g_hero.hover_active != 0) {
            glide_speed = 0.12833333f;
            sink_ratio = 0.98640007f;
        }
        if (sink_ratio_override != 0.0f) {
            sink_ratio = sink_ratio_override;
        }
        velocity_5 = g_hero.motion.velocity;
        glide_vertical_speed = cam_get_view_space_height((s32) velocity_5);
        hero_resolve_stick_direction(glide_speed, 0);
        hero_steer_heading(0, 0.025f, 0.3f, 0.20943955f);
        hero_approach_speed(0.004166667f, 0.0019444445f);
        hero_compute_push_direction(99999.0f);
        hero_apply_mode_pose_offsets();
        cam_project_vector_onto_view_plane((s32) velocity_5, (s32) velocity_5);
        math_spring_float_to_goal((s32) &glide_vertical_speed, (s32) ((char *)&g_hero + 0xA98), -glide_speed * sink_ratio, 0.025f, 0.3f, 0.28333336f);
        hero_apply_mode_transform((s32) velocity_5, (s32) velocity_5, -glide_vertical_speed);
        hero_z = g_hero.motion.pos[2];
        if (hero_z < g_hero.smoothed_ground_z) {
            ApproachValue((s32) &g_hero.smoothed_ground_z, hero_z, 0.06666667f);
        }
        ProbeHeroAirborneWallContact();
        break;
    case HERO_STATE_JUMP:                                       /* switch 1 */
    case HERO_STATE_RUN_JUMP:                                       /* switch 1 */
    case HERO_STATE_PACK_JUMP:                                       /* switch 1 */
    case HERO_STATE_HIGH_JUMP:                                       /* switch 1 */
    case HERO_STATE_JUMP_12:                                       /* switch 1 */
    case HERO_STATE_THRUSTER_JUMP:                                       /* switch 1 */
    case HERO_STATE_DOUBLE_JUMP:                                       /* switch 1 */
    case HERO_STATE_HELI_JUMP:                                       /* switch 1 */
    case HERO_STATE_PACK_LONG_JUMP:                                      /* switch 1 */
    case HERO_STATE_WALL_JUMP:                                      /* switch 1 */
    case HERO_STATE_WATER_JUMP:                                      /* switch 1 */
    case HERO_STATE_LEDGE_JUMP:                                      /* switch 1 */
    case HERO_STATE_BURN_JUMP:                                      /* switch 1 */
    case HERO_STATE_CLANK_JUMP:                                      /* switch 1 */
    case HERO_STATE_CLANK_LEDGE_JUMP:                                      /* switch 1 */
    case HERO_STATE_GIANT_CLANK_JUMP:                                      /* switch 1 */
    case HERO_STATE_QUICKSAND_JUMP:                                      /* switch 1 */
    case HERO_STATE_MAGNET_JUMP:                                      /* switch 1 */
    case HERO_STATE_BOUNCE_JUMP:                                      /* switch 1 */
    case HERO_STATE_JUMP_137:                                      /* switch 1 */
    case HERO_STATE_JUMP_146:                                      /* switch 1 */
        if ((g_hero.state.current == HERO_STATE_LEDGE_JUMP) && (g_hero.pack_disabled == 0) && (g_hero.items[3].item_id == 3)) {
            if (math_is_below_plane_within_depth(10.0f) != 0) {
                hero_play_sound(4, 0);
            }
        }
        if ((g_hero.jump_from_ice != 0) && (g_hero.on_ice_ground != 0)) {
            g_hero.target_speed = (f32) g_hero.ground_speed;
        } else {
            if (g_hero.frames_since_landing != 0) {
                hero_resolve_stick_direction(0.09916667f, 0);
            }
            hero_resolve_stick_direction(g_hero.air_stick_speed, 0);
        }
        launch_frame = g_hero.takeoff_frame;
        frames_in_state = g_hero.state_timer;
        if (frames_in_state == launch_frame) {
            qcopy(g_hero.fall_look_point, g_hero.motion.pos);
        }
        if ((g_hero.frames_since_landing != 0) || ((frames_in_state < launch_frame) && (state_2 = g_hero.state.current, (state_2 != HERO_STATE_HIGH_JUMP)) && (state_2 != HERO_STATE_PACK_LONG_JUMP) && (state_2 != HERO_STATE_JUMP_12) && (state_2 != HERO_STATE_WALL_JUMP) && (state_2 != HERO_STATE_LEDGE_JUMP) && (state_2 != HERO_STATE_JUMP_137) && (state_2 != HERO_STATE_CLANK_LEDGE_JUMP))) {
            hero_steer_heading(0, 0.015f, 0.2f, 0.2501639f);
            saved_move_speed = g_hero.ground_speed;
            if ((u8) g_hero.frames_since_landing >= 2U) {
                g_hero.ground_speed = (f32) (saved_move_speed * 0.4f);
            }
            if (g_hero.locked_on != 0) {
                hero_compute_push_direction(g_hero.lock_yaw);
            } else {
                hero_compute_push_direction(99999.0f);
            }
            g_hero.ground_speed = saved_move_speed;
            if (g_hero.frames_since_landing != 1) {
                hero_approach_speed(g_hero.air_speed_step_up, g_hero.jump_decel);
            }
            if (g_hero.frames_since_landing != 0) {
                if ((*(s32*)&g_hero_state_flags) != 0) {
                    if (g_hero.on_no_walk_moby != 0) {
                        g_hero.ground_speed = 0.0f;
                    }
                }
                if (g_hero.frames_since_landing != 0) {
                    hero_shrink_vector_by_amount(g_hero.jump_decel);
                }
            }
            hero_build_move_impulse(0.5f, 0.033333335f);
            if (g_hero.state.current == HERO_STATE_RUN_JUMP) {
                frames_state9 = g_hero.state_timer;
                if (frames_state9 < (g_hero.takeoff_frame + 4)) {
                    cam_offset_point_by_side_direction((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, (f32) frames_state9 * 0.0044444446f);
                }
            }
            if (g_hero.state.current == HERO_STATE_PACK_JUMP) {
                frames_state10 = g_hero.state_timer;
                if (frames_state10 < 0x22) {
                    cam_offset_point_by_side_direction((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, (f32) frames_state10 * 0.014722222f);
                }
            }
            if ((g_hero.state_timer < 0xA) && (g_hero.stick_magnitude > 0.2f)) {
                qcopy(work_vec0, g_hero.motion.pos);
                cam_offset_point_in_view_space((s32)((TI128*)work_vec0), (s32)((TI128*)work_vec0), 0.5f);
                cam_offset_point_by_side_direction((s32) ((TI128*)work_vec1), (s32)((TI128*)work_vec0), 0.95f);
                if (CollLine((s32)((TI128*)work_vec0), (s32) ((TI128*)work_vec1), 4, (s32) g_hero.moby, 0) != 0) {
                    g_hero.jump_blocked_ahead = 1;
                }
            }
        } else {
            UpdateHeroVelocityForState();
        }
        floor_z = g_hero.ground_z;
        tracked_z = g_hero.smoothed_ground_z;
        if (tracked_z < floor_z) {
            raised_z = tracked_z + 0.10000001f;
            g_hero.smoothed_ground_z = raised_z;
            if (floor_z < raised_z) {
                g_hero.smoothed_ground_z = floor_z;
            }
        }
        current_z = g_hero.motion.pos[2];
        if (current_z < g_hero.smoothed_ground_z) {
            g_hero.smoothed_ground_z = current_z;
        }
        if ((g_hero.takeoff_frame < g_hero.state_timer) && (cam_get_view_space_height((s32) g_hero.motion.velocity) < 0.001f) && ((g_hero.velocity_keys_active == 0) || (g_hero.state_timer > g_hero.velocity_keys_end_frame)) && ((g_hero.state.current != HERO_STATE_DOUBLE_JUMP) || (g_hero.state_timer >= 0x12))) {
            temp_f1_16 = g_hero.fall_gravity;
            g_hero.past_jump_apex = 1U;
            if (temp_f1_16 != 0.0f) {
                g_hero.jump_gravity = temp_f1_16;
            }
        }
        if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            hero_apply_mode_pose_offsets();
        }
        state_3 = g_hero.state.current;
        if ((state_3 == HERO_STATE_PACK_LONG_JUMP) || (state_3 == HERO_STATE_THRUSTER_JUMP)) {
            moby_update_transform_history_followers((s32) ((char *)&g_hero + 0x18E0), (g_hero.state_timer < 0xD) ? 0 : 2);
        }
        if (g_hero.state.current == HERO_STATE_BOUNCE_JUMP) {
            moby_update_transform_history_followers((s32) ((char *)&g_hero + 0x18E0), (g_hero.state_timer < 0xE) ? 0 : 2);
        }
        if (g_hero.state.current == HERO_STATE_PACK_LONG_JUMP) {
            if (g_hero.state_timer >= 9) {
                if (g_hero.anim_frame < 28.0f) {
                    hero_build_relative_point((s32)((TI128*)work_vec0), 1, 0.8f, 0.0f, 0.3f);
                    hit_count_2 = coll_process_hit(0.9f, (s32)((TI128*)work_vec0), 0, (s32) g_hero.moby, 0);
                    if (hit_count_2 != 0) {
                        FastVecScale((s32) ((TI128*)work_vec1), (s32) g_hero.motion.displacement, 7.0f);
                        for (j = 0; j < hit_count_2; j++) {
                            if (moby_is_in_special_class_range(((s32 *)g_contact_moby_list)[j]) != 0) {
                                moby_queue_hit(((s32 *)g_contact_moby_list)[j], (s32) g_hero.moby, 0x10000, (s32) &g_hero.motion, (s32) ((TI128*)work_vec1), 1.0f);
                            }
                        }
                    }
                }
            }
        }
        ApplyHeroGravityAndJumpMotion();
        ProbeHeroAirborneWallContact();
        break;
    case HERO_STATE_HURT:                                      /* switch 1 */
        horizontal_speed = cam_get_view_space_vector_length((s32)g_hero.motion.velocity);
        slow_step = 0.0011111111f;
        if ((g_hero.air_frames == 0) && (g_hero.state_timer >= 0xB)) {
            slow_step = 0.0027777778f;
        }
        horizontal_speed = horizontal_speed - slow_step;
        if (horizontal_speed < 0.0f) {
            horizontal_speed = 0.0f;
        }
        if (g_hero.on_magnet_ground != 0) {
            hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        }
        velocity_7 = g_hero.motion.velocity;
        cam_set_view_space_vector_length((s32) velocity_7, (s32) velocity_7, horizontal_speed);
        hero_apply_mode_transform((s32) velocity_7, (s32) velocity_7, 0.004f);
        break;
    case HERO_STATE_SURFACE_HURT:                                      /* switch 1 */
        qzero(g_drive_velocity_view);
        g_hero.motion.velocity[2] = -0.38333336f;
        break;
    case HERO_STATE_APPROACH_TARGET_POSE:                                      /* switch 1 */
        FastVecSub((s32)((TI128*)work_vec0), (s32)g_hero.target_pose, (s32)g_hero.motion.pos);
        g_hero.motion.move_yaw = fast_arc_tan(work_vec0[0], work_vec0[1]);
        target_distance = vec_length_xy((s32)((TI128*)work_vec0));
        if (target_distance > 0.2f) {
            hero = &g_hero;
            hero->stick_magnitude = 1.0f;
            g_hero.motion.move_yaw = fast_arc_tan(work_vec0[0], work_vec0[1]);
            g_hero.target_speed = target_distance;
            if (target_distance < g_hero_speed_param_table[0][2]) {
                g_hero.target_speed = g_hero_speed_param_table[0][1] * 0.016666668f;
            } else {
                g_hero.target_speed = g_hero_speed_param_table[1][1] * 0.016666668f;
            }
            if (g_hero.vehicle_mode == HERO_AS_CLANK) {
                g_hero.target_speed = 0.015000001f;
            }
        } else {
            g_hero.stick_magnitude = 1.0f;
            g_hero.motion.move_yaw = (f32) g_hero.target_pose[3];
            g_hero.target_speed = 0.0f;
        }
        speed_scale = 1.0f;
        if (g_hero.vehicle_mode == 3) {
            hero_steer_heading(0, 0.03f, 0.3f, 0.093084246f);
        } else if (g_hero.vehicle_mode == HERO_AS_CLANK) {
            hero_steer_heading(0, 0.03f, 0.3f, 0.13089971f);
        } else if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            hero_steer_heading(0, 0.03f, 0.3f, 0.13089971f);
        }
        if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            hero_apply_mode_pose_offsets();
        }
        hero_approach_speed(speed_scale * 0.005f, 0.0055555557f);
        hero_compute_push_direction(99999.0f);
        if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            ClipHeroVelocityAgainstWall(1);
        }
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.displacement, 0.0069444445f);
            hero_cancel_velocity_into_wall();
            break;
        }
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.015000001f);
        break;
    case HERO_STATE_BRAKE_AT_TARGET_POSITION:                                      /* switch 1 */
        FastVecSub((s32)((TI128*)work_vec0), (s32)g_hero.target_pose, (s32)g_hero.motion.pos);
        if (FastVecDot((s32)((TI128*)work_vec0), (s32)g_hero.motion.momentum) < 0.0f) {
            vec_clear_128((s32)g_hero.motion.momentum);
        }
        vec_clear_128((s32)g_hero.motion.velocity);
        hero_shrink_vector_by_amount(0.0075000003f);
        ClipHeroVelocityAgainstWall(0);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) (g_hero.motion.velocity), (s32) (g_hero.target_pose) - 0x1790, 0.0069444445f);
            hero_cancel_velocity_into_wall();
            break;
        }
        hero_apply_mode_transform((s32) (g_hero.motion.velocity), (s32) (g_hero.motion.velocity), 0.015000001f);
        break;
    case HERO_STATE_FIDGET:                                      /* switch 1 */
    case HERO_STATE_AT_TARGET_POSE:                                      /* switch 1 */
        vec_clear_128((s32)g_hero.motion.velocity);
        break;
    case HERO_STATE_QUICKSAND_STUCK:                                      /* switch 1 */
        vec_clear_128((s32)g_hero.motion.velocity);
        if (((f32) g_hero.sink_jump_count * 0.5f) < (g_hero.sink_surface_z - g_hero.motion.pos[2])) {
            g_hero.motion.velocity[2] = -0.004166667f;
        } else {
            g_hero.motion.velocity[2] = -0.016666668f;
        }
        break;
    case HERO_STATE_DEADLY_GROUND_SINK:                                      /* switch 1 */
        vec_clear_128((s32)g_hero.motion.velocity);
        M2C_FIELD((g_hero.motion.velocity), f32*, 8) = -0.016666668f;
        break;
    case 0x60:                                      /* switch 1 */
    case HERO_STATE_CUTSCENE:                                      /* switch 1 */
        vec_clear_128((s32)g_hero.motion.velocity);
        break;
    }
    /* If the handler changed the word at 0x2298 or the animation, restart the matching counter. */
    if (entry_state_counter != g_hero.state.step) {
        g_hero.step_frames = 0;
    }
    if (entry_anim_id != M2C_FIELD(entry_hero_moby, u8*, 0x43)) {
        g_hero.anim_seq_frames = 0;
    }
}

