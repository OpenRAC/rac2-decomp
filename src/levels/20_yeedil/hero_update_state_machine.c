#include "names.h"
/* func_L20_002CD928 (Yeedil): the hero's per-frame state handler, a 149-way switch on the
   state at 0x2294 over 63 bodies (34964 bytes, level 20 only).  One function: one prologue,
   one return.

   The unit's flags (config/cflags.txt) are each needed by retail's code:
   -ffast-math      max.s at 0x002CE2B8;
   -g               the line labels that put retail's nop pairs before the div.s at
                    0x002CDD4C and 0x002D029C;
   -frac2-zero-ti-por           the por+sq clears of 0($sp) (cases 0x0, 0x32);
   -frac2-keep-block-order and  no Cygnus block counting before cse, so case 0x7C's spawn
   -frac2-no-null-pointer-checks  block keeps no stray no-op after its last call;
   (the quadword clears' zero in $a0 (cases 0x0, 0x32) is the compiler's one-GPR TImode reload);
   -frac2-hazard-labels         branch targets on the mtc1 hazard nops (cases 0x32, 0x13).
   See docs/build/compiler-notes.md for each option. */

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
extern f32 g_hero_l20_speed_scale_table[];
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
extern f32 g_hero_l20_speed_params[][4] MACRO_ADDR;
extern s32 g_hero_l20_lock_flag_a MACRO_ADDR;
extern u8 g_hero_state_machine_bytes[];
extern s32 g_hero_hazard_flag MACRO_ADDR;
extern s32 g_frame_l20_counter MACRO_ADDR;
extern s32 g_ripple_surface MACRO_ADDR;
extern s32 g_ripple_surface_data MACRO_ADDR;
extern u8 g_hero_l20_extra_state[];
extern u8 g_hero_aim_data[];
extern u8 g_camera_l20_view_height[];
extern u8 g_special_moby_table[];
extern u8 g_hero_l20_state_alias[];
extern u8 g_hero_speed_blend_value[];
extern u8 g_hero_l20_signed_scalar[];
extern Rec2C g_hero_l20_action_table[];
extern u8 g_hero_l20_blend_table[];
extern u8 g_item_l20_record_table[];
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
extern s32 hero_find_ledge_grab(s32, s32, s32);
extern s32 hero_slot_item_id(s32);
extern void hero_update_turn_from_anim(void);
extern s32 math_is_below_plane_within_depth(f32);
extern void hero_resolve_stick_direction(f32, s32);
extern void hero_update_target_speed(void);
extern void hero_rotate_matrix(f32, f32, f32);
extern void hero_steer_heading(s32, f32, f32, f32);
extern void hero_set_turn_rates(void);
extern void hero_approach_speed(f32, f32);
extern void hero_compute_push_direction(f32);
extern void hero_set_push_direction(s32);
extern void hero_cancel_velocity_into_wall(void);
extern void hero_build_move_impulse(f32, f32);
extern f32 hero_get_speed_along_forward(s32);
extern void ApproachHeroVelocity(f32);
extern void ApplyHeroGravityAndJumpMotion(void);
extern void hero_update_airborne_steering(void);
extern void hero_l00_select_aim_target(f32, f32, f32);
extern void hero_apply_mode_pose_offsets(void);
extern void UpdateHeroMotionResponseParameters(void);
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
extern s32 SelectHeroStateAnimation(s32);
extern void hero_exit_vehicle_mode(s32);
extern void hero_slide_along_wall(s32);
extern s32 hero_l20_set_move_state(s32, s32);
/* Runs the hero's current state for one frame, switching on the state id at 0x2294: reads the
   pad, steers, sets speed and velocity, picks animations and spawns effects and hits. If the
   sub-state or the animation changed during the frame, it clears the matching timer (0x1C0 or
   0x1C4). */
