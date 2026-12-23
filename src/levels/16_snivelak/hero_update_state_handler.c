#include "names.h"
/* func_L16_002B9FF0 (Snivelak): the hero state handler, a 147-way switch on the state at
   0x2294 over 36 bodies (22316 bytes, level 16 only).  One function: one prologue, one
   return.  It is func_L03_002BF8F0 (Endako) with the states 0x3F-0x44, 0x46, 0x47, 0x49-0x4E
   and 0x7A left to the common tail, and with states 0x65 and 0x78 as in
   func_L20_002CD928.  Ported from that match by renaming the per-level symbols and pruning.

   Flags (config/cflags.txt) are the same as Endako: -g, -ffast-math, -frac2-zero-ti-por,
   -frac2-hazard-labels. */

#include "common.h"
typedef int TI128 __attribute__((mode(TI)));
typedef union { u8 b[0x2600]; s8 c[0x2600]; s16 h[0x1300]; u16 uh[0x1300]; s32 i[0x980]; u32 u[0x980]; f32 f[0x980]; void *ptr[0x980]; s64 d[0x4C0]; TI128 q[0x260]; } Hero;
typedef struct { s32 x0[7]; s32 x1C; u8 x20[0xC0]; } LevelInfo;
#include "structs/record_2c.h"
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(d) (0)
extern char g_pad_state[];
extern u8 g_pad_pressed_flags[];
extern u8 g_hero_state_flags[];
extern u8 g_item_slot_to_record[];
extern u8 g_sound_state[];
extern char g_hero_state[];
extern char g_drive_velocity_view[];
extern char g_progress_statistics[];
extern u8 g_hero_state_machine_word[];
extern u32 g_frame_counter MACRO_ADDR;
extern s32 g_current_map_index MACRO_ADDR;
extern u8 g_status_flag_b[0x40] MACRO_ADDR;
extern u8 g_hero_override_flag MACRO_ADDR;
extern f32 g_hero_l16_speed_params[][4] MACRO_ADDR;
extern s32 g_hero_l16_block_flag MACRO_ADDR;
extern u8 g_hero_l16_state_data[];
extern s32 g_level_data_word MACRO_ADDR;
extern s32 g_level_macro_word_a MACRO_ADDR;
extern s32 g_level_macro_word_b MACRO_ADDR;
extern s32 g_level_macro_word_c MACRO_ADDR;
extern u8 g_snivelak_hero_state[];
extern u8 g_hero_l16_aux_state[];
extern u8 g_hero_l16_view_height[];
extern u8 g_blocker_moby_table[];
extern u8 g_hero_l16_state_alias[];
extern u8 g_hero_l16_speed_value[];
extern u8 g_hero_signed_value[];
extern Rec2C g_hero_state_record_table[];
extern u8 g_item_l16_record_table[];
extern s32 CollLine(s32, s32, s32, s32, s32);
extern s32 coll_process_hit(f32, s32, s32, s32, s32);
extern void FadeToBlack(s32);
extern s32 math_fast_float_d(s32);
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
extern void vec_fast_normalize_helper(s32, s32, f32);
extern void matrix_mul_vec3(s32, s32, s32);
extern void transform_vector(s32, s32, s32);
extern f32 math_fast_sin_or_cos_a(f32);
extern f32 math_fast_sin_or_cos_b(f32);
extern f32 mat_fast_helper_a(f32, f32);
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
extern void part_queue_impact_effect(s32, s32, s32, s32, s32, f32);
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
extern void UpdateHeroVelocityForStateWithYawSpring(void);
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
/* Runs the player's per-frame behaviour for the current action (walking, jumping, swinging, swimming and so on). */
void hero_update_state_handler(void) {
    f32 speed_scale;
    s32 lim67;
    s32 *cnt32;
    Hero *hero;
    f32 vec_a[4] __attribute__((aligned(16)));
    f32 vec_b[4] __attribute__((aligned(16)));
    f32 vec_c[4] __attribute__((aligned(16)));
    f32 vec_d[4] __attribute__((aligned(16)));
    f32 vec_e[4] __attribute__((aligned(16)));
    f32 vec_f[4] __attribute__((aligned(16)));
    f32 vec_g[8] __attribute__((aligned(16)));
    f32 heading_matrix[16] __attribute__((aligned(16)));
    f32 vec_h[4] __attribute__((aligned(16)));
    f32 vec_i[4] __attribute__((aligned(16)));
    f32 stick_turn;
    f32 camera_blend;
    s32 next_anim;
    s32 next_anim_blend;
    f32 acceleration;
    void *impulse_vector;
    void* look_target_b;
    void* coast_velocity;
    f32 var_f12_n16_uu2;
    void* var_a1_n5_uu2;
    s32 var_a0_n2_uu2;
    void* var_s0_n3_uu2;
    s32 var_v0_n8_uu2;
    s32 var_v1_n4_uu2;
    void* var_a0_n13_uu2;
    s32 var_a0_n2_uu3;
    void* var_s0_n3_uu3;
    s32 lunge_start_frame;
    s32 follower_switch_frame;
    s32 dive_start_frame;
    s32 follower_mode;
    f32 k02;
    s32 cntA40;

    f32 stack_e0;
    f32 stack_e4;
    f32 arrive_time_root;
    f32 other_time_root;
    f32 clamped_speed;
    f32 raised_planar_speed;
    f32 vertical_speed;
    s32 probe_path_index;
    f32 probe_path_offset;
    s32 lead_path_index;
    f32 lead_path_offset;
    f32 negated_path_gap;
    f32 glide_vertical_speed;
    s32 entry_substate;
    s32 entry_anim_id;
    s32 can_lean_on_path;
    f32 turn_anim_speed;
    f32 side_angle;
    f32 hand_offset_y;
    f32 planar_speed;
    f32 push_direction_y;
    f32 target_distance;
    f32 strike_offset_y;
    f32 temp_f0_n16;
    f32 right_strike_offset_y;
    f32 temp_f0_n18;
    f32 left_strike_offset_y;
    f32 half_lean;
    f32 temp_f0_n21;
    f32 temp_f0_n22;
    f32 spark_velocity_y;
    f32 slope_angle;
    f32 path_speed;
    f32 rope_gap;
    f32 switch_heading;
    f32 knock_angle;
    f32 raised_ground_height;
    f32 temp_f0_n2;
    f32 distance_to_target;
    f32 temp_f0_n3;
    f32 anchor_distance;
    f32 offset_y;
    f32 frames_to_arrive;
    f32 target_pitch;
    f32 push_y;
    f32 current_speed;
    f32 max_speed;
    f32 aim_yaw;
    f32 max_rope_gap;
    f32 vertical_velocity;
    f32 glide_height;
    f32 temp_f12_n6;
    f32 temp_f12_n7;
    f32 temp_f1;
    f32 path_direction;
    f32 new_height;
    f32 sink_scale_override;
    f32 temp_f1_n13;
    f32 ground_height;
    f32 current_height;
    f32 pending_value;
    f32 temp_f1_n17;
    f32 temp_f1_n2;
    f32 temp_f1_n3;
    f32 temp_f1_n4;
    f32 temp_f1_n5;
    f32 ground_clearance;
    f32 anim_time;
    f32 abs_facing_delta;
    f32 impulse_speed;
    f32 temp_f20;
    f32 temp_f20_n10;
    f32 temp_f20_n11;
    f32 temp_f20_n12;
    f32 spark_angle;
    f32 lookahead_distance;
    f32 previous_blend;
    f32 saved_speed;
    f32 temp_f20_n17;
    f32 temp_f20_n18;
    f32 temp_f20_n19;
    f32 temp_f20_n2;
    f32 drag_amount;
    f32 old_rope_length;
    f32 rope_length_change;
    f32 half_swing_frames;
    f32 temp_f20_n7;
    f32 distance_error;
    f32 recent_stick_angle;
    f32 temp_f21;
    f32 temp_f21_n2;
    f32 spark_speed;
    f32 temp_f22;
    f32 strike_angle;
    f32 temp_f22_n3;
    f32 entry_vertical_velocity;
    f32 temp_f2;
    f32 abs_turn_angle;
    f32 abs_turn_angle_now;
    f32 path_floor_height;
    f32 path_height;
    f32 hover_clearance;
    f32 tracked_ground_height;
    f32 hero_height;
    f32 var_f0;
    f32 hover_damping;
    f32 var_f0_n11;
    f32 friction;
    f32 var_f0_n13;
    f32 var_f0_n14;
    f32 var_f0_n15;
    f32 var_f0_n2;
    f32 wrapped_turn_delta;
    f32 ideal_distance;
    f32 facing_delta;
    f32 var_f0_n6;
    f32 var_f0_n7;
    f32 first_arm_angle;
    f32 lean_input;
    f32 accel_fraction;
    f32 var_f12_n10;
    f32 var_f12_n11;
    f32 target_gap;
    f32 var_f12_n14;
    f32 lunge_scale;
    f32 var_f12_n16;
    f32 slope_boost;
    f32 pitch_goal;
    f32 drift_accel;
    f32 var_f12_n20;
    f32 var_f12_n21;
    f32 var_f12_n22;
    f32 var_f12_n4;
    f32 var_f12_n5;
    f32 var_f12_n6;
    f32 var_f12_n7;
    f32 var_f12_n8;
    f32 var_f12_n9;
    f32 var_f14;
    f32 var_f14_n2;
    f32 stop_frames;
    f32 skid_factor;
    f32 turn_slowdown;
    f32 arm_yaw_scale;
    f32 var_f1_n5;
    f32 stop_decel;
    f32 travel_distance;
    f32 bank_angle;
    f32 base_arm_angle;
    f32 slide_speed;
    f32 anchor_heading;
    f32 target_heading;
    f32 push_speed;
    f32 max_fall_speed;
    f32 turn_delta;
    f32 accel_scale;
    f32 deceleration;
    f32 var_f20_n9;
    f32 rise_speed_goal;
    f32 var_f21_n2;
    f32 reach_window;
    f32 steer_roll;
    f32 var_f21_n5;
    f32 var_f21_n6;
    f32 lean_scale;
    f32 max_lunge_scale;
    f32 glide_speed;
    f32 sink_scale;
    f32 var_f2;
    f32 skid_speed_cap;
    f32 lean_angle;
    f32 var_f2_n4;
    f32 var_f2_n5;
    s16 launch_frame;
    s32 temp_v0_n4;
    s16 swing_anim_direction;
    s32 temp_v1_n10;
    s32 temp_v1_n9;
    s32 temp_a0_n21;
    s32 turn_anim;
    s32 temp_a0_n5;
    s32 temp_a0_n7;
    s32 temp_a0_n8;
    s32 temp_a0_n9;
    s32 temp_a1_n3;
    s32 homing_target;
    s32 attack_target;
    s32 aim_target;
    s32 jump_frames;
    s32 temp_a2;
    s32 voice_slot;
    s32 other_voice_slot;
    s32 loop_voice_slot;
    s32 probe_result;
    s32 temp_s0_n9;
    s32 item_poses_arm;
    s32 temp_v0;
    s32 hit_count;
    s32 fall_frames;
    s32 temp_v0_n14;
    s32 next_node;
    s32 blend_frames;
    s32 kick_hit_count;
    s32 temp_v0_n2;
    s32 temp_v1_n12;
    s32 temp_v1_n14;
    s32 pull_substate;
    s32 attack_frames;
    s32 attack_kind;
    s32 lunge_kind;
    s32 attack_frame;
    s32 temp_v1_n23;
    s32 strike_frame;
    s32 temp_v1_n26;
    s32 early_flip_frames;
    s32 long_flip_frames;
    s32 temp_v1_n4;
    s32 temp_v1_n5;
    s32 temp_v1_n6;
    s32 temp_v1_n7;
    s32 temp_v1_n8;
    s32 var_a0;
    s32 var_a0_n10;
    s32 var_a0_n11;
    s32 button_held;
    s32 ground_velocity;
    s32 var_a0_n4;
    s32 var_a0_n5;
    s32 steering_locked;
    s32 may_select_target;
    s32 var_a1_n2;
    s32 off_rail;
    s32 hit_index;
    s32 kick_hit_index;
    s32 var_s1;
    s32 force_forward;
    s32 use_turn_mode_1;
    s32 below_target;
    s32 var_v0;
    s32 var_v0_n2;
    s32 swinging_forward;
    s32 var_v0_n5;
    s32 var_v0_n6;
    s32 var_v0_n7;
    s32 table_offset;
    s32 var_v1;
    s32 var_v1_n2;
    s32 may_auto_aim;
    s32 table_base;
    s32* var_s1_n4;
    s32* var_s1_n6;
    u16 temp_v0_n3;
    u16 temp_v1_n11;
    u16 temp_v1_n2;
    u32 temp_a0;
    u32 state;
    u32 temp_v1_n13;
    u32 rail_state;
    u32 burst_state;
    u32 fall_state;
    u32 pose_state;
    u32 steer_state;
    u32 jump_state;
    u32 landing_state;
    u32 ground_state;
    u32 var_a1_n3;
    u8 hero_anim_id;
    u8 anim_id;
    u8 temp_v1_n25;
    u8 var_a0_n6;
    void* hero_velocity;
    void* temp_a0_n11;
    void* lunge_velocity;
    void* voice_record;
    void* hover_velocity;
    void* other_voice_record;
    void* loop_voice_record;
    void* anim_moby;
    void* temp_a0_n6;
    void* temp_a1;
    void* carrier_moby;
    void* held_item_id;
    void* hero_moby;
    void* hero7C;
    f32 anchor_pitch;
    f32 gauge_angle;
    f32 min_planar_speed;
    void* heroA30;
    void* tether_pvars;
    void* rise_velocity;
    void* aim_direction;
    void* follower_table;
    void* rail_point;
    void* glide_velocity;
    void* temp_s0_n8;
    void* temp_s1;
    void* swing_velocity;
    void* tether_velocity;
    void* dive_velocity;
    void* own_position;
    void* strike_origin;
    void* rail_position;
    void* temp_s1_n8;
    void* temp_s2;
    void* hero_position;
    void* attack_record;
    void* weapon_moby;
    void* swing_position;
    void* temp_s4;
    void* rope_velocity;
    void* tether_position;
    void* backward_anim_moby;
    void* anchor_moby;
    void* target_pvars;
    void* tether_target;
    void* forward_anim_moby;
    void* upper_anim_moby;
    void* swing_target;
    void* hero_base;
    void* temp_v1_n37;
    void* temp_v1_n38;
    void* temp_v1_n39;
    void* var_a0_n13;
    void* var_a0_n7;
    void* var_a1_n5;
    void* slide_velocity;
    void* air_velocity;
    void* look_target;

    entry_substate = ((Hero *)g_hero_state)->i[0x2298/4];
    hero_moby = ((Hero *)g_hero_state)->ptr[0x2290/4];
    entry_anim_id = (s32) M2C_FIELD(hero_moby, u8* , 0x43);
    /* The substate at 0x2298 and the hero moby's animation are remembered so that the timers at
       0x1C0 and 0x1C4 can be cleared at the end if the handler changed either. */
    switch (((Hero *)g_hero_state)->u[0x2294/4]) {                              /* switch 1 */
    case 0x0:                                       /* switch 1 */
    case 0x1:                                       /* switch 1 */
    case 0x3:                                       /* switch 1 */
    case 0x4:                                       /* switch 1 */
    case 0x1C:                                      /* switch 1 */
    case 0x1D:                                      /* switch 1 */
    case 0x1E:                                      /* switch 1 */
    case 0x39:                                      /* switch 1 */
    case 0x6D:                                      /* switch 1 */
    case 0x6F:                                      /* switch 1 */
    case 0x7D:                                      /* switch 1 */
        hero_build_move_impulse(0.5f, 0.033333335f);
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        hero_resolve_stick_direction(1.0f, 0);
        state = ((Hero *)g_hero_state)->u[0x2294/4];
        if ((state == 1) || (state == 0x1D)) {
            if (((Hero *)g_hero_state)->b[0x22B5] != 0) {
                (*(TI128*)vec_a) = 0;
                vec_a[0] = 1.0f;
                matrix_mul_vec3((s32) (((void*)g_hero_state) + 0x190), (s32)((TI128*)vec_a), (s32)&g_hero_l16_aux_state[0x218]);
                ((Hero *)g_hero_state)->f[0x1A0/4] = ((Hero *)g_hero_l16_aux_state)->f[0];
                hero_steer_heading(0, 1.0f, 0.0f, 2.9088826f);
                if ((((Hero *)g_hero_state)->b[0x22BB] != 0) && (((Hero *)g_hero_state)->i[0x1B8/4] == 0x78)) {
                    if (((Hero *)g_progress_statistics)->uh[0xD8/2] < 0xFFFF) {
                        ((Hero *)g_progress_statistics)->uh[0xD8/2]++;
                    }
                    if (g_frame_counter > ((Hero *)g_progress_statistics)->u[0xDC/4]) {
                        ((Hero *)g_progress_statistics)->u[0xDC/4] = g_frame_counter;
                    }
                    ((Hero *)g_progress_statistics)->u[0xE0/4] = ((Hero *)g_progress_statistics)->u[0xE0/4] | (1 << g_current_map_index) | 0x80000000;
                }
            }
        }
        if (((Hero *)g_hero_state)->u[0x2294/4] == 3) {
            if (hero_try_start_grab() != 0) {
                break;
            }
        }
        if (((Hero *)g_hero_state)->u[0x2294/4] == 4) {
            if ((((Hero *)g_hero_state)->f[0x24B8/4] > 0.2f) || (anim_id = M2C_FIELD(((Hero *)g_hero_state)->ptr[0x2290/4], u8* , 0x43), (anim_id == 0xE)) || (anim_id == 0xF)) {
                if (((Hero *)g_hero_state)->u[0x2294/4] == 4) {
                    hero_steer_heading(0, 0.002f, 0.07f, 0.1163553f);
                }
                if (math_fabs(((Hero *)g_hero_state)->f[0x1A4/4]) > 0.0058177654f) {
                    turn_anim = ((Hero *)g_hero_state)->f[0x1A4/4] < 0.0f;
                    turn_anim += 0xE;
                    if (M2C_FIELD(((Hero *)g_hero_state)->ptr[0x2290/4], u8* , 0x43) != turn_anim) {
                        set_hero_animation(turn_anim, 0, 5.0f);
                    }
                    turn_anim_speed = math_fabs(((Hero *)g_hero_state)->f[0x1A4/4]) * 18.093401f;
                    ((Hero *)g_hero_state)->f[0xC20/4] = turn_anim_speed;
                    if (turn_anim_speed < 0.55f) {
                        ((Hero *)g_hero_state)->f[0xC20/4] = 0.55f;
                    }
                    if (((Hero *)g_hero_state)->f[0xC20/4] > 2.5f) {
                        ((Hero *)g_hero_state)->f[0xC20/4] = 2.5f;
                    }
                } else if (((Hero *)g_hero_state)->f[0x1A4/4] == 0.0f) {
                    if (M2C_FIELD(((Hero *)g_hero_state)->ptr[0x2290/4], u8* , 0x43) != 0xD) {
                        set_hero_animation(0xD, 0, 7.0f);
                    }
                }
            }
        }
            ground_state = ((Hero *)g_hero_state)->u[0x2294/4];
            ((Hero *)g_hero_state)->f[0x1B0/4] = 0.0f;
            if (ground_state == 3) {
                accel_fraction = ((Hero *)g_hero_state)->f[0x17C/4] + 1.0f;
                if (accel_fraction > 1.0f) {
                    accel_fraction = 1.0f;
                }
                anim_moby = ((Hero *)g_hero_state)->ptr[0x2290/4];
                stop_decel = accel_fraction * 0.0075000003f;
                ((Hero *)g_hero_state)->f[0x24AC/4] = stop_decel;
                if (M2C_FIELD(anim_moby, u8* , 0x42) == M2C_FIELD(anim_moby, u8* , 0x43)) {
                    stop_frames = ((Hero *)g_hero_state)->f[0x174/4] / stop_decel;
                    if ((stop_frames > 5.0f) && ((f32) M2C_FIELD(anim_moby, u8* , 0x41) < 5.5f)) {
                        AdjustHeroAnimationSpeedForTargetFrame(13.0f, stop_frames, 0.5f, -1.0f);
                        if (((Hero *)g_hero_state)->f[0xC20/4] > 1.1f) {
                            ((Hero *)g_hero_state)->f[0xC20/4] = 1.1f;
                        }
                    } else if ((f32) M2C_FIELD(((Hero *)g_hero_state)->ptr[0x2290/4], u8* , 0x41) > 6.5f) {
                        ((Hero *)g_hero_state)->f[0xC20/4] = 1.0f;
                    }
                }
            } else if (ground_state == 4) {
                stop_decel = 0.0075000003f;
            } else {
                stop_decel = 0.004916667f;
            }
            hero_approach_speed(0.0f, stop_decel);
            vec_clear_128((s32)(g_hero_state + 0xF0));
            hero_shrink_vector_by_amount(stop_decel);
            if ((((Hero *)g_hero_state)->b[0x1497] != 0) && (g_status_flag_b[3] != 0)) {
                ground_velocity = (s32)(g_hero_state + 0xF0);
                if (((Hero *)g_hero_state)->f[0x31C/4] > 0.2f) {
                    hero_apply_mode_transform(ground_velocity, ground_velocity + 0x30, 0.0061111115f);
                } else {
                    hero_apply_mode_transform((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), 0.015000001f);
                    if (((Hero *)g_hero_state)->i[0x33C/4] != 0) {
                        qcopy(&((Hero *)g_hero_state)->q[0x80/16], &((Hero *)g_hero_state)->q[0x2D0/16]);
                        ((Hero *)g_hero_state)->f[0x31C/4] = 0.0f;
                        ((Hero *)g_hero_state)->h[0x34E/2] = 0;
                    }
                }
            } else {
                ClipHeroVelocityAgainstWall(0);
                if (((Hero *)g_hero_state)->h[0x34E/2] == 0) {
                    hero_apply_mode_transform((s32) ((void*)g_hero_state) + 0xF0, (s32) ((void*)g_hero_state) + 0xF0, 0.015000001f);
                } else {
                    hero_apply_mode_transform((s32) ((void*)g_hero_state) + 0xF0, (s32) ((void*)g_hero_state) + 0x130, 0.0069444445f);
                    hero_cancel_velocity_into_wall();
                }
            }
        break;
    case 0x85:                                      /* switch 1 */
        carrier_moby = ((Hero *)g_hero_state)->ptr[0x1830/4];
        qcopy(&((Hero *)g_hero_state)->q[0x80/16], (u8 *)carrier_moby + 0x10);
        qcopy(&((Hero *)g_hero_state)->q[0x90/16], (u8 *)carrier_moby + 0xF0);
        break;
    case 0x2F:                                      /* switch 1 */
        next_anim = -1;
        next_anim_blend = 0;
        if (((Hero *)g_hero_state)->b[0x1492] != 0) {
            hero_build_move_impulse(0.7f, 0.0f);
        } else {
            hero_build_move_impulse(0.5f, 0.033333335f);
        }
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        hero_resolve_stick_direction(1.0f, 0);
        hero_approach_speed(0.004916667f, 0.004916667f);
        vec_clear_128((s32)(g_hero_state + 0xF0));
        hero_shrink_vector_by_amount(0.004916667f);
        if (((Hero *)g_hero_state)->h[0x34E/2] != 0) {
            hero_apply_mode_transform((s32)(g_hero_state + 0xF0), (s32) (((void*)(g_hero_state + 0xF0)) + 0x20), 0.0069444445f);
            hero_cancel_velocity_into_wall();
        } else {
            hero_apply_mode_transform((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), 0.015000001f);
        }
        if ((next_anim != -1) && (M2C_FIELD(((Hero *)g_hero_state)->ptr[0x2290/4], u8* , 0x42) != 0x36)) {
            set_hero_animation(next_anim, 0, (f32) next_anim_blend);
        } else {
            upper_anim_moby = ((Hero *)g_hero_state)->ptr[0x2290/4];
            if ((M2C_FIELD(upper_anim_moby, u8* , 0x60) & 2) && (M2C_FIELD(upper_anim_moby, u8* , 0x42) == 0x36)) {
                set_hero_animation(hero_get_weapon_anim_id(0), 0, 5.0f);
            }
        }
        break;
    case 0x8A:                                      /* switch 1 */
    case 0x8B:                                      /* switch 1 */
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        ((Hero *)g_hero_state)->f[0x1B0/4] = 0.0f;
        hero_approach_speed(0.004916667f, 0.004916667f);
        vec_clear_128((s32)(g_hero_state + 0xF0));
        hero_shrink_vector_by_amount(0.004916667f);
        if (((Hero *)g_hero_state)->h[0x34E/2] != 0) {
            hero_apply_mode_transform((s32)(g_hero_state + 0xF0), (s32) (((void*)g_hero_state) + 0x120), 0.0061111115f);
            hero_cancel_velocity_into_wall();
        } else {
            hero_apply_mode_transform((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), 0.015000001f);
        }
        look_target = ((Hero *)g_hero_state)->ptr[0xB10/4];
        if (look_target != 0) {
            ((Hero *)g_hero_state)->f[0x1A0/4] = mat_fast_helper_a(M2C_FIELD(look_target, f32* , 0x10) - M2C_FIELD(hero_moby, f32* , 0x10), M2C_FIELD(look_target, f32* , 0x14) - M2C_FIELD(hero_moby, f32* , 0x14));
            hero_steer_heading(0, 0.02f, 0.15f, 0.10471977f);
        }
        break;
    case 0x23:                                      /* switch 1 */
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        ((Hero *)g_hero_state)->f[0x1B0/4] = 0.0f;
        hero_approach_speed(0.004916667f, 0.004916667f);
        vec_clear_128((s32)(g_hero_state + 0xF0));
        hero_shrink_vector_by_amount(0.004916667f);
        if (((Hero *)g_hero_state)->h[0x34E/2] != 0) {
            hero_apply_mode_transform((s32)(g_hero_state + 0xF0), (s32) (((void*)g_hero_state) + 0x120), 0.0061111115f);
            hero_cancel_velocity_into_wall();
        } else {
            hero_apply_mode_transform((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), 0.015000001f);
        }
        look_target_b = ((Hero *)g_hero_state)->ptr[0xAA4/4];
        if (look_target_b != 0) {
            ((Hero *)g_hero_state)->f[0x1A0/4] = mat_fast_helper_a(M2C_FIELD(look_target_b, f32* , 0x10) - M2C_FIELD(hero_moby, f32* , 0x10), M2C_FIELD(look_target_b, f32* , 0x14) - M2C_FIELD(hero_moby, f32* , 0x14));
            hero_steer_heading(0, 0.02f, 0.15f, 0.10471977f);
        }
        break;
    case 0x24:                                      /* switch 1 */
        qcopy(vec_a, (u8 *)((Hero *)g_hero_state)->ptr[0xAA4/4] + 0x10);
        anchor_distance = fast_vec_dist((s32) (((void*)g_hero_state) + 0x80), (s32)((TI128*)vec_a));
        ((Hero *)g_hero_state)->f[0xAB0/4] = anchor_distance;
        ((Hero *)g_hero_state)->f[0xAAC/4] = 60.0f;
        if (((Hero *)g_hero_state)->f[0xAA0/4] > 0.0f) {
            ((Hero *)g_hero_state)->f[0xAAC/4] = (f32) (anchor_distance / ((Hero *)g_hero_state)->f[0x170/4]);
        }
        pull_substate = ((Hero *)g_hero_state)->i[0x2298/4];
        if (pull_substate == 0) {
            ApproachValue((s32) (((void*)g_hero_state) + 0xAA0), 0.45000002f, 0.022222223f);
            anchor_moby = ((Hero *)g_hero_state)->ptr[0xAA4/4];
            anchor_heading = mat_fast_helper_a(M2C_FIELD(anchor_moby, f32* , 0x10) - M2C_FIELD(hero_moby, f32* , 0x10), M2C_FIELD(anchor_moby, f32* , 0x14) - M2C_FIELD(hero_moby, f32* , 0x14));
            if (((Hero *)g_hero_state)->i[0x3A0/4] != 0) {
                if (FastDiffRots(((Hero *)g_hero_state)->f[0x98/4], anchor_heading) > 1.5707964f) {
                    anchor_heading = FastAddRotations(anchor_heading, 3.1415927f);
                }
            }
            ((Hero *)g_hero_state)->f[0x1A0/4] = anchor_heading;
            hero_steer_heading(0, 0.03f, 0.15f, 0.12217307f);
        } else if (pull_substate == 1) {
            ApproachValue((s32) (((void*)g_hero_state) + 0xAA0), 0.0f, 0.011666667f);
        }
        if ((math_solve_quadratic((s32) &arrive_time_root, (s32) &other_time_root, -0.0058333334f, ((Hero *)g_hero_state)->f[0xAA0/4], 1.9f - ((Hero *)g_hero_state)->f[0xAB0/4]) > 0) && (arrive_time_root > 0.0f)) {
            ((Hero *)g_hero_state)->f[0xAAC/4] = arrive_time_root;
            ((Hero *)g_hero_state)->i[0x2298/4] = 1;
        }
        ((Hero *)g_hero_state)->h[0x226/2] = 3;
        if (((Hero *)g_hero_state)->f[0xAAC/4] < 20.0f) {
            ((Hero *)g_hero_state)->i[0xAB4/4] = 1;
        }
        if (((Hero *)g_hero_state)->i[0xAB4/4] != 0) {
            StepAngleTowardTarget((s32) (((void*)g_hero_state) + 0x94), 0, 0.0f, 0.06399541f);
        } else {
            anchor_pitch = FastAddRotations(-mat_fast_helper_a(vec_distance_xy((s32) (((void*)g_hero_state) + 0x80), (s32)((TI128*)vec_a)), vec_a[2] - ((Hero *)g_hero_state)->f[0x88/4]), 1.5707965f);
            StepAngleTowardTarget((s32) (((void*)g_hero_state) + 0x94), 0, anchor_pitch, 0.10762865f);
        }
        vec_c[0] = math_fast_sin_or_cos_a(FastAddRotations(((Hero *)g_hero_state)->f[0x98/4], -1.5707965f)) * -0.57f;
        offset_y = math_fast_sin_or_cos_b(FastAddRotations(((Hero *)g_hero_state)->f[0x98/4], -1.5707965f)) * -0.57f;
        vec_c[2] = 0;
        vec_c[1] = offset_y;
        FastVecAdd((s32) ((TI128*)vec_c), (s32) ((TI128*)vec_c), (s32) (((void*)g_hero_state) + 0x80));
        FastVecSub((s32) ((TI128*)vec_b), (s32) (((Hero *)g_hero_state)->ptr[0xAA4/4] + 0x10), (s32) ((TI128*)vec_c));
        vec_scale_to_length((s32) (((void*)g_hero_state) + 0xF0), (s32) ((TI128*)vec_b), ((Hero *)g_hero_state)->f[0xAA0/4]);
        frames_to_arrive = ((Hero *)g_hero_state)->f[0xAAC/4];
        if (frames_to_arrive < 30.0f) {
            ((Hero *)g_hero_state)->f[0xF8/4] = (f32) (((Hero *)g_hero_state)->f[0xF8/4] - ((30.0f - frames_to_arrive) * 0.008055556f));
        }
        break;
    case 0x25:                                      /* switch 1 */
        ApproachValue((s32)(g_hero_state + 0xABC), ((Hero *)g_hero_state)->f[0xAC0/4], 0.16666667f);
        qcopy(&((Hero *)g_hero_state)->q[0xF0/16], &((Hero *)g_hero_state)->q[0x110/16]);
        FastVecScale((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), 0.9f);
        ((Hero *)g_hero_state)->f[0xF8/4] = (f32) (((Hero *)g_hero_state)->f[0xF8/4] - 0.004166667f);
        qcopy(vec_a, (u8 *)((Hero *)g_hero_state)->ptr[0xAA4/4] + 0x10);
        ((Hero *)g_hero_state)->f[0xAB0/4] = fast_vec_dist((s32)(g_hero_state + 0x80), (s32)((TI128*)vec_a));
        FastVecAdd((s32) ((TI128*)vec_b), (s32)(g_hero_state + 0x80), (s32)(g_hero_state + 0xF0));
        FastVecSub((s32) ((TI128*)vec_d), (s32) ((TI128*)vec_b), (s32)((TI128*)vec_a));
        vec_scale_to_length((s32) ((TI128*)vec_d), (s32) ((TI128*)vec_d), ((Hero *)g_hero_state)->f[0xABC/4]);
        FastVecAdd((s32) ((TI128*)vec_c), (s32)((TI128*)vec_a), (s32) ((TI128*)vec_d));
        FastVecSub((s32)(g_hero_state + 0xF0), (s32) ((TI128*)vec_c), (s32)(g_hero_state + 0x80));
        break;
    case 0x2B:                                      /* switch 1 */
        if ((((Hero *)g_hero_state)->i[0xC28/4] & 2) && (M2C_FIELD(hero_moby, u8* , 0x43) == 0x34)) {
            set_hero_animation(0x35, 0xA, 12.0f);
            ((Hero *)g_hero_state)->f[0xC20/4] = 0.3f;
        }
        swing_target = ((Hero *)g_hero_state)->ptr[0xAD4/4];
        entry_vertical_velocity = ((Hero *)g_hero_state)->f[0xF8/4];
        if (swing_target != 0) {
            target_pvars = M2C_FIELD(swing_target, void** , 0x68);
            if ((target_pvars != 0) && (M2C_FIELD(target_pvars, s32* , 0x34) != 0)) {
                target_heading = M2C_FIELD(swing_target, f32* , 0xF8);
                if (FastDiffRots(target_heading, ((Hero *)g_hero_state)->f[0x98/4]) > 90.0f) {
                    target_heading = FastAddRotations(target_heading, 3.1415927f);
                }
                math_approach_with_velocity((s32) (((void*)g_hero_state) + 0xAEC), target_heading, (s32) (((void*)g_hero_state) + 0xAF8), 0.02f, 0.3f, 0.0f, 0);
            }
        }
        ((Hero *)g_hero_state)->f[0x1A0/4] = (f32) ((Hero *)g_hero_state)->f[0xAEC/4];
        hero_steer_heading(0, 0.02f, 0.3f, 0.078539826f);
        FastVecSub((s32)((TI128*)vec_a), (s32) (((Hero *)g_hero_state)->ptr[0xAD4/4] + 0x10), (s32) (((void*)g_hero_state) + 0x80));
        vec_scale_to_length((s32)((TI128*)vec_a), (s32)((TI128*)vec_a), 1.0f);
        if (vec_a[2] < 0.23f) {
            vec_a[2] = 0.23f;
        }
        vec_clear_128((s32) ((TI128*)vec_c));
        vec_c[2] = ((Hero *)g_hero_state)->f[0x98/4];
        euler_to_matrix((s32) ((TI128*)vec_e), (s32) ((TI128*)vec_c));
        matrix_from_basis_rows((s32) ((TI128*)heading_matrix), (s32) ((TI128*)vec_e));
        transform_vector((s32)((TI128*)vec_a), (s32)((TI128*)vec_a), (s32) ((TI128*)heading_matrix));
        vec_b[0] = -mat_fast_helper_a(square_root((vec_a[0] * vec_a[0]) + (vec_a[2] * vec_a[2])), vec_a[1]);
        target_pitch = mat_fast_helper_a(vec_a[2], vec_a[0]);
        vec_b[1] = target_pitch;
        math_approach_with_velocity((s32) (((void*)g_hero_state) + 0x94), target_pitch, (s32) (((void*)g_hero_state) + 0xA4), 0.04f, 0.2f, 0.15998854f, 0);
        math_approach_with_velocity((s32) (((void*)g_hero_state) + 0x90), vec_b[0], (s32) (((void*)g_hero_state) + 0xA0), 0.04f, 0.2f, 0.15998854f, 0);
        below_target = ((Hero *)g_hero_state)->f[0x88/4] < M2C_FIELD(((Hero *)g_hero_state)->ptr[0xAD4/4], f32* , 0x18);
        if (((Hero *)g_hero_state)->h[0xADC/2] != 0) {
            if ((below_target != 0) && (((Hero *)g_hero_state)->i[0x1B8/4] >= 0x29) && (((Hero *)g_hero_state)->f[0x24B8/4] > 0.25f)) {
                hero_resolve_stick_direction(1.0f, 0);
                push_speed = ((Hero *)g_hero_state)->f[0x24B8/4] * 0.0035f;
                if (push_speed > 0.083333336f) {
                    push_speed = 0.083333336f;
                }
                vec_d[0] = math_fast_sin_or_cos_a(((Hero *)g_hero_state)->f[0x1A0/4]) * push_speed;
                push_y = math_fast_sin_or_cos_b(((Hero *)g_hero_state)->f[0x1A0/4]) * push_speed;
                hero_velocity = ((void*)g_hero_state) + 0xF0;
                (*(s32*)&vec_d[2]) = 0;
                vec_d[1] = push_y;
                FastVecAdd((s32) hero_velocity, (s32) hero_velocity, (s32) ((TI128*)vec_d));
            }
            if (((Hero *)g_hero_state)->h[0xADC/2] != 0) {
                hero_position = ((void*)g_hero_state) + 0x80;
                if ((vec_distance_xy((s32) hero_position, (s32) (((Hero *)g_hero_state)->ptr[0xAD4/4] + 0x10)) < (((Hero *)g_hero_state)->f[0xAE0/4] * 1.57f)) || (((Hero *)g_hero_state)->f[0x31C/4] > 1.5f)) {
                    swing_velocity = ((void*)g_hero_state) + 0xF0;
                    hero_apply_mode_transform((s32) swing_velocity, (s32) (((void*)g_hero_state) + 0x110), 0.011111111f);
                    if ((((Hero *)g_hero_state)->h[0xAFE/2] != 0) && (cam_get_view_space_height((s32) swing_velocity) > 0.0f)) {
                        FastVecSub((s32) ((TI128*)vec_d), (s32) hero_position, (s32) (((Hero *)g_hero_state)->ptr[0xAD4/4] + 0x10));
                        hero_apply_mode_transform((s32) swing_velocity, (s32) swing_velocity, 0.015833333f);
                    }
                }
                drag_amount = FastVecLength((s32)(g_hero_state + 0xF0)) * 0.00025f;
                FastVecScale((s32) ((TI128*)vec_d), (s32)(g_hero_state + 0xF0), -1.0f);
                vec_scale_to_length((s32) ((TI128*)vec_d), (s32) ((TI128*)vec_d), drag_amount);
                FastVecAdd((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), (s32) ((TI128*)vec_d));
            }
        }
        tether_target = ((Hero *)g_hero_state)->ptr[0xAD4/4];
        if (tether_target != 0) {
            tether_pvars = M2C_FIELD(tether_target, void** , 0x68);
            tether_velocity = ((void*)g_hero_state) + 0xF0;
            if (tether_pvars != 0) {
                current_speed = FastVecLength((s32) tether_velocity);
                max_speed = M2C_FIELD(tether_pvars, f32* , 0xC);
                clamped_speed = current_speed;
                if (max_speed < current_speed) {
                    ApproachValue((s32) &clamped_speed, max_speed, 0.004166667f);
                    vec_scale_to_length((s32) tether_velocity, (s32) tether_velocity, clamped_speed);
                }
            }
        }
        side_angle = FastAddRotations(((Hero *)g_hero_state)->f[0x98/4], -1.5707965f);
        tether_position = ((void*)g_hero_state) + 0x80;
        rope_velocity = ((void*)g_hero_state) + 0xF0;
        vec_i[0] = math_fast_sin_or_cos_a(side_angle) * 0.15f;
        hand_offset_y = math_fast_sin_or_cos_b(side_angle) * 0.15f;
        (*(s32*)&vec_i[2]) = 0;
        vec_i[1] = hand_offset_y;
        FastVecAdd((s32) &vec_i[0], (s32) &vec_i[0], (s32) tether_position);
        FastVecAdd((s32) ((TI128*)vec_d), (s32) &vec_i[0], (s32) rope_velocity);
        FastVecSub((s32) ((TI128*)vec_h), (s32) ((TI128*)vec_d), (s32) (((Hero *)g_hero_state)->ptr[0xAD4/4] + 0x10));
        vec_scale_to_length((s32) ((TI128*)vec_h), (s32) ((TI128*)vec_h), ((Hero *)g_hero_state)->f[0xAE4/4]);
        FastVecAdd((s32) ((TI128*)vec_d), (s32) (((Hero *)g_hero_state)->ptr[0xAD4/4] + 0x10), (s32) ((TI128*)vec_h));
        FastVecSub((s32) rope_velocity, (s32) ((TI128*)vec_d), (s32) &vec_i[0]);
        old_rope_length = ((Hero *)g_hero_state)->f[0xAE4/4];
        math_spring_float_to_goal((s32) (((void*)g_hero_state) + 0xAE4), (s32) (((void*)g_hero_state) + 0xAE8), ((Hero *)g_hero_state)->f[0xAE0/4], ((Hero *)g_hero_state)->f[0xB04/4], ((Hero *)g_hero_state)->f[0xB08/4], ((Hero *)g_hero_state)->f[0xB0C/4]);
        rope_length_change = ((Hero *)g_hero_state)->f[0xAE4/4] - old_rope_length;
        if (((Hero *)g_hero_state)->f[0xAE4/4] < FastVecLength((s32) ((TI128*)vec_h))) {
            vec_scale_to_length((s32) ((TI128*)vec_h), (s32) ((TI128*)vec_h), rope_length_change);
            FastVecAdd((s32) tether_position, (s32) tether_position, (s32) ((TI128*)vec_h));
        }
        if ((((Hero *)g_hero_state)->h[0xAFE/2] != 0) && (below_target != 0)) {
            min_planar_speed = 0.23333335f;
            planar_speed = vec_length_xy((s32) rope_velocity);
            raised_planar_speed = planar_speed;
            if (planar_speed < min_planar_speed) {
                math_spring_float_to_goal((s32) &raised_planar_speed, (s32) (((void*)g_hero_state) + 0xAF4), min_planar_speed, 0.047f, 0.3f, 0.0f);
                vec_d[0] = math_fast_sin_or_cos_a(((Hero *)g_hero_state)->f[0xAEC/4]) * ((Hero *)g_hero_state)->f[0xAF4/4];
                push_direction_y = math_fast_sin_or_cos_b(((Hero *)g_hero_state)->f[0xAEC/4]);
                vec_d[2] = 0.0f;
                vec_d[1] = push_direction_y * ((Hero *)g_hero_state)->f[0xAF4/4];
                FastVecAdd((s32) rope_velocity, (s32) rope_velocity, (s32) ((TI128*)vec_d));
            }
        }
        if ((((Hero *)g_hero_state)->h[0xADC/2] != 0) && (((Hero *)g_hero_state)->h[0x34E/2] != 0) && (((entry_vertical_velocity < 0.0f) && (((Hero *)g_hero_state)->f[0xF8/4] > 0.0f)) || (((Hero *)g_hero_state)->h[0xAFC/2] != 0))) {
            ((Hero *)g_hero_state)->h[0xAFE/2] = 0;
            /* Pendulum half period, pi * sqrt(length / gravity), used to time the swing
               animation. */
            half_swing_frames = square_root(((Hero *)g_hero_state)->f[0xAE0/4] / ((Hero *)g_hero_state)->f[0xAF0/4]) * 3.1415927f;
            swing_anim_direction = ((Hero *)g_hero_state)->h[0xAFC/2];
            if (swing_anim_direction != 0) {
                swinging_forward = swing_anim_direction == 1;
            } else {
                (*(TI128*)vec_d) = ((Hero *)g_hero_state)->q[0x110/16];
                swinging_forward = hero_get_speed_along_forward((s32) ((TI128*)vec_d)) > 0.0f;
            }
            if (swinging_forward != 0) {
                if (M2C_FIELD(hero_moby, u8* , 0x43) != 0x35) {
                    set_hero_animation(0x35, 6, 17.0f);
                    ((Hero *)g_hero_state)->h[0xAFC/2] = 1;
                } else {
                    forward_anim_moby = ((Hero *)g_hero_state)->ptr[0x2290/4];
                    if (M2C_FIELD(forward_anim_moby, u8* , 0x42) == M2C_FIELD(forward_anim_moby, u8* , 0x43)) {
                        AdjustHeroAnimationSpeedForTargetFrame(42.0f, half_swing_frames, 0.5f, -1.0f);
                        ((Hero *)g_hero_state)->h[0xAFC/2] = 0;
                    }
                }
            } else if (M2C_FIELD(hero_moby, u8* , 0x43) != 0x35) {
                set_hero_animation(0x35, 0x15, 9.0f);
                ((Hero *)g_hero_state)->h[0xAFC/2] = 2;
            } else {
                backward_anim_moby = ((Hero *)g_hero_state)->ptr[0x2290/4];
                if (M2C_FIELD(backward_anim_moby, u8* , 0x42) == M2C_FIELD(backward_anim_moby, u8* , 0x43)) {
                    AdjustHeroAnimationSpeedForTargetFrame(12.0f, half_swing_frames, 0.5f, -1.0f);
                    ((Hero *)g_hero_state)->h[0xAFC/2] = 0;
                }
            }
        }
        break;
    case 0x14:                                      /* switch 1 */
        if ((((Hero *)g_hero_state)->i[0xC2C/4] != 0) || (((Hero *)g_hero_state)->f[0xC38/4] < (f32) g_hero_state_record_table[((Hero *)g_hero_state)->h[0xBFC/2]].w[0x18/4])) {
            ((Hero *)g_hero_state)->c[0x1239] = 2;
        }
        ((Hero *)g_hero_state)->f[0x1B0/4] = 0.0f;
        force_forward = 0;
        if ((((Hero *)g_hero_state)->d[0x1490/8] & (0xFFFFULL << 40)) || (((Hero *)g_hero_state)->b[0x149B] != 0) || (((Hero *)g_hero_state)->f[0x31C/4] > 4.0f)) {
            force_forward = 1;
        }
        homing_target = ((Hero *)g_hero_state)->i[0xBE4/4];
        if (homing_target != 0) {
            FastVecSub((s32)((TI128*)vec_a), homing_target + 0x10, (s32) (((void*)g_hero_state) + 0x80));
            target_distance = cam_get_view_space_vector_length((s32)((TI128*)vec_a));
            if (((target_distance > 2.0f) && (target_distance < 5.0f)) || (force_forward != 0)) {
                ((Hero *)g_hero_state)->f[0x1B0/4] = 0.075f;
            }
            hero_approach_speed(0.0069444445f, 0.0069444445f);
            vec_scale_to_length((s32) ((TI128*)vec_b), (s32)g_hero_state, ((Hero *)g_hero_state)->f[0x1B4/4]);
            cam_set_view_space_vector_length((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), 0.0f);
            FastVecAdd((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), (s32) ((TI128*)vec_b));
        } else {
            if ((force_forward != 0) && (((Hero *)g_hero_state)->i[0x1B8/4] < 0x46)) {
                ((Hero *)g_hero_state)->f[0x1B0/4] = 0.075f;
            }
            hero_approach_speed(0.004166667f, 0.004166667f);
            cam_set_view_space_vector_length((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), ((Hero *)g_hero_state)->f[0x1B4/4]);
        }
        if ((((Hero *)g_hero_state)->i[0xBE8/4] != 0) || (((Hero *)g_hero_state)->i[0xBE4/4] != 0)) {
            ((Hero *)g_hero_state)->f[0x1A0/4] = ((Hero *)g_hero_state)->f[0xBEC/4];
            qcopy(&((Hero *)g_hero_state)->q[0x190/16], &((Hero *)g_hero_state)->q[0xBC0/16]);
            hero_steer_heading(0, 0.05f, 0.2f, 0.2821616f);
        } else if (((Hero *)g_hero_state)->f[0xC38/4] < 25.0f) {
            hero_l00_select_aim_target(8.0f, 1.0471977f, 1.0471977f);
        }
        ground_clearance = ((Hero *)g_hero_state)->f[0x31C/4];
        rise_speed_goal = 0.12833333f;
        if (ground_clearance > 2.25f) {
            rise_speed_goal = 0.064166665f;
        } else if (ground_clearance > 1.8f) {
            rise_speed_goal = 0.08983333f;
        }
        if ((((Hero *)g_hero_state)->i[0xC2C/4] == 0) && (((Hero *)g_hero_state)->f[0xC38/4] > 23.5f) && (((Hero *)g_hero_state)->f[0x118/4] < 0.0f) && (((Hero *)g_hero_state)->h[0x34E/2] != 0)) {
            qcopy(vec_a, &((Hero *)g_hero_state)->q[0x80/16]);
            hero_apply_mode_transform_reversed((s32)((TI128*)vec_a), (s32)((TI128*)vec_a), -0.5f);
            vec_scale_to_length((s32) &vec_e[0], (s32)g_hero_state, 2.0f);
            make_hit_descriptor((s32) ((TI128*)vec_b), (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0x10000, 2.0f, (s32) &vec_e[0]);
            vec_b[3] = 5627.925f;
            (*(u8*)((u8*)vec_c+9)) = 1;
            (*(u16*)((u8*)vec_c+10)) = 0x47;
            (*(u8*)((u8*)vec_c+8)) = 0;
            coll_process_hit(0.4f, (s32)((TI128*)vec_a), 0x10, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], (s32) ((TI128*)vec_b));
        }
        if (math_is_below_plane_within_depth(25.7f) != 0) {
            actuator_play_pattern(0x19);
            ((Hero *)g_hero_state)->h[0x1FA/2] = 0x32;
            if (g_hero_override_flag != 0) {
                ((Hero *)g_snivelak_hero_state)->f[0x180/4] = 0.1f;
                ((Hero *)g_snivelak_hero_state)->i[0x188/4] = 0x1E;
                ((Hero *)g_hero_state)->h[0x224/2] = 0x23;
                ((Hero *)g_snivelak_hero_state)->i[0x16C/4] = 0;
            }
        }
        attack_frames = ((Hero *)g_hero_state)->i[0x1B8/4];
        dive_start_frame = 0xE;
        if (attack_frames < 9) {
            rise_velocity = ((void*)g_hero_state) + 0xF0;
            vertical_speed = cam_get_view_space_height((s32) rise_velocity);
            ApproachValue((s32) &vertical_speed, rise_speed_goal, 0.041666668f);
            cam_set_view_space_height((s32) rise_velocity, (s32) rise_velocity, vertical_speed);
        } else if (attack_frames > dive_start_frame) {
            dive_velocity = ((void*)g_hero_state) + 0xF0;
            hero_apply_mode_transform((s32) dive_velocity, (s32) dive_velocity, 0.036111113f);
            if (cam_get_view_space_height((s32) dive_velocity) < 0.0f) {
                ((Hero *)g_hero_state)->f[0xC00/4] = 1.0f;
            }
            max_fall_speed = -0.6166667f;
            if (g_hero_l16_block_flag != 0) {
                max_fall_speed = -1.1666667f;
            }
            if (cam_get_view_space_height((s32) dive_velocity) < max_fall_speed) {
                cam_set_view_space_height((s32) dive_velocity, (s32) dive_velocity, max_fall_speed);
            }
        }
        break;
    case 0x15:                                      /* switch 1 */
    case 0x83:                                      /* switch 1 */
        ((Hero *)g_hero_state)->f[0x1B0/4] = 0.0f;
        if ((((Hero *)g_hero_state)->i[0xC2C/4] != 0) || (((Hero *)g_hero_state)->f[0xC38/4] < (f32) g_hero_state_record_table[((Hero *)g_hero_state)->h[0xBFC/2]].w[0x18/4])) {
            ((Hero *)g_hero_state)->c[0x1239] = 2;
        }
        steering_locked = (((Hero *)g_hero_state)->i[0x22A0/4] == 1) && (((Hero *)g_hero_state)->i[0x22A8/4] >= 0x15);
        if (steering_locked == 0) {
            if ((((Hero *)g_hero_state)->i[0xBE8/4] != 0) || (((Hero *)g_hero_state)->i[0xBE4/4] != 0)) {
                use_turn_mode_1 = 0;
                if (((Hero *)g_hero_state)->b[0x22C3] != 0) {
                    aim_direction = ((void*)g_hero_state) + 0xBC0;
                    turn_delta = hero_get_direction_angle_delta((s32) aim_direction, 0);
                    wrapped_turn_delta = hero_get_direction_angle_delta((s32) aim_direction, 1);
                } else {
                    turn_delta = fast_subtract_rotations(((Hero *)g_hero_state)->f[0xBEC/4], ((Hero *)g_hero_state)->f[0x98/4]);
                    wrapped_turn_delta = math_shortest_angle_delta(1, ((Hero *)g_hero_state)->f[0xBEC/4], ((Hero *)g_hero_state)->f[0x98/4]);
                }
                if (wrapped_turn_delta < 4.3633237f) {
                    use_turn_mode_1 = 1;
                }
                if (turn_delta > 0.0f) {
                    ((Hero *)g_hero_state)->f[0xC20/4] = (f32) (1.0f / (wrapped_turn_delta + 1.0f));
                }
                ((Hero *)g_hero_state)->f[0x1A0/4] = (f32) ((Hero *)g_hero_state)->f[0xBEC/4];
                qcopy(&((Hero *)g_hero_state)->q[0x190/16], &((Hero *)g_hero_state)->q[0xBC0/16]);
                if (use_turn_mode_1 != 0) {
                    hero_steer_heading(1, 0.057f, 0.2f, 0.2821616f);
                } else {
                    hero_steer_heading(0, 0.057f, 0.2f, 0.2821616f);
                }
            } else {
                    may_select_target = 1;
                    if ((((Hero *)g_hero_state)->u[0x2294/4] == 0x83) && (((Hero *)g_hero_state)->i[0x1B8/4] >= 0xC)) {
                        may_select_target = 0;
                    } else if ((((Hero *)g_hero_state)->i[0xC2C/4] == 0) && (((Hero *)g_hero_state)->f[0xC38/4] > 6.0f)) {
                        may_select_target = 0;
                    }
                    if (may_select_target != 0) {
                        if (((Hero *)g_hero_state)->u[0x2294/4] == 0x15) {
                            hero_l00_select_aim_target(14.0f, 0.52359885f, 0.78539824f);
                        } else {
                            UpdateHeroAimTarget(64.0f, 0.17453295f, 0.3490659f);
                        }
                    }
                }
        }
        if ((((Hero *)g_hero_state)->i[0xC2C/4] == 0) && (M2C_FIELD(((Hero *)g_hero_state)->ptr[0x2290/4], u8* , 0x43) == 0x1A) && (math_is_below_plane_within_depth(33.0f) != 0)) {
            if (((Hero *)g_hero_state)->u[0x2294/4] == 0x15) {
                hero_setup_attached_object_transform();
            }
        }
        hero_approach_speed(0.010277778f, 0.007777778f);
        hero_compute_push_direction(99999.0f);
        if (((Hero *)g_hero_state)->h[0x34E/2] != 0) {
            hero_apply_mode_transform((s32) (((void*)g_hero_state) + 0xF0), (s32) ((void*)g_hero_state) + 0x130, 0.0069444445f);
        } else {
            hero_apply_mode_transform((s32) ((void*)g_hero_state) + 0xF0, (s32) ((void*)g_hero_state) + 0xF0, 0.015000001f);
            break;
        }
        break;
    case 0x13:                                      /* switch 1 */
        if ((((Hero *)g_hero_state)->i[0xC2C/4] != 0) || (((Hero *)g_hero_state)->f[0xC38/4] < (f32) g_hero_state_record_table[((Hero *)g_hero_state)->h[0xBFC/2]].w[0x20/4])) {
            ((Hero *)g_hero_state)->c[0x1239] = 2;
        }
        attack_target = ((Hero *)g_hero_state)->i[0xBE4/4];
        ((Hero *)g_hero_state)->f[0x1B0/4] = 0.0f;
        attack_record = (((Hero *)g_hero_state)->h[0xBFC/2] * 0x2C) + (s32)g_hero_state_record_table;
        if ((attack_target != 0) && (((Hero *)g_hero_state)->i[0x1B8/4] < 4)) {
            own_position = ((void*)g_hero_state) + 0x80;
            target_gap = vec_distance_xy(attack_target + 0x10, (s32) own_position);
            if ((*(s32*)&g_hero_l16_block_flag) != 0) {
                target_gap = fast_vec_dist(((Hero *)g_hero_state)->i[0xBE4/4] + 0x10, (s32) own_position);
            }
            target_gap = target_gap - 0.5f;
            if (target_gap < 0.0f) {
                target_gap = 0.0f;
            }
            attack_kind = M2C_FIELD(attack_record, s32* , 4);
            if (attack_kind == 0) {
                ideal_distance = 0.75f;
                reach_window = 0.8f;
                max_lunge_scale = 4.0f;
            } else if (attack_kind == 1) {
                ideal_distance = 0.6f;
                reach_window = 1.7f;
                max_lunge_scale = 4.0f;
            } else {
                ideal_distance = 1.3f;
                reach_window = 1.7f;
                max_lunge_scale = 1.9f;
            }
            distance_error = target_gap - ideal_distance;
            if (math_fabs(distance_error) < (reach_window + 3.0f)) {
                lunge_scale = distance_error * 1.1111112f;
                if (max_lunge_scale < lunge_scale) {
                    lunge_scale = max_lunge_scale;
                }
                if (lunge_scale > 1.0f) {
                    ((Hero *)g_hero_state)->f[0xBF4/4] = lunge_scale;
                }
            }
        }
        lunge_kind = M2C_FIELD(attack_record, s32* , 4);
        switch (lunge_kind) {
        case 0:
            if (((Hero *)g_hero_state)->f[0xC38/4] < 18.0f) {
                ((Hero *)g_hero_state)->f[0x1B0/4] = ((Hero *)g_hero_state)->f[0xBF4/4] * 0.07333334f;
            }
            break;
        case 1:
            anim_time = ((Hero *)g_hero_state)->f[0xC38/4];
            if ((((Hero *)g_hero_state)->i[0xC2C/4] != 0) || (anim_time < 9.0f)) {
                if (anim_time > 8.0f) {
                    ((Hero *)g_hero_state)->f[0x1B0/4] = ((Hero *)g_hero_state)->f[0xBF4/4] * 0.050000004f;
                } else if (anim_time > 7.0f) {
                    ((Hero *)g_hero_state)->f[0x1B0/4] = ((Hero *)g_hero_state)->f[0xBF4/4] * 0.075f;
                } else {
                    ((Hero *)g_hero_state)->f[0x1B0/4] = ((Hero *)g_hero_state)->f[0xBF4/4] * 0.095f;
                }
            }
            break;
        case 2:
            if ((((Hero *)g_hero_state)->i[0xC2C/4] != 0) || (((Hero *)g_hero_state)->f[0xC38/4] < 12.0f)) {
                ((Hero *)g_hero_state)->f[0x1B0/4] = ((Hero *)g_hero_state)->f[0xBF4/4] * 0.06166667f;
            }
            break;
        }
        ApproachValue((s32)(g_hero_state + 0xC20), 1.0f, 0.2f);
        if ((((Hero *)g_hero_state)->i[0xBE8/4] != 0) || (((Hero *)g_hero_state)->i[0xBE4/4] != 0)) {
        if (((Hero *)g_hero_state)->b[0x22C3] != 0) {
            facing_delta = hero_get_direction_angle_delta((s32)(g_hero_state + 0xBC0), 0);
        } else {
            facing_delta = fast_subtract_rotations(((Hero *)g_hero_state)->f[0xBEC/4], ((Hero *)g_hero_state)->f[0x98/4]);
        }
        abs_facing_delta = math_fabs(facing_delta);
        if ((M2C_FIELD(attack_record, s32* , 4) == 1) && (facing_delta > 0.0f)) {
            ((Hero *)g_hero_state)->f[0xC20/4] = (f32) (1.0f / (abs_facing_delta + 1.0f));
        }
        ((Hero *)g_hero_state)->f[0x1A0/4] = (f32) ((Hero *)g_hero_state)->f[0xBEC/4];
        qcopy(&((Hero *)g_hero_state)->q[0x190/16], &((Hero *)g_hero_state)->q[0xBC0/16]);
        hero_steer_heading(0, 0.05f, 0.2f, 0.2821616f);
    } else {
        may_auto_aim = 1;
        if ((M2C_FIELD(attack_record, s32* , 4) == 1) && (((Hero *)g_hero_state)->i[0xC2C/4] == 0) && (((Hero *)g_hero_state)->f[0xC38/4] > 7.0f)) {
            may_auto_aim = 0;
        }
        if (may_auto_aim != 0) {
            hero_l00_select_aim_target(5.0f, 0.78539824f, 0.78539824f);
        }
    }
        hero_approach_speed(0.010277778f, 0.007777778f);
        if (((Hero *)g_hero_state)->i[0xBE8/4] != 0) {
            if (((Hero *)g_hero_state)->b[0x22C3] != 0) {
                hero_set_push_direction((s32) (((void*)g_hero_state) + 0xBC0));
            } else {
                hero_compute_push_direction(((Hero *)g_hero_state)->f[0xBEC/4]);
            }
        } else {
            hero_compute_push_direction(99999.0f);
        }
        if (((Hero *)g_hero_state)->h[0x34E/2] != 0) {
            hero_apply_mode_transform((s32) (((void*)g_hero_state) + 0xF0), (s32) (((void*)g_hero_state) + 0x130), 0.0069444445f);
        } else {
            lunge_velocity = ((void*)g_hero_state) + 0xF0;
            hero_apply_mode_transform((s32) lunge_velocity, (s32) lunge_velocity, 0.015000001f);
        }
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
            break;
    case 0x77:                                      /* switch 1 */
        ApproachValue((s32)(g_hero_state + 0x1B4), 0.0f, 0.006666667f);
        if ((*(s32*)&g_hero_l16_block_flag) != 0) {
            vec_scale_to_length((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xBD0), ((Hero *)g_hero_state)->f[0x1B4/4]);
            if (((Hero *)g_hero_state)->f[0x31C/4] > 0.0f) {
                hero_apply_mode_transform((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0x130), 0.0069444445f);
            } else {
                cam_set_view_space_height((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), 0.0f);
            }
            FastVecScale((s32)(g_hero_state + 0x190), (s32)(g_hero_state + 0xBD0), -1.0f);
        } else {
            ((Hero *)g_hero_state)->f[0xF0/4] = (f32) (math_fast_sin_or_cos_a(((Hero *)g_hero_state)->f[0xBF0/4]) * ((Hero *)g_hero_state)->f[0x1B4/4]);
            ((Hero *)g_hero_state)->f[0xF4/4] = (f32) (math_fast_sin_or_cos_b(((Hero *)g_hero_state)->f[0xBF0/4]) * ((Hero *)g_hero_state)->f[0x1B4/4]);
            if (((Hero *)g_hero_state)->f[0x31C/4] > 0.0f) {
                ((Hero *)g_hero_state)->f[0xF8/4] = (f32) (((Hero *)g_hero_state)->f[0x128/4] - 0.0069444445f);
            } else {
                ((Hero *)g_hero_state)->f[0xF8/4] = 0.0f;
            }
            ((Hero *)g_hero_state)->f[0x1A0/4] = FastAddRotations(((Hero *)g_hero_state)->f[0xBF0/4], 3.1415927f);
        }
        hero_steer_heading(0, 0.05f, 0.2f, 0.2821616f);
        break;
    case 0x1F:                                      /* switch 1 */
        if ((((Hero *)g_hero_state)->i[0xBE8/4] != 0) || (((Hero *)g_hero_state)->i[0xBE4/4] != 0)) {
            ((Hero *)g_hero_state)->f[0x1A0/4] = ((Hero *)g_hero_state)->f[0xBEC/4];
            hero_steer_heading(0, 0.05f, 0.2f, 0.2821616f);
        } else if (((Hero *)g_hero_state)->i[0x1B8/4] < 4) {
            hero_l00_select_aim_target(11.0f, 0.8726647f, -1.0f);
        }
        lunge_start_frame = 0xA;
        follower_switch_frame = 0x12;
        attack_frame = ((Hero *)g_hero_state)->i[0x1B8/4];
        ((Hero *)g_hero_state)->f[0x1B0/4] = 0.0f;
        if (attack_frame > lunge_start_frame) {
            if (attack_frame < 0x12) {
                ((Hero *)g_hero_state)->f[0x1B0/4] = 0.3f;
            }
        }
        if ((((Hero *)g_hero_state)->i[0x1B8/4] == 8) && (((Hero *)g_hero_state)->f[0x184/4] < 0.33333334f)) {
            follower_table = ((void*)g_hero_state) + 0x18E0;
            level_init_pending_slot((s32) ((Hero *)g_hero_state)->ptr[0x2290/4], (s32) follower_table);
            level_append_record_to_table((s32) follower_table, 0x30, 2, 0.0f);
            level_append_record_to_table((s32) follower_table, 0x17, 4, 0.0f);
            level_append_record_to_table((s32) follower_table, 0xC, 6, 0.0f);
        }
        follower_mode = (((Hero *)g_hero_state)->i[0x1B8/4] > follower_switch_frame) ? 5 : 0;
        moby_update_transform_history_followers((s32) (((void*)g_hero_state) + 0x18E0), follower_mode);
        if (((Hero *)g_hero_state)->i[0x1B8/4] > lunge_start_frame) {
            hero_approach_speed(0.05277778f, 0.025f);
        }
        if (((Hero *)g_hero_state)->i[0xBE8/4] != 0) {
            hero_compute_push_direction(((Hero *)g_hero_state)->f[0xBEC/4]);
        } else {
            hero_compute_push_direction(99999.0f);
        }
        if (((Hero *)g_hero_state)->u[0x2294/4] == 0x1F) {
            strike_frame = ((Hero *)g_hero_state)->i[0x1B8/4];
            if ((strike_frame > lunge_start_frame) && (strike_frame < 0x16)) {
                weapon_moby = ((Hero *)g_hero_state)->ptr[0x1220/4];
                if (weapon_moby != 0) {
                    strike_origin = ((void*)g_hero_state) + 0x80;
                    vec_d[0] = 2.0f * math_fast_sin_or_cos_a(((Hero *)g_hero_state)->f[0x98/4]);
                    vec_d[1] = 2.0f * math_fast_sin_or_cos_b(((Hero *)g_hero_state)->f[0x98/4]);
                    vec_d[2] = 1.3f;
                    make_hit_descriptor((s32)((TI128*)vec_a), (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0x30000, 3.0f, (s32) ((TI128*)vec_d));
                    (*(u8*)((u8*)vec_b+9)) = 3;
                    vec_a[3] = 5627.925f;
                    (*(u8*)((u8*)vec_b+8)) = 0;
                    strike_angle = ((Hero *)g_hero_state)->f[0x98/4];
                    (*(u16*)((u8*)vec_b+10)) = M2C_FIELD(weapon_moby, u16* , 0xAA);
                    vec_e[0] = math_fast_sin_or_cos_a(strike_angle) * 0.8f;
                    strike_offset_y = math_fast_sin_or_cos_b(strike_angle) * 0.8f;
                    vec_e[2] = 0.55f;
                    vec_e[1] = strike_offset_y;
                    FastVecAdd((s32) &vec_e[0], (s32) &vec_e[0], (s32) strike_origin);
                    part_emit_effects_at_nearby_mobys((s32) weapon_moby, coll_process_hit(0.8f, (s32) &vec_e[0], 0, (s32) weapon_moby, (s32)((TI128*)vec_a)));
                    strike_angle = FastAddRotations(((Hero *)g_hero_state)->f[0x98/4], -0.8726647f);
                    vec_e[0] = math_fast_sin_or_cos_a(strike_angle) * 0.8f;
                    right_strike_offset_y = math_fast_sin_or_cos_b(strike_angle) * 0.8f;
                    vec_e[2] = 0.55f;
                    vec_e[1] = right_strike_offset_y;
                    FastVecAdd((s32) &vec_e[0], (s32) &vec_e[0], (s32) strike_origin);
                    part_emit_effects_at_nearby_mobys((s32) weapon_moby, coll_process_hit(0.8f, (s32) &vec_e[0], 0, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], (s32)((TI128*)vec_a)));
                    strike_angle = FastAddRotations(((Hero *)g_hero_state)->f[0x98/4], 0.8726647f);
                    vec_e[0] = math_fast_sin_or_cos_a(strike_angle) * 0.8f;
                    left_strike_offset_y = math_fast_sin_or_cos_b(strike_angle) * 0.8f;
                    vec_e[2] = 0.55f;
                    vec_e[1] = left_strike_offset_y;
                    FastVecAdd((s32) &vec_e[0], (s32) &vec_e[0], (s32) strike_origin);
                    part_emit_effects_at_nearby_mobys((s32) weapon_moby, coll_process_hit(0.8f, (s32) &vec_e[0], 0, (s32) weapon_moby, (s32)((TI128*)vec_a)));
                }
            }
        }
        if (((Hero *)g_hero_state)->i[0x1B8/4] >= 0xB) {
            hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        }
        ClipHeroVelocityAgainstWall(1);
        if (((Hero *)g_hero_state)->h[0x34E/2] != 0) {
            hero_apply_mode_transform((s32) ((void*)g_hero_state) + 0xF0, (s32) ((void*)g_hero_state) + 0x120, 0.0061111115f);
            hero_cancel_velocity_into_wall();
            break;
        }
        hero_apply_mode_transform((s32) ((void*)g_hero_state) + 0xF0, (s32) ((void*)g_hero_state) + 0xF0, 0.015000001f);
        break;
    case 0x22:                                      /* switch 1 */
        ((Hero *)g_hero_state)->f[0x1B0/4] = 0.0f;
        if (((Hero *)g_hero_state)->i[0xBE8/4] != 0) {
            ((Hero *)g_hero_state)->f[0x1A0/4] = (f32) ((Hero *)g_hero_state)->f[0xBEC/4];
            qcopy(&((Hero *)g_hero_state)->q[0x190/16], &((Hero *)g_hero_state)->q[0xBC0/16]);
            hero_steer_heading(0, 0.04f, 0.2f, 0.2821616f);
        } else {
            hero_l00_select_aim_target(11.0f, 0.8726647f, -1.0f);
        }
        hero_approach_speed(0.008333334f, 0.009722223f);
        hero_compute_push_direction(99999.0f);
        if (((Hero *)g_hero_state)->h[0x34E/2] != 0) {
            hero_apply_mode_transform((s32) ((void*)g_hero_state) + 0xF0, (s32) ((void*)g_hero_state) + 0x110, 0.015000001f);
            hero_cancel_velocity_into_wall();
            break;
        }
        hero_apply_mode_transform((s32) ((void*)g_hero_state) + 0xF0, (s32) ((void*)g_hero_state) + 0xF0, 0.015000001f);
        break;
    case 0x2:                                       /* switch 1 */
    case 0x70:                                      /* switch 1 */
        if (((Hero *)g_hero_state)->h[0x1454/2] == 0) {
            if (((Hero *)g_hero_state)->f[0x174/4] < 0.028333336f) {
                ((Hero *)g_hero_state)->b[0x40C] = 1U;
                if ((math_fabs(((Hero *)g_hero_state)->f[0x1A8/4]) > 2.0943954f) && (((Hero *)g_hero_state)->f[0x24B8/4] == 1.0f)) {
                    ((Hero *)g_hero_state)->b[0x40F] = 1U;
                }
            }
            recent_stick_angle = ReadPadFloatHistory(1);
            if ((FastDiffRots(recent_stick_angle, ReadPadFloatHistory(7)) > 1.9198624f) && (math_fabs(((Hero *)g_hero_state)->f[0x1A8/4]) > 1.2217306f) && (((Hero *)g_hero_state)->f[0x24B8/4] == 1.0f)) {
                ((Hero *)g_hero_state)->b[0x40F] = 1U;
                ((Hero *)g_hero_state)->b[0x40C] = 1U;
            }
            if (math_fabs(((Hero *)g_hero_state)->f[0x1A8/4]) < 0.087266475f) {
                ((Hero *)g_hero_state)->b[0x40C] = 0U;
            }
        }
        if ((((Hero *)g_hero_state)->b[0x40F] != 0) && (math_fabs(((Hero *)g_hero_state)->f[0x1A8/4]) < 0.06981318f)) {
            ((Hero *)g_hero_state)->b[0x40F] = 0U;
        }
        if (((Hero *)g_hero_state)->f[0x24B8/4] < 0.2f) {
            if (((Hero *)g_hero_state)->i[0x410/4] != 0) {
                ((Hero *)g_hero_state)->b[0x40F] = 1U;
            }
            ((Hero *)g_hero_state)->f[0x1B0/4] = 0.0f;
            qcopy(&((Hero *)g_hero_state)->q[0x190/16], &((Hero *)g_hero_state)->q[0x3F0/16]);
            ((Hero *)g_hero_state)->f[0x1A0/4] = (f32) ((Hero *)g_hero_state)->f[0x408/4];
        } else {
            hero_refresh_speed_from_timer();
            if ((hero_slot_item_id(0) == 0xA) && ((((Hero *)g_hero_state)->f[0x24BC/4] == 1.0f) || (((Hero *)g_hero_state)->i[0x410/4] != 0)) && (((Hero *)g_hero_state)->b[0x22BA] == 0)) {
                qcopy(&((Hero *)g_hero_state)->q[0x3F0/16], &((Hero *)g_hero_state)->q[0x190/16]);
                ((Hero *)g_hero_state)->i[0x410/4] = 1;
                ((Hero *)g_hero_state)->f[0x408/4] = ((Hero *)g_hero_state)->f[0x1A0/4];
            } else {
                qcopy(&((Hero *)g_hero_state)->q[0x3F0/16], &((Hero *)g_hero_state)->q[0x0/16]);
                ((Hero *)g_hero_state)->f[0x408/4] = ((Hero *)g_hero_state)->f[0x98/4];
            }
        }
        if (((Hero *)g_hero_state)->f[0xA70/4] > 0.0f) {
            impulse_vector = ((void*)g_hero_state) + 0xA60;
            hero_build_move_impulse(0.7f, 0.0f);
            (*(TI128*)vec_a) = ((Hero *)g_hero_state)->q[0xA60/16];
            impulse_speed = ((Hero *)g_hero_state)->f[0x1B0/4] + hero_get_speed_along_forward((s32)((TI128*)vec_a));
            ((Hero *)g_hero_state)->f[0x1B0/4] = impulse_speed;
            if (impulse_speed < 0.011666667f) {
                ((Hero *)g_hero_state)->f[0x1B0/4] = 0.011666667f;
            }
            vec_clear_128((s32) impulse_vector);
        }
        accel_scale = 1.0f;
        if (((Hero *)g_hero_state)->h[0x1454/2] != 0) {
            hero_update_turn_from_anim();
        } else {
            ((Hero *)g_hero_state)->f[0x1458/4] = (f32) ((Hero *)g_hero_state)->f[0x98/4];
            qcopy(&((Hero *)g_hero_state)->q[0x1440/16], &((Hero *)g_hero_state)->q[0x0/16]);
            if ((((Hero *)g_hero_state)->i[0x2298/4] == 1) && (((Hero *)g_hero_state)->b[0x40F] == 0) && (((Hero *)g_hero_state)->b[0x22BA] == 0)) {
                hero_steer_heading(0, 0.02f, 0.17f, 0.16580631f);
            } else {
                abs_turn_angle = math_fabs(((Hero *)g_hero_state)->f[0x1A8/4]);
                if (((((Hero *)g_hero_state)->f[0x24B8/4] < 0.9f) || ((((Hero *)g_hero_state)->b[0x22BA] != 0) && (((Hero *)g_hero_state)->b[0x40F] == 0))) && (abs_turn_angle > 0.78539824f)) {
                    accel_scale = 0.0f;
                }
                hero_set_turn_rates();
            }
        }
        hero_apply_mode_pose_offsets();
        UpdateHeroLeanAndSwayParameters();
        if (((Hero *)g_hero_state)->b[0x40F] != 0) {
            skid_speed_cap = 0.09916667f - (math_fabs(((Hero *)g_hero_state)->f[0x1A8/4]) * 0.029178405f);
            if (skid_speed_cap < 0.0f) {
                skid_speed_cap = 0.0f;
            }
            if (skid_speed_cap < ((Hero *)g_hero_state)->f[0x1B0/4]) {
                ((Hero *)g_hero_state)->f[0x1B0/4] = skid_speed_cap;
            }
        }
        acceleration = accel_scale * 0.005f;
        deceleration = 0.0055555557f;
        if (((Hero *)g_hero_state)->b[0x40F] != 0) {
            skid_factor = 2.617994f - ((Hero *)g_hero_state)->f[0x1A8/4];
            if (skid_factor > 1.0f) {
                skid_factor = 1.0f;
            }
            if (skid_factor < 0.2f) {
                skid_factor = 0.2f;
            }
            deceleration = 0.004722222f;
            ((Hero *)g_hero_state)->f[0x1B0/4] = (f32) (((Hero *)g_hero_state)->f[0x1B0/4] * skid_factor);
        }
        abs_turn_angle_now = math_fabs(((Hero *)g_hero_state)->f[0x1A8/4]);
        if ((((Hero *)g_hero_state)->f[0x24B8/4] < 0.75f) && (abs_turn_angle_now > 0.6108653f)) {
            turn_slowdown = 1.0f - (abs_turn_angle_now * 0.4f);
            if (turn_slowdown < 0.0f) {
                turn_slowdown = 0.0f;
            }
            ((Hero *)g_hero_state)->f[0x1B0/4] = (f32) (((Hero *)g_hero_state)->f[0x1B0/4] * turn_slowdown);
        }
        hero_approach_speed(acceleration, deceleration);
        if ((((Hero *)g_hero_state)->b[0x40C] != 0) || (((Hero *)g_hero_state)->h[0x1454/2] != 0)) {
            if (((Hero *)g_hero_state)->b[0x22C3] == 0) {
                if (((Hero *)g_hero_state)->h[0x1454/2] != 0) {
                    hero_compute_push_direction(((Hero *)g_hero_state)->f[0x1458/4]);
                } else {
                    hero_compute_push_direction(((Hero *)g_hero_state)->f[0x1A0/4]);
                }
            } else if (((Hero *)g_hero_state)->h[0x1454/2] != 0) {
                hero_set_push_direction((s32) (((void*)g_hero_state) + 0x1440));
            } else {
                hero_set_push_direction((s32) (((void*)g_hero_state) + 0x190));
            }
        } else {
            hero_compute_push_direction(99999.0f);
        }
        ClipHeroVelocityAgainstWall(1);
        if (((Hero *)g_hero_state)->h[0x214/2] != 0) {
            hero_try_surface_push_response(5.0f, 0.2f, 0.35f);
        }
        if (((Hero *)g_hero_state)->h[0x34E/2] != 0) {
            hero_apply_mode_transform((s32) ((void*)g_hero_state) + 0xF0, (s32) ((void*)g_hero_state) + 0x130, 0.0069444445f);
            hero_cancel_velocity_into_wall();
            break;
        }
        hero_apply_mode_transform((s32) ((void*)g_hero_state) + 0xF0, (s32) ((void*)g_hero_state) + 0xF0, 0.015000001f);
        break;
    case 0x7B:                                      /* switch 1 */
        snd_update_slot_object(4, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0xD);
        hero_resolve_stick_direction(1.0f, 0);
        ((Hero *)g_hero_state)->f[0x1B0/4] = 0.19166668f;
        pad_clamp_stick_to_unit_range((s32)((TI128*)vec_a), (s32) (((void*)g_hero_state) + 0x9F0), 0.17f);
        steer_roll = (((Hero *)g_hero_state)->f[0x24B8/4] * 0.020362178f) * vec_a[0];
        if ((*(s32*)&g_hero_l16_block_flag) == 0) {
            if (((Hero *)g_hero_state)->i[0x1B8/4] < 0x3C) {
                steer_roll *= 0.1f;
                ((Hero *)g_hero_state)->f[0x1B0/4] = 0.5f;
            }
        }
        if (((Hero *)g_hero_state)->f[0x24B8/4] > 0.2f) {
            hero_rotate_matrix(0.0f, 0.0f, steer_roll);
        }
        hero_approach_speed(0.027777778f, 0.004166667f);
        hero_compute_push_direction(99999.0f);
        if ((*(s32*)&g_hero_l16_block_flag) != 0) {
            qcopy(vec_b, &((Hero *)g_hero_state)->q[0x2D0/16]);
            hero_apply_mode_transform_reversed((s32) ((TI128*)vec_b), (s32) ((TI128*)vec_b), 0.17f);
            vec_spring_to_target((s32) (((void*)g_hero_state) + 0x80), (s32) ((TI128*)vec_b), (s32) (((void*)g_hero_state) + 0xA00), 0.04f, 0.3f, 0.125f);
        } else {
            math_spring_float_to_goal((s32) (((void*)g_hero_state) + 0x88), (s32) (((void*)g_hero_state) + 0xA00), ((Hero *)g_hero_state)->f[0x318/4] + 0.17f, 0.04f, 0.3f, 0.125f);
        }
        FastVecScale((s32) ((TI128*)vec_b), (s32)(g_hero_state + 0x110), 3.0f);
        FastVecAdd((s32) ((TI128*)vec_b), (s32) ((TI128*)vec_b), (s32)(g_hero_state + 0xE0));
        hit_count = coll_process_hit(0.57f, (s32) ((TI128*)vec_b), 0, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0);
        if (hit_count != 0) {
            FastVecScale((s32) ((TI128*)vec_c), (s32)(g_hero_state + 0x110), 7.0f);
            for (hit_index = 0; hit_index < hit_count; hit_index++) {
                if (moby_is_in_special_class_range(((s32 *)g_blocker_moby_table)[hit_index]) != 0) {
                    part_queue_impact_effect(((s32 *)g_blocker_moby_table)[hit_index], (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0x10000, (s32) (((void*)g_hero_state) + 0x80), (s32) ((TI128*)vec_c), 1.0f);
                }
            }
        }
        cam_set_limits_first(0.017f, 0.3f);
        cam_set_limits_third(0.025f, 0.3f);
        cam_set_limits_fourth(0.03f, 0.27f);
        lean_angle = steer_roll * 27.0f;
        if (lean_angle > 1.7f) {
            lean_angle = 1.7f;
        } else if (lean_angle < -1.7f) {
            lean_angle = -1.7f;
        }
        half_lean = lean_angle * 0.5f;
        ((Hero *)g_hero_l16_state_alias)->f[0x60/4] = (f32) -lean_angle;
        ((Hero *)g_hero_l16_state_alias)->f[0x278/4] = half_lean;
        ((Hero *)g_hero_l16_state_alias)->f[0x1C8/4] = half_lean;
        break;
    case 0x27:                                      /* switch 1 */
    case 0x28:                                      /* switch 1 */
    case 0x29:                                      /* switch 1 */
    case 0x2A:                                      /* switch 1 */
    case 0x3E:                                      /* switch 1 */
        rail_state = ((Hero *)g_hero_state)->u[0x2294/4];
        if (((u32) (rail_state - 0x28) >= 2U) && (rail_state != 0x3E)) {
            snd_update_slot_object(0, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0);
        } else {
            voice_slot = ((Hero *)g_hero_state)->i[0x242C/4];
            if (voice_slot != -1) {
                voice_record = (voice_slot * 0x70) + (s32)g_sound_state;
                if (M2C_FIELD(voice_record, s32* , 0x88) == ((Hero *)g_hero_state)->ptr[0x2290/4]) {
                    if (M2C_FIELD(voice_record, u8* , 0x74) != 0) {
                        snd_stop_voice(voice_slot);
                    }
                }
            }
            ((Hero *)g_hero_state)->i[0x242C/4] = -1;
        }
        burst_state = ((Hero *)g_hero_state)->u[0x2294/4];
        if ((burst_state == 0x27) || (burst_state == 0x2A)) {
            qcopy(vec_a, &((Hero *)g_hero_state)->q[0x80/16]);
            spark_angle = FastAddRotations(((Hero *)g_hero_state)->f[0x64C/4], math_random_signed_float_range(0.0f, 0.52359885f));
            spark_speed = math_random_float_range(0.06666667f, 0.116666675f);
            vec_b[0] = math_fast_sin_or_cos_a(spark_angle) * spark_speed;
            spark_velocity_y = math_fast_sin_or_cos_b(spark_angle) * spark_speed;
            vec_b[2] = 0.0f;
            vec_b[1] = spark_velocity_y;
            vec_b[2] = math_random_float_range(0.050000004f, 0.083333336f);
            vec_b[3] = -0.008333334f;
            part_spawn_white_flash((s32)((TI128*)vec_a), (s32) ((TI128*)vec_b), 0, -1.0f);
        }
        held_item_id = ((Hero *)g_hero_state)->ptr[0x1248/4];
        can_lean_on_path = 0;
        item_poses_arm = (((LevelInfo *)g_item_l16_record_table)[g_item_slot_to_record[(s32)held_item_id]].x1C != 0);
        if ((s32)held_item_id == 0xD) {
            item_poses_arm = 0;
        }
        if (item_poses_arm != 0) {
            can_lean_on_path = ((Hero *)g_hero_state)->b[0x22BA] != 0;
        }
        rail_position = ((void*)g_hero_state) + 0x80;
        find_nearest_path_point(((Hero *)g_hero_state)->i[0x630/4], (s32) rail_position, (s32) (((void*)g_hero_state) + 0x5D0), (s32) (((void*)g_hero_state) + 0x634), (s32) (((void*)g_hero_state) + 0x638), ((Hero *)g_hero_state)->i[0x654/4], 999.0f, 2.0f, 2.5f);
        if (((Hero *)g_hero_state)->i[0x660/4] != 0) {
            find_nearest_path_point(((Hero *)g_hero_state)->i[0x664/4], (s32) rail_position, (s32) (((void*)g_hero_state) + 0x610), (s32) (((void*)g_hero_state) + 0x668), (s32) (((void*)g_hero_state) + 0x66C), ((Hero *)g_hero_state)->i[0x670/4], 999.0f, 2.0f, 2.5f);
        }
        off_rail = 0;
        if (((Hero *)g_hero_state)->f[0x31C/4] > 1.0699999f) {
            fall_state = ((Hero *)g_hero_state)->u[0x2294/4];
            if ((fall_state != 0x28) && (fall_state != 0x3E) && (((Hero *)g_hero_state)->i[0x660/4] == 0)) {
                off_rail = ((Hero *)g_hero_state)->i[0x1BC/4] >= 0x1F;
            }
        }
        if (off_rail != 0) {
            ((Hero *)g_hero_state)->i[0x6C8/4] = (s32) (((Hero *)g_hero_state)->i[0x6C8/4] + 1);
        } else {
            ((Hero *)g_hero_state)->i[0x6C8/4] = 0;
        }
        fall_frames = ((Hero *)g_hero_state)->i[0x640/4];
        if (((fall_frames != 0) && ((((Hero *)g_hero_state)->i[0x640/4] = fall_frames + 1) != 0)) || (off_rail != 0)) {
            qcopy(&((Hero *)g_hero_state)->q[0xF0/16], &((Hero *)g_hero_state)->q[0x120/16]);
            hero_base = ((void*)(g_hero_state + 0xF0)) - 0xF0;
            if ((u32) (M2C_FIELD(hero_base, s32* , 0x2294) - 0x28) < 2U) {
                ApplyHeroGravityAndJumpMotion();
            } else {
                M2C_FIELD(hero_base, f32* , 0xF8) = (f32) (M2C_FIELD(hero_base, f32* , 0xF8) - 0.0061111115f);
            }
        } else {
            path_direction = (f32) ((Hero *)g_hero_state)->i[0x648/4];
            travel_distance = ((Hero *)g_hero_state)->f[0x644/4] * path_direction;
            if (((Hero *)g_hero_state)->u[0x2294/4] == 0x3E) {
                travel_distance = ((Hero *)g_hero_state)->f[0x69C/4] * path_direction;
            }
            Spline_AdvanceByDistance(((Hero *)g_hero_state)->i[0x630/4], (s32)((TI128*)vec_a), (s32) (((void*)g_hero_state) + 0x634), (s32) (((void*)g_hero_state) + 0x638), ((Hero *)g_hero_state)->i[0x654/4], travel_distance);
            if (((Hero *)g_hero_state)->i[0x660/4] != 0) {
                Spline_AdvanceByDistance(((Hero *)g_hero_state)->i[0x664/4], (s32) ((TI128*)vec_b), (s32) (((void*)g_hero_state) + 0x668), (s32) (((void*)g_hero_state) + 0x66C), ((Hero *)g_hero_state)->i[0x670/4], travel_distance);
            }
            if (((Hero *)g_hero_state)->i[0x1BC/4] >= 0x5B) {
                lookahead_distance = ((Hero *)g_hero_state)->f[0x170/4] * 30.0f;
                qcopy(vec_c, &((Hero *)g_hero_state)->q[0x80/16]);
                probe_path_index = ((Hero *)g_hero_state)->i[0x634/4];
                probe_path_offset = ((Hero *)g_hero_state)->f[0x638/4];
                probe_result = Spline_AdvanceByDistance(((Hero *)g_hero_state)->i[0x630/4], (s32) ((TI128*)vec_c), (s32) &probe_path_index, (s32) &probe_path_offset, ((Hero *)g_hero_state)->i[0x654/4], lookahead_distance);
                qcopy(vec_d, &((Hero *)g_hero_state)->q[0x80/16]);
                probe_path_index = ((Hero *)g_hero_state)->i[0x634/4];
                probe_path_offset = ((Hero *)g_hero_state)->f[0x638/4];
                if ((((probe_result | Spline_AdvanceByDistance(((Hero *)g_hero_state)->i[0x630/4], (s32) ((TI128*)vec_d), (s32) &probe_path_index, (s32) &probe_path_offset, ((Hero *)g_hero_state)->i[0x654/4], lookahead_distance + 0.1f)) == 0) || (((Hero *)g_hero_state)->i[0x654/4] != 0)) && (((Hero *)g_hero_state)->u[0x2294/4] == 0x27)) {
                    bank_angle = fast_subtract_rotations(((Hero *)g_hero_state)->f[0x64C/4], mat_fast_helper_a(vec_d[0] - vec_c[0], vec_d[1] - vec_c[1])) * 0.47f;
                    if (bank_angle > 0.78539824f) {
                        bank_angle = 0.78539824f;
                    }
                    if (bank_angle < -0.78539824f) {
                        bank_angle = -0.78539824f;
                    }
                    cam_set_limits_first(0.03f, 0.2f);
                    if (((Hero *)g_hero_state)->i[0x65C/4] != 0) {
                        (*(f32*)&g_hero_signed_value) = -bank_angle;
                    } else {
                        (*(f32*)&g_hero_signed_value) = bank_angle;
                    }
                }
            }
            pose_state = ((Hero *)g_hero_state)->u[0x2294/4];
            if ((pose_state != 0x28) && (pose_state != 0x3E) && (pose_state != 0x29)) {
                (*(f32*)&g_hero_l16_speed_value) = mat_fast_helper_a(vec_length_xy((s32) (((void*)g_hero_state) + 0x110)), ((Hero *)g_hero_state)->f[0x118/4]);
            }
            if (item_poses_arm != 0) {
                camera_blend = 0.3f;
                cam_set_limits_fourth(0.017f, camera_blend);
                cam_set_limits_second(0.027f, camera_blend);
                cam_set_limits_third(0.027f, camera_blend);
                aim_target = ((Hero *)g_hero_state)->i[0x6A8/4];
                if (aim_target != 0) {
                    FastVecSub((s32) ((TI128*)vec_c), aim_target + 0x10, (s32) (((void*)g_hero_state) + 0x80));
                    matrix_mul_vec3((s32) ((TI128*)vec_c), (s32) ((TI128*)vec_c), (s32) (((void*)g_hero_state) + 0x40));
                    aim_yaw = mat_fast_helper_a(vec_c[0], vec_c[1]);
                    if (M2C_FIELD(((Hero *)g_hero_state)->ptr[0x2290/4], u8* , 0x42) == 0x31) {
                        aim_yaw = fast_subtract_rotations(aim_yaw, 1.5707965f);
                        arm_yaw_scale = 0.2f;
                    } else {
                        aim_yaw = fast_subtract_rotations(aim_yaw, -1.5707965f);
                        arm_yaw_scale = 0.5f;
                    }
                    ((Hero *)g_hero_l16_state_alias)->f[0x1C8/4] = (f32) (aim_yaw * arm_yaw_scale);
                    ((Hero *)g_hero_l16_state_alias)->f[0x278/4] = (f32) (aim_yaw * camera_blend);
                } else {
                    hero_anim_id = M2C_FIELD(((Hero *)g_hero_state)->ptr[0x2290/4], u8* , 0x43);
                    if (hero_anim_id == 0x31) {
                        lean_scale = 0.58823526f;
                        first_arm_angle = FastAddRotations(-0.8203048f, ((Hero *)g_hero_state)->f[0x6A0/4]);
                        base_arm_angle = 0.73303837f;
                        ((Hero *)g_hero_l16_state_alias)->f[0x278/4] = first_arm_angle;
                        ((Hero *)g_hero_l16_state_alias)->f[0x118/4] = FastAddRotations(base_arm_angle, ((Hero *)g_hero_state)->f[0x6A0/4] * lean_scale);
                        ((Hero *)g_hero_l16_state_alias)->f[0x1C8/4] = FastAddRotations(base_arm_angle, ((Hero *)g_hero_state)->f[0x6A0/4] * lean_scale);
                    } else if (hero_anim_id == 0x48) {
                        lean_scale = 0.5f;
                        first_arm_angle = FastAddRotations(0.13962635f, ((Hero *)g_hero_state)->f[0x6A0/4]);
                        base_arm_angle = -0.06981318f;
                        ((Hero *)g_hero_l16_state_alias)->f[0x278/4] = first_arm_angle;
                        ((Hero *)g_hero_l16_state_alias)->f[0x118/4] = FastAddRotations(base_arm_angle, ((Hero *)g_hero_state)->f[0x6A0/4] * lean_scale);
                        ((Hero *)g_hero_l16_state_alias)->f[0x1C8/4] = FastAddRotations(base_arm_angle, ((Hero *)g_hero_state)->f[0x6A0/4] * lean_scale);
                    } else if (hero_anim_id == 0x47) {
                        lean_scale = 0.58823526f;
                        first_arm_angle = FastAddRotations(-0.8203048f, ((Hero *)g_hero_state)->f[0x6A0/4]);
                        base_arm_angle = 0.73303837f;
                        ((Hero *)g_hero_l16_state_alias)->f[0x278/4] = first_arm_angle;
                        ((Hero *)g_hero_l16_state_alias)->f[0x118/4] = FastAddRotations(base_arm_angle, ((Hero *)g_hero_state)->f[0x6A0/4] * lean_scale);
                        ((Hero *)g_hero_l16_state_alias)->f[0x1C8/4] = FastAddRotations(base_arm_angle, ((Hero *)g_hero_state)->f[0x6A0/4] * lean_scale);
                    }
                }
            }
            next_node = path_advance_index(((Hero *)g_hero_state)->i[0x630/4], ((Hero *)g_hero_state)->i[0x634/4], ((Hero *)g_hero_state)->i[0x648/4], ((Hero *)g_hero_state)->i[0x654/4]);
            FastVecSub((s32) ((TI128*)vec_c), (s32) &((TI128 *)((Hero *)g_hero_state)->ptr[0x630/4])[next_node + 1], (s32)((TI128*)vec_a));
            if (FastVecLength((s32) ((TI128*)vec_c)) < 0.001f) {
                if (((Hero *)g_hero_state)->i[0x634/4] == next_node) {
                    ((Hero *)g_hero_state)->i[0x640/4] = 1;
                } else {
                    goto block_807;
                }
            } else {
                ((Hero *)g_hero_state)->f[0x64C/4] = mat_fast_helper_a(vec_c[0], vec_c[1]);
                ((Hero *)g_hero_state)->f[0x650/4] = mat_fast_helper_a(vec_length_xy((s32) ((TI128*)vec_c)), M2C_BITWISE(f32, vec_c[2]));
block_807:
                ((Hero *)g_hero_state)->f[0x1A0/4] = FastAddRotations(((Hero *)g_hero_state)->f[0x64C/4], ((Hero *)g_hero_state)->f[0x658/4]);
                hero_steer_heading(0, 0.015f, 0.15f, 0.10471977f);
                steer_state = ((Hero *)g_hero_state)->u[0x2294/4];
                if ((((u32) (steer_state - 0x28) < 2U) && (((Hero *)g_hero_state)->b[0x49C] == 0)) || (steer_state == 0x3E)) {
                    if (((Hero *)g_hero_state)->i[0x694/4] != 0) {
                        switch_heading = mat_fast_helper_a(((Hero *)g_hero_state)->f[0x620/4] - ((Hero *)g_hero_state)->f[0x80/4], ((Hero *)g_hero_state)->f[0x624/4] - ((Hero *)g_hero_state)->f[0x84/4]);
                        if (FastDiffRots(((Hero *)g_hero_state)->f[0x98/4], switch_heading) < 1.5707965f) {
                            ((Hero *)g_hero_state)->f[0x1A0/4] = switch_heading;
                            hero_steer_heading(0, 0.04f, 0.2f, 0.10471977f);
                        }
                    }
                    if ((((Hero *)g_hero_state)->i[0x660/4] != 0) && (((Hero *)g_hero_state)->i[0x678/4] < 0x31)) {
                        FastVecSub((s32) ((TI128*)vec_c), (s32)((TI128*)vec_a), (s32) ((TI128*)vec_b));
                        blend_frames = ((Hero *)g_hero_state)->i[0x678/4] + 1;
                        ((Hero *)g_hero_state)->i[0x678/4] = blend_frames;
                        FastVecScale((s32) ((TI128*)vec_c), (s32) ((TI128*)vec_c), (f32) blend_frames * 0.020833334f);
                        previous_blend = (f32) (((Hero *)g_hero_state)->i[0x678/4] - 1) * 0.020833334f;
                        FastVecSub((s32) ((TI128*)vec_d), (s32)((TI128*)vec_a), (s32) ((TI128*)vec_b));
                        FastVecScale((s32) ((TI128*)vec_d), (s32) ((TI128*)vec_d), previous_blend);
                        ((Hero *)g_hero_state)->f[0x88/4] = (f32) (((Hero *)g_hero_state)->f[0x88/4] + (M2C_BITWISE(f32, vec_c[2]) - vec_d[2]));
                        FastVecAdd((s32) ((TI128*)vec_d), (s32) ((TI128*)vec_b), (s32) ((TI128*)vec_c));
                        FastVecSub((s32) ((TI128*)vec_c), (s32) ((TI128*)vec_d), (s32) (((void*)g_hero_state) + 0x80));
                        ((Hero *)g_hero_state)->f[0xF0/4] = vec_c[0];
                        ((Hero *)g_hero_state)->f[0xF4/4] = vec_c[1];
                        FastVecSub((s32) ((TI128*)vec_c), (s32)((TI128*)vec_a), (s32) (((void*)g_hero_state) + 0x5D0));
                        path_height = ((Hero *)g_hero_state)->f[0x5D8/4];
                        new_height = ((Hero *)g_hero_state)->f[0x88/4] + M2C_BITWISE(f32, vec_c[2]);
                        ((Hero *)g_hero_state)->f[0x88/4] = new_height;
                        if (new_height < path_height) {
                            if (((Hero *)g_hero_state)->i[0x678/4] < 0x31) {
                                if (new_height < path_height) {
                                    ((Hero *)g_hero_state)->f[0x88/4] = path_height;
                                }
                            }
                        }
                    } else {
                        FastVecSub((s32) ((TI128*)vec_c), (s32)((TI128*)vec_a), (s32)(g_hero_state + 0x5D0));
                        ((Hero *)g_hero_state)->f[0xF0/4] = vec_c[0];
                        ((Hero *)g_hero_state)->f[0xF4/4] = vec_c[1];
                        ((Hero *)g_hero_state)->f[0x88/4] = (f32) (((Hero *)g_hero_state)->f[0x88/4] + M2C_BITWISE(f32, vec_c[2]));
                        FastVecSub((s32) ((TI128*)vec_d), (s32)(g_hero_state + 0x5D0), (s32)(g_hero_state + 0x80));
                        vec_d[2] = 0.0f;
                        if (FastVecLength((s32) ((TI128*)vec_d)) > 0.016666668f) {
                            vec_scale_to_length((s32) ((TI128*)vec_d), (s32) ((TI128*)vec_d), 0.016666668f);
                        }
                        ((Hero *)g_hero_state)->f[0x80/4] = (f32) (((Hero *)g_hero_state)->f[0x80/4] + vec_d[0]);
                        ((Hero *)g_hero_state)->f[0x84/4] = (f32) (((Hero *)g_hero_state)->f[0x84/4] + vec_d[1]);
                    }
                    if (((Hero *)g_hero_state)->u[0x2294/4] == 0x3E) {
                        ((Hero *)g_hero_state)->f[0xF8/4] = (f32) (((Hero *)g_hero_state)->f[0xF8/4] - 0.006388889f);
                    } else {
                        ApplyHeroGravityAndJumpMotion();
                    }
                } else {
                    ((Hero *)g_hero_state)->i[0x660/4] = 0;
                    lean_input = 0.0f;
                    if ((((Hero *)g_hero_state)->f[0x24B8/4] > 0.2f) && (can_lean_on_path != 0)) {
                        hero_resolve_stick_direction(1.0f, 0);
                        lean_input = fast_subtract_rotations(((Hero *)g_hero_state)->f[0x1A0/4], ((Hero *)g_hero_state)->f[0x64C/4]);
                        if (lean_input > 0.78539824f) {
                            lean_input = 0.78539824f;
                        } else if (lean_input < -0.78539824f) {
                            lean_input = -0.78539824f;
                        }
                    }
                    math_approach_with_velocity((s32)(g_hero_state + 0x6A0), lean_input, (s32)(g_hero_state + 0x6A4), 0.015f, 0.3f, 0.0f, 0);
                    ApproachValue((s32)(g_hero_state + 0x680), 0.20000002f, 0.004166667f);
                    lead_path_index = ((Hero *)g_hero_state)->i[0x634/4];
                    lead_path_offset = ((Hero *)g_hero_state)->f[0x638/4];
                    qcopy(vec_c, &((Hero *)g_hero_state)->q[0x80/16]);
                    Spline_AdvanceByDistance(((Hero *)g_hero_state)->i[0x630/4], (s32) ((TI128*)vec_c), (s32) &lead_path_index, (s32) &lead_path_offset, ((Hero *)g_hero_state)->i[0x654/4], 0.3f);
                    slope_angle = mat_fast_helper_a(vec_distance_xy((s32)(g_hero_state + 0x5D0), (s32) ((TI128*)vec_c)), M2C_BITWISE(f32, vec_c[2]) - ((Hero *)g_hero_state)->f[0x5D8/4]);
                    if (slope_angle > 0.0f) {
                        slope_boost = slope_angle * -0.07957746f;
                        if (slope_angle > 0.26179942f) {
                            ((Hero *)g_hero_state)->i[0x67C/4] = 0;
                        } else if ((slope_angle < 0.13962635f) && (((Hero *)g_hero_state)->i[0x67C/4] == 0)) {
                            ((Hero *)g_hero_state)->i[0x67C/4] = -1;
                        }
                    } else {
                        slope_boost = -slope_angle * 0.38197184f;
                        if (slope_angle < -0.19198623f) {
                            ((Hero *)g_hero_state)->i[0x67C/4] = 1;
                        } else if ((slope_angle > -0.122173056f) && (((Hero *)g_hero_state)->i[0x67C/4] == 1)) {
                            ((Hero *)g_hero_state)->i[0x67C/4] = -1;
                        }
                    }
                    if (((Hero *)g_hero_state)->f[0x674/4] < slope_boost) {
                        ApproachValue((s32) (((void*)g_hero_state) + 0x674), slope_boost, 0.0022222223f);
                    } else {
                        ApproachValue((s32) (((void*)g_hero_state) + 0x674), slope_boost, 0.00055555557f);
                    }
                    if (((Hero *)g_hero_state)->f[0x674/4] > 0.20000002f) {
                        ((Hero *)g_hero_state)->f[0x674/4] = 0.20000002f;
                    }
                    if (((Hero *)g_hero_state)->f[0x674/4] < -0.041666668f) {
                        ((Hero *)g_hero_state)->f[0x674/4] = -0.041666668f;
                    }
                    path_speed = ((Hero *)g_hero_state)->f[0x680/4] + ((Hero *)g_hero_state)->f[0x674/4];
                    ((Hero *)g_hero_state)->f[0x644/4] = path_speed;
                    if (path_speed < 0.0f) {
                        ((Hero *)g_hero_state)->f[0x644/4] = 0.0f;
                    }
                    rail_point = ((void*)g_hero_state) + 0x5D0;
                    FastVecSub((s32) (((void*)g_hero_state) + 0xF0), (s32)((TI128*)vec_a), (s32) rail_point);
                    swing_position = ((void*)g_hero_state) + 0x80;
                    FastVecSub((s32) ((TI128*)vec_c), (s32) rail_point, (s32) swing_position);
                    negated_path_gap = -FastVecLength((s32) ((TI128*)vec_c));
                    math_spring_float_to_goal((s32) &negated_path_gap, (s32) (((void*)g_hero_state) + 0x6AC), 0.0f, 0.03f, 0.3f, 0.116666675f);
                    rope_gap = FastVecLength((s32) ((TI128*)vec_c));
                    if (rope_gap < ((Hero *)g_hero_state)->f[0x6AC/4]) {
                        ((Hero *)g_hero_state)->f[0x6AC/4] = rope_gap;
                    }
                    max_rope_gap = ((Hero *)g_hero_state)->f[0x6AC/4];
                    if (max_rope_gap < rope_gap) {
                        vec_scale_to_length((s32) ((TI128*)vec_c), (s32) ((TI128*)vec_c), max_rope_gap);
                    }
                    FastVecAdd((s32) swing_position, (s32) swing_position, (s32) ((TI128*)vec_c));
                    hero_height = ((Hero *)g_hero_state)->f[0x88/4];
                    path_floor_height = ((Hero *)g_hero_state)->f[0x5D8/4];
                    if (hero_height < path_floor_height) {
                        if (((Hero *)g_hero_state)->f[0x31C/4] < 1.0f) {
                            if (hero_height < path_floor_height) {
                                ((Hero *)g_hero_state)->f[0x88/4] = path_floor_height;
                            }
                        }
                    }
                }
                if (((Hero *)g_hero_state)->u[0x2294/4] == 0x2A) {
                    if (((Hero *)g_hero_state)->i[0x1B8/4] < 0x14) {
                        knock_angle = FastAddRotations(((Hero *)g_hero_state)->f[0x64C/4], math_random_signed_float_range(0.3490659f, 0.6108653f));
                        vec_f[0] = math_fast_sin_or_cos_a(knock_angle);
                        vec_f[1] = math_fast_sin_or_cos_b(knock_angle);
                        vec_f[2] = 0.0f;
                        make_hit_descriptor((s32) ((TI128*)vec_c), (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0x10000, 1.0f, (s32) &vec_f[0]);
                        qcopy(vec_g, &((Hero *)g_hero_state)->q[0x80/16]);
                        vec_g[2] += 0.6f;
                        coll_process_hit(1.0f, (s32) ((TI128*)vec_g), 0x10, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], (s32) ((TI128*)vec_c));
                    }
                }
            }
        }
        break;
    case 0x17:                                      /* switch 1 */
    case 0x18:                                      /* switch 1 */
        FastVecSub((s32)(g_hero_state + 0x190), (s32)(g_hero_state + 0x560), (s32)(g_hero_state + 0x550));
        ((Hero *)g_hero_state)->f[0x1A0/4] = mat_fast_helper_a(((Hero *)g_hero_state)->f[0x190/4], ((Hero *)g_hero_state)->f[0x194/4]);
        hero_steer_heading(0, 0.04f, 0.2f, 0.10471977f);
        if (((Hero *)g_hero_state)->b[0x22C3] != 2) {
            StepAngleTowardTarget((s32)(g_hero_state + 0x94), 0, 0.0f, 0.078539826f);
        }
        FastVecSub((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0x550), (s32)(g_hero_state + 0x80));
        vec_clamp_length((s32)(g_hero_state + 0xF0), 0.06666667f);
        ApproachValue((s32)(g_hero_state + 0x580), ((Hero *)g_hero_state)->f[0x88/4], 0.050000004f);
        break;
    case 0x19:                                      /* switch 1 */
    case 0x1A:                                      /* switch 1 */
        FastVecSub((s32)(g_hero_state + 0x190), (s32)(g_hero_state + 0x560), (s32)(g_hero_state + 0x550));
        ((Hero *)g_hero_state)->f[0x1A0/4] = mat_fast_helper_a(((Hero *)g_hero_state)->f[0x190/4], ((Hero *)g_hero_state)->f[0x194/4]);
        hero_steer_heading(0, 0.02f, 0.2f, 0.078539826f);
        FastVecSub((s32) ((TI128*)vec_g), (s32)(g_hero_state + 0x560), (s32)(g_hero_state + 0x550));
        vec_clear_128((s32)(g_hero_state + 0xF0));
        if (((Hero *)g_hero_state)->u[0x2294/4] == 0x19) {
            FastVecCross((s32) &vec_e[0], (s32)(g_hero_state + 0x2C0), (s32) ((TI128*)vec_g));
        } else {
            FastVecCross((s32) &vec_e[0], (s32) ((TI128*)vec_g), (s32)(g_hero_state + 0x2C0));
        }
        vec_scale_to_length((s32) &vec_e[0], (s32) &vec_e[0], 0.2f);
        FastVecAdd((s32) &vec_f[0], (s32)(g_hero_state + 0x80), (s32) &vec_e[0]);
        if ((ProbeLedgeGrab((s32)(g_hero_state + 0x80), (s32)(g_hero_state + 0x90), 0) != 0) && (ProbeLedgeGrab((s32) &vec_f[0], (s32)(g_hero_state + 0x90), (s32)((TI128*)vec_a)) != 0)) {
            FastVecSub((s32)(g_hero_state + 0xF0), (s32)((TI128*)vec_a), (s32)(g_hero_state + 0x80));
            table_offset = FloatToInt(((Hero *)g_hero_state)->f[0xC38/4]) * 4;
            table_base = (s32)g_hero_l16_state_data;
            vec_scale_to_length((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), *(f32*)(table_offset + table_base) * 0.5f);
        }
        break;
    case 0x76:                                      /* switch 1 */
        ((Hero *)g_hero_state)->f[0x1A0/4] = ((Hero *)g_hero_state)->f[0x32C/4];
        ((Hero *)g_hero_state)->f[0x1B0/4] = 0.09166667f;
        hero_approach_velocity(0.0069444445f);
        hero_apply_mode_transform((s32) (((void*)g_hero_state) + 0xF0), (s32) ((void*)g_hero_state) + 0x130, 0.005f);
        break;
    case 0x6:                                       /* switch 1 */
    case 0x2C:                                      /* switch 1 */
        if (((Hero *)g_hero_state)->u[0x2294/4] == 0x2C) {
            pitch_goal = 0.0f;
            if (((Hero *)g_hero_state)->f[0x31C/4] > 4.0f) {
                pitch_goal = 0.43633235f;
            }
            qcopy(vec_a, &((Hero *)g_hero_state)->q[0x90/16]);
            math_approach_with_velocity((s32) &vec_a[1], pitch_goal, (s32) (((void*)g_hero_state) + 0xA4), 0.02f, 0.3f, 0.043633237f, 0);
            math_approach_with_velocity((s32)((TI128*)vec_a), 0.0f, (s32) (((void*)g_hero_state) + 0xA0), 0.02f, 0.3f, 0.043633237f, 0);
            hero_start_pose_offset(((Hero *)g_hero_state)->f[0xA0/4], ((Hero *)g_hero_state)->f[0xA4/4], 0.0f);
            if (((Hero *)g_hero_state)->f[0x31C/4] > 1.0f) {
                ((Hero *)g_hero_state)->i[0x2298/4] = 1;
            }
        }
        hero_refresh_speed_from_timer();
        if (((Hero *)g_hero_state)->h[0x1E0/2] == 0) {
            UpdateHeroVelocityForStateWithYawSpring();
        }
        air_velocity = ((void*)g_hero_state) + 0xF0;
        hero_apply_mode_pose_offsets();
        hero_build_move_impulse(0.7f, 0.0f);
        hero_apply_mode_transform((s32) air_velocity, (s32) air_velocity, ((Hero *)g_hero_state)->f[0xA80/4]);
        if (cam_get_view_space_height((s32) air_velocity) < -0.8333334f) {
            cam_set_view_space_height((s32) air_velocity, (s32) air_velocity, -0.8333334f);
        }
        break;
    case 0x74:                                      /* switch 1 */
        ((Hero *)g_hero_state)->c[0x22BC] = 1;
        coast_velocity = ((void*)g_hero_state) + 0xF0;
        ApproachValue((s32) (((void*)g_hero_state) + 0xA88), ((Hero *)g_hero_state)->f[0xA90/4], 0.0024240687f);
        ApproachValue((s32) (((void*)g_hero_state) + 0xA8C), ((Hero *)g_hero_state)->f[0xA94/4], 0.0024240687f);
        hero_start_pose_offset(((Hero *)g_hero_state)->f[0xA88/4], ((Hero *)g_hero_state)->f[0xA8C/4], 0.0f);
        func_L00_002EE4D8((s32) coast_velocity, (s32) coast_velocity, vec_length_xy((s32) coast_velocity) * 0.9f);
        hero_apply_mode_transform((s32) coast_velocity, (s32) coast_velocity, ((Hero *)g_hero_state)->f[0xA80/4]);
        if (cam_get_view_space_height((s32) coast_velocity) < -0.8333334f) {
            cam_set_view_space_height((s32) coast_velocity, (s32) coast_velocity, -0.8333334f);
        }
        break;
    case 0x82:                                      /* switch 1 */
        snd_update_slot_object(4, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0xD);
        gauge_angle = (f32) math_lerp_int(0x2D0, 0xB4, ((Hero *)g_hero_state)->f[0x5B0/4] * 0.02f) * 0.00029088825f;
        gauge_popup_show(2, math_update_angle_and_blend((s32) (((void*)g_hero_state) + 0x5A0), 0x60FFFFFF, 0x40FFC0A0, gauge_angle), 0, 1.0f - (((Hero *)g_hero_state)->f[0x5B0/4] * 0.02f));
        button_held = (s32) ((Hero *)g_pad_state)->d[0x1A0/8] & 0x40;
        if (((Hero *)g_hero_state)->f[0x5B0/4] == 0.0f) {
            button_held = 0;
        }
        if (button_held != 0) {
            ApproachValue((s32) (((void*)g_hero_state) + 0x5B0), 0.0f, 0.1f);
            hover_velocity = ((void*)g_hero_state) + 0xF0;
            cam_offset_point_in_view_space((s32) hover_velocity, (s32) hover_velocity, 0.025f);
        } else {
            ApproachValue((s32) (((void*)g_hero_state) + 0x5B0), 0.0f, 0.02f);
        }
        if (((Hero *)g_pad_state)->i[0x1A4/4] & 0x40) {
            ApproachValue((s32)(g_hero_state + 0x5B0), 0.0f, 0.5f);
        }
        hero_apply_mode_transform((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), 0.0075000003f);
        if (cam_get_view_space_height((s32)(g_hero_state + 0xF0)) > 0.10000001f) {
            cam_set_view_space_height((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), 0.10000001f);
        }
        if (cam_get_view_space_height((s32)(g_hero_state + 0xF0)) < -0.20000002f) {
            cam_set_view_space_height((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), -0.20000002f);
        }
        vertical_velocity = cam_get_view_space_height((s32)(g_hero_state + 0xF0));
        if ((((Hero *)g_hero_state)->f[0x5B0/4] > 25.0f) && (((Hero *)g_hero_state)->h[0x5BE/2] < 0x5A) && (vertical_velocity < 0.0f) && (hover_clearance = ((Hero *)g_hero_state)->f[0x31C/4], (hover_clearance < 1.2f))) {
            hover_damping = (hover_clearance - 0.25f) * 1.0526315f;
            ((Hero *)g_hero_state)->h[0x5BE/2] = (s16) ((u16) ((Hero *)g_hero_state)->h[0x5BE/2] + 1);
            if (hover_damping < 0.0f) {
                hover_damping = 0.0f;
            }
            cam_set_view_space_height((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), vertical_velocity * hover_damping);
            if (((Hero *)g_hero_state)->f[0x31C/4] < 0.25f) {
                math_spring_float_to_goal((s32)(g_hero_state + 0x88), (s32)(g_hero_state + 0x5B4), ((Hero *)g_hero_state)->f[0x318/4] + 0.25f, 0.027f, 0.3f, 0.083333336f);
            }
        } else if (vertical_velocity > 0.0f) {
            ((Hero *)g_hero_state)->h[0x5BE/2] = 0;
        }
        (*(f32*)&g_hero_l16_view_height) = cam_get_view_space_height((s32)(g_hero_state + 0xF0));
        hero_apply_mode_pose_offsets();
        hero_resolve_stick_direction(((Hero *)g_hero_state)->f[0x24B8/4] * 0.20000002f, 0);
        if (((Hero *)g_hero_state)->f[0x24B8/4] < 0.2f) {
            ((Hero *)g_hero_state)->f[0x1A0/4] = (f32) ((Hero *)g_hero_state)->f[0x98/4];
        }
        hero_steer_heading(0, 0.027f, 0.3f, ((Hero *)g_hero_state)->f[0x24B8/4] * 0.087266475f);
        drift_accel = 0.0013888889f;
        if (((Hero *)g_hero_state)->f[0x24B8/4] < 0.2f) {
            drift_accel = 0.00055555557f;
        }
        hero_approach_velocity(drift_accel);
        break;
    case 0x8:                                       /* switch 1 */
        if (hero_slot_item_id(3) == 2) {
            other_voice_slot = ((Hero *)g_hero_state)->i[0x243C/4];
            if (other_voice_slot != -1) {
                other_voice_record = (other_voice_slot * 0x70) + (s32)g_sound_state;
                if ((M2C_FIELD(other_voice_record, s32* , 0x88) == ((Hero *)g_hero_state)->ptr[0x2290/4]) && (M2C_FIELD(other_voice_record, u8* , 0x74) != 0)) {
                    snd_stop_voice(other_voice_slot);
                }
            }
            ((Hero *)g_hero_state)->i[0x243C/4] = -1;
            snd_update_slot_object(3, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 2);
        } else {
            loop_voice_slot = ((Hero *)g_hero_state)->i[0x2438/4];
            if (loop_voice_slot != -1) {
                loop_voice_record = (loop_voice_slot * 0x70) + (s32)g_sound_state;
                if ((M2C_FIELD(loop_voice_record, s32* , 0x88) == ((Hero *)g_hero_state)->ptr[0x2290/4]) && (M2C_FIELD(loop_voice_record, u8* , 0x74) != 0)) {
                    snd_stop_voice(loop_voice_slot);
                }
            }
            ((Hero *)g_hero_state)->i[0x2438/4] = -1;
            snd_update_slot_object(4, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0xD);
        }
        glide_speed = 0.050000004f;
        if (((Hero *)g_hero_state)->i[0x1338/4] == 3) {
            glide_speed = 0.083333336f;
        }
        sink_scale = 0.72f;
        sink_scale_override = ((Hero *)g_hero_state)->f[0x24C8/4];
        if (((Hero *)g_hero_state)->b[0x24EF] != 0) {
            glide_speed = 0.12833333f;
            sink_scale = 0.98640007f;
        }
        if (sink_scale_override != 0.0f) {
            sink_scale = sink_scale_override;
        }
        glide_velocity = ((void*)g_hero_state) + 0xF0;
        glide_vertical_speed = cam_get_view_space_height((s32) glide_velocity);
        hero_resolve_stick_direction(glide_speed, 0);
        hero_steer_heading(0, 0.025f, 0.3f, 0.20943955f);
        hero_approach_speed(0.004166667f, 0.0019444445f);
        hero_compute_push_direction(99999.0f);
        hero_apply_mode_pose_offsets();
        cam_project_vector_onto_view_plane((s32) glide_velocity, (s32) glide_velocity);
        math_spring_float_to_goal((s32) &glide_vertical_speed, (s32) (((void*)g_hero_state) + 0xA98), -glide_speed * sink_scale, 0.025f, 0.3f, 0.28333336f);
        hero_apply_mode_transform((s32) glide_velocity, (s32) glide_velocity, -glide_vertical_speed);
        glide_height = ((Hero *)g_hero_state)->f[0x88/4];
        if (glide_height < ((Hero *)g_hero_state)->f[0x490/4]) {
            ApproachValue((s32) (((void*)g_hero_state) + 0x490), glide_height, 0.06666667f);
        }
        ProbeHeroAirborneWallContact();
        break;
    case 0x7:                                       /* switch 1 */
    case 0x9:                                       /* switch 1 */
    case 0xA:                                       /* switch 1 */
    case 0xB:                                       /* switch 1 */
    case 0xC:                                       /* switch 1 */
    case 0xD:                                       /* switch 1 */
    case 0xE:                                       /* switch 1 */
    case 0xF:                                       /* switch 1 */
    case 0x10:                                      /* switch 1 */
    case 0x11:                                      /* switch 1 */
    case 0x12:                                      /* switch 1 */
    case 0x1B:                                      /* switch 1 */
    case 0x38:                                      /* switch 1 */
    case 0x45:                                      /* switch 1 */
    case 0x48:                                      /* switch 1 */
    case 0x5B:                                      /* switch 1 */
    case 0x66:                                      /* switch 1 */
    case 0x6E:                                      /* switch 1 */
    case 0x81:                                      /* switch 1 */
    case 0x89:                                      /* switch 1 */
    case 0x92:                                      /* switch 1 */
        if ((((Hero *)g_hero_state)->u[0x2294/4] == 0x1B) && (((Hero *)g_hero_state)->h[0x24FC/2] == 0) && (((Hero *)g_hero_state)->i[0x1338/4] == 3)) {
            if (math_is_below_plane_within_depth(10.0f) != 0) {
                hero_play_sound(4, 0);
            }
        }
        if ((((Hero *)g_hero_state)->h[0x528/2] != 0) && (((Hero *)g_hero_state)->b[0x1492] != 0)) {
            ((Hero *)g_hero_state)->f[0x1B0/4] = (f32) ((Hero *)g_hero_state)->f[0x1B4/4];
        } else {
            if (((Hero *)g_hero_state)->b[0x49C] != 0) {
                hero_resolve_stick_direction(0.09916667f, 0);
            }
            hero_resolve_stick_direction(((Hero *)g_hero_state)->f[0x4A4/4], 0);
        }
        launch_frame = ((Hero *)g_hero_state)->h[0x4AC/2];
        jump_frames = ((Hero *)g_hero_state)->i[0x1B8/4];
        if (jump_frames == launch_frame) {
            qcopy(&((Hero *)g_hero_state)->q[0x460/16], &((Hero *)g_hero_state)->q[0x80/16]);
        }
        if ((((Hero *)g_hero_state)->b[0x49C] != 0) || ((jump_frames < launch_frame) && (jump_state = ((Hero *)g_hero_state)->u[0x2294/4], (jump_state != 0xB)) && (jump_state != 0x10) && (jump_state != 0xC) && (jump_state != 0x11) && (jump_state != 0x1B) && (jump_state != 0x89) && (jump_state != 0x48))) {
            hero_steer_heading(0, 0.015f, 0.2f, 0.2501639f);
            saved_speed = ((Hero *)g_hero_state)->f[0x1B4/4];
            if ((u8) ((Hero *)g_hero_state)->b[0x49C] >= 2U) {
                ((Hero *)g_hero_state)->f[0x1B4/4] = (f32) (saved_speed * 0.4f);
            }
            if (((Hero *)g_hero_state)->h[0x1454/2] != 0) {
                hero_compute_push_direction(((Hero *)g_hero_state)->f[0x1458/4]);
            } else {
                hero_compute_push_direction(99999.0f);
            }
            ((Hero *)g_hero_state)->f[0x1B4/4] = saved_speed;
            if (((Hero *)g_hero_state)->b[0x49C] != 1) {
                hero_approach_speed(((Hero *)g_hero_state)->f[0x500/4], ((Hero *)g_hero_state)->f[0x504/4]);
            }
            if (((Hero *)g_hero_state)->b[0x49C] != 0) {
                if ((*(s32*)&g_hero_state_flags) != 0) {
                    if (((Hero *)g_hero_state)->h[0x34A/2] != 0) {
                        ((Hero *)g_hero_state)->f[0x1B4/4] = 0.0f;
                    }
                }
                if (((Hero *)g_hero_state)->b[0x49C] != 0) {
                    hero_shrink_vector_by_amount(((Hero *)g_hero_state)->f[0x504/4]);
                }
            }
            hero_build_move_impulse(0.5f, 0.033333335f);
            if (((Hero *)g_hero_state)->u[0x2294/4] == 9) {
                early_flip_frames = ((Hero *)g_hero_state)->i[0x1B8/4];
                if (early_flip_frames < (((Hero *)g_hero_state)->h[0x4AC/2] + 4)) {
                    cam_offset_point_by_side_direction((s32) (((void*)g_hero_state) + 0xF0), (s32) (((void*)g_hero_state) + 0xF0), (f32) early_flip_frames * 0.0044444446f);
                }
            }
            if (((Hero *)g_hero_state)->u[0x2294/4] == 0xA) {
                long_flip_frames = ((Hero *)g_hero_state)->i[0x1B8/4];
                if (long_flip_frames < 0x22) {
                    cam_offset_point_by_side_direction((s32) (((void*)g_hero_state) + 0xF0), (s32) (((void*)g_hero_state) + 0xF0), (f32) long_flip_frames * 0.014722222f);
                }
            }
            if ((((Hero *)g_hero_state)->i[0x1B8/4] < 0xA) && (((Hero *)g_hero_state)->f[0x24B8/4] > 0.2f)) {
                qcopy(vec_a, &((Hero *)g_hero_state)->q[0x80/16]);
                cam_offset_point_in_view_space((s32)((TI128*)vec_a), (s32)((TI128*)vec_a), 0.5f);
                cam_offset_point_by_side_direction((s32) ((TI128*)vec_b), (s32)((TI128*)vec_a), 0.95f);
                if (CollLine((s32)((TI128*)vec_a), (s32) ((TI128*)vec_b), 4, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0) != 0) {
                    ((Hero *)g_hero_state)->h[0x524/2] = 1;
                }
            }
        } else {
            UpdateHeroVelocityForStateWithYawSpring();
        }
        ground_height = ((Hero *)g_hero_state)->f[0x318/4];
        tracked_ground_height = ((Hero *)g_hero_state)->f[0x490/4];
        if (tracked_ground_height < ground_height) {
            raised_ground_height = tracked_ground_height + 0.10000001f;
            ((Hero *)g_hero_state)->f[0x490/4] = raised_ground_height;
            if (ground_height < raised_ground_height) {
                ((Hero *)g_hero_state)->f[0x490/4] = ground_height;
            }
        }
        current_height = ((Hero *)g_hero_state)->f[0x88/4];
        if (current_height < ((Hero *)g_hero_state)->f[0x490/4]) {
            ((Hero *)g_hero_state)->f[0x490/4] = current_height;
        }
        if ((((Hero *)g_hero_state)->h[0x4AC/2] < ((Hero *)g_hero_state)->i[0x1B8/4]) && (cam_get_view_space_height((s32) (((void*)g_hero_state) + 0xF0)) < 0.001f) && ((((Hero *)g_hero_state)->b[0x49D] == 0) || (((Hero *)g_hero_state)->i[0x1B8/4] > ((Hero *)g_hero_state)->i[0x434/4])) && ((((Hero *)g_hero_state)->u[0x2294/4] != 0xE) || (((Hero *)g_hero_state)->i[0x1B8/4] >= 0x12))) {
            pending_value = ((Hero *)g_hero_state)->f[0x458/4];
            ((Hero *)g_hero_state)->b[0x49E] = 1U;
            if (pending_value != 0.0f) {
                ((Hero *)g_hero_state)->f[0x520/4] = pending_value;
            }
        }
        if (((Hero *)g_hero_state)->b[0x22B4] == 0) {
            hero_apply_mode_pose_offsets();
        }
        landing_state = ((Hero *)g_hero_state)->u[0x2294/4];
        if ((landing_state == 0x10) || (landing_state == 0xD)) {
            moby_update_transform_history_followers((s32) (((void*)g_hero_state) + 0x18E0), (((Hero *)g_hero_state)->i[0x1B8/4] < 0xD) ? 0 : 2);
        }
        if (((Hero *)g_hero_state)->u[0x2294/4] == 0x81) {
            moby_update_transform_history_followers((s32) (((void*)g_hero_state) + 0x18E0), (((Hero *)g_hero_state)->i[0x1B8/4] < 0xE) ? 0 : 2);
        }
        if (((Hero *)g_hero_state)->u[0x2294/4] == 0x10) {
            if (((Hero *)g_hero_state)->i[0x1B8/4] >= 9) {
                if (((Hero *)g_hero_state)->f[0xC38/4] < 28.0f) {
                    hero_build_relative_point((s32)((TI128*)vec_a), 1, 0.8f, 0.0f, 0.3f);
                    kick_hit_count = coll_process_hit(0.9f, (s32)((TI128*)vec_a), 0, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0);
                    if (kick_hit_count != 0) {
                        FastVecScale((s32) ((TI128*)vec_b), (s32) (((void*)g_hero_state) + 0x110), 7.0f);
                        for (kick_hit_index = 0; kick_hit_index < kick_hit_count; kick_hit_index++) {
                            if (moby_is_in_special_class_range(((s32 *)g_blocker_moby_table)[kick_hit_index]) != 0) {
                                part_queue_impact_effect(((s32 *)g_blocker_moby_table)[kick_hit_index], (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0x10000, (s32) (((void*)g_hero_state) + 0x80), (s32) ((TI128*)vec_b), 1.0f);
                            }
                        }
                    }
                }
            }
        }
        if ((((Hero *)g_hero_state)->u[0x2294/4] == 0x38) && (((Hero *)g_hero_state)->b[0x49E] == 0) && (((Hero *)g_hero_state)->f[0xF8/4] > 0.025000002f)) {
            EmitHeroTimedEffects();
        }
        ApplyHeroGravityAndJumpMotion();
        ProbeHeroAirborneWallContact();
        break;
    case 0x16:                                      /* switch 1 */
        slide_speed = cam_get_view_space_vector_length((s32)(g_hero_state + 0xF0));
        friction = 0.0011111111f;
        if ((((Hero *)g_hero_state)->h[0x34E/2] == 0) && (((Hero *)g_hero_state)->i[0x1B8/4] >= 0xB)) {
            friction = 0.0027777778f;
        }
        slide_speed = slide_speed - friction;
        if (slide_speed < 0.0f) {
            slide_speed = 0.0f;
        }
        if (((Hero *)g_hero_state)->b[0x1497] != 0) {
            hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        }
        slide_velocity = ((void*)g_hero_state) + 0xF0;
        cam_set_view_space_vector_length((s32) slide_velocity, (s32) slide_velocity, slide_speed);
        hero_apply_mode_transform((s32) slide_velocity, (s32) slide_velocity, 0.004f);
        break;
    case 0x8C:                                      /* switch 1 */
        qzero(g_drive_velocity_view);
        ((Hero *)g_hero_state)->f[0xF8/4] = -0.38333336f;
        break;
    case 0x62:                                      /* switch 1 */
        FastVecSub((s32)((TI128*)vec_a), (s32)(g_hero_state + 0x18A0), (s32)(g_hero_state + 0x80));
        ((Hero *)g_hero_state)->f[0x1A0/4] = mat_fast_helper_a(vec_a[0], vec_a[1]);
        distance_to_target = vec_length_xy((s32)((TI128*)vec_a));
        if (distance_to_target > 0.2f) {
            hero = (Hero *)g_hero_state;
            hero->f[0x24B8/4] = 1.0f;
            ((Hero *)g_hero_state)->f[0x1A0/4] = mat_fast_helper_a(vec_a[0], vec_a[1]);
            ((Hero *)g_hero_state)->f[0x1B0/4] = distance_to_target;
            if (distance_to_target < g_hero_l16_speed_params[0][2]) {
                ((Hero *)g_hero_state)->f[0x1B0/4] = g_hero_l16_speed_params[0][1] * 0.016666668f;
            } else {
                ((Hero *)g_hero_state)->f[0x1B0/4] = g_hero_l16_speed_params[1][1] * 0.016666668f;
            }
            if (((Hero *)g_hero_state)->b[0x22B4] == 1) {
                ((Hero *)g_hero_state)->f[0x1B0/4] = 0.015000001f;
            }
        } else {
            ((Hero *)g_hero_state)->f[0x24B8/4] = 1.0f;
            ((Hero *)g_hero_state)->f[0x1A0/4] = (f32) ((Hero *)g_hero_state)->f[0x18AC/4];
            ((Hero *)g_hero_state)->f[0x1B0/4] = 0.0f;
        }
        speed_scale = 1.0f;
        if (((Hero *)g_hero_state)->b[0x22B4] == 3) {
            hero_steer_heading(0, 0.03f, 0.3f, 0.093084246f);
        } else if (((Hero *)g_hero_state)->b[0x22B4] == 1) {
            hero_steer_heading(0, 0.03f, 0.3f, 0.13089971f);
        } else if (((Hero *)g_hero_state)->b[0x22B4] == 0) {
            hero_steer_heading(0, 0.03f, 0.3f, 0.13089971f);
        }
        if (((Hero *)g_hero_state)->b[0x22B4] == 0) {
            hero_apply_mode_pose_offsets();
        }
        hero_approach_speed(speed_scale * 0.005f, 0.0055555557f);
        hero_compute_push_direction(99999.0f);
        if (((Hero *)g_hero_state)->b[0x22B4] == 0) {
            ClipHeroVelocityAgainstWall(1);
        }
        if (((Hero *)g_hero_state)->h[0x34E/2] != 0) {
            hero_apply_mode_transform((s32) ((void*)g_hero_state) + 0xF0, (s32) ((void*)g_hero_state) + 0x110, 0.0069444445f);
            hero_cancel_velocity_into_wall();
            break;
        }
        hero_apply_mode_transform((s32) ((void*)g_hero_state) + 0xF0, (s32) ((void*)g_hero_state) + 0xF0, 0.015000001f);
        break;
    case 0x63:                                      /* switch 1 */
        FastVecSub((s32)((TI128*)vec_a), (s32)(g_hero_state + 0x18A0), (s32)(g_hero_state + 0x80));
        if (FastVecDot((s32)((TI128*)vec_a), (s32)(g_hero_state + 0x160)) < 0.0f) {
            vec_clear_128((s32)(g_hero_state + 0x160));
        }
        vec_clear_128((s32)(g_hero_state + 0xF0));
        hero_shrink_vector_by_amount(0.0075000003f);
        ClipHeroVelocityAgainstWall(0);
        if (((Hero *)g_hero_state)->h[0x34E/2] != 0) {
            hero_apply_mode_transform((s32) ((void*)(g_hero_state + 0xF0)), (s32) ((void*)(g_hero_state + 0x18A0)) - 0x1790, 0.0069444445f);
            hero_cancel_velocity_into_wall();
            break;
        }
        hero_apply_mode_transform((s32) ((void*)(g_hero_state + 0xF0)), (s32) ((void*)(g_hero_state + 0xF0)), 0.015000001f);
        break;
    case 0x3C:                                      /* switch 1 */
    case 0x64:                                      /* switch 1 */
        vec_clear_128((s32)(g_hero_state + 0xF0));
        break;
    case 0x65:                                      /* switch 1 */
        vec_clear_128((s32)(g_hero_state + 0xF0));
        if (((f32) ((Hero *)g_hero_state)->i[0x18C0/4] * 0.5f) < (((Hero *)g_hero_state)->f[0x334/4] - ((Hero *)g_hero_state)->f[0x88/4])) {
            ((Hero *)g_hero_state)->f[0xF8/4] = -0.004166667f;
        } else {
            ((Hero *)g_hero_state)->f[0xF8/4] = -0.016666668f;
        }
        break;
    case 0x79:                                      /* switch 1 */
        part_emit_hero_radial_particles();
        /* fallthrough */
    case 0x78:                                      /* switch 1 */
        vec_clear_128((s32)(g_hero_state + 0xF0));
        M2C_FIELD(((void*)(g_hero_state + 0xF0)), f32* , 8) = -0.016666668f;
        break;
    case 0x60:                                      /* switch 1 */
    case 0x61:                                      /* switch 1 */
        vec_clear_128((s32)(g_hero_state + 0xF0));
        break;
    }
    if (entry_substate != ((Hero *)g_hero_state)->i[0x2298/4]) {
        ((Hero *)g_hero_state)->i[0x1C0/4] = 0;
    }
    if (entry_anim_id != M2C_FIELD(hero_moby, u8* , 0x43)) {
        ((Hero *)g_hero_state)->i[0x1C4/4] = 0;
    }
}

