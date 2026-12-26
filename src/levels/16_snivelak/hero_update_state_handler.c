#include "names.h"
/* func_L16_002B9FF0 (Snivelak): the hero state handler, a 147-way switch on the state at
   0x2294 over 36 bodies (22316 bytes, level 16 only).  One function: one prologue, one
   return.  It is func_L03_002BF8F0 (Endako) with the states 0x3F-0x44, 0x46, 0x47, 0x49-0x4E
   and 0x7A left to the common tail, and with states 0x65 and 0x78 as in
   func_L20_002CD928.  Ported from that match by renaming the per-level symbols and pruning.

   Flags (config/cflags.txt) are the same as Endako: -g, -ffast-math, -frac2-zero-ti-por,
   -frac2-hazard-labels. */

#include "common.h"
#include "structs/voice.h"
#include "structs/weapon_row.h"
#include "structs/pad.h"
#include "structs/vector.h"
#include "structs/moby.h"
#include "enums/item_id.h"
typedef union { u8 b[0x2600]; s8 c[0x2600]; s16 h[0x1300]; u16 uh[0x1300]; s32 i[0x980]; u32 u[0x980]; f32 f[0x980]; void *ptr[0x980]; s64 d[0x4C0]; VecQuad q[0x260]; } HeroView;
#include "structs/record_2c.h"
#include "structs/hero.h"
#include "structs/hit_info.h"
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(d) (0)
extern PadState g_pad_state;
extern u8 g_pad_pressed_flags[];
extern u8 g_hero_state_flags[];
extern u8 g_item_slot_to_record[];
extern SoundVoices g_sound_state;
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
extern u8 g_camera_l16_state[];
extern u8 g_camera_l16_yaw[];
extern u8 g_hero_l16_view_height[];
extern u8 g_blocker_moby_table[];
extern u8 g_hero_l16_state_alias[];
extern u8 g_hero_l16_speed_value[];
extern u8 g_hero_signed_value[];
extern Rec2C g_hero_state_record_table[];
extern WeaponRow g_item_l16_record_table[];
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
    VoicePoolRow *voice_record;
    void* hover_velocity;
    VoicePoolRow *other_voice_record;
    VoicePoolRow *loop_voice_record;
    Moby *anim_moby;
    void* temp_a0_n6;
    void* temp_a1;
    void* carrier_moby;
    void* held_item_id;
    Moby *hero_moby;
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
    Moby *backward_anim_moby;
    void* anchor_moby;
    void* target_pvars;
    void* tether_target;
    Moby *forward_anim_moby;
    Moby *upper_anim_moby;
    Moby *swing_target;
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

    entry_substate = g_hero.state.step;
    hero_moby = g_hero.moby;
    entry_anim_id = (s32) (hero_moby->next_seq);
    /* The substate at 0x2298 and the hero moby's animation are remembered so that the timers at
       0x1C0 and 0x1C4 can be cleared at the end if the handler changed either. */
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
                (*(VecQuad*)vec_a) = 0;
                vec_a[0] = 1.0f;
                matrix_mul_vec3((s32) g_hero.motion.move_dir, (s32)((VecQuad*)vec_a), (s32)&g_camera_l16_yaw[0x218]);
                g_hero.motion.move_yaw = ((HeroView *)g_camera_l16_yaw)->f[0];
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
            if ((g_hero.stick_magnitude > 0.2f) || (anim_id = (*(u8*)((s8 *)((char *)g_hero.moby) + 0x43)), (anim_id == 0xE)) || (anim_id == 0xF)) {
                if (g_hero.state.current == HERO_STATE_CROUCH) {
                    hero_steer_heading(0, 0.002f, 0.07f, 0.1163553f);
                }
                if (math_fabs(g_hero.motion.yaw_rate) > 0.0058177654f) {
                    turn_anim = g_hero.motion.yaw_rate < 0.0f;
                    turn_anim += 0xE;
                    if ((*(u8*)((s8 *)((char *)g_hero.moby) + 0x43)) != turn_anim) {
                        set_hero_animation(turn_anim, 0, 5.0f);
                    }
                    turn_anim_speed = math_fabs(g_hero.motion.yaw_rate) * 18.093401f;
                    g_hero.anim_speed = turn_anim_speed;
                    if (turn_anim_speed < 0.55f) {
                        g_hero.anim_speed = 0.55f;
                    }
                    if (g_hero.anim_speed > 2.5f) {
                        g_hero.anim_speed = 2.5f;
                    }
                } else if (g_hero.motion.yaw_rate == 0.0f) {
                    if ((*(u8*)((s8 *)((char *)g_hero.moby) + 0x43)) != 0xD) {
                        set_hero_animation(0xD, 0, 7.0f);
                    }
                }
            }
        }
            ground_state = g_hero.state.current;
            g_hero.target_speed = 0.0f;
            if (ground_state == HERO_STATE_STOP) {
                accel_fraction = g_hero.motion.move_slope + 1.0f;
                if (accel_fraction > 1.0f) {
                    accel_fraction = 1.0f;
                }
                anim_moby = g_hero.moby;
                stop_decel = accel_fraction * 0.0075000003f;
                g_hero.stop_decel = stop_decel;
                if ((anim_moby->seq) == (anim_moby->next_seq)) {
                    stop_frames = g_hero.motion.flat_speed / stop_decel;
                    if ((stop_frames > 5.0f) && ((f32) (anim_moby->next_frame) < 5.5f)) {
                        AdjustHeroAnimationSpeedForTargetFrame(13.0f, stop_frames, 0.5f, -1.0f);
                        if (g_hero.anim_speed > 1.1f) {
                            g_hero.anim_speed = 1.1f;
                        }
                    } else if ((f32) (*(u8*)((s8 *)((char *)g_hero.moby) + 0x41)) > 6.5f) {
                        g_hero.anim_speed = 1.0f;
                    }
                }
            } else if (ground_state == HERO_STATE_CROUCH) {
                stop_decel = 0.0075000003f;
            } else {
                stop_decel = 0.004916667f;
            }
            hero_approach_speed(0.0f, stop_decel);
            vec_clear_128((s32)g_hero.motion.velocity);
            hero_shrink_vector_by_amount(stop_decel);
            if ((g_hero.on_magnet_ground != 0) && (g_status_flag_b[3] != 0)) {
                ground_velocity = (s32)g_hero.motion.velocity;
                if (g_hero.ground_distance > 0.2f) {
                    hero_apply_mode_transform(ground_velocity, ground_velocity + 0x30, 0.0061111115f);
                } else {
                    hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.015000001f);
                    if (g_hero.ground_moby != 0) {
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
        carrier_moby = g_hero.ship_moby;
        qcopy(g_hero.motion.pos, (u8 *)carrier_moby + 0x10);
        qcopy(g_hero.motion.rot, (u8 *)carrier_moby + 0xF0);
        break;
    case HERO_STATE_WAIT_FOR_ITEM_RELEASE_THEN_IDLE:                                      /* switch 1 */
        next_anim = -1;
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
        if ((next_anim != -1) && ((*(u8*)((s8 *)((char *)g_hero.moby) + 0x42)) != 0x36)) {
            set_hero_animation(next_anim, 0, (f32) next_anim_blend);
        } else {
            upper_anim_moby = g_hero.moby;
            if (((upper_anim_moby->anim_flags) & 2) && ((upper_anim_moby->seq) == 0x36)) {
                set_hero_animation(hero_get_weapon_anim_id(0), 0, 5.0f);
            }
        }
        break;
    case HERO_STATE_PULL_SHOOT:                                      /* switch 1 */
    case HERO_STATE_PULL:                                      /* switch 1 */
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        g_hero.target_speed = 0.0f;
        hero_approach_speed(0.004916667f, 0.004916667f);
        vec_clear_128((s32)g_hero.motion.velocity);
        hero_shrink_vector_by_amount(0.004916667f);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity, 0.0061111115f);
            hero_cancel_velocity_into_wall();
        } else {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.015000001f);
        }
        look_target = g_hero.pull_target;
        if (look_target != 0) {
            g_hero.motion.move_yaw = fast_arc_tan((*(f32*)((s8 *)(look_target) + 0x10)) - (hero_moby->position[0]), (*(f32*)((s8 *)(look_target) + 0x14)) - (hero_moby->position[1]));
            hero_steer_heading(0, 0.02f, 0.15f, 0.10471977f);
        }
        break;
    case HERO_STATE_GRAPPLE_SHOOT:                                      /* switch 1 */
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        g_hero.target_speed = 0.0f;
        hero_approach_speed(0.004916667f, 0.004916667f);
        vec_clear_128((s32)g_hero.motion.velocity);
        hero_shrink_vector_by_amount(0.004916667f);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity, 0.0061111115f);
            hero_cancel_velocity_into_wall();
        } else {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.015000001f);
        }
        look_target_b = g_hero.grapple_target;
        if (look_target_b != 0) {
            g_hero.motion.move_yaw = fast_arc_tan((*(f32*)((s8 *)(look_target_b) + 0x10)) - (hero_moby->position[0]), (*(f32*)((s8 *)(look_target_b) + 0x14)) - (hero_moby->position[1]));
            hero_steer_heading(0, 0.02f, 0.15f, 0.10471977f);
        }
        break;
    case HERO_STATE_GRAPPLE_PULL:                                      /* switch 1 */
        qcopy(vec_a, g_hero.grapple_target->position);
        anchor_distance = fast_vec_dist((s32) g_hero.motion.pos, (s32)((VecQuad*)vec_a));
        g_hero.grapple_distance = anchor_distance;
        g_hero.target_arrival_frames = 60.0f;
        if (g_hero.grapple_pull_speed > 0.0f) {
            g_hero.target_arrival_frames = (f32) (anchor_distance / g_hero.motion.full_speed);
        }
        pull_substate = g_hero.state.step;
        if (pull_substate == 0) {
            ApproachValue((s32) &g_hero.grapple_pull_speed, 0.45000002f, 0.022222223f);
            anchor_moby = g_hero.grapple_target;
            anchor_heading = fast_arc_tan((*(f32*)((s8 *)(anchor_moby) + 0x10)) - (hero_moby->position[0]), (*(f32*)((s8 *)(anchor_moby) + 0x14)) - (hero_moby->position[1]));
            if (g_hero.platform_moby != 0) {
                if (FastDiffRots(g_hero.motion.rot[2], anchor_heading) > 1.5707964f) {
                    anchor_heading = FastAddRotations(anchor_heading, 3.1415927f);
                }
            }
            g_hero.motion.move_yaw = anchor_heading;
            hero_steer_heading(0, 0.03f, 0.15f, 0.12217307f);
        } else if (pull_substate == 1) {
            ApproachValue((s32) &g_hero.grapple_pull_speed, 0.0f, 0.011666667f);
        }
        if ((math_solve_quadratic((s32) &arrive_time_root, (s32) &other_time_root, -0.0058333334f, g_hero.grapple_pull_speed, 1.9f - g_hero.grapple_distance) > 0) && (arrive_time_root > 0.0f)) {
            g_hero.target_arrival_frames = arrive_time_root;
            g_hero.state.step = 1;
        }
        g_hero.unk_226 = 3;
        if (g_hero.target_arrival_frames < 20.0f) {
            g_hero.grapple_pull_ending = 1;
        }
        if (g_hero.grapple_pull_ending != 0) {
            StepAngleTowardTarget((s32) &g_hero.motion.rot[1], 0, 0.0f, 0.06399541f);
        } else {
            anchor_pitch = FastAddRotations(-fast_arc_tan(vec_distance_xy((s32) g_hero.motion.pos, (s32)((VecQuad*)vec_a)), vec_a[2] - g_hero.motion.pos[2]), 1.5707965f);
            StepAngleTowardTarget((s32) &g_hero.motion.rot[1], 0, anchor_pitch, 0.10762865f);
        }
        vec_c[0] = FastCos(FastAddRotations(g_hero.motion.rot[2], -1.5707965f)) * -0.57f;
        offset_y = FastSin(FastAddRotations(g_hero.motion.rot[2], -1.5707965f)) * -0.57f;
        vec_c[2] = 0;
        vec_c[1] = offset_y;
        FastVecAdd((s32) ((VecQuad*)vec_c), (s32) ((VecQuad*)vec_c), (s32) g_hero.motion.pos);
        FastVecSub((s32) ((VecQuad*)vec_b), (s32) g_hero.grapple_target->position, (s32) ((VecQuad*)vec_c));
        vec_scale_to_length((s32) g_hero.motion.velocity, (s32) ((VecQuad*)vec_b), g_hero.grapple_pull_speed);
        frames_to_arrive = g_hero.target_arrival_frames;
        if (frames_to_arrive < 30.0f) {
            g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - ((30.0f - frames_to_arrive) * 0.008055556f));
        }
        break;
    case HERO_STATE_GRAPPLE_HANG:                                      /* switch 1 */
        ApproachValue((s32)&g_hero.tether_radius, g_hero.grapple_target_radius, 0.16666667f);
        qcopy(g_hero.motion.velocity, g_hero.motion.displacement);
        FastVecScale((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.9f);
        g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - 0.004166667f);
        qcopy(vec_a, g_hero.grapple_target->position);
        g_hero.grapple_distance = fast_vec_dist((s32)g_hero.motion.pos, (s32)((VecQuad*)vec_a));
        FastVecAdd((s32) ((VecQuad*)vec_b), (s32)g_hero.motion.pos, (s32)g_hero.motion.velocity);
        FastVecSub((s32) ((VecQuad*)vec_d), (s32) ((VecQuad*)vec_b), (s32)((VecQuad*)vec_a));
        vec_scale_to_length((s32) ((VecQuad*)vec_d), (s32) ((VecQuad*)vec_d), g_hero.tether_radius);
        FastVecAdd((s32) ((VecQuad*)vec_c), (s32)((VecQuad*)vec_a), (s32) ((VecQuad*)vec_d));
        FastVecSub((s32)g_hero.motion.velocity, (s32) ((VecQuad*)vec_c), (s32)g_hero.motion.pos);
        break;
    case HERO_STATE_GRAPPLE_SWING:                                      /* switch 1 */
        if ((g_hero.anim_flags & 2) && ((hero_moby->next_seq) == 0x34)) {
            set_hero_animation(0x35, 0xA, 12.0f);
            g_hero.anim_speed = 0.3f;
        }
        swing_target = g_hero.swing_target_moby;
        entry_vertical_velocity = g_hero.motion.velocity[2];
        if (swing_target != 0) {
            target_pvars = (swing_target->pvars);
            if ((target_pvars != 0) && ((*(s32*)((s8 *)(target_pvars) + 0x34)) != 0)) {
                target_heading = (swing_target->rot[2]);
                if (FastDiffRots(target_heading, g_hero.motion.rot[2]) > 90.0f) {
                    target_heading = FastAddRotations(target_heading, 3.1415927f);
                }
                math_approach_with_velocity((s32) &g_hero.swing_yaw, target_heading, (s32) &g_hero.swing_yaw_vel, 0.02f, 0.3f, 0.0f, 0);
            }
        }
        g_hero.motion.move_yaw = (f32) g_hero.swing_yaw;
        hero_steer_heading(0, 0.02f, 0.3f, 0.078539826f);
        FastVecSub((s32)((VecQuad*)vec_a), (s32) g_hero.swing_target_moby->position, (s32) g_hero.motion.pos);
        vec_scale_to_length((s32)((VecQuad*)vec_a), (s32)((VecQuad*)vec_a), 1.0f);
        if (vec_a[2] < 0.23f) {
            vec_a[2] = 0.23f;
        }
        vec_clear_128((s32) ((VecQuad*)vec_c));
        vec_c[2] = g_hero.motion.rot[2];
        euler_to_matrix((s32) ((VecQuad*)vec_e), (s32) ((VecQuad*)vec_c));
        matrix_from_basis_rows((s32) ((VecQuad*)heading_matrix), (s32) ((VecQuad*)vec_e));
        transform_vector((s32)((VecQuad*)vec_a), (s32)((VecQuad*)vec_a), (s32) ((VecQuad*)heading_matrix));
        vec_b[0] = -fast_arc_tan(square_root((vec_a[0] * vec_a[0]) + (vec_a[2] * vec_a[2])), vec_a[1]);
        target_pitch = fast_arc_tan(vec_a[2], vec_a[0]);
        vec_b[1] = target_pitch;
        math_approach_with_velocity((s32) &g_hero.motion.rot[1], target_pitch, (s32) &g_hero.motion.rot_spring_vel[1], 0.04f, 0.2f, 0.15998854f, 0);
        math_approach_with_velocity((s32) g_hero.motion.rot, vec_b[0], (s32) g_hero.motion.rot_spring_vel, 0.04f, 0.2f, 0.15998854f, 0);
        below_target = g_hero.motion.pos[2] < (*(f32*)((s8 *)((char *)g_hero.swing_target_moby) + 0x18));
        if (g_hero.swing_hooked != 0) {
            if ((below_target != 0) && (g_hero.state_timer >= 0x29) && (g_hero.stick_magnitude > 0.25f)) {
                hero_resolve_stick_direction(1.0f, 0);
                push_speed = g_hero.stick_magnitude * 0.0035f;
                if (push_speed > 0.083333336f) {
                    push_speed = 0.083333336f;
                }
                vec_d[0] = FastCos(g_hero.motion.move_yaw) * push_speed;
                push_y = FastSin(g_hero.motion.move_yaw) * push_speed;
                hero_velocity = g_hero.motion.velocity;
                (*(s32*)&vec_d[2]) = 0;
                vec_d[1] = push_y;
                FastVecAdd((s32) hero_velocity, (s32) hero_velocity, (s32) ((VecQuad*)vec_d));
            }
            if (g_hero.swing_hooked != 0) {
                hero_position = &g_hero.motion;
                if ((vec_distance_xy((s32) hero_position, (s32) g_hero.swing_target_moby->position) < (g_hero.swing_rest_length * 1.57f)) || (g_hero.ground_distance > 1.5f)) {
                    swing_velocity = g_hero.motion.velocity;
                    hero_apply_mode_transform((s32) swing_velocity, (s32) g_hero.motion.displacement, 0.011111111f);
                    if ((g_hero.swing_entry_push != 0) && (cam_get_view_space_height((s32) swing_velocity) > 0.0f)) {
                        FastVecSub((s32) ((VecQuad*)vec_d), (s32) hero_position, (s32) g_hero.swing_target_moby->position);
                        hero_apply_mode_transform((s32) swing_velocity, (s32) swing_velocity, 0.015833333f);
                    }
                }
                drag_amount = FastVecLength((s32)g_hero.motion.velocity) * 0.00025f;
                FastVecScale((s32) ((VecQuad*)vec_d), (s32)g_hero.motion.velocity, -1.0f);
                vec_scale_to_length((s32) ((VecQuad*)vec_d), (s32) ((VecQuad*)vec_d), drag_amount);
                FastVecAdd((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, (s32) ((VecQuad*)vec_d));
            }
        }
        tether_target = g_hero.swing_target_moby;
        if (tether_target != 0) {
            tether_pvars = (*(void**)((s8 *)(tether_target) + 0x68));
            tether_velocity = g_hero.motion.velocity;
            if (tether_pvars != 0) {
                current_speed = FastVecLength((s32) tether_velocity);
                max_speed = (*(f32*)((s8 *)(tether_pvars) + 0xC));
                clamped_speed = current_speed;
                if (max_speed < current_speed) {
                    ApproachValue((s32) &clamped_speed, max_speed, 0.004166667f);
                    vec_scale_to_length((s32) tether_velocity, (s32) tether_velocity, clamped_speed);
                }
            }
        }
        side_angle = FastAddRotations(g_hero.motion.rot[2], -1.5707965f);
        tether_position = &g_hero.motion;
        rope_velocity = g_hero.motion.velocity;
        vec_i[0] = FastCos(side_angle) * 0.15f;
        hand_offset_y = FastSin(side_angle) * 0.15f;
        (*(s32*)&vec_i[2]) = 0;
        vec_i[1] = hand_offset_y;
        FastVecAdd((s32) vec_i, (s32) vec_i, (s32) tether_position);
        FastVecAdd((s32) ((VecQuad*)vec_d), (s32) vec_i, (s32) rope_velocity);
        FastVecSub((s32) ((VecQuad*)vec_h), (s32) ((VecQuad*)vec_d), (s32) g_hero.swing_target_moby->position);
        vec_scale_to_length((s32) ((VecQuad*)vec_h), (s32) ((VecQuad*)vec_h), g_hero.swing_length);
        FastVecAdd((s32) ((VecQuad*)vec_d), (s32) g_hero.swing_target_moby->position, (s32) ((VecQuad*)vec_h));
        FastVecSub((s32) rope_velocity, (s32) ((VecQuad*)vec_d), (s32) vec_i);
        old_rope_length = g_hero.swing_length;
        math_spring_float_to_goal((s32) &g_hero.swing_length, (s32) &g_hero.swing_length_vel, g_hero.swing_rest_length, g_hero.swing_rope_spring_k, g_hero.swing_rope_damping, g_hero.swing_rope_max_speed);
        rope_length_change = g_hero.swing_length - old_rope_length;
        if (g_hero.swing_length < FastVecLength((s32) ((VecQuad*)vec_h))) {
            vec_scale_to_length((s32) ((VecQuad*)vec_h), (s32) ((VecQuad*)vec_h), rope_length_change);
            FastVecAdd((s32) tether_position, (s32) tether_position, (s32) ((VecQuad*)vec_h));
        }
        if ((g_hero.swing_entry_push != 0) && (below_target != 0)) {
            min_planar_speed = 0.23333335f;
            planar_speed = vec_length_xy((s32) rope_velocity);
            raised_planar_speed = planar_speed;
            if (planar_speed < min_planar_speed) {
                math_spring_float_to_goal((s32) &raised_planar_speed, (s32) &g_hero.swing_push_speed, min_planar_speed, 0.047f, 0.3f, 0.0f);
                vec_d[0] = FastCos(g_hero.swing_yaw) * g_hero.swing_push_speed;
                push_direction_y = FastSin(g_hero.swing_yaw);
                vec_d[2] = 0.0f;
                vec_d[1] = push_direction_y * g_hero.swing_push_speed;
                FastVecAdd((s32) rope_velocity, (s32) rope_velocity, (s32) ((VecQuad*)vec_d));
            }
        }
        if ((g_hero.swing_hooked != 0) && (g_hero.air_frames != 0) && (((entry_vertical_velocity < 0.0f) && (g_hero.motion.velocity[2] > 0.0f)) || (g_hero.swing_anim_dir != 0))) {
            g_hero.swing_entry_push = 0;
            /* Pendulum half period, pi * sqrt(length / gravity), used to time the swing
               animation. */
            half_swing_frames = square_root(g_hero.swing_rest_length / g_hero.swing_gravity) * 3.1415927f;
            swing_anim_direction = g_hero.swing_anim_dir;
            if (swing_anim_direction != 0) {
                swinging_forward = swing_anim_direction == 1;
            } else {
                (*(VecQuad*)vec_d) = *(VecQuad *)g_hero.motion.displacement;
                swinging_forward = hero_get_speed_along_forward((s32) ((VecQuad*)vec_d)) > 0.0f;
            }
            if (swinging_forward != 0) {
                if ((hero_moby->next_seq) != 0x35) {
                    set_hero_animation(0x35, 6, 17.0f);
                    g_hero.swing_anim_dir = 1;
                } else {
                    forward_anim_moby = g_hero.moby;
                    if ((forward_anim_moby->seq) == (forward_anim_moby->next_seq)) {
                        AdjustHeroAnimationSpeedForTargetFrame(42.0f, half_swing_frames, 0.5f, -1.0f);
                        g_hero.swing_anim_dir = 0;
                    }
                }
            } else if ((hero_moby->next_seq) != 0x35) {
                set_hero_animation(0x35, 0x15, 9.0f);
                g_hero.swing_anim_dir = 2;
            } else {
                backward_anim_moby = g_hero.moby;
                if ((backward_anim_moby->seq) == (backward_anim_moby->next_seq)) {
                    AdjustHeroAnimationSpeedForTargetFrame(12.0f, half_swing_frames, 0.5f, -1.0f);
                    g_hero.swing_anim_dir = 0;
                }
            }
        }
        break;
    case HERO_STATE_WRENCH_SLAM:                                      /* switch 1 */
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_state_record_table[g_hero.attack_record].w[0x18/4])) {
            *(s8 *)((char *)&g_hero + 0x1239) = 2;
        }
        g_hero.target_speed = 0.0f;
        force_forward = 0;
        if ((*(s64 *)&g_hero.ground_type & (0xFFFFULL << 40)) || (g_hero.on_deadly_ground != 0) || (g_hero.ground_distance > 4.0f)) {
            force_forward = 1;
        }
        homing_target = (s32)g_hero.melee_target;
        if (homing_target != 0) {
            FastVecSub((s32)((VecQuad*)vec_a), homing_target + 0x10, (s32) g_hero.motion.pos);
            target_distance = cam_get_view_space_vector_length((s32)((VecQuad*)vec_a));
            if (((target_distance > 2.0f) && (target_distance < 5.0f)) || (force_forward != 0)) {
                g_hero.target_speed = 0.075f;
            }
            hero_approach_speed(0.0069444445f, 0.0069444445f);
            vec_scale_to_length((s32) ((VecQuad*)vec_b), (s32)((u8 *)&g_hero), g_hero.ground_speed);
            cam_set_view_space_vector_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0f);
            FastVecAdd((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, (s32) ((VecQuad*)vec_b));
        } else {
            if ((force_forward != 0) && (g_hero.state_timer < 0x46)) {
                g_hero.target_speed = 0.075f;
            }
            hero_approach_speed(0.004166667f, 0.004166667f);
            cam_set_view_space_vector_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, g_hero.ground_speed);
        }
        if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
            g_hero.motion.move_yaw = g_hero.attack_target_yaw;
            qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
            hero_steer_heading(0, 0.05f, 0.2f, 0.2821616f);
        } else if (g_hero.anim_frame < 25.0f) {
            hero_l00_select_aim_target(8.0f, 1.0471977f, 1.0471977f);
        }
        ground_clearance = g_hero.ground_distance;
        rise_speed_goal = 0.12833333f;
        if (ground_clearance > 2.25f) {
            rise_speed_goal = 0.064166665f;
        } else if (ground_clearance > 1.8f) {
            rise_speed_goal = 0.08983333f;
        }
        if ((g_hero.anim_changing == 0) && (g_hero.anim_frame > 23.5f) && (g_hero.motion.displacement[2] < 0.0f) && (g_hero.air_frames != 0)) {
            qcopy(vec_a, g_hero.motion.pos);
            hero_apply_mode_transform_reversed((s32)((VecQuad*)vec_a), (s32)((VecQuad*)vec_a), -0.5f);
            vec_scale_to_length((s32) vec_e, (s32)((u8 *)&g_hero), 2.0f);
            make_hit_descriptor((s32) ((VecQuad*)vec_b), (s32) g_hero.moby, 0x10000, 2.0f, (s32) vec_e);
            vec_b[3] = HIT_PUSH_MARK;
            (*(u8*)((u8*)vec_c+9)) = 1;
            (*(u16*)((u8*)vec_c+10)) = 0x47;
            (*(u8*)((u8*)vec_c+8)) = 0;
            coll_process_hit(0.4f, (s32)((VecQuad*)vec_a), 0x10, (s32) g_hero.moby, (s32) ((VecQuad*)vec_b));
        }
        if (math_is_below_plane_within_depth(25.7f) != 0) {
            actuator_play_pattern(0x19);
            g_hero.item_hold_up_timer = 0x32;
            if (g_hero_override_flag != 0) {
                ((HeroView *)g_camera_l16_state)->f[0x180/4] = 0.1f;
                ((HeroView *)g_camera_l16_state)->i[0x188/4] = 0x1E;
                g_hero.charge_hit_timer = 0x23;
                ((HeroView *)g_camera_l16_state)->i[0x16C/4] = 0;
            }
        }
        attack_frames = g_hero.state_timer;
        dive_start_frame = 0xE;
        if (attack_frames < 9) {
            rise_velocity = g_hero.motion.velocity;
            vertical_speed = cam_get_view_space_height((s32) rise_velocity);
            ApproachValue((s32) &vertical_speed, rise_speed_goal, 0.041666668f);
            cam_set_view_space_height((s32) rise_velocity, (s32) rise_velocity, vertical_speed);
        } else if (attack_frames > dive_start_frame) {
            dive_velocity = g_hero.motion.velocity;
            hero_apply_mode_transform((s32) dive_velocity, (s32) dive_velocity, 0.036111113f);
            if (cam_get_view_space_height((s32) dive_velocity) < 0.0f) {
                g_hero.slam_descending = 1.0f;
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
    case HERO_STATE_WRENCH_THROW:                                      /* switch 1 */
    case HERO_STATE_AIMED_ATTACK:                                      /* switch 1 */
        g_hero.target_speed = 0.0f;
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_state_record_table[g_hero.attack_record].w[0x18/4])) {
            *(s8 *)((char *)&g_hero + 0x1239) = 2;
        }
        steering_locked = (g_hero.state.prev == HERO_STATE_LOOK) && (g_hero.state.prev_timer >= 0x15);
        if (steering_locked == 0) {
            if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
                use_turn_mode_1 = 0;
                if (g_hero.gravity_mode != HERO_GRAVITY_WORLD_DOWN) {
                    aim_direction = g_hero.melee_target_dir;
                    turn_delta = hero_get_direction_angle_delta((s32) aim_direction, 0);
                    wrapped_turn_delta = hero_get_direction_angle_delta((s32) aim_direction, 1);
                } else {
                    turn_delta = fast_subtract_rotations(g_hero.attack_target_yaw, g_hero.motion.rot[2]);
                    wrapped_turn_delta = math_shortest_angle_delta(1, g_hero.attack_target_yaw, g_hero.motion.rot[2]);
                }
                if (wrapped_turn_delta < 4.3633237f) {
                    use_turn_mode_1 = 1;
                }
                if (turn_delta > 0.0f) {
                    g_hero.anim_speed = (f32) (1.0f / (wrapped_turn_delta + 1.0f));
                }
                g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
                qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
                if (use_turn_mode_1 != 0) {
                    hero_steer_heading(1, 0.057f, 0.2f, 0.2821616f);
                } else {
                    hero_steer_heading(0, 0.057f, 0.2f, 0.2821616f);
                }
            } else {
                    may_select_target = 1;
                    if ((g_hero.state.current == HERO_STATE_AIMED_ATTACK) && (g_hero.state_timer >= 0xC)) {
                        may_select_target = 0;
                    } else if ((g_hero.anim_changing == 0) && (g_hero.anim_frame > 6.0f)) {
                        may_select_target = 0;
                    }
                    if (may_select_target != 0) {
                        if (g_hero.state.current == HERO_STATE_WRENCH_THROW) {
                            hero_l00_select_aim_target(14.0f, 0.52359885f, 0.78539824f);
                        } else {
                            UpdateHeroAimTarget(64.0f, 0.17453295f, 0.3490659f);
                        }
                    }
                }
        }
        if ((g_hero.anim_changing == 0) && ((*(u8*)((s8 *)((char *)g_hero.moby) + 0x43)) == 0x1A) && (math_is_below_plane_within_depth(33.0f) != 0)) {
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
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_state_record_table[g_hero.attack_record].w[0x20/4])) {
            *(s8 *)((char *)&g_hero + 0x1239) = 2;
        }
        attack_target = (s32)g_hero.melee_target;
        g_hero.target_speed = 0.0f;
        attack_record = (g_hero.attack_record * 0x2C) + (s32)g_hero_state_record_table;
        if ((attack_target != 0) && (g_hero.state_timer < 4)) {
            own_position = &g_hero.motion;
            target_gap = vec_distance_xy(attack_target + 0x10, (s32) own_position);
            if ((*(s32*)&g_hero_l16_block_flag) != 0) {
                target_gap = fast_vec_dist((s32)g_hero.melee_target + 0x10, (s32) own_position);
            }
            target_gap = target_gap - 0.5f;
            if (target_gap < 0.0f) {
                target_gap = 0.0f;
            }
            attack_kind = (*(s32*)((s8 *)(attack_record) + 4));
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
                    g_hero.speed_scale = lunge_scale;
                }
            }
        }
        lunge_kind = (*(s32*)((s8 *)(attack_record) + 4));
        switch (lunge_kind) {
        case 0:
            if (g_hero.anim_frame < 18.0f) {
                g_hero.target_speed = g_hero.speed_scale * 0.07333334f;
            }
            break;
        case 1:
            anim_time = g_hero.anim_frame;
            if ((g_hero.anim_changing != 0) || (anim_time < 9.0f)) {
                if (anim_time > 8.0f) {
                    g_hero.target_speed = g_hero.speed_scale * 0.050000004f;
                } else if (anim_time > 7.0f) {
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
        if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
        if (g_hero.gravity_mode != HERO_GRAVITY_WORLD_DOWN) {
            facing_delta = hero_get_direction_angle_delta((s32)g_hero.melee_target_dir, 0);
        } else {
            facing_delta = fast_subtract_rotations(g_hero.attack_target_yaw, g_hero.motion.rot[2]);
        }
        abs_facing_delta = math_fabs(facing_delta);
        if (((*(s32*)((s8 *)(attack_record) + 4)) == 1) && (facing_delta > 0.0f)) {
            g_hero.anim_speed = (f32) (1.0f / (abs_facing_delta + 1.0f));
        }
        g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
        qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
        hero_steer_heading(0, 0.05f, 0.2f, 0.2821616f);
    } else {
        may_auto_aim = 1;
        if (((*(s32*)((s8 *)(attack_record) + 4)) == 1) && (g_hero.anim_changing == 0) && (g_hero.anim_frame > 7.0f)) {
            may_auto_aim = 0;
        }
        if (may_auto_aim != 0) {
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
            lunge_velocity = g_hero.motion.velocity;
            hero_apply_mode_transform((s32) lunge_velocity, (s32) lunge_velocity, 0.015000001f);
        }
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
            break;
    case HERO_STATE_WALL_BONK:                                      /* switch 1 */
        ApproachValue((s32)&g_hero.ground_speed, 0.0f, 0.006666667f);
        if ((*(s32*)&g_hero_l16_block_flag) != 0) {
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
        if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
            g_hero.motion.move_yaw = g_hero.attack_target_yaw;
            hero_steer_heading(0, 0.05f, 0.2f, 0.2821616f);
        } else if (g_hero.state_timer < 4) {
            hero_l00_select_aim_target(11.0f, 0.8726647f, -1.0f);
        }
        lunge_start_frame = 0xA;
        follower_switch_frame = 0x12;
        attack_frame = g_hero.state_timer;
        g_hero.target_speed = 0.0f;
        if (attack_frame > lunge_start_frame) {
            if (attack_frame < 0x12) {
                g_hero.target_speed = 0.3f;
            }
        }
        if ((g_hero.state_timer == 8) && (g_hero.motion.platform_speed < 0.33333334f)) {
            follower_table = (char *)&g_hero + 0x18E0;
            level_init_pending_slot((s32) g_hero.moby, (s32) follower_table);
            level_append_record_to_table((s32) follower_table, 0x30, 2, 0.0f);
            level_append_record_to_table((s32) follower_table, 0x17, 4, 0.0f);
            level_append_record_to_table((s32) follower_table, 0xC, 6, 0.0f);
        }
        follower_mode = (g_hero.state_timer > follower_switch_frame) ? 5 : 0;
        moby_update_transform_history_followers((s32) ((char *)&g_hero + 0x18E0), follower_mode);
        if (g_hero.state_timer > lunge_start_frame) {
            hero_approach_speed(0.05277778f, 0.025f);
        }
        if (g_hero.heading_locked != 0) {
            hero_compute_push_direction(g_hero.attack_target_yaw);
        } else {
            hero_compute_push_direction(99999.0f);
        }
        if (g_hero.state.current == HERO_STATE_WALLOPER_ATTACK) {
            strike_frame = g_hero.state_timer;
            if ((strike_frame > lunge_start_frame) && (strike_frame < 0x16)) {
                weapon_moby = g_hero.items[0].moby;
                if (weapon_moby != 0) {
                    strike_origin = &g_hero.motion;
                    vec_d[0] = 2.0f * FastCos(g_hero.motion.rot[2]);
                    vec_d[1] = 2.0f * FastSin(g_hero.motion.rot[2]);
                    vec_d[2] = 1.3f;
                    make_hit_descriptor((s32)((VecQuad*)vec_a), (s32) g_hero.moby, 0x30000, 3.0f, (s32) ((VecQuad*)vec_d));
                    (*(u8*)((u8*)vec_b+9)) = 3;
                    vec_a[3] = HIT_PUSH_MARK;
                    (*(u8*)((u8*)vec_b+8)) = 0;
                    strike_angle = g_hero.motion.rot[2];
                    (*(u16*)((u8*)vec_b+10)) = (*(u16*)((s8 *)(weapon_moby) + 0xAA));
                    vec_e[0] = FastCos(strike_angle) * 0.8f;
                    strike_offset_y = FastSin(strike_angle) * 0.8f;
                    vec_e[2] = 0.55f;
                    vec_e[1] = strike_offset_y;
                    FastVecAdd((s32) vec_e, (s32) vec_e, (s32) strike_origin);
                    part_emit_effects_at_nearby_mobys((s32) weapon_moby, coll_process_hit(0.8f, (s32) vec_e, 0, (s32) weapon_moby, (s32)((VecQuad*)vec_a)));
                    strike_angle = FastAddRotations(g_hero.motion.rot[2], -0.8726647f);
                    vec_e[0] = FastCos(strike_angle) * 0.8f;
                    right_strike_offset_y = FastSin(strike_angle) * 0.8f;
                    vec_e[2] = 0.55f;
                    vec_e[1] = right_strike_offset_y;
                    FastVecAdd((s32) vec_e, (s32) vec_e, (s32) strike_origin);
                    part_emit_effects_at_nearby_mobys((s32) weapon_moby, coll_process_hit(0.8f, (s32) vec_e, 0, (s32) g_hero.moby, (s32)((VecQuad*)vec_a)));
                    strike_angle = FastAddRotations(g_hero.motion.rot[2], 0.8726647f);
                    vec_e[0] = FastCos(strike_angle) * 0.8f;
                    left_strike_offset_y = FastSin(strike_angle) * 0.8f;
                    vec_e[2] = 0.55f;
                    vec_e[1] = left_strike_offset_y;
                    FastVecAdd((s32) vec_e, (s32) vec_e, (s32) strike_origin);
                    part_emit_effects_at_nearby_mobys((s32) weapon_moby, coll_process_hit(0.8f, (s32) vec_e, 0, (s32) weapon_moby, (s32)((VecQuad*)vec_a)));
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
            if ((hero_slot_item_id(0) == ITEM_WRENCH) && ((g_hero.raw_stick_magnitude == 1.0f) || (g_hero.unk_410 != 0)) && (g_hero.item_anim_held == 0)) {
                qcopy(g_hero.run_start_dir, g_hero.motion.move_dir);
                g_hero.unk_410 = 1;
                g_hero.run_yaw = g_hero.motion.move_yaw;
            } else {
                qcopy(g_hero.run_start_dir, g_hero.rot_matrix);
                g_hero.run_yaw = g_hero.motion.rot[2];
            }
        }
        if (g_hero.impulse_speed > 0.0f) {
            impulse_vector = g_hero.move_impulse;
            hero_build_move_impulse(0.7f, 0.0f);
            (*(VecQuad*)vec_a) = *(VecQuad *)g_hero.move_impulse;
            impulse_speed = g_hero.target_speed + hero_get_speed_along_forward((s32)((VecQuad*)vec_a));
            g_hero.target_speed = impulse_speed;
            if (impulse_speed < 0.011666667f) {
                g_hero.target_speed = 0.011666667f;
            }
            vec_clear_128((s32) impulse_vector);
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
                abs_turn_angle = math_fabs(g_hero.motion.yaw_error);
                if (((g_hero.stick_magnitude < 0.9f) || ((g_hero.item_anim_held != 0) && (g_hero.run_quick_turn == 0))) && (abs_turn_angle > 0.78539824f)) {
                    accel_scale = 0.0f;
                }
                hero_set_turn_rates();
            }
        }
        hero_apply_mode_pose_offsets();
        UpdateHeroLeanAndSwayParameters();
        if (g_hero.run_quick_turn != 0) {
            skid_speed_cap = 0.09916667f - (math_fabs(g_hero.motion.yaw_error) * 0.029178405f);
            if (skid_speed_cap < 0.0f) {
                skid_speed_cap = 0.0f;
            }
            if (skid_speed_cap < g_hero.target_speed) {
                g_hero.target_speed = skid_speed_cap;
            }
        }
        acceleration = accel_scale * 0.005f;
        deceleration = 0.0055555557f;
        if (g_hero.run_quick_turn != 0) {
            skid_factor = 2.617994f - g_hero.motion.yaw_error;
            if (skid_factor > 1.0f) {
                skid_factor = 1.0f;
            }
            if (skid_factor < 0.2f) {
                skid_factor = 0.2f;
            }
            deceleration = 0.004722222f;
            g_hero.target_speed = (f32) (g_hero.target_speed * skid_factor);
        }
        abs_turn_angle_now = math_fabs(g_hero.motion.yaw_error);
        if ((g_hero.stick_magnitude < 0.75f) && (abs_turn_angle_now > 0.6108653f)) {
            turn_slowdown = 1.0f - (abs_turn_angle_now * 0.4f);
            if (turn_slowdown < 0.0f) {
                turn_slowdown = 0.0f;
            }
            g_hero.target_speed = (f32) (g_hero.target_speed * turn_slowdown);
        }
        hero_approach_speed(acceleration, deceleration);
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
        pad_clamp_stick_to_unit_range((s32)((VecQuad*)vec_a), (s32) ((char *)&g_hero + 0x9F0), 0.17f);
        steer_roll = (g_hero.stick_magnitude * 0.020362178f) * vec_a[0];
        if ((*(s32*)&g_hero_l16_block_flag) == 0) {
            if (g_hero.state_timer < 0x3C) {
                steer_roll *= 0.1f;
                g_hero.target_speed = 0.5f;
            }
        }
        if (g_hero.stick_magnitude > 0.2f) {
            hero_rotate_matrix(0.0f, 0.0f, steer_roll);
        }
        hero_approach_speed(0.027777778f, 0.004166667f);
        hero_compute_push_direction(99999.0f);
        if ((*(s32*)&g_hero_l16_block_flag) != 0) {
            qcopy(vec_b, g_hero.ground_point);
            hero_apply_mode_transform_reversed((s32) ((VecQuad*)vec_b), (s32) ((VecQuad*)vec_b), 0.17f);
            vec_spring_to_target((s32) g_hero.motion.pos, (s32) ((VecQuad*)vec_b), (s32) ((char *)&g_hero + 0xA00), 0.04f, 0.3f, 0.125f);
        } else {
            math_spring_float_to_goal((s32) &g_hero.motion.pos[2], (s32) ((char *)&g_hero + 0xA00), g_hero.ground_z + 0.17f, 0.04f, 0.3f, 0.125f);
        }
        FastVecScale((s32) ((VecQuad*)vec_b), (s32)g_hero.motion.displacement, 3.0f);
        FastVecAdd((s32) ((VecQuad*)vec_b), (s32) ((VecQuad*)vec_b), (s32)g_hero.motion.body_center);
        hit_count = coll_process_hit(0.57f, (s32) ((VecQuad*)vec_b), 0, (s32) g_hero.moby, 0);
        if (hit_count != 0) {
            FastVecScale((s32) ((VecQuad*)vec_c), (s32)g_hero.motion.displacement, 7.0f);
            for (hit_index = 0; hit_index < hit_count; hit_index++) {
                if (moby_is_in_special_class_range(((s32 *)g_blocker_moby_table)[hit_index]) != 0) {
                    moby_queue_hit(((s32 *)g_blocker_moby_table)[hit_index], (s32) g_hero.moby, 0x10000, (s32) &g_hero.motion, (s32) ((VecQuad*)vec_c), 1.0f);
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
        ((HeroView *)g_hero_l16_state_alias)->f[0x60/4] = (f32) -lean_angle;
        ((HeroView *)g_hero_l16_state_alias)->f[0x278/4] = half_lean;
        ((HeroView *)g_hero_l16_state_alias)->f[0x1C8/4] = half_lean;
        break;
    case HERO_STATE_GRIND:                                      /* switch 1 */
    case HERO_STATE_GRIND_JUMP:                                      /* switch 1 */
    case HERO_STATE_GRIND_RAIL_TRANSFER:                                      /* switch 1 */
    case HERO_STATE_GRIND_ATTACK:                                      /* switch 1 */
    case HERO_STATE_GRIND_HURT:                                      /* switch 1 */
        rail_state = g_hero.state.current;
        if (((u32) (rail_state - 0x28) >= 2U) && (rail_state != HERO_STATE_GRIND_HURT)) {
            snd_update_slot_object(0, (s32) g_hero.moby, 0);
        } else {
            voice_slot = g_hero.sound_slots[0];
            if (voice_slot != -1) {
                voice_record = VOICE_ROW(voice_slot);
                if (((s32)voice_record->voice.moby) == g_hero.moby) {
                    if ((voice_record->voice.state) != VOICE_FREE) {
                        snd_stop_voice(voice_slot);
                    }
                }
            }
            g_hero.sound_slots[0] = -1;
        }
        burst_state = g_hero.state.current;
        if ((burst_state == HERO_STATE_GRIND) || (burst_state == HERO_STATE_GRIND_ATTACK)) {
            qcopy(vec_a, g_hero.motion.pos);
            spark_angle = FastAddRotations(g_hero.rail_dir_yaw, math_random_signed_float_range(0.0f, 0.52359885f));
            spark_speed = math_random_float_range(0.06666667f, 0.116666675f);
            vec_b[0] = FastCos(spark_angle) * spark_speed;
            spark_velocity_y = FastSin(spark_angle) * spark_speed;
            vec_b[2] = 0.0f;
            vec_b[1] = spark_velocity_y;
            vec_b[2] = math_random_float_range(0.050000004f, 0.083333336f);
            vec_b[3] = -0.008333334f;
            part_spawn_white_flash((s32)((VecQuad*)vec_a), (s32) ((VecQuad*)vec_b), 0, -1.0f);
        }
        held_item_id = (void *)g_hero.items[0].item_id;
        can_lean_on_path = 0;
        item_poses_arm = ((&g_item_l16_record_table[g_item_slot_to_record[(s32)held_item_id]])->hold_type != 0);
        if ((s32)held_item_id == 0xD) {
            item_poses_arm = 0;
        }
        if (item_poses_arm != 0) {
            can_lean_on_path = g_hero.item_anim_held != 0;
        }
        rail_position = &g_hero.motion;
        find_nearest_path_point((s32)g_hero.rail_spline, (s32) rail_position, (s32) g_hero.rail_point, (s32) &g_hero.rail_segment, (s32) &g_hero.rail_seg_frac, g_hero.rail_spline_loops, 999.0f, 2.0f, 2.5f);
        if (g_hero.rail_switching != 0) {
            find_nearest_path_point((s32)g_hero.transfer_from_spline, (s32) rail_position, (s32) g_hero.prev_rail_point, (s32) &g_hero.prev_rail_segment, (s32) &g_hero.prev_rail_seg_frac, g_hero.transfer_from_loops, 999.0f, 2.0f, 2.5f);
        }
        off_rail = 0;
        if (g_hero.ground_distance > 1.0699999f) {
            fall_state = g_hero.state.current;
            if ((fall_state != HERO_STATE_GRIND_JUMP) && (fall_state != HERO_STATE_GRIND_HURT) && (g_hero.rail_switching == 0)) {
                off_rail = g_hero.control_mode_timer >= 0x1F;
            }
        }
        if (off_rail != 0) {
            g_hero.unk_6C8 = (s32) (g_hero.unk_6C8 + 1);
        } else {
            g_hero.unk_6C8 = 0;
        }
        fall_frames = g_hero.rail_off_frames;
        if (((fall_frames != 0) && ((g_hero.rail_off_frames = fall_frames + 1) != 0)) || (off_rail != 0)) {
            qcopy(g_hero.motion.velocity, g_hero.motion.resolved_velocity);
            hero_base = ((void*)((char *)&g_hero + 0xF0)) - 0xF0;
            if ((u32) ((*(s32*)((s8 *)(hero_base) + 0x2294)) - 0x28) < 2U) {
                ApplyHeroGravityAndJumpMotion();
            } else {
                (*(f32*)((s8 *)(hero_base) + 0xF8)) = (f32) ((*(f32*)((s8 *)(hero_base) + 0xF8)) - 0.0061111115f);
            }
        } else {
            path_direction = (f32) g_hero.grind_direction;
            travel_distance = g_hero.grind_speed * path_direction;
            if (g_hero.state.current == HERO_STATE_GRIND_HURT) {
                travel_distance = g_hero.grind_recoil_speed * path_direction;
            }
            Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32)((VecQuad*)vec_a), (s32) &g_hero.rail_segment, (s32) &g_hero.rail_seg_frac, g_hero.rail_spline_loops, travel_distance);
            if (g_hero.rail_switching != 0) {
                Spline_AdvanceByDistance((s32)g_hero.transfer_from_spline, (s32) ((VecQuad*)vec_b), (s32) &g_hero.prev_rail_segment, (s32) &g_hero.prev_rail_seg_frac, g_hero.transfer_from_loops, travel_distance);
            }
            if (g_hero.control_mode_timer >= 0x5B) {
                lookahead_distance = g_hero.motion.full_speed * 30.0f;
                qcopy(vec_c, g_hero.motion.pos);
                probe_path_index = g_hero.rail_segment;
                probe_path_offset = g_hero.rail_seg_frac;
                probe_result = Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32) ((VecQuad*)vec_c), (s32) &probe_path_index, (s32) &probe_path_offset, g_hero.rail_spline_loops, lookahead_distance);
                qcopy(vec_d, g_hero.motion.pos);
                probe_path_index = g_hero.rail_segment;
                probe_path_offset = g_hero.rail_seg_frac;
                if ((((probe_result | Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32) ((VecQuad*)vec_d), (s32) &probe_path_index, (s32) &probe_path_offset, g_hero.rail_spline_loops, lookahead_distance + 0.1f)) == 0) || (g_hero.rail_spline_loops != 0)) && (g_hero.state.current == HERO_STATE_GRIND)) {
                    bank_angle = fast_subtract_rotations(g_hero.rail_dir_yaw, fast_arc_tan(vec_d[0] - vec_c[0], vec_d[1] - vec_c[1])) * 0.47f;
                    if (bank_angle > 0.78539824f) {
                        bank_angle = 0.78539824f;
                    }
                    if (bank_angle < -0.78539824f) {
                        bank_angle = -0.78539824f;
                    }
                    cam_set_limits_first(0.03f, 0.2f);
                    if (g_hero.grind_anim_variant != 0) {
                        (*(f32*)&g_hero_signed_value) = -bank_angle;
                    } else {
                        (*(f32*)&g_hero_signed_value) = bank_angle;
                    }
                }
            }
            pose_state = g_hero.state.current;
            if ((pose_state != HERO_STATE_GRIND_JUMP) && (pose_state != HERO_STATE_GRIND_HURT) && (pose_state != HERO_STATE_GRIND_RAIL_TRANSFER)) {
                (*(f32*)&g_hero_l16_speed_value) = fast_arc_tan(vec_length_xy((s32) g_hero.motion.displacement), g_hero.motion.displacement[2]);
            }
            if (item_poses_arm != 0) {
                camera_blend = 0.3f;
                cam_set_limits_fourth(0.017f, camera_blend);
                cam_set_limits_second(0.027f, camera_blend);
                cam_set_limits_third(0.027f, camera_blend);
                aim_target = (s32)g_hero.grind_look_moby;
                if (aim_target != 0) {
                    FastVecSub((s32) ((VecQuad*)vec_c), aim_target + 0x10, (s32) g_hero.motion.pos);
                    matrix_mul_vec3((s32) ((VecQuad*)vec_c), (s32) ((VecQuad*)vec_c), (s32) g_hero.inv_rot_matrix);
                    aim_yaw = fast_arc_tan(vec_c[0], vec_c[1]);
                    if ((*(u8*)((s8 *)((char *)g_hero.moby) + 0x42)) == 0x31) {
                        aim_yaw = fast_subtract_rotations(aim_yaw, 1.5707965f);
                        arm_yaw_scale = 0.2f;
                    } else {
                        aim_yaw = fast_subtract_rotations(aim_yaw, -1.5707965f);
                        arm_yaw_scale = 0.5f;
                    }
                    ((HeroView *)g_hero_l16_state_alias)->f[0x1C8/4] = (f32) (aim_yaw * arm_yaw_scale);
                    ((HeroView *)g_hero_l16_state_alias)->f[0x278/4] = (f32) (aim_yaw * camera_blend);
                } else {
                    hero_anim_id = (*(u8*)((s8 *)((char *)g_hero.moby) + 0x43));
                    if (hero_anim_id == 0x31) {
                        lean_scale = 0.58823526f;
                        first_arm_angle = FastAddRotations(-0.8203048f, g_hero.rail_lean);
                        base_arm_angle = 0.73303837f;
                        ((HeroView *)g_hero_l16_state_alias)->f[0x278/4] = first_arm_angle;
                        ((HeroView *)g_hero_l16_state_alias)->f[0x118/4] = FastAddRotations(base_arm_angle, g_hero.rail_lean * lean_scale);
                        ((HeroView *)g_hero_l16_state_alias)->f[0x1C8/4] = FastAddRotations(base_arm_angle, g_hero.rail_lean * lean_scale);
                    } else if (hero_anim_id == 0x48) {
                        lean_scale = 0.5f;
                        first_arm_angle = FastAddRotations(0.13962635f, g_hero.rail_lean);
                        base_arm_angle = -0.06981318f;
                        ((HeroView *)g_hero_l16_state_alias)->f[0x278/4] = first_arm_angle;
                        ((HeroView *)g_hero_l16_state_alias)->f[0x118/4] = FastAddRotations(base_arm_angle, g_hero.rail_lean * lean_scale);
                        ((HeroView *)g_hero_l16_state_alias)->f[0x1C8/4] = FastAddRotations(base_arm_angle, g_hero.rail_lean * lean_scale);
                    } else if (hero_anim_id == 0x47) {
                        lean_scale = 0.58823526f;
                        first_arm_angle = FastAddRotations(-0.8203048f, g_hero.rail_lean);
                        base_arm_angle = 0.73303837f;
                        ((HeroView *)g_hero_l16_state_alias)->f[0x278/4] = first_arm_angle;
                        ((HeroView *)g_hero_l16_state_alias)->f[0x118/4] = FastAddRotations(base_arm_angle, g_hero.rail_lean * lean_scale);
                        ((HeroView *)g_hero_l16_state_alias)->f[0x1C8/4] = FastAddRotations(base_arm_angle, g_hero.rail_lean * lean_scale);
                    }
                }
            }
            next_node = path_advance_index((s32)g_hero.rail_spline, g_hero.rail_segment, g_hero.grind_direction, g_hero.rail_spline_loops);
            FastVecSub((s32) ((VecQuad*)vec_c), (s32) &((VecQuad *)g_hero.rail_spline)[next_node + 1], (s32)((VecQuad*)vec_a));
            if (FastVecLength((s32) ((VecQuad*)vec_c)) < 0.001f) {
                if (g_hero.rail_segment == next_node) {
                    g_hero.rail_off_frames = 1;
                } else {
                    goto block_807;
                }
            } else {
                g_hero.rail_dir_yaw = fast_arc_tan(vec_c[0], vec_c[1]);
                g_hero.rail_pitch = fast_arc_tan(vec_length_xy((s32) ((VecQuad*)vec_c)), M2C_BITWISE(f32, vec_c[2]));
block_807:
                g_hero.motion.move_yaw = FastAddRotations(g_hero.rail_dir_yaw, g_hero.grind_yaw_offset);
                hero_steer_heading(0, 0.015f, 0.15f, 0.10471977f);
                steer_state = g_hero.state.current;
                if ((((u32) (steer_state - 0x28) < 2U) && (g_hero.frames_since_landing == 0)) || (steer_state == HERO_STATE_GRIND_HURT)) {
                    if (g_hero.rail_gap_jump != 0) {
                        switch_heading = fast_arc_tan(g_hero.jump_target_pos[0] - g_hero.motion.pos[0], g_hero.jump_target_pos[1] - g_hero.motion.pos[1]);
                        if (FastDiffRots(g_hero.motion.rot[2], switch_heading) < 1.5707965f) {
                            g_hero.motion.move_yaw = switch_heading;
                            hero_steer_heading(0, 0.04f, 0.2f, 0.10471977f);
                        }
                    }
                    if ((g_hero.rail_switching != 0) && (g_hero.rail_transfer_frames < 0x31)) {
                        FastVecSub((s32) ((VecQuad*)vec_c), (s32)((VecQuad*)vec_a), (s32) ((VecQuad*)vec_b));
                        blend_frames = g_hero.rail_transfer_frames + 1;
                        g_hero.rail_transfer_frames = blend_frames;
                        FastVecScale((s32) ((VecQuad*)vec_c), (s32) ((VecQuad*)vec_c), (f32) blend_frames * 0.020833334f);
                        previous_blend = (f32) (g_hero.rail_transfer_frames - 1) * 0.020833334f;
                        FastVecSub((s32) ((VecQuad*)vec_d), (s32)((VecQuad*)vec_a), (s32) ((VecQuad*)vec_b));
                        FastVecScale((s32) ((VecQuad*)vec_d), (s32) ((VecQuad*)vec_d), previous_blend);
                        g_hero.motion.pos[2] = (f32) (g_hero.motion.pos[2] + (M2C_BITWISE(f32, vec_c[2]) - vec_d[2]));
                        FastVecAdd((s32) ((VecQuad*)vec_d), (s32) ((VecQuad*)vec_b), (s32) ((VecQuad*)vec_c));
                        FastVecSub((s32) ((VecQuad*)vec_c), (s32) ((VecQuad*)vec_d), (s32) g_hero.motion.pos);
                        g_hero.motion.velocity[0] = vec_c[0];
                        g_hero.motion.velocity[1] = vec_c[1];
                        FastVecSub((s32) ((VecQuad*)vec_c), (s32)((VecQuad*)vec_a), (s32) g_hero.rail_point);
                        path_height = g_hero.rail_point[2];
                        new_height = g_hero.motion.pos[2] + M2C_BITWISE(f32, vec_c[2]);
                        g_hero.motion.pos[2] = new_height;
                        if (new_height < path_height) {
                            if (g_hero.rail_transfer_frames < 0x31) {
                                if (new_height < path_height) {
                                    g_hero.motion.pos[2] = path_height;
                                }
                            }
                        }
                    } else {
                        FastVecSub((s32) ((VecQuad*)vec_c), (s32)((VecQuad*)vec_a), (s32)g_hero.rail_point);
                        g_hero.motion.velocity[0] = vec_c[0];
                        g_hero.motion.velocity[1] = vec_c[1];
                        g_hero.motion.pos[2] = (f32) (g_hero.motion.pos[2] + M2C_BITWISE(f32, vec_c[2]));
                        FastVecSub((s32) ((VecQuad*)vec_d), (s32)g_hero.rail_point, (s32)g_hero.motion.pos);
                        vec_d[2] = 0.0f;
                        if (FastVecLength((s32) ((VecQuad*)vec_d)) > 0.016666668f) {
                            vec_scale_to_length((s32) ((VecQuad*)vec_d), (s32) ((VecQuad*)vec_d), 0.016666668f);
                        }
                        g_hero.motion.pos[0] = (f32) (g_hero.motion.pos[0] + vec_d[0]);
                        g_hero.motion.pos[1] = (f32) (g_hero.motion.pos[1] + vec_d[1]);
                    }
                    if (g_hero.state.current == HERO_STATE_GRIND_HURT) {
                        g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - 0.006388889f);
                    } else {
                        ApplyHeroGravityAndJumpMotion();
                    }
                } else {
                    g_hero.rail_switching = 0;
                    lean_input = 0.0f;
                    if ((g_hero.stick_magnitude > 0.2f) && (can_lean_on_path != 0)) {
                        hero_resolve_stick_direction(1.0f, 0);
                        lean_input = fast_subtract_rotations(g_hero.motion.move_yaw, g_hero.rail_dir_yaw);
                        if (lean_input > 0.78539824f) {
                            lean_input = 0.78539824f;
                        } else if (lean_input < -0.78539824f) {
                            lean_input = -0.78539824f;
                        }
                    }
                    math_approach_with_velocity((s32)&g_hero.rail_lean, lean_input, (s32)&g_hero.grind_lean_vel, 0.015f, 0.3f, 0.0f, 0);
                    ApproachValue((s32)&g_hero.grind_base_speed, 0.20000002f, 0.004166667f);
                    lead_path_index = g_hero.rail_segment;
                    lead_path_offset = g_hero.rail_seg_frac;
                    qcopy(vec_c, g_hero.motion.pos);
                    Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32) ((VecQuad*)vec_c), (s32) &lead_path_index, (s32) &lead_path_offset, g_hero.rail_spline_loops, 0.3f);
                    slope_angle = fast_arc_tan(vec_distance_xy((s32)g_hero.rail_point, (s32) ((VecQuad*)vec_c)), M2C_BITWISE(f32, vec_c[2]) - g_hero.rail_point[2]);
                    if (slope_angle > 0.0f) {
                        slope_boost = slope_angle * -0.07957746f;
                        if (slope_angle > 0.26179942f) {
                            g_hero.grind_pose = 0;
                        } else if ((slope_angle < 0.13962635f) && (g_hero.grind_pose == 0)) {
                            g_hero.grind_pose = -1;
                        }
                    } else {
                        slope_boost = -slope_angle * 0.38197184f;
                        if (slope_angle < -0.19198623f) {
                            g_hero.grind_pose = 1;
                        } else if ((slope_angle > -0.122173056f) && (g_hero.grind_pose == 1)) {
                            g_hero.grind_pose = -1;
                        }
                    }
                    if (g_hero.grind_slope_speed < slope_boost) {
                        ApproachValue((s32) &g_hero.grind_slope_speed, slope_boost, 0.0022222223f);
                    } else {
                        ApproachValue((s32) &g_hero.grind_slope_speed, slope_boost, 0.00055555557f);
                    }
                    if (g_hero.grind_slope_speed > 0.20000002f) {
                        g_hero.grind_slope_speed = 0.20000002f;
                    }
                    if (g_hero.grind_slope_speed < -0.041666668f) {
                        g_hero.grind_slope_speed = -0.041666668f;
                    }
                    path_speed = g_hero.grind_base_speed + g_hero.grind_slope_speed;
                    g_hero.grind_speed = path_speed;
                    if (path_speed < 0.0f) {
                        g_hero.grind_speed = 0.0f;
                    }
                    rail_point = g_hero.rail_point;
                    FastVecSub((s32) g_hero.motion.velocity, (s32)((VecQuad*)vec_a), (s32) rail_point);
                    swing_position = &g_hero.motion;
                    FastVecSub((s32) ((VecQuad*)vec_c), (s32) rail_point, (s32) swing_position);
                    negated_path_gap = -FastVecLength((s32) ((VecQuad*)vec_c));
                    math_spring_float_to_goal((s32) &negated_path_gap, (s32) &g_hero.rail_pull_speed, 0.0f, 0.03f, 0.3f, 0.116666675f);
                    rope_gap = FastVecLength((s32) ((VecQuad*)vec_c));
                    if (rope_gap < g_hero.rail_pull_speed) {
                        g_hero.rail_pull_speed = rope_gap;
                    }
                    max_rope_gap = g_hero.rail_pull_speed;
                    if (max_rope_gap < rope_gap) {
                        vec_scale_to_length((s32) ((VecQuad*)vec_c), (s32) ((VecQuad*)vec_c), max_rope_gap);
                    }
                    FastVecAdd((s32) swing_position, (s32) swing_position, (s32) ((VecQuad*)vec_c));
                    hero_height = g_hero.motion.pos[2];
                    path_floor_height = g_hero.rail_point[2];
                    if (hero_height < path_floor_height) {
                        if (g_hero.ground_distance < 1.0f) {
                            if (hero_height < path_floor_height) {
                                g_hero.motion.pos[2] = path_floor_height;
                            }
                        }
                    }
                }
                if (g_hero.state.current == HERO_STATE_GRIND_ATTACK) {
                    if (g_hero.state_timer < 0x14) {
                        knock_angle = FastAddRotations(g_hero.rail_dir_yaw, math_random_signed_float_range(0.3490659f, 0.6108653f));
                        vec_f[0] = FastCos(knock_angle);
                        vec_f[1] = FastSin(knock_angle);
                        vec_f[2] = 0.0f;
                        make_hit_descriptor((s32) ((VecQuad*)vec_c), (s32) g_hero.moby, 0x10000, 1.0f, (s32) vec_f);
                        qcopy(vec_g, g_hero.motion.pos);
                        vec_g[2] += 0.6f;
                        coll_process_hit(1.0f, (s32) ((VecQuad*)vec_g), 0x10, (s32) g_hero.moby, (s32) ((VecQuad*)vec_c));
                    }
                }
            }
        }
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
        FastVecSub((s32) ((VecQuad*)vec_g), (s32)g_hero.ledge_hang_pos, (s32)g_hero.unk_550);
        vec_clear_128((s32)g_hero.motion.velocity);
        if (g_hero.state.current == HERO_STATE_LEDGE_SHIMMY_POSITIVE_YAW) {
            FastVecCross((s32) vec_e, (s32)g_hero.gravity_dir, (s32) ((VecQuad*)vec_g));
        } else {
            FastVecCross((s32) vec_e, (s32) ((VecQuad*)vec_g), (s32)g_hero.gravity_dir);
        }
        vec_scale_to_length((s32) vec_e, (s32) vec_e, 0.2f);
        FastVecAdd((s32) vec_f, (s32)g_hero.motion.pos, (s32) vec_e);
        if ((ProbeLedgeGrab((s32)&g_hero.motion, (s32)g_hero.motion.rot, 0) != 0) && (ProbeLedgeGrab((s32) vec_f, (s32)g_hero.motion.rot, (s32)((VecQuad*)vec_a)) != 0)) {
            FastVecSub((s32)g_hero.motion.velocity, (s32)((VecQuad*)vec_a), (s32)g_hero.motion.pos);
            table_offset = FloatToInt(g_hero.anim_frame) * 4;
            table_base = (s32)g_hero_l16_state_data;
            vec_scale_to_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, *(f32*)(table_offset + table_base) * 0.5f);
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
        if (g_hero.state.current == HERO_STATE_GRAPPLE_SWING_FALL) {
            pitch_goal = 0.0f;
            if (g_hero.ground_distance > 4.0f) {
                pitch_goal = 0.43633235f;
            }
            qcopy(vec_a, g_hero.motion.rot);
            math_approach_with_velocity((s32) &vec_a[1], pitch_goal, (s32) &g_hero.motion.rot_spring_vel[1], 0.02f, 0.3f, 0.043633237f, 0);
            math_approach_with_velocity((s32)((VecQuad*)vec_a), 0.0f, (s32) g_hero.motion.rot_spring_vel, 0.02f, 0.3f, 0.043633237f, 0);
            hero_start_pose_offset(g_hero.motion.rot_spring_vel[0], g_hero.motion.rot_spring_vel[1], 0.0f);
            if (g_hero.ground_distance > 1.0f) {
                g_hero.state.step = 1;
            }
        }
        hero_refresh_speed_from_timer();
        if (g_hero.move_lock_timer == 0) {
            UpdateHeroVelocityForStateWithYawSpring();
        }
        air_velocity = g_hero.motion.velocity;
        hero_apply_mode_pose_offsets();
        hero_build_move_impulse(0.7f, 0.0f);
        hero_apply_mode_transform((s32) air_velocity, (s32) air_velocity, g_hero.fall_state_gravity);
        if (cam_get_view_space_height((s32) air_velocity) < -0.8333334f) {
            cam_set_view_space_height((s32) air_velocity, (s32) air_velocity, -0.8333334f);
        }
        break;
    case HERO_STATE_FATAL_FALL:                                      /* switch 1 */
        g_hero.item_use_locked = 1;
        coast_velocity = g_hero.motion.velocity;
        ApproachValue((s32) &g_hero.fatal_fall_roll_rate, g_hero.pivot_rot_x_target, 0.0024240687f);
        ApproachValue((s32) &g_hero.fixed_pivot_rot_y, g_hero.fatal_fall_tumble_target_y, 0.0024240687f);
        hero_start_pose_offset(g_hero.fatal_fall_roll_rate, g_hero.fixed_pivot_rot_y, 0.0f);
        func_L00_002EE4D8((s32) coast_velocity, (s32) coast_velocity, vec_length_xy((s32) coast_velocity) * 0.9f);
        hero_apply_mode_transform((s32) coast_velocity, (s32) coast_velocity, g_hero.fall_state_gravity);
        if (cam_get_view_space_height((s32) coast_velocity) < -0.8333334f) {
            cam_set_view_space_height((s32) coast_velocity, (s32) coast_velocity, -0.8333334f);
        }
        break;
    case HERO_STATE_LEVITATOR:                                      /* switch 1 */
        snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        gauge_angle = (f32) math_lerp_int(0x2D0, 0xB4, g_hero.levitator_power * 0.02f) * 0.00029088825f;
        gauge_popup_show(2, math_update_angle_and_blend((s32) ((char *)&g_hero + 0x5A0), 0x60FFFFFF, 0x40FFC0A0, gauge_angle), 0, 1.0f - (g_hero.levitator_power * 0.02f));
        button_held = (s32) ((PadDwords *)&g_pad_state)->held_pressed.l & PAD_CROSS;
        if (g_hero.levitator_power == 0.0f) {
            button_held = 0;
        }
        if (button_held != 0) {
            ApproachValue((s32) &g_hero.levitator_power, 0.0f, 0.1f);
            hover_velocity = g_hero.motion.velocity;
            cam_offset_point_in_view_space((s32) hover_velocity, (s32) hover_velocity, 0.025f);
        } else {
            ApproachValue((s32) &g_hero.levitator_power, 0.0f, 0.02f);
        }
        if (g_pad_state.pressed & PAD_CROSS) {
            ApproachValue((s32)&g_hero.levitator_power, 0.0f, 0.5f);
        }
        hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0075000003f);
        if (cam_get_view_space_height((s32)g_hero.motion.velocity) > 0.10000001f) {
            cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.10000001f);
        }
        if (cam_get_view_space_height((s32)g_hero.motion.velocity) < -0.20000002f) {
            cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, -0.20000002f);
        }
        vertical_velocity = cam_get_view_space_height((s32)g_hero.motion.velocity);
        if ((g_hero.levitator_power > 25.0f) && (g_hero.levitator_low_frames < 0x5A) && (vertical_velocity < 0.0f) && (hover_clearance = g_hero.ground_distance, (hover_clearance < 1.2f))) {
            hover_damping = (hover_clearance - 0.25f) * 1.0526315f;
            g_hero.levitator_low_frames = (s16) ((u16) g_hero.levitator_low_frames + 1);
            if (hover_damping < 0.0f) {
                hover_damping = 0.0f;
            }
            cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, vertical_velocity * hover_damping);
            if (g_hero.ground_distance < 0.25f) {
                math_spring_float_to_goal((s32)&g_hero.motion.pos[2], (s32)&g_hero.levitator_power_vel, g_hero.ground_z + 0.25f, 0.027f, 0.3f, 0.083333336f);
            }
        } else if (vertical_velocity > 0.0f) {
            g_hero.levitator_low_frames = 0;
        }
        (*(f32*)&g_hero_l16_view_height) = cam_get_view_space_height((s32)g_hero.motion.velocity);
        hero_apply_mode_pose_offsets();
        hero_resolve_stick_direction(g_hero.stick_magnitude * 0.20000002f, 0);
        if (g_hero.stick_magnitude < 0.2f) {
            g_hero.motion.move_yaw = (f32) g_hero.motion.rot[2];
        }
        hero_steer_heading(0, 0.027f, 0.3f, g_hero.stick_magnitude * 0.087266475f);
        drift_accel = 0.0013888889f;
        if (g_hero.stick_magnitude < 0.2f) {
            drift_accel = 0.00055555557f;
        }
        hero_approach_velocity(drift_accel);
        break;
    case HERO_STATE_PACK_GLIDE:                                       /* switch 1 */
        if (hero_slot_item_id(3) == ITEM_HELI_PACK) {
            other_voice_slot = g_hero.sound_slots[4];
            if (other_voice_slot != -1) {
                other_voice_record = VOICE_ROW(other_voice_slot);
                if ((((s32)other_voice_record->voice.moby) == g_hero.moby) && ((other_voice_record->voice.state) != VOICE_FREE)) {
                    snd_stop_voice(other_voice_slot);
                }
            }
            g_hero.sound_slots[4] = -1;
            snd_update_slot_object(3, (s32) g_hero.moby, 2);
        } else {
            loop_voice_slot = g_hero.sound_slots[3];
            if (loop_voice_slot != -1) {
                loop_voice_record = VOICE_ROW(loop_voice_slot);
                if ((((s32)loop_voice_record->voice.moby) == g_hero.moby) && ((loop_voice_record->voice.state) != VOICE_FREE)) {
                    snd_stop_voice(loop_voice_slot);
                }
            }
            g_hero.sound_slots[3] = -1;
            snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        }
        glide_speed = 0.050000004f;
        if (g_hero.items[3].item_id == ITEM_THRUSTER_PACK) {
            glide_speed = 0.083333336f;
        }
        sink_scale = 0.72f;
        sink_scale_override = g_hero.glide_boost;
        if (g_hero.hover_active != 0) {
            glide_speed = 0.12833333f;
            sink_scale = 0.98640007f;
        }
        if (sink_scale_override != 0.0f) {
            sink_scale = sink_scale_override;
        }
        glide_velocity = g_hero.motion.velocity;
        glide_vertical_speed = cam_get_view_space_height((s32) glide_velocity);
        hero_resolve_stick_direction(glide_speed, 0);
        hero_steer_heading(0, 0.025f, 0.3f, 0.20943955f);
        hero_approach_speed(0.004166667f, 0.0019444445f);
        hero_compute_push_direction(99999.0f);
        hero_apply_mode_pose_offsets();
        cam_project_vector_onto_view_plane((s32) glide_velocity, (s32) glide_velocity);
        math_spring_float_to_goal((s32) &glide_vertical_speed, (s32) ((char *)&g_hero + 0xA98), -glide_speed * sink_scale, 0.025f, 0.3f, 0.28333336f);
        hero_apply_mode_transform((s32) glide_velocity, (s32) glide_velocity, -glide_vertical_speed);
        glide_height = g_hero.motion.pos[2];
        if (glide_height < g_hero.smoothed_ground_z) {
            ApproachValue((s32) &g_hero.smoothed_ground_z, glide_height, 0.06666667f);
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
        if ((g_hero.state.current == HERO_STATE_LEDGE_JUMP) && (g_hero.pack_disabled == 0) && (g_hero.items[3].item_id == ITEM_THRUSTER_PACK)) {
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
        jump_frames = g_hero.state_timer;
        if (jump_frames == launch_frame) {
            qcopy(g_hero.fall_look_point, g_hero.motion.pos);
        }
        if ((g_hero.frames_since_landing != 0) || ((jump_frames < launch_frame) && (jump_state = g_hero.state.current, (jump_state != HERO_STATE_HIGH_JUMP)) && (jump_state != HERO_STATE_PACK_LONG_JUMP) && (jump_state != HERO_STATE_JUMP_12) && (jump_state != HERO_STATE_WALL_JUMP) && (jump_state != HERO_STATE_LEDGE_JUMP) && (jump_state != HERO_STATE_JUMP_137) && (jump_state != HERO_STATE_CLANK_LEDGE_JUMP))) {
            hero_steer_heading(0, 0.015f, 0.2f, 0.2501639f);
            saved_speed = g_hero.ground_speed;
            if ((u8) g_hero.frames_since_landing >= 2U) {
                g_hero.ground_speed = (f32) (saved_speed * 0.4f);
            }
            if (g_hero.locked_on != 0) {
                hero_compute_push_direction(g_hero.lock_yaw);
            } else {
                hero_compute_push_direction(99999.0f);
            }
            g_hero.ground_speed = saved_speed;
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
                early_flip_frames = g_hero.state_timer;
                if (early_flip_frames < (g_hero.takeoff_frame + 4)) {
                    cam_offset_point_by_side_direction((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, (f32) early_flip_frames * 0.0044444446f);
                }
            }
            if (g_hero.state.current == HERO_STATE_PACK_JUMP) {
                long_flip_frames = g_hero.state_timer;
                if (long_flip_frames < 0x22) {
                    cam_offset_point_by_side_direction((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, (f32) long_flip_frames * 0.014722222f);
                }
            }
            if ((g_hero.state_timer < 0xA) && (g_hero.stick_magnitude > 0.2f)) {
                qcopy(vec_a, g_hero.motion.pos);
                cam_offset_point_in_view_space((s32)((VecQuad*)vec_a), (s32)((VecQuad*)vec_a), 0.5f);
                cam_offset_point_by_side_direction((s32) ((VecQuad*)vec_b), (s32)((VecQuad*)vec_a), 0.95f);
                if (CollLine((s32)((VecQuad*)vec_a), (s32) ((VecQuad*)vec_b), 4, (s32) g_hero.moby, 0) != 0) {
                    g_hero.jump_blocked_ahead = 1;
                }
            }
        } else {
            UpdateHeroVelocityForStateWithYawSpring();
        }
        ground_height = g_hero.ground_z;
        tracked_ground_height = g_hero.smoothed_ground_z;
        if (tracked_ground_height < ground_height) {
            raised_ground_height = tracked_ground_height + 0.10000001f;
            g_hero.smoothed_ground_z = raised_ground_height;
            if (ground_height < raised_ground_height) {
                g_hero.smoothed_ground_z = ground_height;
            }
        }
        current_height = g_hero.motion.pos[2];
        if (current_height < g_hero.smoothed_ground_z) {
            g_hero.smoothed_ground_z = current_height;
        }
        if ((g_hero.takeoff_frame < g_hero.state_timer) && (cam_get_view_space_height((s32) g_hero.motion.velocity) < 0.001f) && ((g_hero.velocity_keys_active == 0) || (g_hero.state_timer > g_hero.velocity_keys_end_frame)) && ((g_hero.state.current != HERO_STATE_DOUBLE_JUMP) || (g_hero.state_timer >= 0x12))) {
            pending_value = g_hero.fall_gravity;
            g_hero.past_jump_apex = 1U;
            if (pending_value != 0.0f) {
                g_hero.jump_gravity = pending_value;
            }
        }
        if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            hero_apply_mode_pose_offsets();
        }
        landing_state = g_hero.state.current;
        if ((landing_state == HERO_STATE_PACK_LONG_JUMP) || (landing_state == HERO_STATE_THRUSTER_JUMP)) {
            moby_update_transform_history_followers((s32) ((char *)&g_hero + 0x18E0), (g_hero.state_timer < 0xD) ? 0 : 2);
        }
        if (g_hero.state.current == HERO_STATE_BOUNCE_JUMP) {
            moby_update_transform_history_followers((s32) ((char *)&g_hero + 0x18E0), (g_hero.state_timer < 0xE) ? 0 : 2);
        }
        if (g_hero.state.current == HERO_STATE_PACK_LONG_JUMP) {
            if (g_hero.state_timer >= 9) {
                if (g_hero.anim_frame < 28.0f) {
                    hero_build_relative_point((s32)((VecQuad*)vec_a), 1, 0.8f, 0.0f, 0.3f);
                    kick_hit_count = coll_process_hit(0.9f, (s32)((VecQuad*)vec_a), 0, (s32) g_hero.moby, 0);
                    if (kick_hit_count != 0) {
                        FastVecScale((s32) ((VecQuad*)vec_b), (s32) g_hero.motion.displacement, 7.0f);
                        for (kick_hit_index = 0; kick_hit_index < kick_hit_count; kick_hit_index++) {
                            if (moby_is_in_special_class_range(((s32 *)g_blocker_moby_table)[kick_hit_index]) != 0) {
                                moby_queue_hit(((s32 *)g_blocker_moby_table)[kick_hit_index], (s32) g_hero.moby, 0x10000, (s32) &g_hero.motion, (s32) ((VecQuad*)vec_b), 1.0f);
                            }
                        }
                    }
                }
            }
        }
        if ((g_hero.state.current == HERO_STATE_BURN_JUMP) && (g_hero.past_jump_apex == 0) && (g_hero.motion.velocity[2] > 0.025000002f)) {
            EmitHeroTimedEffects();
        }
        ApplyHeroGravityAndJumpMotion();
        ProbeHeroAirborneWallContact();
        break;
    case HERO_STATE_HURT:                                      /* switch 1 */
        slide_speed = cam_get_view_space_vector_length((s32)g_hero.motion.velocity);
        friction = 0.0011111111f;
        if ((g_hero.air_frames == 0) && (g_hero.state_timer >= 0xB)) {
            friction = 0.0027777778f;
        }
        slide_speed = slide_speed - friction;
        if (slide_speed < 0.0f) {
            slide_speed = 0.0f;
        }
        if (g_hero.on_magnet_ground != 0) {
            hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        }
        slide_velocity = g_hero.motion.velocity;
        cam_set_view_space_vector_length((s32) slide_velocity, (s32) slide_velocity, slide_speed);
        hero_apply_mode_transform((s32) slide_velocity, (s32) slide_velocity, 0.004f);
        break;
    case HERO_STATE_SURFACE_HURT:                                      /* switch 1 */
        qzero(g_drive_velocity_view);
        g_hero.motion.velocity[2] = -0.38333336f;
        break;
    case HERO_STATE_APPROACH_TARGET_POSE:                                      /* switch 1 */
        FastVecSub((s32)((VecQuad*)vec_a), (s32)g_hero.target_pose, (s32)g_hero.motion.pos);
        g_hero.motion.move_yaw = fast_arc_tan(vec_a[0], vec_a[1]);
        distance_to_target = vec_length_xy((s32)((VecQuad*)vec_a));
        if (distance_to_target > 0.2f) {
            hero = &g_hero;
            hero->stick_magnitude = 1.0f;
            g_hero.motion.move_yaw = fast_arc_tan(vec_a[0], vec_a[1]);
            g_hero.target_speed = distance_to_target;
            if (distance_to_target < g_hero_l16_speed_params[0][2]) {
                g_hero.target_speed = g_hero_l16_speed_params[0][1] * 0.016666668f;
            } else {
                g_hero.target_speed = g_hero_l16_speed_params[1][1] * 0.016666668f;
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
        FastVecSub((s32)((VecQuad*)vec_a), (s32)g_hero.target_pose, (s32)g_hero.motion.pos);
        if (FastVecDot((s32)((VecQuad*)vec_a), (s32)g_hero.motion.momentum) < 0.0f) {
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
    case HERO_STATE_BURN_DEATH:                                      /* switch 1 */
        part_emit_hero_radial_particles();
        /* fallthrough */
    case HERO_STATE_DEADLY_GROUND_SINK:                                      /* switch 1 */
        vec_clear_128((s32)g_hero.motion.velocity);
        (*(f32*)((s8 *)((g_hero.motion.velocity)) + 8)) = -0.016666668f;
        break;
    case 0x60:                                      /* switch 1 */
    case HERO_STATE_CUTSCENE:                                      /* switch 1 */
        vec_clear_128((s32)g_hero.motion.velocity);
        break;
    }
    if (entry_substate != g_hero.state.step) {
        g_hero.step_frames = 0;
    }
    if (entry_anim_id != (hero_moby->next_seq)) {
        g_hero.anim_seq_frames = 0;
    }
}