void hero_l20_update_state_machine(void) {
    f32 accel_factor;
    s32 frames_per_step;
    s32 *cnt32;
    Hero *hero;
    f32 v0[4] __attribute__((aligned(16)));
    f32 v10[4] __attribute__((aligned(16)));
    f32 v20[4] __attribute__((aligned(16)));
    f32 v30[4] __attribute__((aligned(16)));
    f32 v40[4] __attribute__((aligned(16)));
    f32 probe_point[4] __attribute__((aligned(16)));
    f32 ledge_edge[4] __attribute__((aligned(16)));
    f32 m70[16] __attribute__((aligned(16)));
    f32 vB0[4] __attribute__((aligned(16)));
    f32 rope_offset[4] __attribute__((aligned(16)));
    f32 hand_point[4] __attribute__((aligned(16)));
    f32 pitch_accel;
    f32 k03;
    s32 next_anim;
    s32 next_blend;
    f32 run_accel;
    void *external_push;
    void* face_moby_aa4;
    void* drift_velocity;
    f32 transform_rate;
    void* transform_target;
    s32 var_a0_2_u2;
    void* var_s0_3_u2;
    s32 var_v0_8_u2;
    s32 var_v1_4_u2;
    void* var_a0_13_u2;
    s32 var_a0_2_u3;
    void* var_s0_3_u3;
    s32 strike_start_time;
    s32 strike_end_time;
    s32 fall_start_time;
    s32 follower_mode;
    f32 min_trigger;
    s32 down_hold_count;

    f32 coast_speed;
    f32 sink_drift_speed;
    f32 arrival_frames;
    f32 other_root;
    f32 clamped_speed;
    f32 boosted_speed;
    f32 vertical_speed;
    s32 ahead_point_index;
    f32 ahead_point_offset;
    s32 slope_point_index;
    f32 slope_point_offset;
    f32 spring_offset;
    f32 glide_vertical_speed;
    s32 entry_substate;
    s32 entry_anim;
    s32 rail_steer_enabled;
    f32 temp_f0;
    f32 side_yaw;
    f32 hand_offset_y;
    f32 flat_swing_speed;
    f32 boost_dir_y;
    f32 air_target_distance;
    f32 hit_y_ahead;
    f32 temp_f0_16;
    f32 hit_y_right;
    f32 temp_f0_18;
    f32 hit_y_left;
    f32 half_lean;
    f32 lean_forward;
    f32 temp_f0_22;
    f32 spark_velocity_y;
    f32 rail_slope;
    f32 rail_speed;
    f32 offset_length;
    f32 yaw_to_point;
    f32 swat_yaw;
    f32 raised_z;
    f32 roll_bend;
    f32 goal_distance;
    f32 paddle_velocity_y;
    f32 target_distance;
    f32 pull_offset_y;
    f32 frames_left;
    f32 swing_yaw;
    f32 pump_y;
    f32 swing_speed;
    f32 max_swing_speed;
    f32 aim_angle;
    f32 spring_length;
    f32 hover_vertical_speed;
    f32 glide_z;
    f32 brake_speed;
    f32 shot_brake_speed;
    f32 temp_f1;
    f32 rail_direction;
    f32 moved_z;
    f32 sink_ratio_override;
    f32 landing_anim_time;
    f32 ground_z;
    f32 hero_z;
    f32 landing_value;
    f32 attack_anim_frame;
    f32 swim_anim_time;
    f32 small_pitch_bend;
    f32 paddle_anim_time;
    f32 lunge_distance;
    f32 height_above_ground;
    f32 swing_time;
    f32 combo_turn_size;
    f32 pushed_speed;
    f32 old_pitch;
    f32 lean_side;
    f32 temp_f20_11;
    f32 temp_f20_12;
    f32 spark_yaw;
    f32 look_ahead_distance;
    f32 prev_switch_fraction;
    f32 saved_speed;
    f32 temp_f20_17;
    f32 run_stick_yaw;
    f32 shot_stick_yaw;
    f32 paddle_speed;
    f32 drag_amount;
    f32 old_rope_length;
    f32 rope_length_change;
    f32 half_period;
    f32 backward_yaw;
    f32 range_error;
    f32 recent_stick_yaw;
    f32 climb_angle;
    f32 target_roll;
    f32 spark_speed;
    f32 pitch_step;
    f32 hit_yaw;
    f32 motion_yaw;
    f32 old_vertical_speed;
    f32 pitch_bend;
    f32 turn_sharpness;
    f32 slow_turn_sharpness;
    f32 rail_floor_z;
    f32 rail_point_z;
    f32 hover_height;
    f32 tracked_z;
    f32 rail_hero_z;
    f32 var_f0;
    f32 fall_damping;
    f32 jump_flat_speed;
    f32 slide_friction;
    f32 var_f0_13;
    f32 var_f0_14;
    f32 var_f0_15;
    f32 min_input_scale;
    f32 aim_delta_size;
    f32 strike_range;
    f32 combo_turn_delta;
    f32 lean_limit;
    f32 var_f0_7;
    f32 arm_angle;
    f32 rail_lean_target;
    f32 run_scale;
    f32 var_f12_10;
    f32 var_f12_11;
    f32 reach;
    f32 var_f12_14;
    f32 lunge_scale;
    f32 pull_rate;
    f32 slope_boost_target;
    f32 tilt_target;
    f32 hover_accel;
    f32 var_f12_20;
    f32 run_turn_rate;
    f32 shot_turn_rate;
    f32 target_pitch;
    f32 down_pressure;
    f32 up_pressure;
    f32 stroke_speed;
    f32 lean_goal;
    f32 var_f12_9;
    f32 run_turn_limit;
    f32 shot_turn_limit;
    f32 speed_ratio;
    f32 skid_scale;
    f32 turn_slow_scale;
    f32 aim_twist_scale;
    f32 var_f1_5;
    f32 decel_rate;
    f32 rail_step;
    f32 rail_curve_lean;
    f32 arm_base_angle;
    f32 slide_speed;
    f32 target_yaw;
    f32 anchor_yaw;
    f32 pump_speed;
    f32 max_fall_speed;
    f32 aim_delta;
    f32 accel_scale;
    f32 run_decel;
    f32 turn_lean;
    f32 max_rise_speed;
    f32 drift_speed;
    f32 range_window;
    f32 turn_step;
    f32 lean_amount;
    f32 var_f21_6;
    f32 arm_lean_gain;
    f32 max_lunge_scale;
    f32 glide_speed;
    f32 sink_ratio;
    f32 swim_input_scale;
    f32 skid_speed_cap;
    f32 lean;
    f32 run_skid_speed_cap;
    f32 shot_skid_speed_cap;
    s16 takeoff_time;
    s32 temp_v0_4;
    s16 swing_anim_phase;
    s32 full_press_frames;
    s32 up_hold_count;
    s32 attack_record_type;
    s32 turn_anim;
    s32 follow_moby;
    s32 splash_strength;
    s32 splash_count;
    s32 effect_strength;
    s32 lunge_target;
    s32 air_target;
    s32 combo_target;
    s32 aim_moby;
    s32 jump_time;
    s32 swim_voice;
    s32 rail_voice;
    s32 item_voice;
    s32 jump_voice;
    s32 ahead_result;
    s32 joint_index;
    s32 use_aim_pose;
    s32 new_moby;
    s32 hit_count;
    s32 rail_end_frames;
    s32 temp_v0_14;
    s32 next_point_index;
    s32 switch_frames;
    s32 swipe_hit_count;
    s32 swim_frames;
    s32 stat_frame;
    s32 sink_time;
    s32 pull_substate;
    s32 attack_time;
    s32 attack_type;
    s32 attack_kind;
    s32 strike_time;
    s32 air_strike_time;
    s32 hit_time;
    s32 temp_v1_26;
    s32 flip_time;
    s32 long_jump_time;
    s32 spawned_moby;
    s32 temp_v1_5;
    s32 fading_moby;
    s32 surfacing_time;
    s32 swim_substate;
    s32 var_a0;
    s32 var_a0_10;
    s32 shallow_wading;
    s32 thrust_held;
    s32 ground_velocity;
    s32 bubble_delay_min;
    s32 var_a0_5;
    s32 after_long_run;
    s32 may_auto_aim;
    s32 bubble_delay_max;
    s32 high_on_rail;
    s32 i;
    s32 j;
    s32 k;
    s32 wants_lunge;
    s32 fast_turn;
    s32 below_anchor;
    s32 var_v0;
    s32 bubble_delay;
    s32 swinging_forward;
    s32 var_v0_5;
    s32 var_v0_6;
    s32 var_v0_7;
    s32 table_offset;
    s32 var_v1;
    s32 force_lunge;
    s32 may_aim_combo;
    s32 table_base;
    s32* var_s1_4;
    s32* var_s1_6;
    u16 temp_v0_3;
    u16 stat_count;
    u16 temp_v1_2;
    u32 temp_a0;
    u32 idle_state;
    u32 swim_state;
    u32 rail_state_sound;
    u32 rail_state_sparks;
    u32 rail_state_height;
    u32 rail_state_pitch;
    u32 rail_state_motion;
    u32 jump_state;
    u32 final_state;
    u32 ground_state;
    u32 var_a1_3;
    u8 aim_anim_id;
    u8 anim_now;
    u8 anim_id;
    u8 var_a0_6;
    void* swing_velocity;
    void* lunge_velocity;
    void* combo_velocity;
    void* rail_voice_record;
    void* thrust_velocity;
    void* item_voice_slot;
    void* jump_voice_slot;
    void* run_moby;
    void* swim_voice_slot;
    void* follow_source;
    void* attach_moby;
    void* held_item;
    void* hero_moby;
    void* hero_7c;
    f32 pitch_to_target;
    f32 gauge_sweep;
    f32 min_swing_speed;
    void* hero_bubbles;
    void* speed_limit_data;
    void* rise_velocity;
    void* aim_vector;
    void* followers;
    void* rail_point;
    void* glide_velocity;
    void* jump_velocity;
    void* velocity_73;
    void* swing_velocity_b;
    void* swing_velocity_c;
    void* fall_velocity;
    void* attack_position;
    void* hit_origin;
    void* rail_hero_position;
    void* shot_velocity;
    void* hero_base;
    void* swing_position;
    void* attack_entry;
    void* weapon_moby;
    void* rail_rider_position;
    void* bubble_gadget;
    void* swing_velocity_d;
    void* swing_base_position;
    void* back_swing_moby;
    void* pull_target;
    void* anchor_data;
    void* speed_limit_moby;
    void* forward_swing_moby;
    void* landing_moby;
    void* anchor_moby;
    void* hero_rail;
    void* attack_record;
    void* hero_brake;
    void* hero_shot_brake;
    void* var_a0_13;
    void* var_a0_7;
    void* var_a1_5;
    void* slide_velocity;
    void* air_velocity;
    void* face_moby_b10;

    /* Remember the sub-state and animation so their timers can be cleared at the end if they
       change. */
    entry_substate = ((Hero *)g_hero_state)->i[0x2298/4];
    hero_moby = ((Hero *)g_hero_state)->ptr[0x2290/4];
    entry_anim = (s32) M2C_FIELD(hero_moby, u8* , 0x43);
    switch (((Hero *)g_hero_state)->u[0x2294/4]) {                              /* switch 1 */
    /* Probably the standing states: braking to a stop, turning in place and matching the stop
       animation to the remaining speed. */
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
        if (((Hero *)g_hero_state)->b[0x22B9] != 0) {
            part_spawn_jittered_after_delay(0xF, 0x1E);
        }
        if (((Hero *)g_hero_state)->b[0x1492] != 0) {
            hero_build_move_impulse(0.7f, 0.0f);
        } else {
            hero_build_move_impulse(0.5f, 0.033333335f);
        }
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        hero_resolve_stick_direction(1.0f, 0);
        idle_state = ((Hero *)g_hero_state)->u[0x2294/4];
        if ((idle_state == 1) || (idle_state == 0x1D)) {
            if (((Hero *)g_hero_state)->b[0x22B5] != 0) {
                (*(TI128*)v0) = 0;
                v0[0] = 1.0f;
                matrix_mul_vec3((s32) (((void*)g_hero_state) + 0x190), (s32)((TI128*)v0), (s32)&g_hero_aim_data[0x218]);
                ((Hero *)g_hero_state)->f[0x1A0/4] = ((Hero *)g_hero_aim_data)->f[0];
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
            if ((((Hero *)g_hero_state)->f[0x24B8/4] > 0.2f) || (anim_now = M2C_FIELD(((Hero *)g_hero_state)->ptr[0x2290/4], u8* , 0x43), (anim_now == 0xE)) || (anim_now == 0xF)) {
                if (((Hero *)g_hero_state)->u[0x2294/4] == 4) {
                    hero_steer_heading(0, 0.002f, 0.07f, 0.1163553f);
                }
                if (math_fabs(((Hero *)g_hero_state)->f[0x1A4/4]) > 0.0058177654f) {
                    turn_anim = ((Hero *)g_hero_state)->f[0x1A4/4] < 0.0f;
                    turn_anim += 0xE;
                    if (M2C_FIELD(((Hero *)g_hero_state)->ptr[0x2290/4], u8* , 0x43) != turn_anim) {
                        set_hero_animation(turn_anim, 0, 5.0f);
                    }
                    temp_f0 = math_fabs(((Hero *)g_hero_state)->f[0x1A4/4]) * 18.093401f;
                    ((Hero *)g_hero_state)->f[0xC20/4] = temp_f0;
                    if (temp_f0 < 0.55f) {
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
                run_scale = ((Hero *)g_hero_state)->f[0x17C/4] + 1.0f;
                if (run_scale > 1.0f) {
                    run_scale = 1.0f;
                }
                run_moby = ((Hero *)g_hero_state)->ptr[0x2290/4];
                decel_rate = run_scale * 0.0075000003f;
                ((Hero *)g_hero_state)->f[0x24AC/4] = decel_rate;
                if (M2C_FIELD(run_moby, u8* , 0x42) == M2C_FIELD(run_moby, u8* , 0x43)) {
                    speed_ratio = ((Hero *)g_hero_state)->f[0x174/4] / decel_rate;
                    if ((speed_ratio > 5.0f) && ((f32) M2C_FIELD(run_moby, u8* , 0x41) < 5.5f)) {
                        AdjustHeroAnimationSpeedForTargetFrame(13.0f, speed_ratio, 0.5f, -1.0f);
                        if (((Hero *)g_hero_state)->f[0xC20/4] > 1.1f) {
                            ((Hero *)g_hero_state)->f[0xC20/4] = 1.1f;
                        }
                    } else if ((f32) M2C_FIELD(((Hero *)g_hero_state)->ptr[0x2290/4], u8* , 0x41) > 6.5f) {
                        ((Hero *)g_hero_state)->f[0xC20/4] = 1.0f;
                    }
                }
            } else if (ground_state == 4) {
                decel_rate = 0.0075000003f;
                if (((Hero *)g_hero_state)->b[0x1492] != 0) {
                    decel_rate = 0.00047222225f;
                }
            } else {
                decel_rate = 0.004916667f;
            }
            hero_approach_speed(0.0f, decel_rate);
            vec_clear_128((s32)(g_hero_state + 0xF0));
            hero_shrink_vector_by_amount(decel_rate);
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
                hero_slide_along_wall(0);
                if (((Hero *)g_hero_state)->h[0x34E/2] == 0) {
                    hero_apply_mode_transform((s32) ((void*)g_hero_state) + 0xF0, (s32) ((void*)g_hero_state) + 0xF0, 0.015000001f);
                } else {
                    hero_apply_mode_transform((s32) ((void*)g_hero_state) + 0xF0, (s32) ((void*)g_hero_state) + 0x130, 0.0069444445f);
                    hero_cancel_velocity_into_wall();
                }
            }
        break;
    /* Spawns moby class 0x52A once, fades it in and keeps it on the hero. */
    case 0x7C:                                      /* switch 1 */
        hero_7c = (void*)g_hero_state;
        if (((Hero *)hero_7c)->i[0x7A4/4] == 0) {
            new_moby = CreateMoby(0x52A);
            ((Hero *)hero_7c)->i[0x7A4/4] = new_moby;
            if (((Hero *)hero_7c)->i[0x7A4/4] != 0) {
            qcopy((u8 *)new_moby + 0x10, &((Hero *)hero_7c)->q[0x80/16]);
            qcopy((u8 *)new_moby + 0xF0, &((Hero *)hero_7c)->q[0x90/16]);
            M2C_FIELD(new_moby, s16* , 0x32) = 0x40;
            M2C_FIELD(((Hero *)hero_7c)->i[0x7A4/4], s8* , 0x31) = 1;
            M2C_FIELD(((Hero *)hero_7c)->i[0x7A4/4], s8* , 0x30) = 0;
            M2C_FIELD(((Hero *)hero_7c)->i[0x7A4/4], u8* , 0x23) = 0U;
            spawned_moby = ((Hero *)hero_7c)->i[0x7A4/4];
            M2C_FIELD(spawned_moby, u16* , 0x34) = (u16) (M2C_FIELD(spawned_moby, u16* , 0x34) | 0x800);
            func_002A0F48(((Hero *)hero_7c)->i[0x7A4/4]);
            PlayMobySound(0, 0, ((Hero *)hero_7c)->i[0x7A4/4]);
            }
        }
        if (((Hero *)hero_7c)->i[0x7A4/4] != 0) {
        M2C_FIELD(((Hero *)hero_7c)->i[0x7A4/4], u8* , 0x23) += FloatToInt(5.0f);
        fading_moby = ((Hero *)hero_7c)->i[0x7A4/4];
        if ((u8) M2C_FIELD(fading_moby, u8* , 0x23) >= 0x81U) {
            M2C_FIELD(fading_moby, u8* , 0x23) = 0x80U;
        }
        follow_moby = ((Hero *)hero_7c)->i[0x7A4/4];
        follow_source = ((Hero *)hero_7c)->ptr[0x2290/4];
        qcopy((u8 *)follow_moby + 0x10, (u8 *)follow_source + 0x10);
        qcopy((u8 *)follow_moby + 0xF0, (u8 *)follow_source + 0xF0);
        func_002A0F48(follow_moby);
        }
        ((Hero *)g_hero_state)->f[0xF8/4] = 0.0f;
        func_L00_002EE4D8((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), vec_length_xy((s32)(g_hero_state + 0xF0)) * 0.92f);
        hero_update_height_offset();
        break;
    /* States 0x32-0x34 are probably swimming: the triggers pitch the hero up and down and
       bubbles are emitted; 0x34 looks like the boosted stroke. */
    case 0x32:                                      /* switch 1 */
    case 0x33:                                      /* switch 1 */
    case 0x34:                                      /* switch 1 */
        if (((Hero *)g_hero_state)->u[0x2294/4] == 0x34) {
            if (((Hero *)g_hero_state)->i[0x1B8/4] >= 0x47) {
                (*(u16*)&g_hero_state_machine_word) = 0xFFFF;
            }
            snd_update_slot_object(5, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0xF);
            actuator_play_pattern(0x16);
        } else {
            swim_voice = ((Hero *)g_hero_state)->i[0x2440/4];
            if (swim_voice != -1) {
                swim_voice_slot = (swim_voice * 0x70) + (s32)g_sound_state;
                if (M2C_FIELD(swim_voice_slot, s32* , 0x88) == ((Hero *)g_hero_state)->ptr[0x2290/4]) {
                    if (M2C_FIELD(swim_voice_slot, u8* , 0x74) != 0) {
                        snd_stop_voice(swim_voice);
                    }
                }
            }
            ((Hero *)g_hero_state)->i[0x2440/4] = -1;
        }
        if (((Hero *)g_hero_state)->h[0xA4A/2] != 0) {
            FastDecTimer((s32) (((void*)g_hero_state) + 0xA4A));
            splash_strength = (s32) ((u16) ((Hero *)g_hero_state)->h[0xA4A/2] << 0x10) >> 0x12;
            EmitHeroRandomizedMotionEffects((splash_strength >= 9) ? 8 : splash_strength, 0, 0);
        }
        if ((((Hero *)g_hero_state)->u[0x2294/4] == 0x32) && (((Hero *)g_hero_state)->i[0xC2C/4] == 0)) {
            swim_anim_time = ((Hero *)g_hero_state)->f[0xC38/4];
            if (swim_anim_time > 0.0f) {
                if (swim_anim_time < 10.0f) {
                    EmitHeroRandomizedMotionEffects(4, 1, 0);
                }
            }
        }
        if (((Hero *)g_hero_state)->u[0x2294/4] == 0x33) {
            if (((Hero *)g_hero_state)->i[0x22A0/4] == 0x34) {
                surfacing_time = ((Hero *)g_hero_state)->i[0x1B8/4];
                if (surfacing_time < 0xF) {
                    EmitHeroRandomizedMotionEffects(((s32) (0x14 - surfacing_time) / 3) + 1, 1, 0);
                }
            }
        }
        swim_substate = ((Hero *)g_hero_state)->i[0x2298/4];
        if (swim_substate == 1) {
            if (((Hero *)g_hero_state)->i[0x1B8/4] == swim_substate) {
                part_emit_hero_dust_and_debris(3, 0x10, 0);
                if (g_ripple_surface != 0) {
                    RippleDisturb(g_ripple_surface, g_ripple_surface_data, 0, ((Hero *)g_hero_state)->f[0x80/4], ((Hero *)g_hero_state)->f[0x84/4], 0.4f, -0.3f);
                }
                ((Hero *)g_hero_state)->h[0xA4A/2] = 0x46;
            }
            swim_frames = ((Hero *)g_hero_state)->i[0xA20/4] + 1;
            ((Hero *)g_hero_state)->i[0xA20/4] = swim_frames;
            if (swim_frames >= 0x29) {
                ((Hero *)g_hero_state)->i[0x2298/4] = 0;
            }
        }
        pitch_accel = 0.011635531f;
        pitch_accel += (((Hero *)g_pad_state)->f[0x12C/4] > ((Hero *)g_pad_state)->f[0x128/4] ? ((Hero *)g_pad_state)->f[0x12C/4] : ((Hero *)g_pad_state)->f[0x128/4]) * 0.008726647f;
        target_pitch = 0.0f;
        min_trigger = 0.2f;
        if ((((((Hero *)g_pad_state)->d[0x1A0/8] & 0xC0) == 0x80)) || (((Hero *)g_hero_state)->i[0x2298/4] == 1)) {
            up_pressure = ((Hero *)g_pad_state)->f[0x12C/4] * 1.5f;
            if (up_pressure > 1.0f) {
                up_pressure = 1.0f;
            }
            if (up_pressure < min_trigger) {
                up_pressure = min_trigger;
            }
            if (((Hero *)g_pad_state)->i[0x1DC/4] != 0x79) {
                up_hold_count = ((Hero *)g_hero_state)->uh[0xA42/2] + 1;
                ((Hero *)g_hero_state)->uh[0xA40/2] = 0U;
                up_pressure = ((f32) (s16) up_hold_count * 0.025f) + 0.5f;
                ((Hero *)g_hero_state)->uh[0xA42/2] = (u16) up_hold_count;
                if (up_pressure > 1.0f) {
                    up_pressure = 1.0f;
                }
            }
            if ((((Hero *)g_hero_state)->i[0x2298/4] == 1) && (up_pressure < 0.35f)) {
                up_pressure = 0.35f;
            }
            target_pitch = up_pressure * 1.361357f;
        } else if ((s32) ((Hero *)g_pad_state)->d[0x1A0/8] & 0x40) {
            down_pressure = ((Hero *)g_pad_state)->f[0x128/4] * 1.5f;
            if (down_pressure > 1.0f) {
                down_pressure = 1.0f;
            }
            if (down_pressure < min_trigger) {
                down_pressure = min_trigger;
            }
            if (((Hero *)g_pad_state)->i[0x1DC/4] != 0x79) {
                down_hold_count = ((Hero *)g_hero_state)->uh[0xA40/2] + 1;
                ((Hero *)g_hero_state)->uh[0xA42/2] = 0U;
                ((Hero *)g_hero_state)->h[0xA40/2] = down_hold_count;
                down_pressure = ((f32) (s16) down_hold_count * 0.025f) + 0.5f;
                if (down_pressure > 1.0f) {
                    down_pressure = 1.0f;
                }
            }
            if ((f32) ((Hero *)g_hero_state)->i[0x24C0/4] < 1500.0f) {
                down_pressure = 1.0f;
            }
            target_pitch = down_pressure * -1.361357f;
        } else {
            ((Hero *)g_hero_state)->uh[0xA40/2] = 0U;
            ((Hero *)g_hero_state)->uh[0xA42/2] = 0U;
        }
        if ((s32) ((Hero *)g_pad_state)->d[0x1A0/8] & 0x40) {
            ((Hero *)g_hero_state)->uh[0xA4E/2] = (u16) (((Hero *)g_hero_state)->uh[0xA4E/2] + 1);
            if (((Hero *)g_pad_state)->f[0x128/4] > 0.75f) {
                full_press_frames = ((Hero *)g_hero_state)->uh[0xA4C/2] + 1;
                ((Hero *)g_hero_state)->h[0xA4C/2] = full_press_frames;
                if ((s16) full_press_frames >= 0x5B) {
                    stat_count = ((Hero *)g_progress_statistics)->uh[0x84/2];
                    if (stat_count <= 0xFFFEU) {
                        ((Hero *)g_progress_statistics)->uh[0x84/2] = (u16) (stat_count + 1);
                    }
                }
                stat_frame = (*(s32*)&g_frame_counter);
                if ((u32) ((Hero *)g_progress_statistics)->u[0x88/4] < (u32) stat_frame) {
                    ((Hero *)g_progress_statistics)->u[0x88/4] = (u32) stat_frame;
                }
                ((Hero *)g_progress_statistics)->i[0x8C/4] = (s32) (((Hero *)g_progress_statistics)->i[0x8C/4] | (1 << (*(s32*)&g_current_map_index)) | 0x80000000);
            } else {
                ((Hero *)g_hero_state)->uh[0xA4C/2] = 0U;
            }
        } else {
            ((Hero *)g_hero_state)->uh[0xA4E/2] = 0U;
            ((Hero *)g_hero_state)->uh[0xA4C/2] = 0U;
        }
        if (((Hero *)g_pad_state)->i[0x1A4/4] & 0x40) {
            hero = (Hero *)g_hero_state;
            if ((g_frame_l20_counter - hero->i[0xA54/4]) < 0x46) {
                hero->i[0xA50/4]++;
            }
            hero->i[0xA54/4] = g_frame_l20_counter;
        }
        if ((s16) ((Hero *)g_hero_state)->uh[0xA4E/2] >= 0x47) {
            ((Hero *)g_hero_state)->i[0xA50/4] = 0;
        }
        if ((s32) ((Hero *)g_pad_state)->d[0x1A0/8] & 0x80) {
            ((Hero *)g_hero_state)->i[0xA50/4] = 0;
        }
        if (((Hero *)g_hero_state)->u[0x2294/4] == 0x33) {
            target_pitch = 0.0f;
        }
        old_pitch = ((Hero *)g_hero_state)->f[0x94/4];
        math_approach_with_velocity((s32) (((void*)g_hero_state) + 0x94), target_pitch, (s32) (((void*)g_hero_state) + 0xA28), 0.015f, 0.2f, pitch_accel, 0);
        pitch_step = fast_subtract_rotations(((Hero *)g_hero_state)->f[0x94/4], old_pitch);
        hero_resolve_stick_direction(1.0f, 0);
        hero_steer_heading(0, 0.007f, 0.08f, 0.087266475f);
        ((Hero *)g_hero_state)->f[0xA2C/4] = (f32) ((Hero *)g_hero_state)->f[0x1A4/4];
        math_fast_float_d((s32) (((void*)g_hero_state) + 0xA34));
        if (((Hero *)g_hero_state)->i[0x2298/4] == 1) {
            ((Hero *)g_hero_state)->f[0x1B0/4] = 0.10000001f;
        } else if (((Hero *)g_hero_state)->u[0x2294/4] == 0x34) {
            if ((s32) ((Hero *)g_pad_state)->d[0x1A0/8] & 0xA) {
                ((Hero *)g_hero_state)->f[0x1B0/4] = 0.116666675f;
            } else {
                ((Hero *)g_hero_state)->f[0x1B0/4] = 0.04666667f;
            }
        } else {
            ((Hero *)g_hero_state)->f[0x1B0/4] = 0.050000004f;
        }
        swim_input_scale = ((Hero *)g_hero_state)->f[0x24B8/4];
        if (((s32) ((Hero *)g_pad_state)->d[0x1A0/8] & 0xC0) || (((Hero *)g_hero_state)->i[0x2298/4] == 1)) {
            if (swim_input_scale < 1.0f) {
                swim_input_scale = 1.0f;
            }
        }
        if (((Hero *)g_hero_state)->f[0x24B8/4] > 0.15f) {
            min_input_scale = 0.35f;
            if (((Hero *)g_hero_state)->u[0x2294/4] == 0x34) {
                min_input_scale = 0.4f;
            }
            if (swim_input_scale < min_input_scale) {
                swim_input_scale = min_input_scale;
            }
        }
        if ((((Hero *)g_hero_state)->u[0x2294/4] != 0x34) || !((s32) ((Hero *)g_pad_state)->d[0x1A0/8] & 0xA)) {
            ((Hero *)g_hero_state)->f[0x1B0/4] = (f32) (((Hero *)g_hero_state)->f[0x1B0/4] * swim_input_scale);
        }
        if (math_fast_float_d((s32)(g_hero_state + 0xA30)) != 0) {
            hero_bubbles = (void*)g_hero_state;
            moby_transform_joint_to_world((s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 4, (s32)((TI128*)v0));
            (*(TI128*)v20) = 0;
            v20[0] = 0.4f;
            matrix_mul_vec3((s32) ((TI128*)v20), (s32) ((TI128*)v20), (s32) (((Hero *)g_hero_state)->ptr[0x2290/4] + 0xC0));
            FastVecAdd((s32)((TI128*)v0), (s32)((TI128*)v0), (s32) ((TI128*)v20));
            qcopy(v10, &((Hero *)g_hero_state)->q[0x110/16]);
            vec_scale_to_length((s32) ((TI128*)v20), (s32) ((TI128*)v20), 0.025000002f);
            FastVecAdd((s32) ((TI128*)v10), (s32) ((TI128*)v10), (s32) ((TI128*)v20));
            v10[2] += 0.033333335f;
            part_spawn_bubble((s32)((TI128*)v0), (s32) ((TI128*)v10), 25200.0f, -1.0f);
            if ((f32) math_random_int_below(0x64) < 40.0f) {
                bubble_delay_min = 4;
                bubble_delay_max = 0xB;
            } else {
                bubble_delay_min = 0x28;
                bubble_delay_max = 0x5A;
            }
            ((Hero *)hero_bubbles)->i[0xA30/4] = math_random_int_range(bubble_delay_min, bubble_delay_max);
        }
        if (((Hero *)g_hero_state)->u[0x2294/4] == 0x34) {
            if (FastDecTimer((s32) (((void*)g_hero_state) + 0xA38)) != 0) {
                bubble_gadget = ((Hero *)g_hero_state)->ptr[0x1310/4];
                if (bubble_gadget != 0) {
                    if (M2C_FIELD(bubble_gadget, s16* , 0xAA) == 0x261) {
                        for (k = 0; k < 4; k++) {
                            moby_transform_joint_to_world((s32) bubble_gadget, k % 2, (s32)((TI128*)v0));
                            (*(TI128*)v20) = 0;
                            v20[0] = -0.15f;
                            matrix_mul_vec3((s32) ((TI128*)v20), (s32) ((TI128*)v20), (s32) (((Hero *)g_hero_state)->ptr[0x2290/4] + 0xC0));
                            FastVecAdd((s32)((TI128*)v0), (s32)((TI128*)v0), (s32) ((TI128*)v20));
                            v0[0] += math_random_float_range(0.0f, 0.03f);
                            v0[1] += math_random_float_range(0.0f, 0.03f);
                            v0[2] += math_random_float_range(0.0f, 0.03f);
                            qcopy(v10, &((Hero *)g_hero_state)->q[0x110/16]);
                            vec_add_offset((s32) ((TI128*)v10), (s32) ((TI128*)v10), -0.012500001f, ((Hero *)g_hero_state)->f[0x98/4], ((Hero *)g_hero_state)->f[0x94/4]);
                            ((Hero *)g_hero_state)->h[0xA38/2] = FloatToInt((0.116666675f - ((Hero *)g_hero_state)->f[0x1B4/4]) * 42.85714f);
                            part_spawn_bubble((s32)((TI128*)v0), (s32) ((TI128*)v10), math_random_float_range(6300.0f, 9450.0f), -1.0f);
                        }
                    }
                }
            }
            if (((Hero *)g_hero_state)->u[0x2294/4] == 0x34) {
                hero_approach_speed(0.003611111f, 0.0022222223f);
            } else {
                goto block_198;
            }
        } else {
block_198:
            hero_approach_speed(0.0019444445f, 0.0011111111f);
        }
        climb_angle = FastAddRotations(-((Hero *)g_hero_state)->f[0x94/4], 0.0f);
        swim_state = ((Hero *)g_hero_state)->u[0x2294/4];
        if (swim_state == 0x34) {
            vec_build_spherical_offset((s32) (((void*)g_hero_state) + 0xF0), ((Hero *)g_hero_state)->f[0x1B4/4], ((Hero *)g_hero_state)->f[0x98/4], climb_angle);
        } else if (swim_state == 0x32) {
            stroke_speed = ((Hero *)g_hero_state)->f[0x1B4/4] * math_blend_table_entries_by_clock((s32)g_hero_l20_blend_table, 0x1E) * 5.0f;
            if ((((Hero *)g_hero_state)->i[0x22A0/4] == 0x34) && (((Hero *)g_hero_state)->i[0x1B8/4] < 0xF) && (stroke_speed < 0.075f)) {
                stroke_speed = 0.075f;
            }
            vec_build_spherical_offset((s32)(g_hero_state + 0xF0), stroke_speed, ((Hero *)g_hero_state)->f[0x98/4], climb_angle);
        } else if (swim_state == 0x33) {
            coast_speed = FastVecLength((s32) (((void*)g_hero_state) + 0x160));
            if (((Hero *)g_hero_state)->i[0x22A0/4] == 0x34) {
                ApproachValue((s32) &coast_speed, 0.0f, 0.0022222223f);
            } else {
                ApproachValue((s32) &coast_speed, 0.0f, 0.0011111111f);
            }
            vec_scale_to_length((s32)(g_hero_state + 0x160), (s32)(g_hero_state + 0x160), coast_speed);
            qcopy(&((Hero *)g_hero_state)->q[0xF0/16], &((Hero *)g_hero_state)->q[0x160/16]);
        }
        hero_slide_along_wall(0);
        target_roll = ((Hero *)g_hero_state)->f[0xA2C/4] * math_fast_sin_or_cos_a(climb_angle) * -7.0f;
        math_approach_with_velocity((s32) (((void*)g_hero_state) + 0x90), target_roll, (s32) (((void*)g_hero_state) + 0xA24), 0.007f, 0.17f, 0.020362178f, 0);
        cam_set_limits_second(0.009f, 0.22f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        pitch_bend = pitch_step * 47.0f;
        ((Hero *)g_hero_l20_state_alias)->f[0x114/4] = pitch_bend;
        ((Hero *)g_hero_l20_state_alias)->f[0x118/4] = (f32) (target_roll * 1.5f);
        ((Hero *)g_hero_l20_state_alias)->f[0x110/4] = (f32) (target_roll * 1.4f);
        if (pitch_bend > 0.8726647f) {
            ((Hero *)g_hero_l20_state_alias)->f[0x114/4] = 0.8726647f;
        } else if (pitch_bend < -0.8726647f) {
            ((Hero *)g_hero_l20_state_alias)->f[0x114/4] = -0.8726647f;
        }
        small_pitch_bend = pitch_step * 40.0f;
        roll_bend = target_roll * 1.1f;
        ((Hero *)g_hero_l20_state_alias)->f[0x364/4] = 0.03f;
        ((Hero *)g_hero_l20_state_alias)->f[0x368/4] = 0.22f;
        ((Hero *)g_hero_l20_state_alias)->f[0x324/4] = small_pitch_bend;
        ((Hero *)g_hero_l20_state_alias)->f[0x328/4] = roll_bend;
        ((Hero *)g_hero_l20_state_alias)->f[0x414/4] = 0.03f;
        ((Hero *)g_hero_l20_state_alias)->f[0x418/4] = 0.22f;
        ((Hero *)g_hero_l20_state_alias)->f[0x3D4/4] = small_pitch_bend;
        ((Hero *)g_hero_l20_state_alias)->f[0x3D8/4] = roll_bend;
        break;
    case 0x73:                                      /* switch 1 */
        splash_count = 0xA - ((s32) ((Hero *)g_hero_state)->i[0x1B8/4] / 3);
        velocity_73 = ((void*)g_hero_state) + 0xF0;
        EmitHeroRandomizedMotionEffects((splash_count >= 9) ? 8 : splash_count, 0, 0);
        ((Hero *)g_hero_state)->f[0xF8/4] = 0.0f;
        func_L00_002EE4D8((s32) velocity_73, (s32) velocity_73, vec_length_xy((s32) velocity_73) * 0.92f);
        hero_slide_along_wall(0);
        break;
    case 0x72:                                      /* switch 1 */
        part_spawn_jittered_after_delay(0xF, 0x1E);
        ((Hero *)g_hero_state)->f[0xF8/4] = 0.0f;
        func_L00_002EE4D8((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), vec_length_xy((s32)(g_hero_state + 0xF0)) * 0.92f);
        hero_slide_along_wall(0);
        hero_update_height_offset();
        break;
    case 0x67:                                      /* switch 1 */
    case 0x7F:                                      /* switch 1 */
        sink_drift_speed = FastVecLength((s32)(g_hero_state + 0x160));
        ApproachValue((s32) &sink_drift_speed, 0.0f, 0.0011111111f);
        vec_scale_to_length((s32)(g_hero_state + 0x160), (s32)(g_hero_state + 0x160), sink_drift_speed);
        qcopy(&((Hero *)g_hero_state)->q[0xF0/16], &((Hero *)g_hero_state)->q[0x160/16]);
        if (math_fast_float_d((s32) (((void*)(g_hero_state + 0x160)) + 0x8D0)) == 2) {
            hero_base = ((void*)(g_hero_state + 0x160)) - 0x160;
            moby_transform_joint_to_world(M2C_FIELD(hero_base, s32* , 0x2290), 4, (s32)((TI128*)v0));
            (*(TI128*)v20) = 0;
            v20[0] = 0.4f;
            matrix_mul_vec3((s32) ((TI128*)v20), (s32) ((TI128*)v20), M2C_FIELD(hero_base, s32* , 0x2290) + 0xC0);
            FastVecAdd((s32)((TI128*)v0), (s32)((TI128*)v0), (s32) ((TI128*)v20));
            qcopy(v10, &((Hero *)g_hero_state)->q[0x110/16]);
            vec_scale_to_length((s32) ((TI128*)v20), (s32) ((TI128*)v20), 0.025000002f);
            FastVecAdd((s32) ((TI128*)v10), (s32) ((TI128*)v10), (s32) ((TI128*)v20));
            v10[2] += 0.033333335f;
            part_spawn_bubble((s32)((TI128*)v0), (s32) ((TI128*)v10), 25200.0f, -1.0f);
            sink_time = M2C_FIELD(hero_base, s32* , 0x1B8);
            if (sink_time < 0x28) {
                frames_per_step = 5;
                bubble_delay = math_random_int_range(2, frames_per_step) + ((s32) M2C_FIELD(hero_base, s32* , 0x1B8) / frames_per_step);
                goto block_224;
            }
            if (sink_time >= 0x47) {
                bubble_delay = math_random_int_range(0xA, 0x14);
block_224:
                M2C_FIELD(hero_base, s32* , 0xA30) = bubble_delay;
            }
        }
        if (((Hero *)g_hero_state)->f[0xA3C/4] > 0.0f) {
            ((Hero *)g_hero_state)->f[0xA3C/4] = 0.0f;
        }
        ApproachValue((s32) (((void*)g_hero_state) + 0xA3C), -0.025000002f, 0.00041666668f);
        ((Hero *)g_hero_state)->f[0xF8/4] = (f32) ((Hero *)g_hero_state)->f[0xA3C/4];
        break;
    case 0x35:                                      /* switch 1 */
    case 0x36:                                      /* switch 1 */
        if (((Hero *)g_hero_state)->u[0x2294/4] == 0x36) {
            part_spawn_jittered_after_delay(0xF, 0x1E);
        }
        if (((Hero *)g_hero_state)->f[0x174/4] > 0.025000002f) {
            part_emit_hero_trail_spark(4, 0xC);
        }
        if ((((Hero *)g_hero_state)->u[0x2294/4] == 0x35) && (((Hero *)g_hero_state)->f[0x174/4] > 0.016666668f)) {
            part_emit_hero_side_particles(0, 1);
        }
        if (((Hero *)g_hero_state)->h[0xA4A/2] != 0) {
            ((Hero *)g_hero_state)->h[0xA4A/2] -= 1;
            effect_strength = ((Hero *)g_hero_state)->h[0xA4A/2] >> 3;
            EmitHeroRandomizedMotionEffects((effect_strength >= 7) ? 6 : effect_strength, 0, 0);
        }
        ((Hero *)g_hero_state)->f[0xC20/4] = 0.6f;
        hero_resolve_stick_direction(0.050000004f, 0);
        if ((((Hero *)g_pad_state)->i[0x1D4/4] == 0) && (((Hero *)g_hero_state)->f[0x1B0/4] < 0.025000002f)) {
            ((Hero *)g_hero_state)->f[0x1B0/4] = 0.025000002f;
        }
        hero_steer_heading(0, 0.007f, 0.08f, 0.087266475f);
        math_fast_float_d((s32)(g_hero_state + 0x798));
        if (((Hero *)g_hero_state)->u[0x2294/4] == 0x35) {
            if ((((Hero *)g_pad_state)->i[0x1D4/4] != 0) && (((Hero *)g_hero_state)->i[0x798/4] != 0)) {
                ((Hero *)g_hero_state)->f[0x1B0/4] = 0.050000004f;
            }
            if (math_fabs(((Hero *)g_hero_state)->f[0x1A8/4]) > 0.78539824f) {
                ((Hero *)g_hero_state)->f[0x1B0/4] = 0.0f;
            }
            hero_approach_speed(0.0011111111f, 0.0013888889f);
            paddle_speed = ((Hero *)g_hero_state)->f[0x1B4/4] * math_blend_table_entries_by_clock((s32)g_hero_l20_blend_table, 0x1E) * 5.5f;
            ((Hero *)g_hero_state)->f[0xF0/4] = (f32) (math_fast_sin_or_cos_a(((Hero *)g_hero_state)->f[0x98/4]) * paddle_speed);
            paddle_velocity_y = math_fast_sin_or_cos_b(((Hero *)g_hero_state)->f[0x98/4]) * paddle_speed;
            ((Hero *)g_hero_state)->f[0xF8/4] = 0.0f;
            ((Hero *)g_hero_state)->f[0xF4/4] = paddle_velocity_y;
        } else {
            ((Hero *)g_hero_state)->f[0x1B4/4] = 0.0f;
            vec_clear_128((s32)(g_hero_state + 0xF0));
        }
        if ((((Hero *)g_hero_state)->u[0x2294/4] == 0x35) && (((Hero *)g_hero_state)->i[0xC2C/4] == 0)) {
            paddle_anim_time = ((Hero *)g_hero_state)->f[0xC38/4];
            if ((paddle_anim_time > 0.0f) && (paddle_anim_time < 10.0f)) {
                EmitHeroRandomizedMotionEffects(4, 1, 0);
            }
        }
        hero_shrink_vector_by_amount(0.0011666666f);
        hero_slide_along_wall(0);
        hero_update_height_offset();
        break;
    /* The hero just takes the position and rotation of the moby stored at 0x1830. */
    case 0x85:                                      /* switch 1 */
        attach_moby = ((Hero *)g_hero_state)->ptr[0x1830/4];
        qcopy(&((Hero *)g_hero_state)->q[0x80/16], (u8 *)attach_moby + 0x10);
        qcopy(&((Hero *)g_hero_state)->q[0x90/16], (u8 *)attach_moby + 0xF0);
        break;
    case 0x86:                                      /* switch 1 */
        FastVecScale((s32)((TI128*)v0), (s32)(g_hero_state + 0x2C0), -1.0f);
        lean_goal = 0.0f;
        if (((Hero *)g_hero_state)->f[0x24B8/4] > 0.2f) {
            lean_goal = -((Hero *)g_hero_state)->f[0x1FB4/4] * 0.75f;
        }
        math_spring_float_to_goal((s32)(g_hero_state + 0x7C0), (s32)(g_hero_state + 0x7C4), lean_goal, 0.007f, 0.3f, 0.03f);
        FastVecScale((s32) ((TI128*)v10), (s32)g_hero_state, ((Hero *)g_hero_state)->f[0x7C0/4]);
        FastVecAdd((s32)((TI128*)v0), (s32)((TI128*)v0), (s32) ((TI128*)v10));
        vec_scale_to_length((s32)((TI128*)v0), (s32)((TI128*)v0), 1.0f);
        hero_apply_reference_tilt_rotation((s32)((TI128*)v0), (s32) ((TI128*)v30), 0, 0.025f, 0.4f, 0.0f);
        ((Hero *)g_hero_state)->f[0x1B4/4] = 0.21666668f;
        vec_scale_to_length((s32)(g_hero_state + 0xF0), (s32)g_hero_state, 0.21666668f);
        cam_set_view_space_height((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), 0.0f);
        vec_clear_128((s32)((TI128*)v0));
        v0[1] = -((Hero *)g_hero_state)->f[0x1FB0/4];
        matrix_mul_vec3((s32)(g_hero_state + 0x190), (s32)((TI128*)v0), (s32)&g_hero_aim_data[0x218]);
        hero_steer_heading(0, 0.02f, 0.3f, 0.034906592f);
        break;
    case 0x2F:                                      /* switch 1 */
        next_anim = -1;
        next_blend = 0;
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
            set_hero_animation(next_anim, 0, (f32) next_blend);
        } else {
            landing_moby = ((Hero *)g_hero_state)->ptr[0x2290/4];
            if ((M2C_FIELD(landing_moby, u8* , 0x60) & 2) && (M2C_FIELD(landing_moby, u8* , 0x42) == 0x36)) {
                set_hero_animation(SelectHeroStateAnimation(0), 0, 5.0f);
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
        face_moby_b10 = ((Hero *)g_hero_state)->ptr[0xB10/4];
        if (face_moby_b10 != 0) {
            ((Hero *)g_hero_state)->f[0x1A0/4] = mat_fast_helper_a(M2C_FIELD(face_moby_b10, f32* , 0x10) - M2C_FIELD(hero_moby, f32* , 0x10), M2C_FIELD(face_moby_b10, f32* , 0x14) - M2C_FIELD(hero_moby, f32* , 0x14));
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
        face_moby_aa4 = ((Hero *)g_hero_state)->ptr[0xAA4/4];
        if (face_moby_aa4 != 0) {
            ((Hero *)g_hero_state)->f[0x1A0/4] = mat_fast_helper_a(M2C_FIELD(face_moby_aa4, f32* , 0x10) - M2C_FIELD(hero_moby, f32* , 0x10), M2C_FIELD(face_moby_aa4, f32* , 0x14) - M2C_FIELD(hero_moby, f32* , 0x14));
            hero_steer_heading(0, 0.02f, 0.15f, 0.10471977f);
        }
        break;
    /* Probably being pulled to a grapple point: solves for the number of frames until the hero
       is 1.9 units from the target. */
    case 0x24:                                      /* switch 1 */
        qcopy(v0, (u8 *)((Hero *)g_hero_state)->ptr[0xAA4/4] + 0x10);
        target_distance = fast_vec_dist((s32) (((void*)g_hero_state) + 0x80), (s32)((TI128*)v0));
        ((Hero *)g_hero_state)->f[0xAB0/4] = target_distance;
        ((Hero *)g_hero_state)->f[0xAAC/4] = 60.0f;
        if (((Hero *)g_hero_state)->f[0xAA0/4] > 0.0f) {
            ((Hero *)g_hero_state)->f[0xAAC/4] = (f32) (target_distance / ((Hero *)g_hero_state)->f[0x170/4]);
        }
        pull_substate = ((Hero *)g_hero_state)->i[0x2298/4];
        if (pull_substate == 0) {
            ApproachValue((s32) (((void*)g_hero_state) + 0xAA0), 0.45000002f, 0.022222223f);
            pull_target = ((Hero *)g_hero_state)->ptr[0xAA4/4];
            target_yaw = mat_fast_helper_a(M2C_FIELD(pull_target, f32* , 0x10) - M2C_FIELD(hero_moby, f32* , 0x10), M2C_FIELD(pull_target, f32* , 0x14) - M2C_FIELD(hero_moby, f32* , 0x14));
            if (((Hero *)g_hero_state)->i[0x3A0/4] != 0) {
                if (FastDiffRots(((Hero *)g_hero_state)->f[0x98/4], target_yaw) > 1.5707964f) {
                    target_yaw = FastAddRotations(target_yaw, 3.1415927f);
                }
            }
            ((Hero *)g_hero_state)->f[0x1A0/4] = target_yaw;
            hero_steer_heading(0, 0.03f, 0.15f, 0.12217307f);
        } else if (pull_substate == 1) {
            ApproachValue((s32) (((void*)g_hero_state) + 0xAA0), 0.0f, 0.011666667f);
        }
        if ((math_solve_quadratic((s32) &arrival_frames, (s32) &other_root, -0.0058333334f, ((Hero *)g_hero_state)->f[0xAA0/4], 1.9f - ((Hero *)g_hero_state)->f[0xAB0/4]) > 0) && (arrival_frames > 0.0f)) {
            ((Hero *)g_hero_state)->f[0xAAC/4] = arrival_frames;
            ((Hero *)g_hero_state)->i[0x2298/4] = 1;
        }
        ((Hero *)g_hero_state)->h[0x226/2] = 3;
        if (((Hero *)g_hero_state)->f[0xAAC/4] < 20.0f) {
            ((Hero *)g_hero_state)->i[0xAB4/4] = 1;
        }
        if (((Hero *)g_hero_state)->i[0xAB4/4] != 0) {
            StepAngleTowardTarget((s32) (((void*)g_hero_state) + 0x94), 0, 0.0f, 0.06399541f);
        } else {
            pitch_to_target = FastAddRotations(-mat_fast_helper_a(vec_distance_xy((s32) (((void*)g_hero_state) + 0x80), (s32)((TI128*)v0)), v0[2] - ((Hero *)g_hero_state)->f[0x88/4]), 1.5707965f);
            StepAngleTowardTarget((s32) (((void*)g_hero_state) + 0x94), 0, pitch_to_target, 0.10762865f);
        }
        v20[0] = math_fast_sin_or_cos_a(FastAddRotations(((Hero *)g_hero_state)->f[0x98/4], -1.5707965f)) * -0.57f;
        pull_offset_y = math_fast_sin_or_cos_b(FastAddRotations(((Hero *)g_hero_state)->f[0x98/4], -1.5707965f)) * -0.57f;
        v20[2] = 0;
        v20[1] = pull_offset_y;
        FastVecAdd((s32) ((TI128*)v20), (s32) ((TI128*)v20), (s32) (((void*)g_hero_state) + 0x80));
        FastVecSub((s32) ((TI128*)v10), (s32) (((Hero *)g_hero_state)->ptr[0xAA4/4] + 0x10), (s32) ((TI128*)v20));
        vec_scale_to_length((s32) (((void*)g_hero_state) + 0xF0), (s32) ((TI128*)v10), ((Hero *)g_hero_state)->f[0xAA0/4]);
        frames_left = ((Hero *)g_hero_state)->f[0xAAC/4];
        if (frames_left < 30.0f) {
            ((Hero *)g_hero_state)->f[0xF8/4] = (f32) (((Hero *)g_hero_state)->f[0xF8/4] - ((30.0f - frames_left) * 0.008055556f));
        }
        break;
    case 0x25:                                      /* switch 1 */
        ApproachValue((s32)(g_hero_state + 0xABC), ((Hero *)g_hero_state)->f[0xAC0/4], 0.16666667f);
        qcopy(&((Hero *)g_hero_state)->q[0xF0/16], &((Hero *)g_hero_state)->q[0x110/16]);
        FastVecScale((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), 0.9f);
        ((Hero *)g_hero_state)->f[0xF8/4] = (f32) (((Hero *)g_hero_state)->f[0xF8/4] - 0.004166667f);
        qcopy(v0, (u8 *)((Hero *)g_hero_state)->ptr[0xAA4/4] + 0x10);
        ((Hero *)g_hero_state)->f[0xAB0/4] = fast_vec_dist((s32)(g_hero_state + 0x80), (s32)((TI128*)v0));
        FastVecAdd((s32) ((TI128*)v10), (s32)(g_hero_state + 0x80), (s32)(g_hero_state + 0xF0));
        FastVecSub((s32) ((TI128*)v30), (s32) ((TI128*)v10), (s32)((TI128*)v0));
        vec_scale_to_length((s32) ((TI128*)v30), (s32) ((TI128*)v30), ((Hero *)g_hero_state)->f[0xABC/4]);
        FastVecAdd((s32) ((TI128*)v20), (s32)((TI128*)v0), (s32) ((TI128*)v30));
        FastVecSub((s32)(g_hero_state + 0xF0), (s32) ((TI128*)v20), (s32)(g_hero_state + 0x80));
        break;
    /* Probably swinging from a grapple point. The rope length is spring-driven, and half a
       pendulum period (pi * sqrt(length / gravity)) times the swing animation. */
    case 0x2B:                                      /* switch 1 */
        if ((((Hero *)g_hero_state)->i[0xC28/4] & 2) && (M2C_FIELD(hero_moby, u8* , 0x43) == 0x34)) {
            set_hero_animation(0x35, 0xA, 12.0f);
            ((Hero *)g_hero_state)->f[0xC20/4] = 0.3f;
        }
        anchor_moby = ((Hero *)g_hero_state)->ptr[0xAD4/4];
        old_vertical_speed = ((Hero *)g_hero_state)->f[0xF8/4];
        if (anchor_moby != 0) {
            anchor_data = M2C_FIELD(anchor_moby, void** , 0x68);
            if ((anchor_data != 0) && (M2C_FIELD(anchor_data, s32* , 0x34) != 0)) {
                anchor_yaw = M2C_FIELD(anchor_moby, f32* , 0xF8);
                if (FastDiffRots(anchor_yaw, ((Hero *)g_hero_state)->f[0x98/4]) > 90.0f) {
                    anchor_yaw = FastAddRotations(anchor_yaw, 3.1415927f);
                }
                math_approach_with_velocity((s32) (((void*)g_hero_state) + 0xAEC), anchor_yaw, (s32) (((void*)g_hero_state) + 0xAF8), 0.02f, 0.3f, 0.0f, 0);
            }
        }
        ((Hero *)g_hero_state)->f[0x1A0/4] = (f32) ((Hero *)g_hero_state)->f[0xAEC/4];
        hero_steer_heading(0, 0.02f, 0.3f, 0.078539826f);
        FastVecSub((s32)((TI128*)v0), (s32) (((Hero *)g_hero_state)->ptr[0xAD4/4] + 0x10), (s32) (((void*)g_hero_state) + 0x80));
        vec_scale_to_length((s32)((TI128*)v0), (s32)((TI128*)v0), 1.0f);
        if (v0[2] < 0.23f) {
            v0[2] = 0.23f;
        }
        vec_clear_128((s32) ((TI128*)ledge_edge));
        ledge_edge[2] = ((Hero *)g_hero_state)->f[0x98/4];
        euler_to_matrix((s32) ((TI128*)v20), (s32) ((TI128*)ledge_edge));
        matrix_from_basis_rows((s32) ((TI128*)m70), (s32) ((TI128*)v20));
        transform_vector((s32)((TI128*)v0), (s32)((TI128*)v0), (s32) ((TI128*)m70));
        v10[0] = -mat_fast_helper_a(square_root((v0[0] * v0[0]) + (v0[2] * v0[2])), v0[1]);
        swing_yaw = mat_fast_helper_a(v0[2], v0[0]);
        v10[1] = swing_yaw;
        math_approach_with_velocity((s32) (((void*)g_hero_state) + 0x94), swing_yaw, (s32) (((void*)g_hero_state) + 0xA4), 0.04f, 0.2f, 0.15998854f, 0);
        math_approach_with_velocity((s32) (((void*)g_hero_state) + 0x90), v10[0], (s32) (((void*)g_hero_state) + 0xA0), 0.04f, 0.2f, 0.15998854f, 0);
        below_anchor = ((Hero *)g_hero_state)->f[0x88/4] < M2C_FIELD(((Hero *)g_hero_state)->ptr[0xAD4/4], f32* , 0x18);
        if (((Hero *)g_hero_state)->h[0xADC/2] != 0) {
            if ((below_anchor != 0) && (((Hero *)g_hero_state)->i[0x1B8/4] >= 0x29) && (((Hero *)g_hero_state)->f[0x24B8/4] > 0.25f)) {
                hero_resolve_stick_direction(1.0f, 0);
                pump_speed = ((Hero *)g_hero_state)->f[0x24B8/4] * 0.0035f;
                if (pump_speed > 0.083333336f) {
                    pump_speed = 0.083333336f;
                }
                vB0[0] = math_fast_sin_or_cos_a(((Hero *)g_hero_state)->f[0x1A0/4]) * pump_speed;
                pump_y = math_fast_sin_or_cos_b(((Hero *)g_hero_state)->f[0x1A0/4]) * pump_speed;
                swing_velocity = ((void*)g_hero_state) + 0xF0;
                (*(s32*)&vB0[2]) = 0;
                vB0[1] = pump_y;
                FastVecAdd((s32) swing_velocity, (s32) swing_velocity, (s32) ((TI128*)vB0));
            }
            if (((Hero *)g_hero_state)->h[0xADC/2] != 0) {
                swing_position = ((void*)g_hero_state) + 0x80;
                if ((vec_distance_xy((s32) swing_position, (s32) (((Hero *)g_hero_state)->ptr[0xAD4/4] + 0x10)) < (((Hero *)g_hero_state)->f[0xAE0/4] * 1.57f)) || (((Hero *)g_hero_state)->f[0x31C/4] > 1.5f)) {
                    swing_velocity_b = ((void*)g_hero_state) + 0xF0;
                    hero_apply_mode_transform((s32) swing_velocity_b, (s32) (((void*)g_hero_state) + 0x110), 0.011111111f);
                    if ((((Hero *)g_hero_state)->h[0xAFE/2] != 0) && (cam_get_view_space_height((s32) swing_velocity_b) > 0.0f)) {
                        FastVecSub((s32) ((TI128*)vB0), (s32) swing_position, (s32) (((Hero *)g_hero_state)->ptr[0xAD4/4] + 0x10));
                        hero_apply_mode_transform((s32) swing_velocity_b, (s32) swing_velocity_b, 0.015833333f);
                    }
                }
                drag_amount = FastVecLength((s32)(g_hero_state + 0xF0)) * 0.00025f;
                FastVecScale((s32) ((TI128*)vB0), (s32)(g_hero_state + 0xF0), -1.0f);
                vec_scale_to_length((s32) ((TI128*)vB0), (s32) ((TI128*)vB0), drag_amount);
                FastVecAdd((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), (s32) ((TI128*)vB0));
            }
        }
        speed_limit_moby = ((Hero *)g_hero_state)->ptr[0xAD4/4];
        if (speed_limit_moby != 0) {
            speed_limit_data = M2C_FIELD(speed_limit_moby, void** , 0x68);
            swing_velocity_c = ((void*)g_hero_state) + 0xF0;
            if (speed_limit_data != 0) {
                swing_speed = FastVecLength((s32) swing_velocity_c);
                max_swing_speed = M2C_FIELD(speed_limit_data, f32* , 0xC);
                clamped_speed = swing_speed;
                if (max_swing_speed < swing_speed) {
                    ApproachValue((s32) &clamped_speed, max_swing_speed, 0.004166667f);
                    vec_scale_to_length((s32) swing_velocity_c, (s32) swing_velocity_c, clamped_speed);
                }
            }
        }
        side_yaw = FastAddRotations(((Hero *)g_hero_state)->f[0x98/4], -1.5707965f);
        swing_base_position = ((void*)g_hero_state) + 0x80;
        swing_velocity_d = ((void*)g_hero_state) + 0xF0;
        hand_point[0] = math_fast_sin_or_cos_a(side_yaw) * 0.15f;
        hand_offset_y = math_fast_sin_or_cos_b(side_yaw) * 0.15f;
        (*(s32*)&hand_point[2]) = 0;
        hand_point[1] = hand_offset_y;
        FastVecAdd((s32) &hand_point[0], (s32) &hand_point[0], (s32) swing_base_position);
        FastVecAdd((s32) ((TI128*)vB0), (s32) &hand_point[0], (s32) swing_velocity_d);
        FastVecSub((s32) ((TI128*)rope_offset), (s32) ((TI128*)vB0), (s32) (((Hero *)g_hero_state)->ptr[0xAD4/4] + 0x10));
        vec_scale_to_length((s32) ((TI128*)rope_offset), (s32) ((TI128*)rope_offset), ((Hero *)g_hero_state)->f[0xAE4/4]);
        FastVecAdd((s32) ((TI128*)vB0), (s32) (((Hero *)g_hero_state)->ptr[0xAD4/4] + 0x10), (s32) ((TI128*)rope_offset));
        FastVecSub((s32) swing_velocity_d, (s32) ((TI128*)vB0), (s32) &hand_point[0]);
        old_rope_length = ((Hero *)g_hero_state)->f[0xAE4/4];
        math_spring_float_to_goal((s32) (((void*)g_hero_state) + 0xAE4), (s32) (((void*)g_hero_state) + 0xAE8), ((Hero *)g_hero_state)->f[0xAE0/4], ((Hero *)g_hero_state)->f[0xB04/4], ((Hero *)g_hero_state)->f[0xB08/4], ((Hero *)g_hero_state)->f[0xB0C/4]);
        rope_length_change = ((Hero *)g_hero_state)->f[0xAE4/4] - old_rope_length;
        if (((Hero *)g_hero_state)->f[0xAE4/4] < FastVecLength((s32) ((TI128*)rope_offset))) {
            vec_scale_to_length((s32) ((TI128*)rope_offset), (s32) ((TI128*)rope_offset), rope_length_change);
            FastVecAdd((s32) swing_base_position, (s32) swing_base_position, (s32) ((TI128*)rope_offset));
        }
        if ((((Hero *)g_hero_state)->h[0xAFE/2] != 0) && (below_anchor != 0)) {
            min_swing_speed = 0.23333335f;
            flat_swing_speed = vec_length_xy((s32) swing_velocity_d);
            boosted_speed = flat_swing_speed;
            if (flat_swing_speed < min_swing_speed) {
                math_spring_float_to_goal((s32) &boosted_speed, (s32) (((void*)g_hero_state) + 0xAF4), min_swing_speed, 0.047f, 0.3f, 0.0f);
                vB0[0] = math_fast_sin_or_cos_a(((Hero *)g_hero_state)->f[0xAEC/4]) * ((Hero *)g_hero_state)->f[0xAF4/4];
                boost_dir_y = math_fast_sin_or_cos_b(((Hero *)g_hero_state)->f[0xAEC/4]);
                vB0[2] = 0.0f;
                vB0[1] = boost_dir_y * ((Hero *)g_hero_state)->f[0xAF4/4];
                FastVecAdd((s32) swing_velocity_d, (s32) swing_velocity_d, (s32) ((TI128*)vB0));
            }
        }
        if ((((Hero *)g_hero_state)->h[0xADC/2] != 0) && (((Hero *)g_hero_state)->h[0x34E/2] != 0) && (((old_vertical_speed < 0.0f) && (((Hero *)g_hero_state)->f[0xF8/4] > 0.0f)) || (((Hero *)g_hero_state)->h[0xAFC/2] != 0))) {
            ((Hero *)g_hero_state)->h[0xAFE/2] = 0;
            half_period = square_root(((Hero *)g_hero_state)->f[0xAE0/4] / ((Hero *)g_hero_state)->f[0xAF0/4]) * 3.1415927f;
            swing_anim_phase = ((Hero *)g_hero_state)->h[0xAFC/2];
            if (swing_anim_phase != 0) {
                swinging_forward = swing_anim_phase == 1;
            } else {
                (*(TI128*)vB0) = ((Hero *)g_hero_state)->q[0x110/16];
                swinging_forward = hero_get_speed_along_forward((s32) ((TI128*)vB0)) > 0.0f;
            }
            if (swinging_forward != 0) {
                if (M2C_FIELD(hero_moby, u8* , 0x43) != 0x35) {
                    set_hero_animation(0x35, 6, 17.0f);
                    ((Hero *)g_hero_state)->h[0xAFC/2] = 1;
                } else {
                    forward_swing_moby = ((Hero *)g_hero_state)->ptr[0x2290/4];
                    if (M2C_FIELD(forward_swing_moby, u8* , 0x42) == M2C_FIELD(forward_swing_moby, u8* , 0x43)) {
                        AdjustHeroAnimationSpeedForTargetFrame(42.0f, half_period, 0.5f, -1.0f);
                        ((Hero *)g_hero_state)->h[0xAFC/2] = 0;
                    }
                }
            } else if (M2C_FIELD(hero_moby, u8* , 0x43) != 0x35) {
                set_hero_animation(0x35, 0x15, 9.0f);
                ((Hero *)g_hero_state)->h[0xAFC/2] = 2;
            } else {
                back_swing_moby = ((Hero *)g_hero_state)->ptr[0x2290/4];
                if (M2C_FIELD(back_swing_moby, u8* , 0x42) == M2C_FIELD(back_swing_moby, u8* , 0x43)) {
                    AdjustHeroAnimationSpeedForTargetFrame(12.0f, half_period, 0.5f, -1.0f);
                    ((Hero *)g_hero_state)->h[0xAFC/2] = 0;
                }
            }
        }
        break;
    case 0x14:                                      /* switch 1 */
        if ((((Hero *)g_hero_state)->i[0xC2C/4] != 0) || (((Hero *)g_hero_state)->f[0xC38/4] < (f32) g_hero_l20_action_table[((Hero *)g_hero_state)->h[0xBFC/2]].w[0x18/4])) {
            ((Hero *)g_hero_state)->c[0x1239] = 2;
        }
        ((Hero *)g_hero_state)->f[0x1B0/4] = 0.0f;
        if (((Hero *)g_hero_state)->b[0x1492] != 0) {
            lunge_target = ((Hero *)g_hero_state)->i[0xBE4/4];
            if (lunge_target != 0) {
                lunge_distance = vec_distance_xy((s32) (((void*)g_hero_state) + 0x80), lunge_target + 0x10);
                force_lunge = 0;
                if ((((Hero *)g_hero_state)->b[0x1496] != 0) || (((Hero *)g_hero_state)->b[0x149B] != 0) || (((Hero *)g_hero_state)->b[0x1495] != 0)) {
                    force_lunge = 1;
                }
                if (((lunge_distance > 2.0f) && (lunge_distance < 5.0f)) || (force_lunge != 0)) {
                    ((Hero *)g_hero_state)->f[0x1B0/4] = 0.075f;
                }
                hero_approach_speed(0.0011111111f, 0.0011111111f);
                ((Hero *)g_hero_state)->f[0xF0/4] = (f32) (math_fast_sin_or_cos_a(((Hero *)g_hero_state)->f[0x98/4]) * ((Hero *)g_hero_state)->f[0x1B4/4]);
                ((Hero *)g_hero_state)->f[0xF4/4] = (f32) (math_fast_sin_or_cos_b(((Hero *)g_hero_state)->f[0x98/4]) * ((Hero *)g_hero_state)->f[0x1B4/4]);
            } else {
                hero_approach_speed(0.00055555557f, 0.00055555557f);
                lunge_velocity = ((void*)g_hero_state) + 0xF0;
                cam_set_view_space_vector_length((s32) lunge_velocity, (s32) lunge_velocity, ((Hero *)g_hero_state)->f[0x1B4/4]);
            }
        } else {
            wants_lunge = 0;
            if ((((Hero *)g_hero_state)->d[0x1490/8] & (0xFFFFULL << 40)) || (((Hero *)g_hero_state)->b[0x149B] != 0) || (((Hero *)g_hero_state)->f[0x31C/4] > 4.0f)) {
                wants_lunge = 1;
            }
            air_target = ((Hero *)g_hero_state)->i[0xBE4/4];
            if (air_target != 0) {
                FastVecSub((s32)((TI128*)v0), air_target + 0x10, (s32) (((void*)g_hero_state) + 0x80));
                air_target_distance = cam_get_view_space_vector_length((s32)((TI128*)v0));
                if (((air_target_distance > 2.0f) && (air_target_distance < 5.0f)) || (wants_lunge != 0)) {
                    ((Hero *)g_hero_state)->f[0x1B0/4] = 0.075f;
                }
                hero_approach_speed(0.0069444445f, 0.0069444445f);
                vec_scale_to_length((s32) ((TI128*)v10), (s32)g_hero_state, ((Hero *)g_hero_state)->f[0x1B4/4]);
                cam_set_view_space_vector_length((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), 0.0f);
                FastVecAdd((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), (s32) ((TI128*)v10));
            } else {
                if ((wants_lunge != 0) && (((Hero *)g_hero_state)->i[0x1B8/4] < 0x46)) {
                    ((Hero *)g_hero_state)->f[0x1B0/4] = 0.075f;
                }
                hero_approach_speed(0.004166667f, 0.004166667f);
                cam_set_view_space_vector_length((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), ((Hero *)g_hero_state)->f[0x1B4/4]);
            }
        }
        if ((((Hero *)g_hero_state)->i[0xBE8/4] != 0) || (((Hero *)g_hero_state)->i[0xBE4/4] != 0)) {
            ((Hero *)g_hero_state)->f[0x1A0/4] = ((Hero *)g_hero_state)->f[0xBEC/4];
            qcopy(&((Hero *)g_hero_state)->q[0x190/16], &((Hero *)g_hero_state)->q[0xBC0/16]);
            hero_steer_heading(0, 0.05f, 0.2f, 0.2821616f);
        } else if (((Hero *)g_hero_state)->f[0xC38/4] < 25.0f) {
            hero_l00_select_aim_target(8.0f, 1.0471977f, 1.0471977f);
        }
        height_above_ground = ((Hero *)g_hero_state)->f[0x31C/4];
        max_rise_speed = 0.12833333f;
        if (height_above_ground > 2.25f) {
            max_rise_speed = 0.064166665f;
        } else if (height_above_ground > 1.8f) {
            max_rise_speed = 0.08983333f;
        }
        if ((((Hero *)g_hero_state)->i[0xC2C/4] == 0) && (((Hero *)g_hero_state)->f[0xC38/4] > 23.5f) && (((Hero *)g_hero_state)->f[0x118/4] < 0.0f) && (((Hero *)g_hero_state)->h[0x34E/2] != 0)) {
            qcopy(v0, &((Hero *)g_hero_state)->q[0x80/16]);
            hero_apply_mode_transform_reversed((s32)((TI128*)v0), (s32)((TI128*)v0), -0.5f);
            vec_scale_to_length((s32) &v40[0], (s32)g_hero_state, 2.0f);
            make_hit_descriptor((s32) ((TI128*)v10), (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0x10000, 2.0f, (s32) &v40[0]);
            v10[3] = 5627.925f;
            (*(u8*)((u8*)v20+9)) = 1;
            (*(u16*)((u8*)v20+10)) = 0x47;
            (*(u8*)((u8*)v20+8)) = 0;
            coll_process_hit(0.4f, (s32)((TI128*)v0), 0x10, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], (s32) ((TI128*)v10));
        }
        if (math_is_below_plane_within_depth(25.7f) != 0) {
            actuator_play_pattern(0x19);
            ((Hero *)g_hero_state)->h[0x1FA/2] = 0x32;
            if (g_hero_override_flag != 0) {
                ((Hero *)g_hero_l20_extra_state)->f[0x180/4] = 0.1f;
                ((Hero *)g_hero_l20_extra_state)->i[0x188/4] = 0x1E;
                ((Hero *)g_hero_state)->h[0x224/2] = 0x23;
                ((Hero *)g_hero_l20_extra_state)->i[0x16C/4] = 0;
            }
        }
        attack_time = ((Hero *)g_hero_state)->i[0x1B8/4];
        fall_start_time = 0xE;
        if (attack_time < 9) {
            rise_velocity = ((void*)g_hero_state) + 0xF0;
            vertical_speed = cam_get_view_space_height((s32) rise_velocity);
            ApproachValue((s32) &vertical_speed, max_rise_speed, 0.041666668f);
            cam_set_view_space_height((s32) rise_velocity, (s32) rise_velocity, vertical_speed);
        } else if (attack_time > fall_start_time) {
            fall_velocity = ((void*)g_hero_state) + 0xF0;
            hero_apply_mode_transform((s32) fall_velocity, (s32) fall_velocity, 0.036111113f);
            if (cam_get_view_space_height((s32) fall_velocity) < 0.0f) {
                ((Hero *)g_hero_state)->f[0xC00/4] = 1.0f;
            }
            max_fall_speed = -0.6166667f;
            if (g_hero_l20_lock_flag_a != 0) {
                max_fall_speed = -1.1666667f;
            }
            if (cam_get_view_space_height((s32) fall_velocity) < max_fall_speed) {
                cam_set_view_space_height((s32) fall_velocity, (s32) fall_velocity, max_fall_speed);
            }
        }
        break;
    case 0x15:                                      /* switch 1 */
    case 0x83:                                      /* switch 1 */
        ((Hero *)g_hero_state)->f[0x1B0/4] = 0.0f;
        if ((((Hero *)g_hero_state)->i[0xC2C/4] != 0) || (((Hero *)g_hero_state)->f[0xC38/4] < (f32) g_hero_l20_action_table[((Hero *)g_hero_state)->h[0xBFC/2]].w[0x18/4])) {
            ((Hero *)g_hero_state)->c[0x1239] = 2;
        }
        after_long_run = (((Hero *)g_hero_state)->i[0x22A0/4] == 1) && (((Hero *)g_hero_state)->i[0x22A8/4] >= 0x15);
        if (after_long_run == 0) {
            if ((((Hero *)g_hero_state)->i[0xBE8/4] != 0) || (((Hero *)g_hero_state)->i[0xBE4/4] != 0)) {
                fast_turn = 0;
                if (((Hero *)g_hero_state)->b[0x22C3] != 0) {
                    aim_vector = ((void*)g_hero_state) + 0xBC0;
                    aim_delta = hero_get_direction_angle_delta((s32) aim_vector, 0);
                    aim_delta_size = hero_get_direction_angle_delta((s32) aim_vector, 1);
                } else {
                    aim_delta = fast_subtract_rotations(((Hero *)g_hero_state)->f[0xBEC/4], ((Hero *)g_hero_state)->f[0x98/4]);
                    aim_delta_size = math_shortest_angle_delta(1, ((Hero *)g_hero_state)->f[0xBEC/4], ((Hero *)g_hero_state)->f[0x98/4]);
                }
                if (aim_delta_size < 4.3633237f) {
                    fast_turn = 1;
                }
                if (aim_delta > 0.0f) {
                    ((Hero *)g_hero_state)->f[0xC20/4] = (f32) (1.0f / (aim_delta_size + 1.0f));
                }
                ((Hero *)g_hero_state)->f[0x1A0/4] = (f32) ((Hero *)g_hero_state)->f[0xBEC/4];
                qcopy(&((Hero *)g_hero_state)->q[0x190/16], &((Hero *)g_hero_state)->q[0xBC0/16]);
                if (fast_turn != 0) {
                    hero_steer_heading(1, 0.057f, 0.2f, 0.2821616f);
                } else {
                    hero_steer_heading(0, 0.057f, 0.2f, 0.2821616f);
                }
            } else {
                    may_auto_aim = 1;
                    if ((((Hero *)g_hero_state)->u[0x2294/4] == 0x83) && (((Hero *)g_hero_state)->i[0x1B8/4] >= 0xC)) {
                        may_auto_aim = 0;
                    } else if ((((Hero *)g_hero_state)->i[0xC2C/4] == 0) && (((Hero *)g_hero_state)->f[0xC38/4] > 6.0f)) {
                        may_auto_aim = 0;
                    }
                    if (may_auto_aim != 0) {
                        if (((Hero *)g_hero_state)->u[0x2294/4] == 0x15) {
                            hero_l00_select_aim_target(14.0f, 0.52359885f, 0.78539824f);
                        } else {
                            UpdateHeroAimTarget(64.0f, 0.17453295f, 0.3490659f);
                        }
                    }
                }
        }
        if ((((Hero *)g_hero_state)->i[0xC2C/4] == 0) && (M2C_FIELD(((Hero *)g_hero_state)->ptr[0x2290/4], u8* , 0x43) == 0x1A) && (math_is_below_plane_within_depth(33.0f) != 0)) {
            if ((((Hero *)g_hero_state)->b[0x1492] != 0) && (((Hero *)g_hero_state)->f[0x170/4] < 0.033333335f)) {
                {
                    ((Hero *)g_hero_state)->f[0xF0/4] = (f32) (((Hero *)g_hero_state)->f[0xF0/4] + (math_fast_sin_or_cos_a(((Hero *)g_hero_state)->f[0x98/4]) * 0.021666666f));
                    ((Hero *)g_hero_state)->f[0xF4/4] = (f32) (((Hero *)g_hero_state)->f[0xF4/4] + (math_fast_sin_or_cos_b(((Hero *)g_hero_state)->f[0x98/4]) * 0.021666666f));
                    qcopy(&((Hero *)g_hero_state)->q[0x140/16], &((Hero *)g_hero_state)->q[0xF0/16]);
                }
            }
            if (((Hero *)g_hero_state)->u[0x2294/4] == 0x15) {
                hero_setup_attached_object_transform();
            }
        }
        if (((Hero *)g_hero_state)->b[0x1492] != 0) {
            if (math_is_below_plane_within_depth(84.0f) != 0) {
                drift_speed = 0.041666668f;
                backward_yaw = FastAddRotations(((Hero *)g_hero_state)->f[0x98/4], 3.1415927f);
                if ((*(s32*)&g_pad_pressed_flags) & 8) {
                    drift_speed = 0.050000004f;
                }
                ((Hero *)g_hero_state)->f[0xF0/4] = (f32) (((Hero *)g_hero_state)->f[0xF0/4] + (math_fast_sin_or_cos_a(backward_yaw) * drift_speed));
                ((Hero *)g_hero_state)->f[0xF4/4] = (f32) (((Hero *)g_hero_state)->f[0xF4/4] + (math_fast_sin_or_cos_b(backward_yaw) * drift_speed));
                qcopy(&((Hero *)g_hero_state)->q[0x140/16], &((Hero *)g_hero_state)->q[0xF0/16]);
            }
            hero_steer_reference_point();
        } else {
            hero_approach_speed(0.010277778f, 0.007777778f);
            hero_compute_push_direction(99999.0f);
            if (((Hero *)g_hero_state)->h[0x34E/2] != 0) {
                hero_apply_mode_transform((s32) (((void*)g_hero_state) + 0xF0), (s32) ((void*)g_hero_state) + 0x130, 0.0069444445f);
            } else {
                hero_apply_mode_transform((s32) ((void*)g_hero_state) + 0xF0, (s32) ((void*)g_hero_state) + 0xF0, 0.015000001f);
                break;
            }
        }
        break;
    /* Probably the melee combo: each attack's type and timings come from
       g_hero_l20_action_table, indexed by the halfword at 0xBFC. */
    case 0x13:                                      /* switch 1 */
        if ((((Hero *)g_hero_state)->i[0xC2C/4] != 0) || (((Hero *)g_hero_state)->f[0xC38/4] < (f32) g_hero_l20_action_table[((Hero *)g_hero_state)->h[0xBFC/2]].w[0x20/4])) {
            ((Hero *)g_hero_state)->c[0x1239] = 2;
        }
        if (((Hero *)g_hero_state)->b[0x1492] != 0) {
            hero_steer_reference_point();
            break;
        }
        combo_target = ((Hero *)g_hero_state)->i[0xBE4/4];
        ((Hero *)g_hero_state)->f[0x1B0/4] = 0.0f;
        attack_entry = (((Hero *)g_hero_state)->h[0xBFC/2] * 0x2C) + (s32)g_hero_l20_action_table;
        if ((combo_target != 0) && (((Hero *)g_hero_state)->i[0x1B8/4] < 4)) {
            attack_position = ((void*)g_hero_state) + 0x80;
            reach = vec_distance_xy(combo_target + 0x10, (s32) attack_position);
            if ((*(s32*)&g_hero_l20_lock_flag_a) != 0) {
                reach = fast_vec_dist(((Hero *)g_hero_state)->i[0xBE4/4] + 0x10, (s32) attack_position);
            }
            reach = reach - 0.5f;
            if (reach < 0.0f) {
                reach = 0.0f;
            }
            attack_type = M2C_FIELD(attack_entry, s32* , 4);
            if (attack_type == 0) {
                strike_range = 0.75f;
                range_window = 0.8f;
                max_lunge_scale = 4.0f;
            } else if (attack_type == 1) {
                strike_range = 0.6f;
                range_window = 1.7f;
                max_lunge_scale = 4.0f;
            } else {
                strike_range = 1.3f;
                range_window = 1.7f;
                max_lunge_scale = 1.9f;
            }
            range_error = reach - strike_range;
            if (math_fabs(range_error) < (range_window + 3.0f)) {
                lunge_scale = range_error * 1.1111112f;
                if (max_lunge_scale < lunge_scale) {
                    lunge_scale = max_lunge_scale;
                }
                if (lunge_scale > 1.0f) {
                    ((Hero *)g_hero_state)->f[0xBF4/4] = lunge_scale;
                }
            }
        }
        attack_kind = M2C_FIELD(attack_entry, s32* , 4);
        switch (attack_kind) {
        case 0:
            if (((Hero *)g_hero_state)->f[0xC38/4] < 18.0f) {
                ((Hero *)g_hero_state)->f[0x1B0/4] = ((Hero *)g_hero_state)->f[0xBF4/4] * 0.07333334f;
            }
            break;
        case 1:
            swing_time = ((Hero *)g_hero_state)->f[0xC38/4];
            if ((((Hero *)g_hero_state)->i[0xC2C/4] != 0) || (swing_time < 9.0f)) {
                if (swing_time > 8.0f) {
                    ((Hero *)g_hero_state)->f[0x1B0/4] = ((Hero *)g_hero_state)->f[0xBF4/4] * 0.050000004f;
                } else if (swing_time > 7.0f) {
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
            combo_turn_delta = hero_get_direction_angle_delta((s32)(g_hero_state + 0xBC0), 0);
        } else {
            combo_turn_delta = fast_subtract_rotations(((Hero *)g_hero_state)->f[0xBEC/4], ((Hero *)g_hero_state)->f[0x98/4]);
        }
        combo_turn_size = math_fabs(combo_turn_delta);
        if ((M2C_FIELD(attack_entry, s32* , 4) == 1) && (combo_turn_delta > 0.0f)) {
            ((Hero *)g_hero_state)->f[0xC20/4] = (f32) (1.0f / (combo_turn_size + 1.0f));
        }
        ((Hero *)g_hero_state)->f[0x1A0/4] = (f32) ((Hero *)g_hero_state)->f[0xBEC/4];
        qcopy(&((Hero *)g_hero_state)->q[0x190/16], &((Hero *)g_hero_state)->q[0xBC0/16]);
        hero_steer_heading(0, 0.05f, 0.2f, 0.2821616f);
    } else {
        may_aim_combo = 1;
        if ((M2C_FIELD(attack_entry, s32* , 4) == 1) && (((Hero *)g_hero_state)->i[0xC2C/4] == 0) && (((Hero *)g_hero_state)->f[0xC38/4] > 7.0f)) {
            may_aim_combo = 0;
        }
        if (may_aim_combo != 0) {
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
            combo_velocity = ((void*)g_hero_state) + 0xF0;
            hero_apply_mode_transform((s32) combo_velocity, (s32) combo_velocity, 0.015000001f);
        }
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
            break;
    case 0x77:                                      /* switch 1 */
        ApproachValue((s32)(g_hero_state + 0x1B4), 0.0f, 0.006666667f);
        if ((*(s32*)&g_hero_l20_lock_flag_a) != 0) {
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
        strike_start_time = 0xA;
        strike_end_time = 0x12;
        strike_time = ((Hero *)g_hero_state)->i[0x1B8/4];
        ((Hero *)g_hero_state)->f[0x1B0/4] = 0.0f;
        if (strike_time > strike_start_time) {
            if (strike_time < 0x12) {
                ((Hero *)g_hero_state)->f[0x1B0/4] = 0.3f;
            }
        }
        if ((((Hero *)g_hero_state)->i[0x1B8/4] == 8) && (((Hero *)g_hero_state)->f[0x184/4] < 0.33333334f)) {
            followers = ((void*)g_hero_state) + 0x18E0;
            level_init_pending_slot((s32) ((Hero *)g_hero_state)->ptr[0x2290/4], (s32) followers);
            level_append_record_to_table((s32) followers, 0x30, 2, 0.0f);
            level_append_record_to_table((s32) followers, 0x17, 4, 0.0f);
            level_append_record_to_table((s32) followers, 0xC, 6, 0.0f);
        }
        follower_mode = (((Hero *)g_hero_state)->i[0x1B8/4] > strike_end_time) ? 5 : 0;
        moby_update_transform_history_followers((s32) (((void*)g_hero_state) + 0x18E0), follower_mode);
        if (((Hero *)g_hero_state)->b[0x1492] != 0) {
            air_strike_time = ((Hero *)g_hero_state)->i[0x1B8/4];
            if ((air_strike_time > strike_start_time) && (air_strike_time < 0x11) && (((Hero *)g_hero_state)->f[0x178/4] < 0.14166668f)) {
                ((Hero *)g_hero_state)->f[0xF0/4] = (f32) (((Hero *)g_hero_state)->f[0xF0/4] + (math_fast_sin_or_cos_a(((Hero *)g_hero_state)->f[0x98/4]) * 0.020000001f));
                ((Hero *)g_hero_state)->f[0xF4/4] = (f32) (((Hero *)g_hero_state)->f[0xF4/4] + (math_fast_sin_or_cos_b(((Hero *)g_hero_state)->f[0x98/4]) * 0.020000001f));
                qcopy(&((Hero *)g_hero_state)->q[0x140/16], &((Hero *)g_hero_state)->q[0xF0/16]);
            }
            hero_steer_reference_point();
        } else {
            if (((Hero *)g_hero_state)->i[0x1B8/4] > strike_start_time) {
                hero_approach_speed(0.05277778f, 0.025f);
            }
            if (((Hero *)g_hero_state)->i[0xBE8/4] != 0) {
                hero_compute_push_direction(((Hero *)g_hero_state)->f[0xBEC/4]);
            } else {
                hero_compute_push_direction(99999.0f);
            }
        }
        if (((Hero *)g_hero_state)->u[0x2294/4] == 0x1F) {
            hit_time = ((Hero *)g_hero_state)->i[0x1B8/4];
            if ((hit_time > strike_start_time) && (hit_time < 0x16)) {
                weapon_moby = ((Hero *)g_hero_state)->ptr[0x1220/4];
                if (weapon_moby != 0) {
                    hit_origin = ((void*)g_hero_state) + 0x80;
                    v30[0] = 2.0f * math_fast_sin_or_cos_a(((Hero *)g_hero_state)->f[0x98/4]);
                    v30[1] = 2.0f * math_fast_sin_or_cos_b(((Hero *)g_hero_state)->f[0x98/4]);
                    v30[2] = 1.3f;
                    make_hit_descriptor((s32)((TI128*)v0), (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0x30000, 3.0f, (s32) ((TI128*)v30));
                    (*(u8*)((u8*)v10+9)) = 3;
                    v0[3] = 5627.925f;
                    (*(u8*)((u8*)v10+8)) = 0;
                    hit_yaw = ((Hero *)g_hero_state)->f[0x98/4];
                    (*(u16*)((u8*)v10+10)) = M2C_FIELD(weapon_moby, u16* , 0xAA);
                    v40[0] = math_fast_sin_or_cos_a(hit_yaw) * 0.8f;
                    hit_y_ahead = math_fast_sin_or_cos_b(hit_yaw) * 0.8f;
                    v40[2] = 0.55f;
                    v40[1] = hit_y_ahead;
                    FastVecAdd((s32) &v40[0], (s32) &v40[0], (s32) hit_origin);
                    part_emit_effects_at_nearby_mobys((s32) weapon_moby, coll_process_hit(0.8f, (s32) &v40[0], 0, (s32) weapon_moby, (s32)((TI128*)v0)));
                    hit_yaw = FastAddRotations(((Hero *)g_hero_state)->f[0x98/4], -0.8726647f);
                    v40[0] = math_fast_sin_or_cos_a(hit_yaw) * 0.8f;
                    hit_y_right = math_fast_sin_or_cos_b(hit_yaw) * 0.8f;
                    v40[2] = 0.55f;
                    v40[1] = hit_y_right;
                    FastVecAdd((s32) &v40[0], (s32) &v40[0], (s32) hit_origin);
                    part_emit_effects_at_nearby_mobys((s32) weapon_moby, coll_process_hit(0.8f, (s32) &v40[0], 0, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], (s32)((TI128*)v0)));
                    hit_yaw = FastAddRotations(((Hero *)g_hero_state)->f[0x98/4], 0.8726647f);
                    v40[0] = math_fast_sin_or_cos_a(hit_yaw) * 0.8f;
                    hit_y_left = math_fast_sin_or_cos_b(hit_yaw) * 0.8f;
                    v40[2] = 0.55f;
                    v40[1] = hit_y_left;
                    FastVecAdd((s32) &v40[0], (s32) &v40[0], (s32) hit_origin);
                    part_emit_effects_at_nearby_mobys((s32) weapon_moby, coll_process_hit(0.8f, (s32) &v40[0], 0, (s32) weapon_moby, (s32)((TI128*)v0)));
                }
            }
        }
        if (((Hero *)g_hero_state)->i[0x1B8/4] >= 0xB) {
            hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        }
        hero_slide_along_wall(1);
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
        shallow_wading = 0;
        if ((((Hero *)g_hero_state)->b[0x1494] != 0) && (((Hero *)g_hero_state)->f[0x24C4/4] < 0.25f)) {
            shallow_wading = 1;
        }
        if ((((Hero *)g_hero_state)->b[0x22B9] != 0) || (shallow_wading != 0)) {
            if (((Hero *)g_hero_state)->f[0x174/4] > 0.016666668f) {
                part_emit_hero_side_particles(0, 2);
            }
            if (((Hero *)g_hero_state)->f[0x174/4] > 0.008333334f) {
                part_emit_hero_trail_spark(2, 4);
            }
            EmitHeroRandomizedMotionEffects(5, 2, 0);
        }
        if (((Hero *)g_hero_state)->h[0x1454/2] == 0) {
            if (((Hero *)g_hero_state)->f[0x174/4] < 0.028333336f) {
                ((Hero *)g_hero_state)->b[0x40C] = 1U;
                if ((math_fabs(((Hero *)g_hero_state)->f[0x1A8/4]) > 2.0943954f) && (((Hero *)g_hero_state)->f[0x24B8/4] == 1.0f)) {
                    ((Hero *)g_hero_state)->b[0x40F] = 1U;
                }
            }
            recent_stick_yaw = ReadPadFloatHistory(1);
            if ((FastDiffRots(recent_stick_yaw, ReadPadFloatHistory(7)) > 1.9198624f) && (math_fabs(((Hero *)g_hero_state)->f[0x1A8/4]) > 1.2217306f) && (((Hero *)g_hero_state)->f[0x24B8/4] == 1.0f)) {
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
            hero_update_target_speed();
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
            external_push = ((void*)g_hero_state) + 0xA60;
            hero_build_move_impulse(0.7f, 0.0f);
            (*(TI128*)v0) = ((Hero *)g_hero_state)->q[0xA60/16];
            pushed_speed = ((Hero *)g_hero_state)->f[0x1B0/4] + hero_get_speed_along_forward((s32)((TI128*)v0));
            ((Hero *)g_hero_state)->f[0x1B0/4] = pushed_speed;
            if (pushed_speed < 0.011666667f) {
                ((Hero *)g_hero_state)->f[0x1B0/4] = 0.011666667f;
            }
            vec_clear_128((s32) external_push);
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
                turn_sharpness = math_fabs(((Hero *)g_hero_state)->f[0x1A8/4]);
                if (((((Hero *)g_hero_state)->f[0x24B8/4] < 0.9f) || ((((Hero *)g_hero_state)->b[0x22BA] != 0) && (((Hero *)g_hero_state)->b[0x40F] == 0))) && (turn_sharpness > 0.78539824f)) {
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
        run_accel = accel_scale * 0.005f;
        run_decel = 0.0055555557f;
        if (((Hero *)g_hero_state)->b[0x40F] != 0) {
            skid_scale = 2.617994f - ((Hero *)g_hero_state)->f[0x1A8/4];
            if (skid_scale > 1.0f) {
                skid_scale = 1.0f;
            }
            if (skid_scale < 0.2f) {
                skid_scale = 0.2f;
            }
            run_decel = 0.004722222f;
            ((Hero *)g_hero_state)->f[0x1B0/4] = (f32) (((Hero *)g_hero_state)->f[0x1B0/4] * skid_scale);
        }
        slow_turn_sharpness = math_fabs(((Hero *)g_hero_state)->f[0x1A8/4]);
        if ((((Hero *)g_hero_state)->f[0x24B8/4] < 0.75f) && (slow_turn_sharpness > 0.6108653f)) {
            turn_slow_scale = 1.0f - (slow_turn_sharpness * 0.4f);
            if (turn_slow_scale < 0.0f) {
                turn_slow_scale = 0.0f;
            }
            ((Hero *)g_hero_state)->f[0x1B0/4] = (f32) (((Hero *)g_hero_state)->f[0x1B0/4] * turn_slow_scale);
        }
        hero_approach_speed(run_accel, run_decel);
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
        hero_slide_along_wall(1);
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
    /* Fast movement at speed 0.19 with the stick steering and anything touched ahead being hit;
       probably a boost or charge. */
    case 0x7B:                                      /* switch 1 */
        snd_update_slot_object(4, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0xD);
        hero_resolve_stick_direction(1.0f, 0);
        ((Hero *)g_hero_state)->f[0x1B0/4] = 0.19166668f;
        pad_clamp_stick_to_unit_range((s32)((TI128*)v0), (s32) (((void*)g_hero_state) + 0x9F0), 0.17f);
        turn_step = (((Hero *)g_hero_state)->f[0x24B8/4] * 0.020362178f) * v0[0];
        if ((*(s32*)&g_hero_l20_lock_flag_a) == 0) {
            if (((Hero *)g_hero_state)->i[0x1B8/4] < 0x3C) {
                turn_step *= 0.1f;
                ((Hero *)g_hero_state)->f[0x1B0/4] = 0.5f;
            }
        }
        if (((Hero *)g_hero_state)->f[0x24B8/4] > 0.2f) {
            hero_rotate_matrix(0.0f, 0.0f, turn_step);
        }
        hero_approach_speed(0.027777778f, 0.004166667f);
        hero_compute_push_direction(99999.0f);
        if ((*(s32*)&g_hero_l20_lock_flag_a) != 0) {
            qcopy(v10, &((Hero *)g_hero_state)->q[0x2D0/16]);
            hero_apply_mode_transform_reversed((s32) ((TI128*)v10), (s32) ((TI128*)v10), 0.17f);
            vec_spring_to_target((s32) (((void*)g_hero_state) + 0x80), (s32) ((TI128*)v10), (s32) (((void*)g_hero_state) + 0xA00), 0.04f, 0.3f, 0.125f);
        } else {
            math_spring_float_to_goal((s32) (((void*)g_hero_state) + 0x88), (s32) (((void*)g_hero_state) + 0xA00), ((Hero *)g_hero_state)->f[0x318/4] + 0.17f, 0.04f, 0.3f, 0.125f);
        }
        FastVecScale((s32) ((TI128*)v10), (s32)(g_hero_state + 0x110), 3.0f);
        FastVecAdd((s32) ((TI128*)v10), (s32) ((TI128*)v10), (s32)(g_hero_state + 0xE0));
        hit_count = coll_process_hit(0.57f, (s32) ((TI128*)v10), 0, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0);
        if (hit_count != 0) {
            FastVecScale((s32) ((TI128*)v20), (s32)(g_hero_state + 0x110), 7.0f);
            for (i = 0; i < hit_count; i++) {
                if (moby_is_in_special_class_range(((s32 *)g_special_moby_table)[i]) != 0) {
                    part_queue_impact_effect(((s32 *)g_special_moby_table)[i], (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0x10000, (s32) (((void*)g_hero_state) + 0x80), (s32) ((TI128*)v20), 1.0f);
                }
            }
        }
        cam_set_limits_first(0.017f, 0.3f);
        cam_set_limits_third(0.025f, 0.3f);
        cam_set_limits_fourth(0.03f, 0.27f);
        lean = turn_step * 27.0f;
        if (lean > 1.7f) {
            lean = 1.7f;
        } else if (lean < -1.7f) {
            lean = -1.7f;
        }
        half_lean = lean * 0.5f;
        ((Hero *)g_hero_l20_state_alias)->f[0x60/4] = (f32) -lean;
        ((Hero *)g_hero_l20_state_alias)->f[0x278/4] = half_lean;
        ((Hero *)g_hero_l20_state_alias)->f[0x1C8/4] = half_lean;
        break;
    case 0x2E:                                      /* switch 1 */
        hero_steer_reference_point();
        cam_set_limits_first(0.04f, 0.2f);
        cam_set_limits_second(0.04f, 0.2f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        anim_id = M2C_FIELD(hero_moby, u8* , 0x43);
        if (anim_id == 0x37) {
            lean_limit = 1.4f;
            turn_lean = ((Hero *)g_hero_state)->f[0x1A8/4];
            if ((turn_lean > 1.4f) || (lean_limit = -1.4f, (turn_lean < -1.4f))) {
                turn_lean = lean_limit;
            }
            ((Hero *)g_hero_l20_state_alias)->f[0x60/4] = (f32) (turn_lean * -0.14f);
            ((Hero *)g_hero_l20_state_alias)->f[0x118/4] = (f32) (turn_lean * 0.3f);
            ((Hero *)g_hero_l20_state_alias)->f[0x1C0/4] = (f32) (turn_lean * -0.22f);
            ((Hero *)g_hero_l20_state_alias)->f[0x278/4] = (f32) (turn_lean * 0.4f);
            ((Hero *)g_hero_l20_state_alias)->f[0x274/4] = (f32) (math_fabs(turn_lean) * -0.09f);
            ((Hero *)g_hero_l20_state_alias)->f[0x270/4] = (f32) (math_fabs(turn_lean) * 0.08f);
        } else if (anim_id == 0x66) {
            motion_yaw = FastAddRotations(fast_subtract_rotations(mat_fast_helper_a(((Hero *)g_hero_state)->f[0x110/4], ((Hero *)g_hero_state)->f[0x114/4]), ((Hero *)g_hero_state)->f[0x98/4]), 3.1415927f);
            lean_amount = ((Hero *)g_hero_state)->f[0x174/4] * 6.9813175f;
            if (lean_amount > 0.43633235f) {
                lean_amount = 0.43633235f;
            }
            lean_side = math_fast_sin_or_cos_a(motion_yaw) * lean_amount;
            lean_forward = -math_fast_sin_or_cos_b(motion_yaw);
            ((Hero *)g_hero_l20_state_alias)->f[0x114/4] = lean_side;
            ((Hero *)g_hero_l20_state_alias)->f[0x110/4] = (f32) (lean_forward * lean_amount);
        }
        if (((Hero *)g_hero_state)->h[0x34E/2] != 0) {
            pull_rate = 0.0069444445f;
            hero_apply_mode_transform((s32)(g_hero_state + 0xF0), (s32) (((void*)g_hero_state) + 0x110), pull_rate);
        } else {
            ((Hero *)g_hero_state)->f[0xF8/4] = 0.0f;
            hero_apply_mode_transform((s32) ((void*)g_hero_state) + 0xF0, (s32) ((void*)g_hero_state) + 0xF0, 0.041666668f);
            break;
        }
        break;
    case 0x30:                                      /* switch 1 */
        temp_v1_26 = (*(s32*)&g_current_map_index);
        if (temp_v1_26 == 0) {
            snd_update_slot_object(2, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0x13);
            var_v0_6 = g_current_map_index;
        } else {
            if (temp_v1_26 != 1) {
                snd_update_slot_object(2, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 6);
            }
            var_v0_6 = (*(s32*)&g_current_map_index);
        }
        if ((u32) var_v0_6 < 2U) {
            EmitHeroRandomizedMotionEffects(4, 2, 1);
        } else {
            EmitHeroRandomizedMotionEffects(4, 2, 0);
            v0[0] = ((Hero *)g_hero_state)->f[0x80/4] + math_random_float_range(-0.25f, 0.25f);
            v0[1] = ((Hero *)g_hero_state)->f[0x84/4] + math_random_float_range(-0.25f, 0.25f);
            v0[2] = ((Hero *)g_hero_state)->f[0x88/4] + math_random_float_range(-0.1f, 0.4f);
            FastVecScale((s32) ((TI128*)v10), (s32) (((void*)g_hero_state) + 0x110), 0.9f);
            v10[0] += math_random_float_range(-0.011666667f, 0.011666667f);
            v10[1] += math_random_float_range(-0.011666667f, 0.011666667f);
            v10[2] = M2C_BITWISE(f32, v10[2]) + math_random_float_range(0.016666668f, 0.033333335f);
            part_spawn_two_point_effect((s32)((TI128*)v0), (s32) ((TI128*)v10), math_random_float_range(37800.0f, 75600.0f));
        }
        ((Hero *)g_hero_state)->f[0x1A0/4] = (f32) ((Hero *)g_hero_state)->f[0xB40/4];
        temp_f20_11 = ((Hero *)g_hero_state)->f[0x98/4];
        hero_steer_heading(0, 0.033f, 0.3f, 0.069813184f);
        var_f21_6 = FastDiffRots(((Hero *)g_hero_state)->f[0x98/4], temp_f20_11);
        vec_clear_128((s32) (((void*)g_hero_state) + 0xF0));
        hero_shrink_vector_by_amount(0.0019444445f);
        temp_f0_22 = ((Hero *)g_hero_state)->f[0x118/4] - 0.013888889f;
        ((Hero *)g_hero_state)->f[0xF8/4] = temp_f0_22;
        if (temp_f0_22 > -0.011111111f) {
            ((Hero *)g_hero_state)->f[0xF8/4] = -0.011111111f;
        }
        if (var_f21_6 > 0.023271061f) {
            var_f21_6 = 0.023271061f;
        }
        temp_f20_12 = var_f21_6 * 9.0f;
        math_approach_with_velocity((s32) (((void*)g_hero_state) + 0x90), temp_f20_12 * 0.5f, (s32) (((void*)g_hero_state) + 0xB54), 0.007f, 0.17f, 0.020362178f, 0);
        math_approach_with_velocity((s32) (((void*)g_hero_state) + 0x94), -((Hero *)g_hero_state)->f[0xB44/4], (s32) (((void*)g_hero_state) + 0xB58), 0.035f, 0.3f, 0.031997707f, 0);
        cam_set_limits_second(0.009f, 0.22f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        ((Hero *)g_hero_l20_state_alias)->f[0x118/4] = (f32) (temp_f20_12 * 2.1f);
        ((Hero *)g_hero_l20_state_alias)->f[0x110/4] = (f32) (temp_f20_12 * 3.5f);
        break;
    /* Probably grind rails: the hero follows the spline at 0x630, speeds up or slows with its
       slope, leans into curves and can switch to the second spline at 0x664. */
    case 0x27:                                      /* switch 1 */
    case 0x28:                                      /* switch 1 */
    case 0x29:                                      /* switch 1 */
    case 0x2A:                                      /* switch 1 */
    case 0x3E:                                      /* switch 1 */
        rail_state_sound = ((Hero *)g_hero_state)->u[0x2294/4];
        if (((u32) (rail_state_sound - 0x28) >= 2U) && (rail_state_sound != 0x3E)) {
            snd_update_slot_object(0, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0);
        } else {
            rail_voice = ((Hero *)g_hero_state)->i[0x242C/4];
            if (rail_voice != -1) {
                rail_voice_record = (rail_voice * 0x70) + (s32)g_sound_state;
                if (M2C_FIELD(rail_voice_record, s32* , 0x88) == ((Hero *)g_hero_state)->ptr[0x2290/4]) {
                    if (M2C_FIELD(rail_voice_record, u8* , 0x74) != 0) {
                        snd_stop_voice(rail_voice);
                    }
                }
            }
            ((Hero *)g_hero_state)->i[0x242C/4] = -1;
        }
        rail_state_sparks = ((Hero *)g_hero_state)->u[0x2294/4];
        if ((rail_state_sparks == 0x27) || (rail_state_sparks == 0x2A)) {
            qcopy(v0, &((Hero *)g_hero_state)->q[0x80/16]);
            spark_yaw = FastAddRotations(((Hero *)g_hero_state)->f[0x64C/4], math_random_signed_float_range(0.0f, 0.52359885f));
            spark_speed = math_random_float_range(0.06666667f, 0.116666675f);
            v10[0] = math_fast_sin_or_cos_a(spark_yaw) * spark_speed;
            spark_velocity_y = math_fast_sin_or_cos_b(spark_yaw) * spark_speed;
            v10[2] = 0.0f;
            v10[1] = spark_velocity_y;
            v10[2] = math_random_float_range(0.050000004f, 0.083333336f);
            v10[3] = -0.008333334f;
            part_spawn_white_flash((s32)((TI128*)v0), (s32) ((TI128*)v10), 0, -1.0f);
        }
        held_item = ((Hero *)g_hero_state)->ptr[0x1248/4];
        rail_steer_enabled = 0;
        use_aim_pose = (((LevelInfo *)g_item_l20_record_table)[g_item_slot_to_record[(s32)held_item]].x1C != 0);
        if ((s32)held_item == 0xD) {
            use_aim_pose = 0;
        }
        if (use_aim_pose != 0) {
            rail_steer_enabled = ((Hero *)g_hero_state)->b[0x22BA] != 0;
        }
        rail_hero_position = ((void*)g_hero_state) + 0x80;
        find_nearest_path_point(((Hero *)g_hero_state)->i[0x630/4], (s32) rail_hero_position, (s32) (((void*)g_hero_state) + 0x5D0), (s32) (((void*)g_hero_state) + 0x634), (s32) (((void*)g_hero_state) + 0x638), ((Hero *)g_hero_state)->i[0x654/4], 999.0f, 2.0f, 2.5f);
        if (((Hero *)g_hero_state)->i[0x660/4] != 0) {
            find_nearest_path_point(((Hero *)g_hero_state)->i[0x664/4], (s32) rail_hero_position, (s32) (((void*)g_hero_state) + 0x610), (s32) (((void*)g_hero_state) + 0x668), (s32) (((void*)g_hero_state) + 0x66C), ((Hero *)g_hero_state)->i[0x670/4], 999.0f, 2.0f, 2.5f);
        }
        high_on_rail = 0;
        if (((Hero *)g_hero_state)->f[0x31C/4] > 1.0699999f) {
            rail_state_height = ((Hero *)g_hero_state)->u[0x2294/4];
            if ((rail_state_height != 0x28) && (rail_state_height != 0x3E) && (((Hero *)g_hero_state)->i[0x660/4] == 0)) {
                high_on_rail = ((Hero *)g_hero_state)->i[0x1BC/4] >= 0x1F;
            }
        }
        if (high_on_rail != 0) {
            ((Hero *)g_hero_state)->i[0x6C8/4] = (s32) (((Hero *)g_hero_state)->i[0x6C8/4] + 1);
        } else {
            ((Hero *)g_hero_state)->i[0x6C8/4] = 0;
        }
        rail_end_frames = ((Hero *)g_hero_state)->i[0x640/4];
        if (((rail_end_frames != 0) && ((((Hero *)g_hero_state)->i[0x640/4] = rail_end_frames + 1) != 0)) || (high_on_rail != 0)) {
            qcopy(&((Hero *)g_hero_state)->q[0xF0/16], &((Hero *)g_hero_state)->q[0x120/16]);
            hero_rail = ((void*)(g_hero_state + 0xF0)) - 0xF0;
            if ((u32) (M2C_FIELD(hero_rail, s32* , 0x2294) - 0x28) < 2U) {
                ApplyHeroGravityAndJumpMotion();
            } else {
                M2C_FIELD(hero_rail, f32* , 0xF8) = (f32) (M2C_FIELD(hero_rail, f32* , 0xF8) - 0.0061111115f);
            }
        } else {
            rail_direction = (f32) ((Hero *)g_hero_state)->i[0x648/4];
            rail_step = ((Hero *)g_hero_state)->f[0x644/4] * rail_direction;
            if (((Hero *)g_hero_state)->u[0x2294/4] == 0x3E) {
                rail_step = ((Hero *)g_hero_state)->f[0x69C/4] * rail_direction;
            }
            Spline_AdvanceByDistance(((Hero *)g_hero_state)->i[0x630/4], (s32)((TI128*)v0), (s32) (((void*)g_hero_state) + 0x634), (s32) (((void*)g_hero_state) + 0x638), ((Hero *)g_hero_state)->i[0x654/4], rail_step);
            if (((Hero *)g_hero_state)->i[0x660/4] != 0) {
                Spline_AdvanceByDistance(((Hero *)g_hero_state)->i[0x664/4], (s32) ((TI128*)v10), (s32) (((void*)g_hero_state) + 0x668), (s32) (((void*)g_hero_state) + 0x66C), ((Hero *)g_hero_state)->i[0x670/4], rail_step);
            }
            if (((Hero *)g_hero_state)->i[0x1BC/4] >= 0x5B) {
                look_ahead_distance = ((Hero *)g_hero_state)->f[0x170/4] * 30.0f;
                qcopy(v20, &((Hero *)g_hero_state)->q[0x80/16]);
                ahead_point_index = ((Hero *)g_hero_state)->i[0x634/4];
                ahead_point_offset = ((Hero *)g_hero_state)->f[0x638/4];
                ahead_result = Spline_AdvanceByDistance(((Hero *)g_hero_state)->i[0x630/4], (s32) ((TI128*)v20), (s32) &ahead_point_index, (s32) &ahead_point_offset, ((Hero *)g_hero_state)->i[0x654/4], look_ahead_distance);
                qcopy(v30, &((Hero *)g_hero_state)->q[0x80/16]);
                ahead_point_index = ((Hero *)g_hero_state)->i[0x634/4];
                ahead_point_offset = ((Hero *)g_hero_state)->f[0x638/4];
                if ((((ahead_result | Spline_AdvanceByDistance(((Hero *)g_hero_state)->i[0x630/4], (s32) ((TI128*)v30), (s32) &ahead_point_index, (s32) &ahead_point_offset, ((Hero *)g_hero_state)->i[0x654/4], look_ahead_distance + 0.1f)) == 0) || (((Hero *)g_hero_state)->i[0x654/4] != 0)) && (((Hero *)g_hero_state)->u[0x2294/4] == 0x27)) {
                    rail_curve_lean = fast_subtract_rotations(((Hero *)g_hero_state)->f[0x64C/4], mat_fast_helper_a(v30[0] - v20[0], v30[1] - v20[1])) * 0.47f;
                    if (rail_curve_lean > 0.78539824f) {
                        rail_curve_lean = 0.78539824f;
                    }
                    if (rail_curve_lean < -0.78539824f) {
                        rail_curve_lean = -0.78539824f;
                    }
                    cam_set_limits_first(0.03f, 0.2f);
                    if (((Hero *)g_hero_state)->i[0x65C/4] != 0) {
                        (*(f32*)&g_hero_l20_signed_scalar) = -rail_curve_lean;
                    } else {
                        (*(f32*)&g_hero_l20_signed_scalar) = rail_curve_lean;
                    }
                }
            }
            rail_state_pitch = ((Hero *)g_hero_state)->u[0x2294/4];
            if ((rail_state_pitch != 0x28) && (rail_state_pitch != 0x3E) && (rail_state_pitch != 0x29)) {
                (*(f32*)&g_hero_speed_blend_value) = mat_fast_helper_a(vec_length_xy((s32) (((void*)g_hero_state) + 0x110)), ((Hero *)g_hero_state)->f[0x118/4]);
            }
            if (use_aim_pose != 0) {
                k03 = 0.3f;
                cam_set_limits_fourth(0.017f, k03);
                cam_set_limits_second(0.027f, k03);
                cam_set_limits_third(0.027f, k03);
                aim_moby = ((Hero *)g_hero_state)->i[0x6A8/4];
                if (aim_moby != 0) {
                    FastVecSub((s32) ((TI128*)v20), aim_moby + 0x10, (s32) (((void*)g_hero_state) + 0x80));
                    matrix_mul_vec3((s32) ((TI128*)v20), (s32) ((TI128*)v20), (s32) (((void*)g_hero_state) + 0x40));
                    aim_angle = mat_fast_helper_a(v20[0], v20[1]);
                    if (M2C_FIELD(((Hero *)g_hero_state)->ptr[0x2290/4], u8* , 0x42) == 0x31) {
                        aim_angle = fast_subtract_rotations(aim_angle, 1.5707965f);
                        aim_twist_scale = 0.2f;
                    } else {
                        aim_angle = fast_subtract_rotations(aim_angle, -1.5707965f);
                        aim_twist_scale = 0.5f;
                    }
                    ((Hero *)g_hero_l20_state_alias)->f[0x1C8/4] = (f32) (aim_angle * aim_twist_scale);
                    ((Hero *)g_hero_l20_state_alias)->f[0x278/4] = (f32) (aim_angle * k03);
                } else {
                    aim_anim_id = M2C_FIELD(((Hero *)g_hero_state)->ptr[0x2290/4], u8* , 0x43);
                    if (aim_anim_id == 0x31) {
                        arm_lean_gain = 0.58823526f;
                        arm_angle = FastAddRotations(-0.8203048f, ((Hero *)g_hero_state)->f[0x6A0/4]);
                        arm_base_angle = 0.73303837f;
                        ((Hero *)g_hero_l20_state_alias)->f[0x278/4] = arm_angle;
                        ((Hero *)g_hero_l20_state_alias)->f[0x118/4] = FastAddRotations(arm_base_angle, ((Hero *)g_hero_state)->f[0x6A0/4] * arm_lean_gain);
                        ((Hero *)g_hero_l20_state_alias)->f[0x1C8/4] = FastAddRotations(arm_base_angle, ((Hero *)g_hero_state)->f[0x6A0/4] * arm_lean_gain);
                    } else if (aim_anim_id == 0x48) {
                        arm_lean_gain = 0.5f;
                        arm_angle = FastAddRotations(0.13962635f, ((Hero *)g_hero_state)->f[0x6A0/4]);
                        arm_base_angle = -0.06981318f;
                        ((Hero *)g_hero_l20_state_alias)->f[0x278/4] = arm_angle;
                        ((Hero *)g_hero_l20_state_alias)->f[0x118/4] = FastAddRotations(arm_base_angle, ((Hero *)g_hero_state)->f[0x6A0/4] * arm_lean_gain);
                        ((Hero *)g_hero_l20_state_alias)->f[0x1C8/4] = FastAddRotations(arm_base_angle, ((Hero *)g_hero_state)->f[0x6A0/4] * arm_lean_gain);
                    } else if (aim_anim_id == 0x47) {
                        arm_lean_gain = 0.58823526f;
                        arm_angle = FastAddRotations(-0.8203048f, ((Hero *)g_hero_state)->f[0x6A0/4]);
                        arm_base_angle = 0.73303837f;
                        ((Hero *)g_hero_l20_state_alias)->f[0x278/4] = arm_angle;
                        ((Hero *)g_hero_l20_state_alias)->f[0x118/4] = FastAddRotations(arm_base_angle, ((Hero *)g_hero_state)->f[0x6A0/4] * arm_lean_gain);
                        ((Hero *)g_hero_l20_state_alias)->f[0x1C8/4] = FastAddRotations(arm_base_angle, ((Hero *)g_hero_state)->f[0x6A0/4] * arm_lean_gain);
                    }
                }
            }
            next_point_index = path_advance_index(((Hero *)g_hero_state)->i[0x630/4], ((Hero *)g_hero_state)->i[0x634/4], ((Hero *)g_hero_state)->i[0x648/4], ((Hero *)g_hero_state)->i[0x654/4]);
            FastVecSub((s32) ((TI128*)v20), (s32) &((TI128 *)((Hero *)g_hero_state)->ptr[0x630/4])[next_point_index + 1], (s32)((TI128*)v0));
            if (FastVecLength((s32) ((TI128*)v20)) < 0.001f) {
                if (((Hero *)g_hero_state)->i[0x634/4] == next_point_index) {
                    ((Hero *)g_hero_state)->i[0x640/4] = 1;
                } else {
                    goto block_807;
                }
            } else {
                ((Hero *)g_hero_state)->f[0x64C/4] = mat_fast_helper_a(v20[0], v20[1]);
                ((Hero *)g_hero_state)->f[0x650/4] = mat_fast_helper_a(vec_length_xy((s32) ((TI128*)v20)), M2C_BITWISE(f32, v20[2]));
block_807:
                ((Hero *)g_hero_state)->f[0x1A0/4] = FastAddRotations(((Hero *)g_hero_state)->f[0x64C/4], ((Hero *)g_hero_state)->f[0x658/4]);
                hero_steer_heading(0, 0.015f, 0.15f, 0.10471977f);
                rail_state_motion = ((Hero *)g_hero_state)->u[0x2294/4];
                if ((((u32) (rail_state_motion - 0x28) < 2U) && (((Hero *)g_hero_state)->b[0x49C] == 0)) || (rail_state_motion == 0x3E)) {
                    if (((Hero *)g_hero_state)->i[0x694/4] != 0) {
                        yaw_to_point = mat_fast_helper_a(((Hero *)g_hero_state)->f[0x620/4] - ((Hero *)g_hero_state)->f[0x80/4], ((Hero *)g_hero_state)->f[0x624/4] - ((Hero *)g_hero_state)->f[0x84/4]);
                        if (FastDiffRots(((Hero *)g_hero_state)->f[0x98/4], yaw_to_point) < 1.5707965f) {
                            ((Hero *)g_hero_state)->f[0x1A0/4] = yaw_to_point;
                            hero_steer_heading(0, 0.04f, 0.2f, 0.10471977f);
                        }
                    }
                    if ((((Hero *)g_hero_state)->i[0x660/4] != 0) && (((Hero *)g_hero_state)->i[0x678/4] < 0x31)) {
                        FastVecSub((s32) ((TI128*)v20), (s32)((TI128*)v0), (s32) ((TI128*)v10));
                        switch_frames = ((Hero *)g_hero_state)->i[0x678/4] + 1;
                        ((Hero *)g_hero_state)->i[0x678/4] = switch_frames;
                        FastVecScale((s32) ((TI128*)v20), (s32) ((TI128*)v20), (f32) switch_frames * 0.020833334f);
                        prev_switch_fraction = (f32) (((Hero *)g_hero_state)->i[0x678/4] - 1) * 0.020833334f;
                        FastVecSub((s32) ((TI128*)v30), (s32)((TI128*)v0), (s32) ((TI128*)v10));
                        FastVecScale((s32) ((TI128*)v30), (s32) ((TI128*)v30), prev_switch_fraction);
                        ((Hero *)g_hero_state)->f[0x88/4] = (f32) (((Hero *)g_hero_state)->f[0x88/4] + (M2C_BITWISE(f32, v20[2]) - v30[2]));
                        FastVecAdd((s32) ((TI128*)v30), (s32) ((TI128*)v10), (s32) ((TI128*)v20));
                        FastVecSub((s32) ((TI128*)v20), (s32) ((TI128*)v30), (s32) (((void*)g_hero_state) + 0x80));
                        ((Hero *)g_hero_state)->f[0xF0/4] = v20[0];
                        ((Hero *)g_hero_state)->f[0xF4/4] = v20[1];
                        FastVecSub((s32) ((TI128*)v20), (s32)((TI128*)v0), (s32) (((void*)g_hero_state) + 0x5D0));
                        rail_point_z = ((Hero *)g_hero_state)->f[0x5D8/4];
                        moved_z = ((Hero *)g_hero_state)->f[0x88/4] + M2C_BITWISE(f32, v20[2]);
                        ((Hero *)g_hero_state)->f[0x88/4] = moved_z;
                        if (moved_z < rail_point_z) {
                            if (((Hero *)g_hero_state)->i[0x678/4] < 0x31) {
                                if (moved_z < rail_point_z) {
                                    ((Hero *)g_hero_state)->f[0x88/4] = rail_point_z;
                                }
                            }
                        }
                    } else {
                        FastVecSub((s32) ((TI128*)v20), (s32)((TI128*)v0), (s32)(g_hero_state + 0x5D0));
                        ((Hero *)g_hero_state)->f[0xF0/4] = v20[0];
                        ((Hero *)g_hero_state)->f[0xF4/4] = v20[1];
                        ((Hero *)g_hero_state)->f[0x88/4] = (f32) (((Hero *)g_hero_state)->f[0x88/4] + M2C_BITWISE(f32, v20[2]));
                        FastVecSub((s32) ((TI128*)v30), (s32)(g_hero_state + 0x5D0), (s32)(g_hero_state + 0x80));
                        v30[2] = 0.0f;
                        if (FastVecLength((s32) ((TI128*)v30)) > 0.016666668f) {
                            vec_scale_to_length((s32) ((TI128*)v30), (s32) ((TI128*)v30), 0.016666668f);
                        }
                        ((Hero *)g_hero_state)->f[0x80/4] = (f32) (((Hero *)g_hero_state)->f[0x80/4] + v30[0]);
                        ((Hero *)g_hero_state)->f[0x84/4] = (f32) (((Hero *)g_hero_state)->f[0x84/4] + v30[1]);
                    }
                    if (((Hero *)g_hero_state)->u[0x2294/4] == 0x3E) {
                        ((Hero *)g_hero_state)->f[0xF8/4] = (f32) (((Hero *)g_hero_state)->f[0xF8/4] - 0.006388889f);
                    } else {
                        ApplyHeroGravityAndJumpMotion();
                    }
                } else {
                    ((Hero *)g_hero_state)->i[0x660/4] = 0;
                    rail_lean_target = 0.0f;
                    if ((((Hero *)g_hero_state)->f[0x24B8/4] > 0.2f) && (rail_steer_enabled != 0)) {
                        hero_resolve_stick_direction(1.0f, 0);
                        rail_lean_target = fast_subtract_rotations(((Hero *)g_hero_state)->f[0x1A0/4], ((Hero *)g_hero_state)->f[0x64C/4]);
                        if (rail_lean_target > 0.78539824f) {
                            rail_lean_target = 0.78539824f;
                        } else if (rail_lean_target < -0.78539824f) {
                            rail_lean_target = -0.78539824f;
                        }
                    }
                    math_approach_with_velocity((s32)(g_hero_state + 0x6A0), rail_lean_target, (s32)(g_hero_state + 0x6A4), 0.015f, 0.3f, 0.0f, 0);
                    ApproachValue((s32)(g_hero_state + 0x680), 0.20000002f, 0.004166667f);
                    slope_point_index = ((Hero *)g_hero_state)->i[0x634/4];
                    slope_point_offset = ((Hero *)g_hero_state)->f[0x638/4];
                    qcopy(v20, &((Hero *)g_hero_state)->q[0x80/16]);
                    Spline_AdvanceByDistance(((Hero *)g_hero_state)->i[0x630/4], (s32) ((TI128*)v20), (s32) &slope_point_index, (s32) &slope_point_offset, ((Hero *)g_hero_state)->i[0x654/4], 0.3f);
                    rail_slope = mat_fast_helper_a(vec_distance_xy((s32)(g_hero_state + 0x5D0), (s32) ((TI128*)v20)), M2C_BITWISE(f32, v20[2]) - ((Hero *)g_hero_state)->f[0x5D8/4]);
                    if (rail_slope > 0.0f) {
                        slope_boost_target = rail_slope * -0.07957746f;
                        if (rail_slope > 0.26179942f) {
                            ((Hero *)g_hero_state)->i[0x67C/4] = 0;
                        } else if ((rail_slope < 0.13962635f) && (((Hero *)g_hero_state)->i[0x67C/4] == 0)) {
                            ((Hero *)g_hero_state)->i[0x67C/4] = -1;
                        }
                    } else {
                        slope_boost_target = -rail_slope * 0.38197184f;
                        if (rail_slope < -0.19198623f) {
                            ((Hero *)g_hero_state)->i[0x67C/4] = 1;
                        } else if ((rail_slope > -0.122173056f) && (((Hero *)g_hero_state)->i[0x67C/4] == 1)) {
                            ((Hero *)g_hero_state)->i[0x67C/4] = -1;
                        }
                    }
                    if (((Hero *)g_hero_state)->f[0x674/4] < slope_boost_target) {
                        ApproachValue((s32) (((void*)g_hero_state) + 0x674), slope_boost_target, 0.0022222223f);
                    } else {
                        ApproachValue((s32) (((void*)g_hero_state) + 0x674), slope_boost_target, 0.00055555557f);
                    }
                    if (((Hero *)g_hero_state)->f[0x674/4] > 0.20000002f) {
                        ((Hero *)g_hero_state)->f[0x674/4] = 0.20000002f;
                    }
                    if (((Hero *)g_hero_state)->f[0x674/4] < -0.041666668f) {
                        ((Hero *)g_hero_state)->f[0x674/4] = -0.041666668f;
                    }
                    rail_speed = ((Hero *)g_hero_state)->f[0x680/4] + ((Hero *)g_hero_state)->f[0x674/4];
                    ((Hero *)g_hero_state)->f[0x644/4] = rail_speed;
                    if (rail_speed < 0.0f) {
                        ((Hero *)g_hero_state)->f[0x644/4] = 0.0f;
                    }
                    rail_point = ((void*)g_hero_state) + 0x5D0;
                    FastVecSub((s32) (((void*)g_hero_state) + 0xF0), (s32)((TI128*)v0), (s32) rail_point);
                    rail_rider_position = ((void*)g_hero_state) + 0x80;
                    FastVecSub((s32) ((TI128*)v20), (s32) rail_point, (s32) rail_rider_position);
                    spring_offset = -FastVecLength((s32) ((TI128*)v20));
                    math_spring_float_to_goal((s32) &spring_offset, (s32) (((void*)g_hero_state) + 0x6AC), 0.0f, 0.03f, 0.3f, 0.116666675f);
                    offset_length = FastVecLength((s32) ((TI128*)v20));
                    if (offset_length < ((Hero *)g_hero_state)->f[0x6AC/4]) {
                        ((Hero *)g_hero_state)->f[0x6AC/4] = offset_length;
                    }
                    spring_length = ((Hero *)g_hero_state)->f[0x6AC/4];
                    if (spring_length < offset_length) {
                        vec_scale_to_length((s32) ((TI128*)v20), (s32) ((TI128*)v20), spring_length);
                    }
                    FastVecAdd((s32) rail_rider_position, (s32) rail_rider_position, (s32) ((TI128*)v20));
                    rail_hero_z = ((Hero *)g_hero_state)->f[0x88/4];
                    rail_floor_z = ((Hero *)g_hero_state)->f[0x5D8/4];
                    if (rail_hero_z < rail_floor_z) {
                        if (((Hero *)g_hero_state)->f[0x31C/4] < 1.0f) {
                            if (rail_hero_z < rail_floor_z) {
                                ((Hero *)g_hero_state)->f[0x88/4] = rail_floor_z;
                            }
                        }
                    }
                }
                if (((Hero *)g_hero_state)->u[0x2294/4] == 0x2A) {
                    if (((Hero *)g_hero_state)->i[0x1B8/4] < 0x14) {
                        swat_yaw = FastAddRotations(((Hero *)g_hero_state)->f[0x64C/4], math_random_signed_float_range(0.3490659f, 0.6108653f));
                        probe_point[0] = math_fast_sin_or_cos_a(swat_yaw);
                        probe_point[1] = math_fast_sin_or_cos_b(swat_yaw);
                        probe_point[2] = 0.0f;
                        make_hit_descriptor((s32) ((TI128*)v20), (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0x10000, 1.0f, (s32) &probe_point[0]);
                        qcopy(ledge_edge, &((Hero *)g_hero_state)->q[0x80/16]);
                        ledge_edge[2] += 0.6f;
                        coll_process_hit(1.0f, (s32) ((TI128*)ledge_edge), 0x10, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], (s32) ((TI128*)v20));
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
    case 0x46:                                      /* switch 1 */
    case 0x47:                                      /* switch 1 */
        FastVecSub((s32)(g_hero_state + 0x190), (s32)(g_hero_state + 0x560), (s32)(g_hero_state + 0x550));
        ((Hero *)g_hero_state)->f[0x1A0/4] = mat_fast_helper_a(((Hero *)g_hero_state)->f[0x190/4], ((Hero *)g_hero_state)->f[0x194/4]);
        hero_steer_heading(0, 0.02f, 0.2f, 0.078539826f);
        FastVecSub((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0x550), (s32)(g_hero_state + 0x80));
        vec_clamp_length((s32)(g_hero_state + 0xF0), 0.028333336f);
        ApproachValue((s32)(g_hero_state + 0x580), ((Hero *)g_hero_state)->f[0x88/4], 0.050000004f);
        break;
    case 0x19:                                      /* switch 1 */
    case 0x1A:                                      /* switch 1 */
        FastVecSub((s32)(g_hero_state + 0x190), (s32)(g_hero_state + 0x560), (s32)(g_hero_state + 0x550));
        ((Hero *)g_hero_state)->f[0x1A0/4] = mat_fast_helper_a(((Hero *)g_hero_state)->f[0x190/4], ((Hero *)g_hero_state)->f[0x194/4]);
        hero_steer_heading(0, 0.02f, 0.2f, 0.078539826f);
        FastVecSub((s32) ((TI128*)ledge_edge), (s32)(g_hero_state + 0x560), (s32)(g_hero_state + 0x550));
        vec_clear_128((s32)(g_hero_state + 0xF0));
        if (((Hero *)g_hero_state)->u[0x2294/4] == 0x19) {
            FastVecCross((s32) &v40[0], (s32)(g_hero_state + 0x2C0), (s32) ((TI128*)ledge_edge));
        } else {
            FastVecCross((s32) &v40[0], (s32) ((TI128*)ledge_edge), (s32)(g_hero_state + 0x2C0));
        }
        vec_scale_to_length((s32) &v40[0], (s32) &v40[0], 0.2f);
        FastVecAdd((s32) &probe_point[0], (s32)(g_hero_state + 0x80), (s32) &v40[0]);
        if ((hero_find_ledge_grab((s32)(g_hero_state + 0x80), (s32)(g_hero_state + 0x90), 0) != 0) && (hero_find_ledge_grab((s32) &probe_point[0], (s32)(g_hero_state + 0x90), (s32)((TI128*)v0)) != 0)) {
            FastVecSub((s32)(g_hero_state + 0xF0), (s32)((TI128*)v0), (s32)(g_hero_state + 0x80));
            table_offset = FloatToInt(((Hero *)g_hero_state)->f[0xC38/4]) * 4;
            table_base = (s32)g_hero_state_machine_bytes;
            vec_scale_to_length((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), *(f32*)(table_offset + table_base) * 0.5f);
        }
        break;
    case 0x76:                                      /* switch 1 */
        ((Hero *)g_hero_state)->f[0x1A0/4] = ((Hero *)g_hero_state)->f[0x32C/4];
        ((Hero *)g_hero_state)->f[0x1B0/4] = 0.09166667f;
        ApproachHeroVelocity(0.0069444445f);
        hero_apply_mode_transform((s32) (((void*)g_hero_state) + 0xF0), (s32) ((void*)g_hero_state) + 0x130, 0.005f);
        break;
    case 0x6:                                       /* switch 1 */
    case 0x2C:                                      /* switch 1 */
        if (((Hero *)g_hero_state)->u[0x2294/4] == 0x2C) {
            tilt_target = 0.0f;
            if (((Hero *)g_hero_state)->f[0x31C/4] > 4.0f) {
                tilt_target = 0.43633235f;
            }
            qcopy(v0, &((Hero *)g_hero_state)->q[0x90/16]);
            math_approach_with_velocity((s32) &v0[1], tilt_target, (s32) (((void*)g_hero_state) + 0xA4), 0.02f, 0.3f, 0.043633237f, 0);
            math_approach_with_velocity((s32)((TI128*)v0), 0.0f, (s32) (((void*)g_hero_state) + 0xA0), 0.02f, 0.3f, 0.043633237f, 0);
            hero_start_pose_offset(((Hero *)g_hero_state)->f[0xA0/4], ((Hero *)g_hero_state)->f[0xA4/4], 0.0f);
            if (((Hero *)g_hero_state)->f[0x31C/4] > 1.0f) {
                ((Hero *)g_hero_state)->i[0x2298/4] = 1;
            }
        }
        hero_update_target_speed();
        if (((Hero *)g_hero_state)->h[0x1E0/2] == 0) {
            hero_update_airborne_steering();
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
        drift_velocity = ((void*)g_hero_state) + 0xF0;
        ApproachValue((s32) (((void*)g_hero_state) + 0xA88), ((Hero *)g_hero_state)->f[0xA90/4], 0.0024240687f);
        ApproachValue((s32) (((void*)g_hero_state) + 0xA8C), ((Hero *)g_hero_state)->f[0xA94/4], 0.0024240687f);
        hero_start_pose_offset(((Hero *)g_hero_state)->f[0xA88/4], ((Hero *)g_hero_state)->f[0xA8C/4], 0.0f);
        func_L00_002EE4D8((s32) drift_velocity, (s32) drift_velocity, vec_length_xy((s32) drift_velocity) * 0.9f);
        hero_apply_mode_transform((s32) drift_velocity, (s32) drift_velocity, ((Hero *)g_hero_state)->f[0xA80/4]);
        if (cam_get_view_space_height((s32) drift_velocity) < -0.8333334f) {
            cam_set_view_space_height((s32) drift_velocity, (s32) drift_velocity, -0.8333334f);
        }
        break;
    /* Hover with a gauge: holding the 0x40 button thrusts while the value at 0x5B0 drains. */
    case 0x82:                                      /* switch 1 */
        snd_update_slot_object(4, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0xD);
        gauge_sweep = (f32) math_lerp_int(0x2D0, 0xB4, ((Hero *)g_hero_state)->f[0x5B0/4] * 0.02f) * 0.00029088825f;
        gauge_popup_show(2, math_update_angle_and_blend((s32) (((void*)g_hero_state) + 0x5A0), 0x60FFFFFF, 0x40FFC0A0, gauge_sweep), 0, 1.0f - (((Hero *)g_hero_state)->f[0x5B0/4] * 0.02f));
        thrust_held = (s32) ((Hero *)g_pad_state)->d[0x1A0/8] & 0x40;
        if (((Hero *)g_hero_state)->f[0x5B0/4] == 0.0f) {
            thrust_held = 0;
        }
        if (thrust_held != 0) {
            ApproachValue((s32) (((void*)g_hero_state) + 0x5B0), 0.0f, 0.1f);
            thrust_velocity = ((void*)g_hero_state) + 0xF0;
            cam_offset_point_in_view_space((s32) thrust_velocity, (s32) thrust_velocity, 0.025f);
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
        hover_vertical_speed = cam_get_view_space_height((s32)(g_hero_state + 0xF0));
        if ((((Hero *)g_hero_state)->f[0x5B0/4] > 25.0f) && (((Hero *)g_hero_state)->h[0x5BE/2] < 0x5A) && (hover_vertical_speed < 0.0f) && (hover_height = ((Hero *)g_hero_state)->f[0x31C/4], (hover_height < 1.2f))) {
            fall_damping = (hover_height - 0.25f) * 1.0526315f;
            ((Hero *)g_hero_state)->h[0x5BE/2] = (s16) ((u16) ((Hero *)g_hero_state)->h[0x5BE/2] + 1);
            if (fall_damping < 0.0f) {
                fall_damping = 0.0f;
            }
            cam_set_view_space_height((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), hover_vertical_speed * fall_damping);
            if (((Hero *)g_hero_state)->f[0x31C/4] < 0.25f) {
                math_spring_float_to_goal((s32)(g_hero_state + 0x88), (s32)(g_hero_state + 0x5B4), ((Hero *)g_hero_state)->f[0x318/4] + 0.25f, 0.027f, 0.3f, 0.083333336f);
            }
        } else if (hover_vertical_speed > 0.0f) {
            ((Hero *)g_hero_state)->h[0x5BE/2] = 0;
        }
        (*(f32*)&g_camera_l20_view_height) = cam_get_view_space_height((s32)(g_hero_state + 0xF0));
        hero_apply_mode_pose_offsets();
        hero_resolve_stick_direction(((Hero *)g_hero_state)->f[0x24B8/4] * 0.20000002f, 0);
        if (((Hero *)g_hero_state)->f[0x24B8/4] < 0.2f) {
            ((Hero *)g_hero_state)->f[0x1A0/4] = (f32) ((Hero *)g_hero_state)->f[0x98/4];
        }
        hero_steer_heading(0, 0.027f, 0.3f, ((Hero *)g_hero_state)->f[0x24B8/4] * 0.087266475f);
        hover_accel = 0.0013888889f;
        if (((Hero *)g_hero_state)->f[0x24B8/4] < 0.2f) {
            hover_accel = 0.00055555557f;
        }
        ApproachHeroVelocity(hover_accel);
        break;
    case 0x8:                                       /* switch 1 */
        if (hero_slot_item_id(3) == 2) {
            item_voice = ((Hero *)g_hero_state)->i[0x243C/4];
            if (item_voice != -1) {
                item_voice_slot = (item_voice * 0x70) + (s32)g_sound_state;
                if ((M2C_FIELD(item_voice_slot, s32* , 0x88) == ((Hero *)g_hero_state)->ptr[0x2290/4]) && (M2C_FIELD(item_voice_slot, u8* , 0x74) != 0)) {
                    snd_stop_voice(item_voice);
                }
            }
            ((Hero *)g_hero_state)->i[0x243C/4] = -1;
            snd_update_slot_object(3, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 2);
        } else {
            jump_voice = ((Hero *)g_hero_state)->i[0x2438/4];
            if (jump_voice != -1) {
                jump_voice_slot = (jump_voice * 0x70) + (s32)g_sound_state;
                if ((M2C_FIELD(jump_voice_slot, s32* , 0x88) == ((Hero *)g_hero_state)->ptr[0x2290/4]) && (M2C_FIELD(jump_voice_slot, u8* , 0x74) != 0)) {
                    snd_stop_voice(jump_voice);
                }
            }
            ((Hero *)g_hero_state)->i[0x2438/4] = -1;
            snd_update_slot_object(4, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0xD);
        }
        glide_speed = 0.050000004f;
        if (((Hero *)g_hero_state)->i[0x1338/4] == 3) {
            glide_speed = 0.083333336f;
        }
        sink_ratio = 0.72f;
        sink_ratio_override = ((Hero *)g_hero_state)->f[0x24C8/4];
        if (((Hero *)g_hero_state)->b[0x24EF] != 0) {
            glide_speed = 0.12833333f;
            sink_ratio = 0.98640007f;
        }
        if (sink_ratio_override != 0.0f) {
            sink_ratio = sink_ratio_override;
        }
        glide_velocity = ((void*)g_hero_state) + 0xF0;
        glide_vertical_speed = cam_get_view_space_height((s32) glide_velocity);
        hero_resolve_stick_direction(glide_speed, 0);
        hero_steer_heading(0, 0.025f, 0.3f, 0.20943955f);
        hero_approach_speed(0.004166667f, 0.0019444445f);
        hero_compute_push_direction(99999.0f);
        hero_apply_mode_pose_offsets();
        cam_project_vector_onto_view_plane((s32) glide_velocity, (s32) glide_velocity);
        math_spring_float_to_goal((s32) &glide_vertical_speed, (s32) (((void*)g_hero_state) + 0xA98), -glide_speed * sink_ratio, 0.025f, 0.3f, 0.28333336f);
        hero_apply_mode_transform((s32) glide_velocity, (s32) glide_velocity, -glide_vertical_speed);
        glide_z = ((Hero *)g_hero_state)->f[0x88/4];
        if (glide_z < ((Hero *)g_hero_state)->f[0x490/4]) {
            ApproachValue((s32) (((void*)g_hero_state) + 0x490), glide_z, 0.06666667f);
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
        if (((Hero *)g_hero_state)->u[0x2294/4] == 0x12) {
            if (((Hero *)g_hero_state)->i[0x1B8/4] == 0x14) {
                part_emit_hero_dust_and_debris(3, 0x10, 1);
                if (g_ripple_surface != 0) {
                    RippleDisturb(g_ripple_surface, g_ripple_surface_data, 0, ((Hero *)g_hero_state)->f[0x80/4], ((Hero *)g_hero_state)->f[0x84/4], 0.4f, 0.35f);
                }
            }
            landing_anim_time = ((Hero *)g_hero_state)->f[0xC38/4];
            if ((landing_anim_time >= 4.0f) && (landing_anim_time <= 7.0f)) {
                EmitHeroRandomizedMotionEffects(7, 0, 0);
            }
        }
        takeoff_time = ((Hero *)g_hero_state)->h[0x4AC/2];
        jump_time = ((Hero *)g_hero_state)->i[0x1B8/4];
        if (jump_time == takeoff_time) {
            qcopy(&((Hero *)g_hero_state)->q[0x460/16], &((Hero *)g_hero_state)->q[0x80/16]);
        }
        if ((((Hero *)g_hero_state)->b[0x49C] != 0) || ((jump_time < takeoff_time) && (jump_state = ((Hero *)g_hero_state)->u[0x2294/4], (jump_state != 0xB)) && (jump_state != 0x10) && (jump_state != 0xC) && (jump_state != 0x11) && (jump_state != 0x1B) && (jump_state != 0x89) && (jump_state != 0x48))) {
            if (((Hero *)g_hero_state)->h[0x528/2] != 0) {
                hero_steer_reference_point();
                if ((((Hero *)g_hero_state)->u[0x2294/4] == 0xA) && (((Hero *)g_hero_state)->i[0x1B8/4] < 0xA) && (((Hero *)g_hero_state)->f[0x178/4] < 0.116666675f)) {
                    ((Hero *)g_hero_state)->f[0xF0/4] = (f32) (((Hero *)g_hero_state)->f[0xF0/4] + (math_fast_sin_or_cos_a(((Hero *)g_hero_state)->f[0x98/4]) * 0.011666667f));
                    ((Hero *)g_hero_state)->f[0xF4/4] = (f32) (((Hero *)g_hero_state)->f[0xF4/4] + (math_fast_sin_or_cos_b(((Hero *)g_hero_state)->f[0x98/4]) * 0.011666667f));
                    qcopy(&((Hero *)g_hero_state)->q[0x140/16], &((Hero *)g_hero_state)->q[0xF0/16]);
                }
            } else {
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
                    flip_time = ((Hero *)g_hero_state)->i[0x1B8/4];
                    if (flip_time < (((Hero *)g_hero_state)->h[0x4AC/2] + 4)) {
                        cam_offset_point_by_side_direction((s32) (((void*)g_hero_state) + 0xF0), (s32) (((void*)g_hero_state) + 0xF0), (f32) flip_time * 0.0044444446f);
                    }
                }
                if (((Hero *)g_hero_state)->u[0x2294/4] == 0xA) {
                    long_jump_time = ((Hero *)g_hero_state)->i[0x1B8/4];
                    if (long_jump_time < 0x22) {
                        cam_offset_point_by_side_direction((s32) (((void*)g_hero_state) + 0xF0), (s32) (((void*)g_hero_state) + 0xF0), (f32) long_jump_time * 0.014722222f);
                    }
                }
                if ((((Hero *)g_hero_state)->i[0x1B8/4] < 0xA) && (((Hero *)g_hero_state)->f[0x24B8/4] > 0.2f)) {
                    qcopy(v0, &((Hero *)g_hero_state)->q[0x80/16]);
                    cam_offset_point_in_view_space((s32)((TI128*)v0), (s32)((TI128*)v0), 0.5f);
                    cam_offset_point_by_side_direction((s32) ((TI128*)v10), (s32)((TI128*)v0), 0.95f);
                    if (CollLine((s32)((TI128*)v0), (s32) ((TI128*)v10), 4, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0) != 0) {
                        ((Hero *)g_hero_state)->h[0x524/2] = 1;
                    }
                }
            }
        } else {
            hero_update_airborne_steering();
            if (((Hero *)g_hero_state)->u[0x2294/4] == 0x12) {
                jump_velocity = ((void*)g_hero_state) + 0xF0;
                jump_flat_speed = vec_length_xy((s32) jump_velocity);
                if (jump_flat_speed > 0.06166667f) {
                    jump_flat_speed = 0.06166667f;
                }
                vec_fast_normalize_helper((s32) jump_velocity, (s32) jump_velocity, jump_flat_speed);
            }
        }
        ground_z = ((Hero *)g_hero_state)->f[0x318/4];
        tracked_z = ((Hero *)g_hero_state)->f[0x490/4];
        if (tracked_z < ground_z) {
            raised_z = tracked_z + 0.10000001f;
            ((Hero *)g_hero_state)->f[0x490/4] = raised_z;
            if (ground_z < raised_z) {
                ((Hero *)g_hero_state)->f[0x490/4] = ground_z;
            }
        }
        hero_z = ((Hero *)g_hero_state)->f[0x88/4];
        if (hero_z < ((Hero *)g_hero_state)->f[0x490/4]) {
            ((Hero *)g_hero_state)->f[0x490/4] = hero_z;
        }
        if ((((Hero *)g_hero_state)->h[0x4AC/2] < ((Hero *)g_hero_state)->i[0x1B8/4]) && (cam_get_view_space_height((s32) (((void*)g_hero_state) + 0xF0)) < 0.001f) && ((((Hero *)g_hero_state)->b[0x49D] == 0) || (((Hero *)g_hero_state)->i[0x1B8/4] > ((Hero *)g_hero_state)->i[0x434/4])) && ((((Hero *)g_hero_state)->u[0x2294/4] != 0xE) || (((Hero *)g_hero_state)->i[0x1B8/4] >= 0x12))) {
            landing_value = ((Hero *)g_hero_state)->f[0x458/4];
            ((Hero *)g_hero_state)->b[0x49E] = 1U;
            if (landing_value != 0.0f) {
                ((Hero *)g_hero_state)->f[0x520/4] = landing_value;
            }
        }
        if (((Hero *)g_hero_state)->b[0x22B4] == 0) {
            hero_apply_mode_pose_offsets();
        }
        if (((Hero *)g_hero_state)->b[0x22B4] == 1) {
            UpdateHeroMotionResponseParameters();
        }
        final_state = ((Hero *)g_hero_state)->u[0x2294/4];
        if ((final_state == 0x10) || (final_state == 0xD)) {
            moby_update_transform_history_followers((s32) (((void*)g_hero_state) + 0x18E0), (((Hero *)g_hero_state)->i[0x1B8/4] < 0xD) ? 0 : 2);
        }
        if (((Hero *)g_hero_state)->u[0x2294/4] == 0x81) {
            moby_update_transform_history_followers((s32) (((void*)g_hero_state) + 0x18E0), (((Hero *)g_hero_state)->i[0x1B8/4] < 0xE) ? 0 : 2);
        }
        if (((Hero *)g_hero_state)->u[0x2294/4] == 0x10) {
            if (((Hero *)g_hero_state)->i[0x1B8/4] >= 9) {
                if (((Hero *)g_hero_state)->f[0xC38/4] < 28.0f) {
                    hero_build_relative_point((s32)((TI128*)v0), 1, 0.8f, 0.0f, 0.3f);
                    swipe_hit_count = coll_process_hit(0.9f, (s32)((TI128*)v0), 0, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0);
                    if (swipe_hit_count != 0) {
                        FastVecScale((s32) ((TI128*)v10), (s32) (((void*)g_hero_state) + 0x110), 7.0f);
                        for (j = 0; j < swipe_hit_count; j++) {
                            if (moby_is_in_special_class_range(((s32 *)g_special_moby_table)[j]) != 0) {
                                part_queue_impact_effect(((s32 *)g_special_moby_table)[j], (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0x10000, (s32) (((void*)g_hero_state) + 0x80), (s32) ((TI128*)v10), 1.0f);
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
    /* A decaying slide: keeps the current flat velocity and reduces it by friction. */
    case 0x16:                                      /* switch 1 */
        slide_speed = cam_get_view_space_vector_length((s32)(g_hero_state + 0xF0));
        slide_friction = 0.0011111111f;
        if ((((Hero *)g_hero_state)->h[0x34E/2] == 0) && (((Hero *)g_hero_state)->i[0x1B8/4] >= 0xB)) {
            slide_friction = 0.0027777778f;
        }
        slide_speed = slide_speed - slide_friction;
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
        FastVecSub((s32)((TI128*)v0), (s32)(g_hero_state + 0x18A0), (s32)(g_hero_state + 0x80));
        ((Hero *)g_hero_state)->f[0x1A0/4] = mat_fast_helper_a(v0[0], v0[1]);
        goal_distance = vec_length_xy((s32)((TI128*)v0));
        if (goal_distance > 0.2f) {
            hero = (Hero *)g_hero_state;
            hero->f[0x24B8/4] = 1.0f;
            ((Hero *)g_hero_state)->f[0x1A0/4] = mat_fast_helper_a(v0[0], v0[1]);
            ((Hero *)g_hero_state)->f[0x1B0/4] = goal_distance;
            if (goal_distance < g_hero_l20_speed_params[0][2]) {
                ((Hero *)g_hero_state)->f[0x1B0/4] = g_hero_l20_speed_params[0][1] * 0.016666668f;
            } else {
                ((Hero *)g_hero_state)->f[0x1B0/4] = g_hero_l20_speed_params[1][1] * 0.016666668f;
            }
            if (((Hero *)g_hero_state)->b[0x22B4] == 1) {
                ((Hero *)g_hero_state)->f[0x1B0/4] = 0.015000001f;
            }
        } else {
            ((Hero *)g_hero_state)->f[0x24B8/4] = 1.0f;
            ((Hero *)g_hero_state)->f[0x1A0/4] = (f32) ((Hero *)g_hero_state)->f[0x18AC/4];
            ((Hero *)g_hero_state)->f[0x1B0/4] = 0.0f;
        }
        accel_factor = 1.0f;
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
        hero_approach_speed(accel_factor * 0.005f, 0.0055555557f);
        hero_compute_push_direction(99999.0f);
        if (((Hero *)g_hero_state)->b[0x22B4] == 0) {
            hero_slide_along_wall(1);
        }
        if (((Hero *)g_hero_state)->h[0x34E/2] != 0) {
            hero_apply_mode_transform((s32) ((void*)g_hero_state) + 0xF0, (s32) ((void*)g_hero_state) + 0x110, 0.0069444445f);
            hero_cancel_velocity_into_wall();
            break;
        }
        hero_apply_mode_transform((s32) ((void*)g_hero_state) + 0xF0, (s32) ((void*)g_hero_state) + 0xF0, 0.015000001f);
        break;
    case 0x63:                                      /* switch 1 */
        FastVecSub((s32)((TI128*)v0), (s32)(g_hero_state + 0x18A0), (s32)(g_hero_state + 0x80));
        if (FastVecDot((s32)((TI128*)v0), (s32)(g_hero_state + 0x160)) < 0.0f) {
            vec_clear_128((s32)(g_hero_state + 0x160));
        }
        vec_clear_128((s32)(g_hero_state + 0xF0));
        hero_shrink_vector_by_amount(0.0075000003f);
        hero_slide_along_wall(0);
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
    case 0x7A:                                      /* switch 1 */
        vec_clear_128((s32)(g_hero_state + 0xF0));
        M2C_FIELD(((void*)(g_hero_state + 0xF0)), f32* , 8) = -0.0058333334f;
        break;
    case 0x3F:                                      /* switch 1 */
    case 0x43:                                      /* switch 1 */
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        hero_resolve_stick_direction(1.0f, 0);
        ((Hero *)g_hero_state)->f[0x1B0/4] = 0.0f;
        hero_approach_speed(0.0f, 0.0035f);
        vec_clear_128((s32)(g_hero_state + 0xF0));
        hero_slide_along_wall(0);
        if (((Hero *)g_hero_state)->h[0x34E/2] != 0) {
            hero_apply_mode_transform((s32) ((void*)(g_hero_state + 0xF0)), (s32) ((void*)g_hero_state) + 0x130, 0.0069444445f);
            hero_cancel_velocity_into_wall();
            break;
        }
        hero_apply_mode_transform((s32) ((void*)(g_hero_state + 0xF0)), (s32) ((void*)(g_hero_state + 0xF0)), 0.015000001f);
        break;
    case 0x4D:                                      /* switch 1 */
        ((Hero *)g_hero_state)->f[0x1B0/4] = 0.0f;
        attack_record = (s32) &g_hero_l20_action_table[((Hero *)g_hero_state)->h[0xBFC/2]];
        attack_record_type = M2C_FIELD(attack_record, s32* , 4);
        switch (attack_record_type) {
        case 0:
            if (((Hero *)g_hero_state)->f[0xC38/4] < 5.5f) {
                ((Hero *)g_hero_state)->f[0x1B0/4] = 0.058333337f;
            }
            break;
        case 1:
            if (((Hero *)g_hero_state)->f[0xC38/4] < 5.5f) {
                ((Hero *)g_hero_state)->f[0x1B0/4] = 0.058333337f;
            }
            break;
        }
        if (((Hero *)g_hero_state)->i[0xC2C/4] == 0) {
            attack_anim_frame = ((Hero *)g_hero_state)->f[0xC38/4];
            if ((f32) M2C_FIELD(attack_record, s32* , 0x1C) <= attack_anim_frame) {
                if (attack_anim_frame <= (f32) M2C_FIELD(attack_record, s32* , 0x20)) {
                    joint_index = ((M2C_FIELD(attack_record, s32* , 4) ^ 1) == 0) ? 0 : 2;
                    moby_transform_joint_to_world((s32) ((Hero *)g_hero_state)->ptr[0x2290/4], joint_index, (s32) ((TI128*)v10));
                    moby_transform_joint_to_world((s32) ((Hero *)g_hero_state)->ptr[0x2290/4], joint_index | 1, (s32) ((TI128*)v20));
                    FastVecAdd((s32)((TI128*)v0), (s32) ((TI128*)v10), (s32) ((TI128*)v20));
                    FastVecScale((s32)((TI128*)v0), (s32)((TI128*)v0), 0.5f);
                    coll_sweep_from_object((s32) ((Hero *)g_hero_state)->ptr[0x2290/4], (s32)((TI128*)v0), 0x10000, 0.25f, 1.0f, 1.0f, 0, 1, 0);
                }
            }
        }
        ApproachValue((s32)(g_hero_state + 0xC20), 1.0f, 0.2f);
        if ((((Hero *)g_hero_state)->i[0xBE8/4] != 0) || (((Hero *)g_hero_state)->i[0xBE4/4] != 0)) {
            ((Hero *)g_hero_state)->f[0x1A0/4] = (f32) ((Hero *)g_hero_state)->f[0xBEC/4];
            hero_steer_heading(0, 0.05f, 0.2f, 0.2821616f);
        } else {
            hero_l00_select_aim_target(5.0f, 0.78539824f, 0.78539824f);
        }
        hero_approach_speed(0.010277778f, 0.007777778f);
        if (((Hero *)g_hero_state)->i[0xBE8/4] != 0) {
            if (((Hero *)g_hero_state)->b[0x22C3] == 2) {
                hero_set_push_direction((s32) (((void*)g_hero_state) + 0xBC0));
            } else {
                hero_compute_push_direction(((Hero *)g_hero_state)->f[0xBEC/4]);
            }
        } else {
            hero_compute_push_direction(99999.0f);
        }
        if (((Hero *)g_hero_state)->h[0x34E/2] != 0) {
            ((Hero *)g_hero_state)->f[0xF8/4] = (f32) (((Hero *)g_hero_state)->f[0x118/4] - 0.0069444445f);
            hero_cancel_velocity_into_wall();
        } else {
            ((Hero *)g_hero_state)->f[0xF8/4] = (f32) (((Hero *)g_hero_state)->f[0xF8/4] - 0.015000001f);
        }
        hero_try_surface_push_response(0.7f, 0.0f, 0.3f);
        break;
    case 0x4B:                                      /* switch 1 */
        hero_resolve_stick_direction(0.033333335f, 0);
        hero_steer_heading(0, 0.04f, 0.2f, 0.14544412f);
        hero_approach_speed(0.004166667f, 0.0019444445f);
        hero_compute_push_direction(99999.0f);
        cam_project_vector_onto_view_plane((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0));
        hero_apply_mode_transform((s32) ((void*)(g_hero_state + 0xF0)), (s32) ((void*)(g_hero_state + 0xF0)), 0.024000002f);
        break;
    case 0x4E:                                      /* switch 1 */
        ((Hero *)g_hero_state)->f[0x1A0/4] = (f32) ((Hero *)g_hero_state)->f[0x32C/4];
        ((Hero *)g_hero_state)->f[0x1B0/4] = 0.09166667f;
        ApproachHeroVelocity(0.0069444445f);
        transform_rate = 0.005f;
        transform_target = ((void*)g_hero_state) + 0x130;
        hero_apply_mode_transform((s32)(g_hero_state + 0xF0), (s32) transform_target, transform_rate);
        break;
    case 0x41:                                      /* switch 1 */
        hero_resolve_stick_direction(0.050000004f, 0);
        if (((Hero *)g_hero_state)->h[0x1E0/2] == 0) {
            hero_update_airborne_steering();
        }
        hero_apply_mode_transform((s32) (((void*)g_hero_state) + 0xF0), (s32) (((void*)g_hero_state) + 0xF0), 0.0033333334f);
        if (((Hero *)g_hero_state)->f[0xF8/4] < -0.16666667f) {
            ((Hero *)g_hero_state)->f[0xF8/4] = -0.16666667f;
        }
        break;
    case 0x44:                                      /* switch 1 */
        if (((Hero *)g_hero_state)->f[0xF8/4] > 0.0f) {
            hero_start_pose_offset(0.0f, 0.20943955f, 0.0f);
        }
        hero_apply_mode_transform((s32) ((void*)g_hero_state) + 0xF0, (s32) ((void*)g_hero_state) + 0xF0, 0.0055555557f);
        break;
    case 0x40:                                      /* switch 1 */
    case 0x4C:                                      /* switch 1 */
        hero_resolve_stick_direction(0.050000004f, 0);
        run_turn_limit = 0.16580631f;
        run_turn_rate = 0.033f;
        if (((Hero *)g_hero_state)->b[0x40F] != 0) {
            run_turn_limit = 0.19489513f;
            run_turn_rate = 0.037f;
        }
        hero_steer_heading(0, run_turn_rate, 0.15f, run_turn_limit);
        hero_approach_speed(0.005f, 0.0055555557f);
        if (((Hero *)g_hero_state)->f[0x174/4] < 0.011666667f) {
            ((Hero *)g_hero_state)->b[0x40C] = 1U;
            if ((math_fabs(((Hero *)g_hero_state)->f[0x1A8/4]) > 1.7453294f) && (((Hero *)g_hero_state)->f[0x24B8/4] > 0.8f)) {
                ((Hero *)g_hero_state)->b[0x40F] = 1U;
            }
        }
        run_stick_yaw = ReadPadFloatHistory(0);
        if ((FastDiffRots(run_stick_yaw, ReadPadFloatHistory(2)) > 2.617994f) && (math_fabs(((Hero *)g_hero_state)->f[0x1A8/4]) > 1.2217306f) && (((Hero *)g_hero_state)->f[0x24B8/4] > 0.8f)) {
            ((Hero *)g_hero_state)->b[0x40F] = 1U;
            ((Hero *)g_hero_state)->b[0x40C] = 1U;
        }
        if (math_fabs(((Hero *)g_hero_state)->f[0x1A8/4]) < 0.087266475f) {
            ((Hero *)g_hero_state)->b[0x40C] = 0U;
        }
        if (((Hero *)g_hero_state)->b[0x40F] != 0) {
            if (math_fabs(((Hero *)g_hero_state)->f[0x1A8/4]) < 0.06981318f) {
                ((Hero *)g_hero_state)->b[0x40F] = 0U;
            }
            if (((Hero *)g_hero_state)->b[0x40F] != 0) {
                run_skid_speed_cap = 0.050000004f - (math_fabs(((Hero *)g_hero_state)->f[0x1A8/4]) * 0.02122066f);
                if (run_skid_speed_cap < 0.0f) {
                    run_skid_speed_cap = 0.0f;
                }
                if (run_skid_speed_cap < ((Hero *)g_hero_state)->f[0x1B0/4]) {
                    ((Hero *)g_hero_state)->f[0x1B0/4] = run_skid_speed_cap;
                }
            }
        }
        if (((Hero *)g_hero_state)->b[0x40C] != 0) {
            hero_compute_push_direction(((Hero *)g_hero_state)->f[0x1A0/4]);
        } else {
            hero_compute_push_direction(99999.0f);
        }
        hero_slide_along_wall(1);
        if (((Hero *)g_hero_state)->h[0x34E/2] != 0) {
            hero_apply_mode_transform((s32) ((void*)g_hero_state) + 0xF0, (s32) ((void*)g_hero_state) + 0x130, 0.0069444445f);
            hero_cancel_velocity_into_wall();
        } else {
            hero_apply_mode_transform((s32) ((void*)g_hero_state) + 0xF0, (s32) ((void*)g_hero_state) + 0xF0, 0.015000001f);
        }
        break;
    case 0x42:                                      /* switch 1 */
        brake_speed = vec_length_xy((s32)(g_hero_state + 0xF0));
        if (*(s16 *)(g_hero_state + 0x34E) != 0) {
            brake_speed = brake_speed * 0.99f;
        } else {
            brake_speed = brake_speed * 0.92f;
        }
        func_L00_002EE4D8((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), brake_speed);
        hero_brake = ((void*)(g_hero_state + 0xF0)) - 0xF0;
        M2C_FIELD(hero_brake, s32* , 0xF8) = 0;
        if (M2C_FIELD(hero_brake, s16* , 0x34E) != 0) {
            hero_apply_mode_transform((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0) + 0x30, 0.0061111115f);
        } else {
            hero_apply_mode_transform((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), 0.004f);
        }
        break;
    case 0x49:                                      /* switch 1 */
    case 0x4A:                                      /* switch 1 */
        ((Hero *)g_hero_state)->f[0xC20/4] = 1.3f;
        FastVecSub((s32)(g_hero_state + 0x190), (s32)(g_hero_state + 0x560), (s32)(g_hero_state + 0x550));
        ((Hero *)g_hero_state)->f[0x1A0/4] = mat_fast_helper_a(((Hero *)g_hero_state)->f[0x190/4], ((Hero *)g_hero_state)->f[0x194/4]);
        hero_steer_heading(0, 0.02f, 0.2f, 0.078539826f);
        FastVecSub((s32) ((TI128*)ledge_edge), (s32)(g_hero_state + 0x560), (s32)(g_hero_state + 0x550));
        vec_clear_128((s32) (((void*)g_hero_state) + 0xF0));
        if (((Hero *)g_hero_state)->u[0x2294/4] == 0x49) {
            FastVecCross((s32) &v40[0], (s32) (((void*)g_hero_state) + 0x2C0), (s32) ((TI128*)ledge_edge));
        } else {
            FastVecCross((s32) &v40[0], (s32) ((TI128*)ledge_edge), (s32) (((void*)g_hero_state) + 0x2C0));
        }
        vec_scale_to_length((s32) &v40[0], (s32) &v40[0], 0.2f);
        FastVecAdd((s32) &probe_point[0], (s32)(g_hero_state + 0x80), (s32) &v40[0]);
        if ((hero_find_ledge_grab((s32)(g_hero_state + 0x80), (s32)(g_hero_state + 0x90), 0) != 0) && (hero_find_ledge_grab((s32) &probe_point[0], (s32)(g_hero_state + 0x90), (s32)((TI128*)v0)) != 0)) {
            FastVecSub((s32)(g_hero_state + 0xF0), (s32)((TI128*)v0), (s32)(g_hero_state + 0x80));
            vec_scale_to_length((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), g_hero_l20_speed_scale_table[FloatToInt(((Hero *)g_hero_state)->f[0xC38/4])] * 0.5f);
            break;
        }
        break;
    case 0x8D:                                      /* switch 1 */
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        if (((*(s32*)&g_hero_hazard_flag) == 0) && (((Hero *)g_hero_state)->u[0x2294/4] != 0x6F)) {
            shot_velocity = ((void*)g_hero_state) + 0xF0;
            hero_update_held_grab();
            hero_resolve_stick_direction(1.0f, 0);
            ((Hero *)g_hero_state)->f[0x1B0/4] = 0.0f;
            hero_approach_speed(0.0f, 0.0035f);
            vec_clear_128((s32) shot_velocity);
            hero_slide_along_wall(0);
            if (((Hero *)g_hero_state)->h[0x34E/2] != 0) {
                hero_apply_mode_transform((s32) shot_velocity, (s32) ((void*)g_hero_state) + 0x130, 0.0069444445f);
                hero_cancel_velocity_into_wall();
                break;
            }
            hero_apply_mode_transform((s32) shot_velocity, (s32) shot_velocity, 0.015000001f);
            break;
        }
        break;
    case 0x91:                                      /* switch 1 */
        if (((Hero *)g_hero_state)->h[0x1E0/2] < 0xA) {
            if (g_hero_hazard_flag == 0) {
                if (((Hero *)g_hero_state)->u[0x2294/4] != 0x6F) {
                    ((Hero *)g_hero_state)->h[0x1E0/2] = 0x28;
                    ((Hero *)g_hero_state)->i[0x229C/4] = 0;
                    ((Hero *)g_hero_state)->i[0x24A0/4] = 0;
                    hero_exit_vehicle_mode(0);
                    FadeToBlack(0x10);
                    ((Hero *)g_hero_state)->c[0x22C1] = 1;
                }
            }
        }
        break;
    case 0x93:                                      /* switch 1 */
        if (((*(s32*)&g_hero_hazard_flag) == 0) && (((Hero *)g_hero_state)->u[0x2294/4] != 0x6F)) {
            ((Hero *)g_hero_state)->f[0x1B0/4] = 0.0f;
            hero_approach_speed(0.010277778f, 0.007777778f);
            hero_compute_push_direction(99999.0f);
            if (((Hero *)g_hero_state)->h[0x34E/2] != 0) {
                ((Hero *)g_hero_state)->f[0xF8/4] = (f32) (((Hero *)g_hero_state)->f[0x118/4] - 0.0069444445f);
                hero_cancel_velocity_into_wall();
            } else {
                ((Hero *)g_hero_state)->f[0xF8/4] = (f32) (((Hero *)g_hero_state)->f[0xF8/4] - 0.015000001f);
            }
            hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
            if (shooter_update_ranged_attack((s32) hero_moby) != 0) {
                hero_l20_set_move_state(0x8D, 1);
            }
        }
        break;
    case 0x94:                                      /* switch 1 */
        if (((*(s32*)&g_hero_hazard_flag) == 0) && (((Hero *)g_hero_state)->u[0x2294/4] != 0x6F)) {
            ((Hero *)g_hero_state)->f[0x1A0/4] = ((Hero *)g_hero_state)->f[0x32C/4];
            ((Hero *)g_hero_state)->f[0x1B0/4] = 0.09166667f;
            ApproachHeroVelocity(0.0069444445f);
                    hero_apply_mode_transform((s32) (((void*)g_hero_state) + 0xF0), (s32) ((void*)g_hero_state) + 0x130, 0.005f);
            break;
        }
        break;
    case 0x8F:                                      /* switch 1 */
        if (((*(s32*)&g_hero_hazard_flag) == 0) && (((Hero *)g_hero_state)->u[0x2294/4] != 0x6F)) {
            hero_update_held_grab();
            hero_resolve_stick_direction(0.09583334f, 0);
            if (((Hero *)g_hero_state)->h[0x1E0/2] == 0) {
                hero_update_airborne_steering();
            }
            hero_apply_mode_transform((s32) (((void*)g_hero_state) + 0xF0), (s32) (((void*)g_hero_state) + 0xF0), 0.0033333334f);
            if (((Hero *)g_hero_state)->f[0xF8/4] < -0.16666667f) {
                ((Hero *)g_hero_state)->f[0xF8/4] = -0.16666667f;
            }
        }
        break;
    case 0x8E:                                      /* switch 1 */
        if (((*(s32*)&g_hero_hazard_flag) == 0) && (((Hero *)g_hero_state)->u[0x2294/4] != 0x6F)) {
            hero_resolve_stick_direction(0.09583334f, 0);
            hero_update_held_grab();
            if (((Hero *)g_hero_state)->h[0x1454/2] != 0) {
                hero_update_turn_from_anim();
            } else {
                ((Hero *)g_hero_state)->f[0x1458/4] = (f32) ((Hero *)g_hero_state)->f[0x98/4];
                qcopy(&((Hero *)g_hero_state)->q[0x1440/16], &((Hero *)g_hero_state)->q[0x0/16]);
                shot_turn_limit = 0.10762865f;
                shot_turn_rate = 0.033f;
                if (((Hero *)g_hero_state)->b[0x40F] != 0) {
                    shot_turn_limit = 0.13671748f;
                    shot_turn_rate = 0.037f;
                }
                hero_steer_heading(0, shot_turn_rate, 0.15f, shot_turn_limit);
            }
            hero_approach_speed(0.005f, 0.0055555557f);
            if (((Hero *)g_hero_state)->f[0x174/4] < 0.011666667f) {
                ((Hero *)g_hero_state)->b[0x40C] = 1U;
                if ((math_fabs(((Hero *)g_hero_state)->f[0x1A8/4]) > 1.7453294f) && (((Hero *)g_hero_state)->f[0x24B8/4] > 0.8f)) {
                    ((Hero *)g_hero_state)->b[0x40F] = 1U;
                }
            }
            shot_stick_yaw = ReadPadFloatHistory(0);
            if ((FastDiffRots(shot_stick_yaw, ReadPadFloatHistory(2)) > 2.617994f) && (math_fabs(((Hero *)g_hero_state)->f[0x1A8/4]) > 1.2217306f) && (((Hero *)g_hero_state)->f[0x24B8/4] > 0.8f)) {
                ((Hero *)g_hero_state)->b[0x40F] = 1U;
                ((Hero *)g_hero_state)->b[0x40C] = 1U;
            }
            if (math_fabs(((Hero *)g_hero_state)->f[0x1A8/4]) < 0.087266475f) {
                ((Hero *)g_hero_state)->b[0x40C] = 0U;
            }
            if (((Hero *)g_hero_state)->b[0x40F] != 0) {
                if (math_fabs(((Hero *)g_hero_state)->f[0x1A8/4]) < 0.06981318f) {
                    ((Hero *)g_hero_state)->b[0x40F] = 0U;
                }
                if (((Hero *)g_hero_state)->b[0x40F] != 0) {
                    shot_skid_speed_cap = 0.09583334f - (math_fabs(((Hero *)g_hero_state)->f[0x1A8/4]) * 0.02122066f);
                    if (shot_skid_speed_cap < 0.0f) {
                        shot_skid_speed_cap = 0.0f;
                    }
                    if (shot_skid_speed_cap < ((Hero *)g_hero_state)->f[0x1B0/4]) {
                        ((Hero *)g_hero_state)->f[0x1B0/4] = shot_skid_speed_cap;
                    }
                }
            }
            if (((Hero *)g_hero_state)->h[0x1454/2] != 0) {
                hero_set_push_direction((s32) (((void*)g_hero_state) + 0x1440));
            } else {
                hero_set_push_direction((s32) (((void*)g_hero_state) + 0x190));
            }
            hero_slide_along_wall(1);
            if (((Hero *)g_hero_state)->h[0x34E/2] != 0) {
                hero_apply_mode_transform((s32) ((void*)g_hero_state) + 0xF0, (s32) ((void*)g_hero_state) + 0x130, 0.0069444445f);
                hero_cancel_velocity_into_wall();
                break;
            }
            hero_apply_mode_transform((s32) ((void*)g_hero_state) + 0xF0, (s32) ((void*)g_hero_state) + 0xF0, 0.015000001f);
            break;
        }
        break;
    case 0x90:                                      /* switch 1 */
        if ((g_hero_hazard_flag == 0) && (((Hero *)g_hero_state)->u[0x2294/4] != 0x6F)) {
            shot_brake_speed = vec_length_xy((s32)&((Hero *)g_hero_state)->b[0xF0]);
            if (((Hero *)g_hero_state)->h[0x34E/2] != 0) {
                shot_brake_speed = shot_brake_speed * 0.99f;
            } else {
                shot_brake_speed = shot_brake_speed * 0.92f;
            }
            func_L00_002EE4D8((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), shot_brake_speed);
            hero_shot_brake = ((void*)(g_hero_state + 0xF0)) - 0xF0;
            M2C_FIELD(hero_shot_brake, s32* , 0xF8) = 0;
            if (M2C_FIELD(hero_shot_brake, s16* , 0x34E) != 0) {
                hero_apply_mode_transform((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0) + 0x30, 0.0061111115f);
            } else {
                hero_apply_mode_transform((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), 0.004f);
            }
        }
        break;
    case 0x37:                                      /* switch 1 */
        if (M2C_FIELD(((Hero *)g_hero_state)->ptr[0x2290/4], u8* , 0x43) == 0x44) {
            hero_steer_heading(0, 0.137f, 0.25f, 0.20362177f);
        } else {
            hero_steer_heading(0, 1.0f, 0.1f, 0.40724355f);
        }
        break;
    case 0x60:                                      /* switch 1 */
    case 0x61:                                      /* switch 1 */
        vec_clear_128((s32)(g_hero_state + 0xF0));
        break;
    }
    if (entry_substate != ((Hero *)g_hero_state)->i[0x2298/4]) {
        ((Hero *)g_hero_state)->i[0x1C0/4] = 0;
    }
    if (entry_anim != M2C_FIELD(hero_moby, u8* , 0x43)) {
        ((Hero *)g_hero_state)->i[0x1C4/4] = 0;
    }
}

