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
extern f32 g_hero_l20_speed_scale_table[];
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
extern WeaponRow g_item_l20_record_table[];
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
    VoicePoolRow *rail_voice_record;
    void* thrust_velocity;
    VoicePoolRow *item_voice_slot;
    VoicePoolRow *jump_voice_slot;
    Moby *run_moby;
    VoicePoolRow *swim_voice_slot;
    void* follow_source;
    void* attach_moby;
    void* held_item;
    Moby *hero_moby;
    Hero *hero_7c;
    f32 pitch_to_target;
    f32 gauge_sweep;
    f32 min_swing_speed;
    Hero *hero_bubbles;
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
    Moby *back_swing_moby;
    void* pull_target;
    void* anchor_data;
    void* speed_limit_moby;
    Moby *forward_swing_moby;
    Moby *landing_moby;
    Moby *anchor_moby;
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
    entry_substate = g_hero.state.step;
    hero_moby = g_hero.moby;
    entry_anim = (s32) (hero_moby->next_seq);
    switch (g_hero.state.current) {                              /* switch 1 */
    /* Probably the standing states: braking to a stop, turning in place and matching the stop
       animation to the remaining speed. */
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
        if (g_hero.wading != 0) {
            part_spawn_jittered_after_delay(0xF, 0x1E);
        }
        if (g_hero.on_ice_ground != 0) {
            hero_build_move_impulse(0.7f, 0.0f);
        } else {
            hero_build_move_impulse(0.5f, 0.033333335f);
        }
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        hero_resolve_stick_direction(1.0f, 0);
        idle_state = g_hero.state.current;
        if ((idle_state == HERO_STATE_LOOK) || (idle_state == HERO_STATE_LOOK_WITH_WEAPON)) {
            if (g_hero.hide_hero != 0) {
                (*(VecQuad*)v0) = 0;
                v0[0] = 1.0f;
                matrix_mul_vec3((s32) g_hero.motion.move_dir, (s32)((VecQuad*)v0), (s32)&g_hero_aim_data[0x218]);
                g_hero.motion.move_yaw = ((HeroView *)g_hero_aim_data)->f[0];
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
            if ((g_hero.stick_magnitude > 0.2f) || (anim_now = (*(u8*)((s8 *)((char *)g_hero.moby) + 0x43)), (anim_now == 0xE)) || (anim_now == 0xF)) {
                if (g_hero.state.current == HERO_STATE_CROUCH) {
                    hero_steer_heading(0, 0.002f, 0.07f, 0.1163553f);
                }
                if (math_fabs(g_hero.motion.yaw_rate) > 0.0058177654f) {
                    turn_anim = g_hero.motion.yaw_rate < 0.0f;
                    turn_anim += 0xE;
                    if ((*(u8*)((s8 *)((char *)g_hero.moby) + 0x43)) != turn_anim) {
                        set_hero_animation(turn_anim, 0, 5.0f);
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
                    if ((*(u8*)((s8 *)((char *)g_hero.moby) + 0x43)) != 0xD) {
                        set_hero_animation(0xD, 0, 7.0f);
                    }
                }
            }
        }
            ground_state = g_hero.state.current;
            g_hero.target_speed = 0.0f;
            if (ground_state == HERO_STATE_STOP) {
                run_scale = g_hero.motion.move_slope + 1.0f;
                if (run_scale > 1.0f) {
                    run_scale = 1.0f;
                }
                run_moby = g_hero.moby;
                decel_rate = run_scale * 0.0075000003f;
                g_hero.stop_decel = decel_rate;
                if ((run_moby->seq) == (run_moby->next_seq)) {
                    speed_ratio = g_hero.motion.flat_speed / decel_rate;
                    if ((speed_ratio > 5.0f) && ((f32) (run_moby->next_frame) < 5.5f)) {
                        AdjustHeroAnimationSpeedForTargetFrame(13.0f, speed_ratio, 0.5f, -1.0f);
                        if (g_hero.anim_speed > 1.1f) {
                            g_hero.anim_speed = 1.1f;
                        }
                    } else if ((f32) (*(u8*)((s8 *)((char *)g_hero.moby) + 0x41)) > 6.5f) {
                        g_hero.anim_speed = 1.0f;
                    }
                }
            } else if (ground_state == HERO_STATE_CROUCH) {
                decel_rate = 0.0075000003f;
                if (g_hero.on_ice_ground != 0) {
                    decel_rate = 0.00047222225f;
                }
            } else {
                decel_rate = 0.004916667f;
            }
            hero_approach_speed(0.0f, decel_rate);
            vec_clear_128((s32)g_hero.motion.velocity);
            hero_shrink_vector_by_amount(decel_rate);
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
                hero_slide_along_wall(0);
                if (g_hero.air_frames == 0) {
                    hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.015000001f);
                } else {
                    hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.0069444445f);
                    hero_cancel_velocity_into_wall();
                }
            }
        break;
    /* Spawns moby class 0x52A once, fades it in and keeps it on the hero. */
    case HERO_STATE_FREEZE_IN_WATER:                                      /* switch 1 */
        hero_7c = &g_hero;
        if (*(s32 *)((char *)(u8 *)hero_7c + 0x7A4) == 0) {
            new_moby = CreateMoby(0x52A);
            *(s32 *)((char *)(u8 *)hero_7c + 0x7A4) = new_moby;
            if (*(s32 *)((char *)(u8 *)hero_7c + 0x7A4) != 0) {
            qcopy((u8 *)new_moby + 0x10, hero_7c->motion.pos);
            qcopy((u8 *)new_moby + 0xF0, hero_7c->motion.rot);
            (*(s16*)((s8 *)(new_moby) + 0x32)) = 0x40;
            (*(s8*)((s8 *)(*(s32 *)((char *)(u8 *)hero_7c + 0x7A4)) + 0x31)) = 1;
            (*(s8*)((s8 *)(*(s32 *)((char *)(u8 *)hero_7c + 0x7A4)) + 0x30)) = 0;
            (*(u8*)((s8 *)(*(s32 *)((char *)(u8 *)hero_7c + 0x7A4)) + 0x23)) = 0U;
            spawned_moby = *(s32 *)((char *)(u8 *)hero_7c + 0x7A4);
            (*(u16*)((s8 *)(spawned_moby) + 0x34)) = (u16) ((*(u16*)((s8 *)(spawned_moby) + 0x34)) | 0x800);
            func_002A0F48(*(s32 *)((char *)(u8 *)hero_7c + 0x7A4));
            PlayMobySound(0, 0, *(s32 *)((char *)(u8 *)hero_7c + 0x7A4));
            }
        }
        if (*(s32 *)((char *)(u8 *)hero_7c + 0x7A4) != 0) {
        (*(u8*)((s8 *)(*(s32 *)((char *)(u8 *)hero_7c + 0x7A4)) + 0x23)) += FloatToInt(5.0f);
        fading_moby = *(s32 *)((char *)(u8 *)hero_7c + 0x7A4);
        if ((u8) (*(u8*)((s8 *)(fading_moby) + 0x23)) >= 0x81U) {
            (*(u8*)((s8 *)(fading_moby) + 0x23)) = 0x80U;
        }
        follow_moby = *(s32 *)((char *)(u8 *)hero_7c + 0x7A4);
        follow_source = hero_7c->moby;
        qcopy((u8 *)follow_moby + 0x10, (u8 *)follow_source + 0x10);
        qcopy((u8 *)follow_moby + 0xF0, (u8 *)follow_source + 0xF0);
        func_002A0F48(follow_moby);
        }
        g_hero.motion.velocity[2] = 0.0f;
        func_L00_002EE4D8((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, vec_length_xy((s32)g_hero.motion.velocity) * 0.92f);
        hero_update_height_offset();
        break;
    /* States 0x32-0x34 are probably swimming: the triggers pitch the hero up and down and
       bubbles are emitted; 0x34 looks like the boosted stroke. */
    case HERO_STATE_SWIM:                                      /* switch 1 */
    case HERO_STATE_SWIM_IDLE:                                      /* switch 1 */
    case HERO_STATE_HYDRO_PACK_DASH:                                      /* switch 1 */
        if (g_hero.state.current == HERO_STATE_HYDRO_PACK_DASH) {
            if (g_hero.state_timer >= 0x47) {
                (*(u16*)&g_hero_state_machine_word) = 0xFFFF;
            }
            snd_update_slot_object(5, (s32) g_hero.moby, 0xF);
            actuator_play_pattern(0x16);
        } else {
            swim_voice = g_hero.sound_slots[5];
            if (swim_voice != -1) {
                swim_voice_slot = VOICE_ROW(swim_voice);
                if (((s32)swim_voice_slot->voice.moby) == g_hero.moby) {
                    if ((swim_voice_slot->voice.state) != VOICE_FREE) {
                        snd_stop_voice(swim_voice);
                    }
                }
            }
            g_hero.sound_slots[5] = -1;
        }
        if (g_hero.splash_effect_timer != 0) {
            FastDecTimer((s32) &g_hero.splash_effect_timer);
            splash_strength = (s32) ((u16) g_hero.splash_effect_timer << 0x10) >> 0x12;
            EmitHeroRandomizedMotionEffects((splash_strength >= 9) ? 8 : splash_strength, 0, 0);
        }
        if ((g_hero.state.current == HERO_STATE_SWIM) && (g_hero.anim_changing == 0)) {
            swim_anim_time = g_hero.anim_frame;
            if (swim_anim_time > 0.0f) {
                if (swim_anim_time < 10.0f) {
                    EmitHeroRandomizedMotionEffects(4, 1, 0);
                }
            }
        }
        if (g_hero.state.current == HERO_STATE_SWIM_IDLE) {
            if (g_hero.state.prev == HERO_STATE_HYDRO_PACK_DASH) {
                surfacing_time = g_hero.state_timer;
                if (surfacing_time < 0xF) {
                    EmitHeroRandomizedMotionEffects(((s32) (0x14 - surfacing_time) / 3) + 1, 1, 0);
                }
            }
        }
        swim_substate = g_hero.state.step;
        if (swim_substate == 1) {
            if (g_hero.state_timer == swim_substate) {
                part_emit_hero_dust_and_debris(3, 0x10, 0);
                if (g_ripple_surface != 0) {
                    RippleDisturb(g_ripple_surface, g_ripple_surface_data, 0, g_hero.motion.pos[0], g_hero.motion.pos[1], 0.4f, -0.3f);
                }
                g_hero.splash_effect_timer = 0x46;
            }
            swim_frames = g_hero.swim_enter_frames + 1;
            g_hero.swim_enter_frames = swim_frames;
            if (swim_frames >= 0x29) {
                g_hero.state.step = 0;
            }
        }
        pitch_accel = 0.011635531f;
        pitch_accel += (g_pad_state.analog[11] > g_pad_state.analog[10] ? g_pad_state.analog[11] : g_pad_state.analog[10]) * 0.008726647f;
        target_pitch = 0.0f;
        min_trigger = 0.2f;
        if ((((((PadDwords *)&g_pad_state)->held_pressed.l & (PAD_CROSS | PAD_SQUARE)) == 0x80)) || (g_hero.state.step == 1)) {
            up_pressure = g_pad_state.analog[11] * 1.5f;
            if (up_pressure > 1.0f) {
                up_pressure = 1.0f;
            }
            if (up_pressure < min_trigger) {
                up_pressure = min_trigger;
            }
            if (g_pad_state.model != 0x79) {
                up_hold_count = g_hero.swim_square_hold_frames + 1;
                g_hero.swim_cross_hold_frames = 0U;
                up_pressure = ((f32) (s16) up_hold_count * 0.025f) + 0.5f;
                g_hero.swim_square_hold_frames = (u16) up_hold_count;
                if (up_pressure > 1.0f) {
                    up_pressure = 1.0f;
                }
            }
            if ((g_hero.state.step == 1) && (up_pressure < 0.35f)) {
                up_pressure = 0.35f;
            }
            target_pitch = up_pressure * 1.361357f;
        } else if ((s32) ((PadDwords *)&g_pad_state)->held_pressed.l & PAD_CROSS) {
            down_pressure = g_pad_state.analog[10] * 1.5f;
            if (down_pressure > 1.0f) {
                down_pressure = 1.0f;
            }
            if (down_pressure < min_trigger) {
                down_pressure = min_trigger;
            }
            if (g_pad_state.model != 0x79) {
                down_hold_count = g_hero.swim_cross_hold_frames + 1;
                g_hero.swim_square_hold_frames = 0U;
                g_hero.swim_cross_hold_frames = down_hold_count;
                down_pressure = ((f32) (s16) down_hold_count * 0.025f) + 0.5f;
                if (down_pressure > 1.0f) {
                    down_pressure = 1.0f;
                }
            }
            if ((f32) g_hero.underwater_air < 1500.0f) {
                down_pressure = 1.0f;
            }
            target_pitch = down_pressure * -1.361357f;
        } else {
            g_hero.swim_cross_hold_frames = 0U;
            g_hero.swim_square_hold_frames = 0U;
        }
        if ((s32) ((PadDwords *)&g_pad_state)->held_pressed.l & PAD_CROSS) {
            g_hero.jump_button_frames = (u16) (g_hero.jump_button_frames + 1);
            if (g_pad_state.analog[10] > 0.75f) {
                full_press_frames = g_hero.swim_hard_press_frames + 1;
                g_hero.swim_hard_press_frames = full_press_frames;
                if ((s16) full_press_frames >= 0x5B) {
                    stat_count = ((HeroView *)g_progress_statistics)->uh[0x84/2];
                    if (stat_count <= 0xFFFEU) {
                        ((HeroView *)g_progress_statistics)->uh[0x84/2] = (u16) (stat_count + 1);
                    }
                }
                stat_frame = (*(s32*)&g_frame_counter);
                if ((u32) ((HeroView *)g_progress_statistics)->u[0x88/4] < (u32) stat_frame) {
                    ((HeroView *)g_progress_statistics)->u[0x88/4] = (u32) stat_frame;
                }
                ((HeroView *)g_progress_statistics)->i[0x8C/4] = (s32) (((HeroView *)g_progress_statistics)->i[0x8C/4] | (1 << (*(s32*)&g_current_map_index)) | 0x80000000);
            } else {
                g_hero.swim_hard_press_frames = 0U;
            }
        } else {
            g_hero.jump_button_frames = 0U;
            g_hero.swim_hard_press_frames = 0U;
        }
        if (g_pad_state.pressed & PAD_CROSS) {
            hero = &g_hero;
            if ((g_frame_l20_counter - *(s32 *)((char *)(u8 *)hero + 0xA54)) < 0x46) {
                (hero->swim_cross_tap_count)++;
            }
            *(s32 *)((char *)(u8 *)hero + 0xA54) = g_frame_l20_counter;
        }
        if ((s16) g_hero.jump_button_frames >= 0x47) {
            g_hero.swim_cross_tap_count = 0;
        }
        if ((s32) ((PadDwords *)&g_pad_state)->held_pressed.l & PAD_SQUARE) {
            g_hero.swim_cross_tap_count = 0;
        }
        if (g_hero.state.current == HERO_STATE_SWIM_IDLE) {
            target_pitch = 0.0f;
        }
        old_pitch = g_hero.motion.rot[1];
        math_approach_with_velocity((s32) &g_hero.motion.rot[1], target_pitch, (s32) ((char *)&g_hero + 0xA28), 0.015f, 0.2f, pitch_accel, 0);
        pitch_step = fast_subtract_rotations(g_hero.motion.rot[1], old_pitch);
        hero_resolve_stick_direction(1.0f, 0);
        hero_steer_heading(0, 0.007f, 0.08f, 0.087266475f);
        g_hero.swim_yaw_rate = (f32) g_hero.motion.yaw_rate;
        fast_dec_word_timer((s32) &g_hero.swim_enter_timer);
        if (g_hero.state.step == 1) {
            g_hero.target_speed = 0.10000001f;
        } else if (g_hero.state.current == HERO_STATE_HYDRO_PACK_DASH) {
            if ((s32) ((PadDwords *)&g_pad_state)->held_pressed.l & (PAD_R2 | PAD_R1)) {
                g_hero.target_speed = 0.116666675f;
            } else {
                g_hero.target_speed = 0.04666667f;
            }
        } else {
            g_hero.target_speed = 0.050000004f;
        }
        swim_input_scale = g_hero.stick_magnitude;
        if (((s32) ((PadDwords *)&g_pad_state)->held_pressed.l & (PAD_CROSS | PAD_SQUARE)) || (g_hero.state.step == 1)) {
            if (swim_input_scale < 1.0f) {
                swim_input_scale = 1.0f;
            }
        }
        if (g_hero.stick_magnitude > 0.15f) {
            min_input_scale = 0.35f;
            if (g_hero.state.current == HERO_STATE_HYDRO_PACK_DASH) {
                min_input_scale = 0.4f;
            }
            if (swim_input_scale < min_input_scale) {
                swim_input_scale = min_input_scale;
            }
        }
        if ((g_hero.state.current != HERO_STATE_HYDRO_PACK_DASH) || !((s32) ((PadDwords *)&g_pad_state)->held_pressed.l & (PAD_R2 | PAD_R1))) {
            g_hero.target_speed = (f32) (g_hero.target_speed * swim_input_scale);
        }
        if (fast_dec_word_timer((s32)&g_hero.puff_timer) != 0) {
            hero_bubbles = &g_hero;
            moby_transform_joint_to_world((s32) g_hero.moby, 4, (s32)((VecQuad*)v0));
            (*(VecQuad*)v20) = 0;
            v20[0] = 0.4f;
            matrix_mul_vec3((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), (s32) g_hero.moby->rot_rows);
            FastVecAdd((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), (s32) ((VecQuad*)v20));
            qcopy(v10, g_hero.motion.displacement);
            vec_scale_to_length((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), 0.025000002f);
            FastVecAdd((s32) ((VecQuad*)v10), (s32) ((VecQuad*)v10), (s32) ((VecQuad*)v20));
            v10[2] += 0.033333335f;
            part_spawn_bubble((s32)((VecQuad*)v0), (s32) ((VecQuad*)v10), 25200.0f, -1.0f);
            if ((f32) math_random_int_below(0x64) < 40.0f) {
                bubble_delay_min = 4;
                bubble_delay_max = 0xB;
            } else {
                bubble_delay_min = 0x28;
                bubble_delay_max = 0x5A;
            }
            hero_bubbles->puff_timer = math_random_int_range(bubble_delay_min, bubble_delay_max);
        }
        if (g_hero.state.current == HERO_STATE_HYDRO_PACK_DASH) {
            if (FastDecTimer((s32) &g_hero.pack_particle_timer) != 0) {
                bubble_gadget = g_hero.items[3].moby;
                if (bubble_gadget != 0) {
                    if ((*(s16*)((s8 *)(bubble_gadget) + 0xAA)) == 0x261) {
                        for (k = 0; k < 4; k++) {
                            moby_transform_joint_to_world((s32) bubble_gadget, k % 2, (s32)((VecQuad*)v0));
                            (*(VecQuad*)v20) = 0;
                            v20[0] = -0.15f;
                            matrix_mul_vec3((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), (s32) g_hero.moby->rot_rows);
                            FastVecAdd((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), (s32) ((VecQuad*)v20));
                            v0[0] += math_random_float_range(0.0f, 0.03f);
                            v0[1] += math_random_float_range(0.0f, 0.03f);
                            v0[2] += math_random_float_range(0.0f, 0.03f);
                            qcopy(v10, g_hero.motion.displacement);
                            vec_add_offset((s32) ((VecQuad*)v10), (s32) ((VecQuad*)v10), -0.012500001f, g_hero.motion.rot[2], g_hero.motion.rot[1]);
                            g_hero.pack_particle_timer = FloatToInt((0.116666675f - g_hero.ground_speed) * 42.85714f);
                            part_spawn_bubble((s32)((VecQuad*)v0), (s32) ((VecQuad*)v10), math_random_float_range(6300.0f, 9450.0f), -1.0f);
                        }
                    }
                }
            }
            if (g_hero.state.current == HERO_STATE_HYDRO_PACK_DASH) {
                hero_approach_speed(0.003611111f, 0.0022222223f);
            } else {
                goto block_198;
            }
        } else {
block_198:
            hero_approach_speed(0.0019444445f, 0.0011111111f);
        }
        climb_angle = FastAddRotations(-g_hero.motion.rot[1], 0.0f);
        swim_state = g_hero.state.current;
        if (swim_state == HERO_STATE_HYDRO_PACK_DASH) {
            vec_build_spherical_offset((s32) g_hero.motion.velocity, g_hero.ground_speed, g_hero.motion.rot[2], climb_angle);
        } else if (swim_state == HERO_STATE_SWIM) {
            stroke_speed = g_hero.ground_speed * math_blend_table_entries_by_clock((s32)g_hero_l20_blend_table, 0x1E) * 5.0f;
            if ((g_hero.state.prev == HERO_STATE_HYDRO_PACK_DASH) && (g_hero.state_timer < 0xF) && (stroke_speed < 0.075f)) {
                stroke_speed = 0.075f;
            }
            vec_build_spherical_offset((s32)g_hero.motion.velocity, stroke_speed, g_hero.motion.rot[2], climb_angle);
        } else if (swim_state == HERO_STATE_SWIM_IDLE) {
            coast_speed = FastVecLength((s32) g_hero.motion.momentum);
            if (g_hero.state.prev == HERO_STATE_HYDRO_PACK_DASH) {
                ApproachValue((s32) &coast_speed, 0.0f, 0.0022222223f);
            } else {
                ApproachValue((s32) &coast_speed, 0.0f, 0.0011111111f);
            }
            vec_scale_to_length((s32)g_hero.motion.momentum, (s32)g_hero.motion.momentum, coast_speed);
            qcopy(g_hero.motion.velocity, g_hero.motion.momentum);
        }
        hero_slide_along_wall(0);
        target_roll = g_hero.swim_yaw_rate * FastCos(climb_angle) * -7.0f;
        math_approach_with_velocity((s32) g_hero.motion.rot, target_roll, (s32) ((char *)&g_hero + 0xA24), 0.007f, 0.17f, 0.020362178f, 0);
        cam_set_limits_second(0.009f, 0.22f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        pitch_bend = pitch_step * 47.0f;
        ((HeroView *)g_hero_l20_state_alias)->f[0x114/4] = pitch_bend;
        ((HeroView *)g_hero_l20_state_alias)->f[0x118/4] = (f32) (target_roll * 1.5f);
        ((HeroView *)g_hero_l20_state_alias)->f[0x110/4] = (f32) (target_roll * 1.4f);
        if (pitch_bend > 0.8726647f) {
            ((HeroView *)g_hero_l20_state_alias)->f[0x114/4] = 0.8726647f;
        } else if (pitch_bend < -0.8726647f) {
            ((HeroView *)g_hero_l20_state_alias)->f[0x114/4] = -0.8726647f;
        }
        small_pitch_bend = pitch_step * 40.0f;
        roll_bend = target_roll * 1.1f;
        ((HeroView *)g_hero_l20_state_alias)->f[0x364/4] = 0.03f;
        ((HeroView *)g_hero_l20_state_alias)->f[0x368/4] = 0.22f;
        ((HeroView *)g_hero_l20_state_alias)->f[0x324/4] = small_pitch_bend;
        ((HeroView *)g_hero_l20_state_alias)->f[0x328/4] = roll_bend;
        ((HeroView *)g_hero_l20_state_alias)->f[0x414/4] = 0.03f;
        ((HeroView *)g_hero_l20_state_alias)->f[0x418/4] = 0.22f;
        ((HeroView *)g_hero_l20_state_alias)->f[0x3D4/4] = small_pitch_bend;
        ((HeroView *)g_hero_l20_state_alias)->f[0x3D8/4] = roll_bend;
        break;
    case HERO_STATE_SWIM_HURT:                                      /* switch 1 */
        splash_count = 0xA - ((s32) g_hero.state_timer / 3);
        velocity_73 = g_hero.motion.velocity;
        EmitHeroRandomizedMotionEffects((splash_count >= 9) ? 8 : splash_count, 0, 0);
        g_hero.motion.velocity[2] = 0.0f;
        func_L00_002EE4D8((s32) velocity_73, (s32) velocity_73, vec_length_xy((s32) velocity_73) * 0.92f);
        hero_slide_along_wall(0);
        break;
    case HERO_STATE_WATER_SURFACE_HURT:                                      /* switch 1 */
        part_spawn_jittered_after_delay(0xF, 0x1E);
        g_hero.motion.velocity[2] = 0.0f;
        func_L00_002EE4D8((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, vec_length_xy((s32)g_hero.motion.velocity) * 0.92f);
        hero_slide_along_wall(0);
        hero_update_height_offset();
        break;
    case HERO_STATE_DROWN:                                      /* switch 1 */
    case HERO_STATE_DYING_UNDERWATER:                                      /* switch 1 */
        sink_drift_speed = FastVecLength((s32)g_hero.motion.momentum);
        ApproachValue((s32) &sink_drift_speed, 0.0f, 0.0011111111f);
        vec_scale_to_length((s32)g_hero.motion.momentum, (s32)g_hero.motion.momentum, sink_drift_speed);
        qcopy(g_hero.motion.velocity, g_hero.motion.momentum);
        if (fast_dec_word_timer((s32) (((void*)((char *)&g_hero + 0x160)) + 0x8D0)) == 2) {
            hero_base = ((void*)((char *)&g_hero + 0x160)) - 0x160;
            moby_transform_joint_to_world((*(s32*)((s8 *)(hero_base) + 0x2290)), 4, (s32)((VecQuad*)v0));
            (*(VecQuad*)v20) = 0;
            v20[0] = 0.4f;
            matrix_mul_vec3((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), (*(s32*)((s8 *)(hero_base) + 0x2290)) + 0xC0);
            FastVecAdd((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), (s32) ((VecQuad*)v20));
            qcopy(v10, g_hero.motion.displacement);
            vec_scale_to_length((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), 0.025000002f);
            FastVecAdd((s32) ((VecQuad*)v10), (s32) ((VecQuad*)v10), (s32) ((VecQuad*)v20));
            v10[2] += 0.033333335f;
            part_spawn_bubble((s32)((VecQuad*)v0), (s32) ((VecQuad*)v10), 25200.0f, -1.0f);
            sink_time = (*(s32*)((s8 *)(hero_base) + 0x1B8));
            if (sink_time < 0x28) {
                frames_per_step = 5;
                bubble_delay = math_random_int_range(2, frames_per_step) + ((s32) (*(s32*)((s8 *)(hero_base) + 0x1B8)) / frames_per_step);
                goto block_224;
            }
            if (sink_time >= 0x47) {
                bubble_delay = math_random_int_range(0xA, 0x14);
block_224:
                (*(s32*)((s8 *)(hero_base) + 0xA30)) = bubble_delay;
            }
        }
        if (g_hero.water_spring_vel > 0.0f) {
            g_hero.water_spring_vel = 0.0f;
        }
        ApproachValue((s32) &g_hero.water_spring_vel, -0.025000002f, 0.00041666668f);
        g_hero.motion.velocity[2] = (f32) g_hero.water_spring_vel;
        break;
    case HERO_STATE_WATER_SURFACE_MOVE:                                      /* switch 1 */
    case HERO_STATE_WATER_SURFACE_ENTRY:                                      /* switch 1 */
        if (g_hero.state.current == HERO_STATE_WATER_SURFACE_ENTRY) {
            part_spawn_jittered_after_delay(0xF, 0x1E);
        }
        if (g_hero.motion.flat_speed > 0.025000002f) {
            part_emit_hero_trail_spark(4, 0xC);
        }
        if ((g_hero.state.current == HERO_STATE_WATER_SURFACE_MOVE) && (g_hero.motion.flat_speed > 0.016666668f)) {
            part_emit_hero_side_particles(0, 1);
        }
        if (g_hero.splash_effect_timer != 0) {
            g_hero.splash_effect_timer -= 1;
            effect_strength = g_hero.splash_effect_timer >> 3;
            EmitHeroRandomizedMotionEffects((effect_strength >= 7) ? 6 : effect_strength, 0, 0);
        }
        g_hero.anim_speed = 0.6f;
        hero_resolve_stick_direction(0.050000004f, 0);
        if ((g_pad_state.no_direction == 0) && (g_hero.target_speed < 0.025000002f)) {
            g_hero.target_speed = 0.025000002f;
        }
        hero_steer_heading(0, 0.007f, 0.08f, 0.087266475f);
        fast_dec_word_timer((s32)&g_hero.surface_still_timer);
        if (g_hero.state.current == HERO_STATE_WATER_SURFACE_MOVE) {
            if ((g_pad_state.no_direction != 0) && (g_hero.surface_still_timer != 0)) {
                g_hero.target_speed = 0.050000004f;
            }
            if (math_fabs(g_hero.motion.yaw_error) > 0.78539824f) {
                g_hero.target_speed = 0.0f;
            }
            hero_approach_speed(0.0011111111f, 0.0013888889f);
            paddle_speed = g_hero.ground_speed * math_blend_table_entries_by_clock((s32)g_hero_l20_blend_table, 0x1E) * 5.5f;
            g_hero.motion.velocity[0] = (f32) (FastCos(g_hero.motion.rot[2]) * paddle_speed);
            paddle_velocity_y = FastSin(g_hero.motion.rot[2]) * paddle_speed;
            g_hero.motion.velocity[2] = 0.0f;
            g_hero.motion.velocity[1] = paddle_velocity_y;
        } else {
            g_hero.ground_speed = 0.0f;
            vec_clear_128((s32)g_hero.motion.velocity);
        }
        if ((g_hero.state.current == HERO_STATE_WATER_SURFACE_MOVE) && (g_hero.anim_changing == 0)) {
            paddle_anim_time = g_hero.anim_frame;
            if ((paddle_anim_time > 0.0f) && (paddle_anim_time < 10.0f)) {
                EmitHeroRandomizedMotionEffects(4, 1, 0);
            }
        }
        hero_shrink_vector_by_amount(0.0011666666f);
        hero_slide_along_wall(0);
        hero_update_height_offset();
        break;
    /* The hero just takes the position and rotation of the moby stored at 0x1830. */
    case HERO_STATE_BIKE_85:                                      /* switch 1 */
        attach_moby = g_hero.ship_moby;
        qcopy(g_hero.motion.pos, (u8 *)attach_moby + 0x10);
        qcopy(g_hero.motion.rot, (u8 *)attach_moby + 0xF0);
        break;
    case HERO_STATE_BIKE_RACE:                                      /* switch 1 */
        FastVecScale((s32)((VecQuad*)v0), (s32)g_hero.gravity_dir, -1.0f);
        lean_goal = 0.0f;
        if (g_hero.stick_magnitude > 0.2f) {
            lean_goal = -g_hero.stick_y * 0.75f;
        }
        math_spring_float_to_goal((s32)&g_hero.slip_lean, (s32)&g_hero.slip_lean_vel, lean_goal, 0.007f, 0.3f, 0.03f);
        FastVecScale((s32) ((VecQuad*)v10), (s32)((u8 *)&g_hero), g_hero.slip_lean);
        FastVecAdd((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), (s32) ((VecQuad*)v10));
        vec_scale_to_length((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), 1.0f);
        hero_apply_reference_tilt_rotation((s32)((VecQuad*)v0), (s32) ((VecQuad*)v30), 0, 0.025f, 0.4f, 0.0f);
        g_hero.ground_speed = 0.21666668f;
        vec_scale_to_length((s32)g_hero.motion.velocity, (s32)((u8 *)&g_hero), 0.21666668f);
        cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0f);
        vec_clear_128((s32)((VecQuad*)v0));
        v0[1] = -g_hero.stick_x;
        matrix_mul_vec3((s32)g_hero.motion.move_dir, (s32)((VecQuad*)v0), (s32)&g_hero_aim_data[0x218]);
        hero_steer_heading(0, 0.02f, 0.3f, 0.034906592f);
        break;
    case HERO_STATE_WAIT_FOR_ITEM_RELEASE_THEN_IDLE:                                      /* switch 1 */
        next_anim = -1;
        next_blend = 0;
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
            set_hero_animation(next_anim, 0, (f32) next_blend);
        } else {
            landing_moby = g_hero.moby;
            if (((landing_moby->anim_flags) & 2) && ((landing_moby->seq) == 0x36)) {
                set_hero_animation(SelectHeroStateAnimation(0), 0, 5.0f);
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
        face_moby_b10 = g_hero.pull_target;
        if (face_moby_b10 != 0) {
            g_hero.motion.move_yaw = fast_arc_tan((*(f32*)((s8 *)(face_moby_b10) + 0x10)) - (hero_moby->position[0]), (*(f32*)((s8 *)(face_moby_b10) + 0x14)) - (hero_moby->position[1]));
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
        face_moby_aa4 = g_hero.grapple_target;
        if (face_moby_aa4 != 0) {
            g_hero.motion.move_yaw = fast_arc_tan((*(f32*)((s8 *)(face_moby_aa4) + 0x10)) - (hero_moby->position[0]), (*(f32*)((s8 *)(face_moby_aa4) + 0x14)) - (hero_moby->position[1]));
            hero_steer_heading(0, 0.02f, 0.15f, 0.10471977f);
        }
        break;
    /* Probably being pulled to a grapple point: solves for the number of frames until the hero
       is 1.9 units from the target. */
    case HERO_STATE_GRAPPLE_PULL:                                      /* switch 1 */
        qcopy(v0, g_hero.grapple_target->position);
        target_distance = fast_vec_dist((s32) g_hero.motion.pos, (s32)((VecQuad*)v0));
        g_hero.grapple_distance = target_distance;
        g_hero.target_arrival_frames = 60.0f;
        if (g_hero.grapple_pull_speed > 0.0f) {
            g_hero.target_arrival_frames = (f32) (target_distance / g_hero.motion.full_speed);
        }
        pull_substate = g_hero.state.step;
        if (pull_substate == 0) {
            ApproachValue((s32) &g_hero.grapple_pull_speed, 0.45000002f, 0.022222223f);
            pull_target = g_hero.grapple_target;
            target_yaw = fast_arc_tan((*(f32*)((s8 *)(pull_target) + 0x10)) - (hero_moby->position[0]), (*(f32*)((s8 *)(pull_target) + 0x14)) - (hero_moby->position[1]));
            if (g_hero.platform_moby != 0) {
                if (FastDiffRots(g_hero.motion.rot[2], target_yaw) > 1.5707964f) {
                    target_yaw = FastAddRotations(target_yaw, 3.1415927f);
                }
            }
            g_hero.motion.move_yaw = target_yaw;
            hero_steer_heading(0, 0.03f, 0.15f, 0.12217307f);
        } else if (pull_substate == 1) {
            ApproachValue((s32) &g_hero.grapple_pull_speed, 0.0f, 0.011666667f);
        }
        if ((math_solve_quadratic((s32) &arrival_frames, (s32) &other_root, -0.0058333334f, g_hero.grapple_pull_speed, 1.9f - g_hero.grapple_distance) > 0) && (arrival_frames > 0.0f)) {
            g_hero.target_arrival_frames = arrival_frames;
            g_hero.state.step = 1;
        }
        g_hero.unk_226 = 3;
        if (g_hero.target_arrival_frames < 20.0f) {
            g_hero.grapple_pull_ending = 1;
        }
        if (g_hero.grapple_pull_ending != 0) {
            StepAngleTowardTarget((s32) &g_hero.motion.rot[1], 0, 0.0f, 0.06399541f);
        } else {
            pitch_to_target = FastAddRotations(-fast_arc_tan(vec_distance_xy((s32) g_hero.motion.pos, (s32)((VecQuad*)v0)), v0[2] - g_hero.motion.pos[2]), 1.5707965f);
            StepAngleTowardTarget((s32) &g_hero.motion.rot[1], 0, pitch_to_target, 0.10762865f);
        }
        v20[0] = FastCos(FastAddRotations(g_hero.motion.rot[2], -1.5707965f)) * -0.57f;
        pull_offset_y = FastSin(FastAddRotations(g_hero.motion.rot[2], -1.5707965f)) * -0.57f;
        v20[2] = 0;
        v20[1] = pull_offset_y;
        FastVecAdd((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), (s32) g_hero.motion.pos);
        FastVecSub((s32) ((VecQuad*)v10), (s32) g_hero.grapple_target->position, (s32) ((VecQuad*)v20));
        vec_scale_to_length((s32) g_hero.motion.velocity, (s32) ((VecQuad*)v10), g_hero.grapple_pull_speed);
        frames_left = g_hero.target_arrival_frames;
        if (frames_left < 30.0f) {
            g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - ((30.0f - frames_left) * 0.008055556f));
        }
        break;
    case HERO_STATE_GRAPPLE_HANG:                                      /* switch 1 */
        ApproachValue((s32)&g_hero.tether_radius, g_hero.grapple_target_radius, 0.16666667f);
        qcopy(g_hero.motion.velocity, g_hero.motion.displacement);
        FastVecScale((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.9f);
        g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - 0.004166667f);
        qcopy(v0, g_hero.grapple_target->position);
        g_hero.grapple_distance = fast_vec_dist((s32)g_hero.motion.pos, (s32)((VecQuad*)v0));
        FastVecAdd((s32) ((VecQuad*)v10), (s32)g_hero.motion.pos, (s32)g_hero.motion.velocity);
        FastVecSub((s32) ((VecQuad*)v30), (s32) ((VecQuad*)v10), (s32)((VecQuad*)v0));
        vec_scale_to_length((s32) ((VecQuad*)v30), (s32) ((VecQuad*)v30), g_hero.tether_radius);
        FastVecAdd((s32) ((VecQuad*)v20), (s32)((VecQuad*)v0), (s32) ((VecQuad*)v30));
        FastVecSub((s32)g_hero.motion.velocity, (s32) ((VecQuad*)v20), (s32)g_hero.motion.pos);
        break;
    /* Probably swinging from a grapple point. The rope length is spring-driven, and half a
       pendulum period (pi * sqrt(length / gravity)) times the swing animation. */
    case HERO_STATE_GRAPPLE_SWING:                                      /* switch 1 */
        if ((g_hero.anim_flags & 2) && ((hero_moby->next_seq) == 0x34)) {
            set_hero_animation(0x35, 0xA, 12.0f);
            g_hero.anim_speed = 0.3f;
        }
        anchor_moby = g_hero.swing_target_moby;
        old_vertical_speed = g_hero.motion.velocity[2];
        if (anchor_moby != 0) {
            anchor_data = (anchor_moby->pvars);
            if ((anchor_data != 0) && ((*(s32*)((s8 *)(anchor_data) + 0x34)) != 0)) {
                anchor_yaw = (anchor_moby->rot[2]);
                if (FastDiffRots(anchor_yaw, g_hero.motion.rot[2]) > 90.0f) {
                    anchor_yaw = FastAddRotations(anchor_yaw, 3.1415927f);
                }
                math_approach_with_velocity((s32) &g_hero.swing_yaw, anchor_yaw, (s32) &g_hero.swing_yaw_vel, 0.02f, 0.3f, 0.0f, 0);
            }
        }
        g_hero.motion.move_yaw = (f32) g_hero.swing_yaw;
        hero_steer_heading(0, 0.02f, 0.3f, 0.078539826f);
        FastVecSub((s32)((VecQuad*)v0), (s32) g_hero.swing_target_moby->position, (s32) g_hero.motion.pos);
        vec_scale_to_length((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), 1.0f);
        if (v0[2] < 0.23f) {
            v0[2] = 0.23f;
        }
        vec_clear_128((s32) ((VecQuad*)ledge_edge));
        ledge_edge[2] = g_hero.motion.rot[2];
        euler_to_matrix((s32) ((VecQuad*)v20), (s32) ((VecQuad*)ledge_edge));
        matrix_from_basis_rows((s32) ((VecQuad*)m70), (s32) ((VecQuad*)v20));
        transform_vector((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), (s32) ((VecQuad*)m70));
        v10[0] = -fast_arc_tan(square_root((v0[0] * v0[0]) + (v0[2] * v0[2])), v0[1]);
        swing_yaw = fast_arc_tan(v0[2], v0[0]);
        v10[1] = swing_yaw;
        math_approach_with_velocity((s32) &g_hero.motion.rot[1], swing_yaw, (s32) &g_hero.motion.rot_spring_vel[1], 0.04f, 0.2f, 0.15998854f, 0);
        math_approach_with_velocity((s32) g_hero.motion.rot, v10[0], (s32) g_hero.motion.rot_spring_vel, 0.04f, 0.2f, 0.15998854f, 0);
        below_anchor = g_hero.motion.pos[2] < (*(f32*)((s8 *)((char *)g_hero.swing_target_moby) + 0x18));
        if (g_hero.swing_hooked != 0) {
            if ((below_anchor != 0) && (g_hero.state_timer >= 0x29) && (g_hero.stick_magnitude > 0.25f)) {
                hero_resolve_stick_direction(1.0f, 0);
                pump_speed = g_hero.stick_magnitude * 0.0035f;
                if (pump_speed > 0.083333336f) {
                    pump_speed = 0.083333336f;
                }
                vB0[0] = FastCos(g_hero.motion.move_yaw) * pump_speed;
                pump_y = FastSin(g_hero.motion.move_yaw) * pump_speed;
                swing_velocity = g_hero.motion.velocity;
                (*(s32*)&vB0[2]) = 0;
                vB0[1] = pump_y;
                FastVecAdd((s32) swing_velocity, (s32) swing_velocity, (s32) ((VecQuad*)vB0));
            }
            if (g_hero.swing_hooked != 0) {
                swing_position = &g_hero.motion;
                if ((vec_distance_xy((s32) swing_position, (s32) g_hero.swing_target_moby->position) < (g_hero.swing_rest_length * 1.57f)) || (g_hero.ground_distance > 1.5f)) {
                    swing_velocity_b = g_hero.motion.velocity;
                    hero_apply_mode_transform((s32) swing_velocity_b, (s32) g_hero.motion.displacement, 0.011111111f);
                    if ((g_hero.swing_entry_push != 0) && (cam_get_view_space_height((s32) swing_velocity_b) > 0.0f)) {
                        FastVecSub((s32) ((VecQuad*)vB0), (s32) swing_position, (s32) g_hero.swing_target_moby->position);
                        hero_apply_mode_transform((s32) swing_velocity_b, (s32) swing_velocity_b, 0.015833333f);
                    }
                }
                drag_amount = FastVecLength((s32)g_hero.motion.velocity) * 0.00025f;
                FastVecScale((s32) ((VecQuad*)vB0), (s32)g_hero.motion.velocity, -1.0f);
                vec_scale_to_length((s32) ((VecQuad*)vB0), (s32) ((VecQuad*)vB0), drag_amount);
                FastVecAdd((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, (s32) ((VecQuad*)vB0));
            }
        }
        speed_limit_moby = g_hero.swing_target_moby;
        if (speed_limit_moby != 0) {
            speed_limit_data = (*(void**)((s8 *)(speed_limit_moby) + 0x68));
            swing_velocity_c = g_hero.motion.velocity;
            if (speed_limit_data != 0) {
                swing_speed = FastVecLength((s32) swing_velocity_c);
                max_swing_speed = (*(f32*)((s8 *)(speed_limit_data) + 0xC));
                clamped_speed = swing_speed;
                if (max_swing_speed < swing_speed) {
                    ApproachValue((s32) &clamped_speed, max_swing_speed, 0.004166667f);
                    vec_scale_to_length((s32) swing_velocity_c, (s32) swing_velocity_c, clamped_speed);
                }
            }
        }
        side_yaw = FastAddRotations(g_hero.motion.rot[2], -1.5707965f);
        swing_base_position = &g_hero.motion;
        swing_velocity_d = g_hero.motion.velocity;
        hand_point[0] = FastCos(side_yaw) * 0.15f;
        hand_offset_y = FastSin(side_yaw) * 0.15f;
        (*(s32*)&hand_point[2]) = 0;
        hand_point[1] = hand_offset_y;
        FastVecAdd((s32) hand_point, (s32) hand_point, (s32) swing_base_position);
        FastVecAdd((s32) ((VecQuad*)vB0), (s32) hand_point, (s32) swing_velocity_d);
        FastVecSub((s32) ((VecQuad*)rope_offset), (s32) ((VecQuad*)vB0), (s32) g_hero.swing_target_moby->position);
        vec_scale_to_length((s32) ((VecQuad*)rope_offset), (s32) ((VecQuad*)rope_offset), g_hero.swing_length);
        FastVecAdd((s32) ((VecQuad*)vB0), (s32) g_hero.swing_target_moby->position, (s32) ((VecQuad*)rope_offset));
        FastVecSub((s32) swing_velocity_d, (s32) ((VecQuad*)vB0), (s32) hand_point);
        old_rope_length = g_hero.swing_length;
        math_spring_float_to_goal((s32) &g_hero.swing_length, (s32) &g_hero.swing_length_vel, g_hero.swing_rest_length, g_hero.swing_rope_spring_k, g_hero.swing_rope_damping, g_hero.swing_rope_max_speed);
        rope_length_change = g_hero.swing_length - old_rope_length;
        if (g_hero.swing_length < FastVecLength((s32) ((VecQuad*)rope_offset))) {
            vec_scale_to_length((s32) ((VecQuad*)rope_offset), (s32) ((VecQuad*)rope_offset), rope_length_change);
            FastVecAdd((s32) swing_base_position, (s32) swing_base_position, (s32) ((VecQuad*)rope_offset));
        }
        if ((g_hero.swing_entry_push != 0) && (below_anchor != 0)) {
            min_swing_speed = 0.23333335f;
            flat_swing_speed = vec_length_xy((s32) swing_velocity_d);
            boosted_speed = flat_swing_speed;
            if (flat_swing_speed < min_swing_speed) {
                math_spring_float_to_goal((s32) &boosted_speed, (s32) &g_hero.swing_push_speed, min_swing_speed, 0.047f, 0.3f, 0.0f);
                vB0[0] = FastCos(g_hero.swing_yaw) * g_hero.swing_push_speed;
                boost_dir_y = FastSin(g_hero.swing_yaw);
                vB0[2] = 0.0f;
                vB0[1] = boost_dir_y * g_hero.swing_push_speed;
                FastVecAdd((s32) swing_velocity_d, (s32) swing_velocity_d, (s32) ((VecQuad*)vB0));
            }
        }
        if ((g_hero.swing_hooked != 0) && (g_hero.air_frames != 0) && (((old_vertical_speed < 0.0f) && (g_hero.motion.velocity[2] > 0.0f)) || (g_hero.swing_anim_dir != 0))) {
            g_hero.swing_entry_push = 0;
            half_period = square_root(g_hero.swing_rest_length / g_hero.swing_gravity) * 3.1415927f;
            swing_anim_phase = g_hero.swing_anim_dir;
            if (swing_anim_phase != 0) {
                swinging_forward = swing_anim_phase == 1;
            } else {
                (*(VecQuad*)vB0) = *(VecQuad *)g_hero.motion.displacement;
                swinging_forward = hero_get_speed_along_forward((s32) ((VecQuad*)vB0)) > 0.0f;
            }
            if (swinging_forward != 0) {
                if ((hero_moby->next_seq) != 0x35) {
                    set_hero_animation(0x35, 6, 17.0f);
                    g_hero.swing_anim_dir = 1;
                } else {
                    forward_swing_moby = g_hero.moby;
                    if ((forward_swing_moby->seq) == (forward_swing_moby->next_seq)) {
                        AdjustHeroAnimationSpeedForTargetFrame(42.0f, half_period, 0.5f, -1.0f);
                        g_hero.swing_anim_dir = 0;
                    }
                }
            } else if ((hero_moby->next_seq) != 0x35) {
                set_hero_animation(0x35, 0x15, 9.0f);
                g_hero.swing_anim_dir = 2;
            } else {
                back_swing_moby = g_hero.moby;
                if ((back_swing_moby->seq) == (back_swing_moby->next_seq)) {
                    AdjustHeroAnimationSpeedForTargetFrame(12.0f, half_period, 0.5f, -1.0f);
                    g_hero.swing_anim_dir = 0;
                }
            }
        }
        break;
    case HERO_STATE_WRENCH_SLAM:                                      /* switch 1 */
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_l20_action_table[g_hero.attack_record].w[0x18/4])) {
            *(s8 *)((char *)&g_hero + 0x1239) = 2;
        }
        g_hero.target_speed = 0.0f;
        if (g_hero.on_ice_ground != 0) {
            lunge_target = (s32)g_hero.melee_target;
            if (lunge_target != 0) {
                lunge_distance = vec_distance_xy((s32) g_hero.motion.pos, lunge_target + 0x10);
                force_lunge = 0;
                if ((g_hero.on_quicksand != 0) || (g_hero.on_deadly_ground != 0) || (g_hero.on_burning_ground != 0)) {
                    force_lunge = 1;
                }
                if (((lunge_distance > 2.0f) && (lunge_distance < 5.0f)) || (force_lunge != 0)) {
                    g_hero.target_speed = 0.075f;
                }
                hero_approach_speed(0.0011111111f, 0.0011111111f);
                g_hero.motion.velocity[0] = (f32) (FastCos(g_hero.motion.rot[2]) * g_hero.ground_speed);
                g_hero.motion.velocity[1] = (f32) (FastSin(g_hero.motion.rot[2]) * g_hero.ground_speed);
            } else {
                hero_approach_speed(0.00055555557f, 0.00055555557f);
                lunge_velocity = g_hero.motion.velocity;
                cam_set_view_space_vector_length((s32) lunge_velocity, (s32) lunge_velocity, g_hero.ground_speed);
            }
        } else {
            wants_lunge = 0;
            if ((*(s64 *)&g_hero.ground_type & (0xFFFFULL << 40)) || (g_hero.on_deadly_ground != 0) || (g_hero.ground_distance > 4.0f)) {
                wants_lunge = 1;
            }
            air_target = (s32)g_hero.melee_target;
            if (air_target != 0) {
                FastVecSub((s32)((VecQuad*)v0), air_target + 0x10, (s32) g_hero.motion.pos);
                air_target_distance = cam_get_view_space_vector_length((s32)((VecQuad*)v0));
                if (((air_target_distance > 2.0f) && (air_target_distance < 5.0f)) || (wants_lunge != 0)) {
                    g_hero.target_speed = 0.075f;
                }
                hero_approach_speed(0.0069444445f, 0.0069444445f);
                vec_scale_to_length((s32) ((VecQuad*)v10), (s32)((u8 *)&g_hero), g_hero.ground_speed);
                cam_set_view_space_vector_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0f);
                FastVecAdd((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, (s32) ((VecQuad*)v10));
            } else {
                if ((wants_lunge != 0) && (g_hero.state_timer < 0x46)) {
                    g_hero.target_speed = 0.075f;
                }
                hero_approach_speed(0.004166667f, 0.004166667f);
                cam_set_view_space_vector_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, g_hero.ground_speed);
            }
        }
        if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
            g_hero.motion.move_yaw = g_hero.attack_target_yaw;
            qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
            hero_steer_heading(0, 0.05f, 0.2f, 0.2821616f);
        } else if (g_hero.anim_frame < 25.0f) {
            hero_l00_select_aim_target(8.0f, 1.0471977f, 1.0471977f);
        }
        height_above_ground = g_hero.ground_distance;
        max_rise_speed = 0.12833333f;
        if (height_above_ground > 2.25f) {
            max_rise_speed = 0.064166665f;
        } else if (height_above_ground > 1.8f) {
            max_rise_speed = 0.08983333f;
        }
        if ((g_hero.anim_changing == 0) && (g_hero.anim_frame > 23.5f) && (g_hero.motion.displacement[2] < 0.0f) && (g_hero.air_frames != 0)) {
            qcopy(v0, g_hero.motion.pos);
            hero_apply_mode_transform_reversed((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), -0.5f);
            vec_scale_to_length((s32) v40, (s32)((u8 *)&g_hero), 2.0f);
            make_hit_descriptor((s32) ((VecQuad*)v10), (s32) g_hero.moby, 0x10000, 2.0f, (s32) v40);
            v10[3] = HIT_PUSH_MARK;
            (*(u8*)((u8*)v20+9)) = 1;
            (*(u16*)((u8*)v20+10)) = 0x47;
            (*(u8*)((u8*)v20+8)) = 0;
            coll_process_hit(0.4f, (s32)((VecQuad*)v0), 0x10, (s32) g_hero.moby, (s32) ((VecQuad*)v10));
        }
        if (math_is_below_plane_within_depth(25.7f) != 0) {
            actuator_play_pattern(0x19);
            g_hero.item_hold_up_timer = 0x32;
            if (g_hero_override_flag != 0) {
                ((HeroView *)g_hero_l20_extra_state)->f[0x180/4] = 0.1f;
                ((HeroView *)g_hero_l20_extra_state)->i[0x188/4] = 0x1E;
                g_hero.charge_hit_timer = 0x23;
                ((HeroView *)g_hero_l20_extra_state)->i[0x16C/4] = 0;
            }
        }
        attack_time = g_hero.state_timer;
        fall_start_time = 0xE;
        if (attack_time < 9) {
            rise_velocity = g_hero.motion.velocity;
            vertical_speed = cam_get_view_space_height((s32) rise_velocity);
            ApproachValue((s32) &vertical_speed, max_rise_speed, 0.041666668f);
            cam_set_view_space_height((s32) rise_velocity, (s32) rise_velocity, vertical_speed);
        } else if (attack_time > fall_start_time) {
            fall_velocity = g_hero.motion.velocity;
            hero_apply_mode_transform((s32) fall_velocity, (s32) fall_velocity, 0.036111113f);
            if (cam_get_view_space_height((s32) fall_velocity) < 0.0f) {
                g_hero.slam_descending = 1.0f;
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
    case HERO_STATE_WRENCH_THROW:                                      /* switch 1 */
    case HERO_STATE_AIMED_ATTACK:                                      /* switch 1 */
        g_hero.target_speed = 0.0f;
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_l20_action_table[g_hero.attack_record].w[0x18/4])) {
            *(s8 *)((char *)&g_hero + 0x1239) = 2;
        }
        after_long_run = (g_hero.state.prev == HERO_STATE_LOOK) && (g_hero.state.prev_timer >= 0x15);
        if (after_long_run == 0) {
            if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
                fast_turn = 0;
                if (g_hero.gravity_mode != HERO_GRAVITY_WORLD_DOWN) {
                    aim_vector = g_hero.melee_target_dir;
                    aim_delta = hero_get_direction_angle_delta((s32) aim_vector, 0);
                    aim_delta_size = hero_get_direction_angle_delta((s32) aim_vector, 1);
                } else {
                    aim_delta = fast_subtract_rotations(g_hero.attack_target_yaw, g_hero.motion.rot[2]);
                    aim_delta_size = math_shortest_angle_delta(1, g_hero.attack_target_yaw, g_hero.motion.rot[2]);
                }
                if (aim_delta_size < 4.3633237f) {
                    fast_turn = 1;
                }
                if (aim_delta > 0.0f) {
                    g_hero.anim_speed = (f32) (1.0f / (aim_delta_size + 1.0f));
                }
                g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
                qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
                if (fast_turn != 0) {
                    hero_steer_heading(1, 0.057f, 0.2f, 0.2821616f);
                } else {
                    hero_steer_heading(0, 0.057f, 0.2f, 0.2821616f);
                }
            } else {
                    may_auto_aim = 1;
                    if ((g_hero.state.current == HERO_STATE_AIMED_ATTACK) && (g_hero.state_timer >= 0xC)) {
                        may_auto_aim = 0;
                    } else if ((g_hero.anim_changing == 0) && (g_hero.anim_frame > 6.0f)) {
                        may_auto_aim = 0;
                    }
                    if (may_auto_aim != 0) {
                        if (g_hero.state.current == HERO_STATE_WRENCH_THROW) {
                            hero_l00_select_aim_target(14.0f, 0.52359885f, 0.78539824f);
                        } else {
                            UpdateHeroAimTarget(64.0f, 0.17453295f, 0.3490659f);
                        }
                    }
                }
        }
        if ((g_hero.anim_changing == 0) && ((*(u8*)((s8 *)((char *)g_hero.moby) + 0x43)) == 0x1A) && (math_is_below_plane_within_depth(33.0f) != 0)) {
            if ((g_hero.on_ice_ground != 0) && (g_hero.motion.full_speed < 0.033333335f)) {
                {
                    g_hero.motion.velocity[0] = (f32) (g_hero.motion.velocity[0] + (FastCos(g_hero.motion.rot[2]) * 0.021666666f));
                    g_hero.motion.velocity[1] = (f32) (g_hero.motion.velocity[1] + (FastSin(g_hero.motion.rot[2]) * 0.021666666f));
                    qcopy(g_hero.motion.resolved_velocity_xy, g_hero.motion.velocity);
                }
            }
            if (g_hero.state.current == HERO_STATE_WRENCH_THROW) {
                hero_setup_attached_object_transform();
            }
        }
        if (g_hero.on_ice_ground != 0) {
            if (math_is_below_plane_within_depth(84.0f) != 0) {
                drift_speed = 0.041666668f;
                backward_yaw = FastAddRotations(g_hero.motion.rot[2], 3.1415927f);
                if ((*(s32*)&g_pad_pressed_flags) & 8) {
                    drift_speed = 0.050000004f;
                }
                g_hero.motion.velocity[0] = (f32) (g_hero.motion.velocity[0] + (FastCos(backward_yaw) * drift_speed));
                g_hero.motion.velocity[1] = (f32) (g_hero.motion.velocity[1] + (FastSin(backward_yaw) * drift_speed));
                qcopy(g_hero.motion.resolved_velocity_xy, g_hero.motion.velocity);
            }
            hero_steer_reference_point();
        } else {
            hero_approach_speed(0.010277778f, 0.007777778f);
            hero_compute_push_direction(99999.0f);
            if (g_hero.air_frames != 0) {
                hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.0069444445f);
            } else {
                hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.015000001f);
                break;
            }
        }
        break;
    /* Probably the melee combo: each attack's type and timings come from
       g_hero_l20_action_table, indexed by the halfword at 0xBFC. */
    case HERO_STATE_WRENCH_COMBO:                                      /* switch 1 */
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_l20_action_table[g_hero.attack_record].w[0x20/4])) {
            *(s8 *)((char *)&g_hero + 0x1239) = 2;
        }
        if (g_hero.on_ice_ground != 0) {
            hero_steer_reference_point();
            break;
        }
        combo_target = (s32)g_hero.melee_target;
        g_hero.target_speed = 0.0f;
        attack_entry = (g_hero.attack_record * 0x2C) + (s32)g_hero_l20_action_table;
        if ((combo_target != 0) && (g_hero.state_timer < 4)) {
            attack_position = &g_hero.motion;
            reach = vec_distance_xy(combo_target + 0x10, (s32) attack_position);
            if ((*(s32*)&g_hero_l20_lock_flag_a) != 0) {
                reach = fast_vec_dist((s32)g_hero.melee_target + 0x10, (s32) attack_position);
            }
            reach = reach - 0.5f;
            if (reach < 0.0f) {
                reach = 0.0f;
            }
            attack_type = (*(s32*)((s8 *)(attack_entry) + 4));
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
                    g_hero.speed_scale = lunge_scale;
                }
            }
        }
        attack_kind = (*(s32*)((s8 *)(attack_entry) + 4));
        switch (attack_kind) {
        case 0:
            if (g_hero.anim_frame < 18.0f) {
                g_hero.target_speed = g_hero.speed_scale * 0.07333334f;
            }
            break;
        case 1:
            swing_time = g_hero.anim_frame;
            if ((g_hero.anim_changing != 0) || (swing_time < 9.0f)) {
                if (swing_time > 8.0f) {
                    g_hero.target_speed = g_hero.speed_scale * 0.050000004f;
                } else if (swing_time > 7.0f) {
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
            combo_turn_delta = hero_get_direction_angle_delta((s32)g_hero.melee_target_dir, 0);
        } else {
            combo_turn_delta = fast_subtract_rotations(g_hero.attack_target_yaw, g_hero.motion.rot[2]);
        }
        combo_turn_size = math_fabs(combo_turn_delta);
        if (((*(s32*)((s8 *)(attack_entry) + 4)) == 1) && (combo_turn_delta > 0.0f)) {
            g_hero.anim_speed = (f32) (1.0f / (combo_turn_size + 1.0f));
        }
        g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
        qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
        hero_steer_heading(0, 0.05f, 0.2f, 0.2821616f);
    } else {
        may_aim_combo = 1;
        if (((*(s32*)((s8 *)(attack_entry) + 4)) == 1) && (g_hero.anim_changing == 0) && (g_hero.anim_frame > 7.0f)) {
            may_aim_combo = 0;
        }
        if (may_aim_combo != 0) {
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
            combo_velocity = g_hero.motion.velocity;
            hero_apply_mode_transform((s32) combo_velocity, (s32) combo_velocity, 0.015000001f);
        }
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
            break;
    case HERO_STATE_WALL_BONK:                                      /* switch 1 */
        ApproachValue((s32)&g_hero.ground_speed, 0.0f, 0.006666667f);
        if ((*(s32*)&g_hero_l20_lock_flag_a) != 0) {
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
        strike_start_time = 0xA;
        strike_end_time = 0x12;
        strike_time = g_hero.state_timer;
        g_hero.target_speed = 0.0f;
        if (strike_time > strike_start_time) {
            if (strike_time < 0x12) {
                g_hero.target_speed = 0.3f;
            }
        }
        if ((g_hero.state_timer == 8) && (g_hero.motion.platform_speed < 0.33333334f)) {
            followers = (char *)&g_hero + 0x18E0;
            level_init_pending_slot((s32) g_hero.moby, (s32) followers);
            level_append_record_to_table((s32) followers, 0x30, 2, 0.0f);
            level_append_record_to_table((s32) followers, 0x17, 4, 0.0f);
            level_append_record_to_table((s32) followers, 0xC, 6, 0.0f);
        }
        follower_mode = (g_hero.state_timer > strike_end_time) ? 5 : 0;
        moby_update_transform_history_followers((s32) ((char *)&g_hero + 0x18E0), follower_mode);
        if (g_hero.on_ice_ground != 0) {
            air_strike_time = g_hero.state_timer;
            if ((air_strike_time > strike_start_time) && (air_strike_time < 0x11) && (g_hero.motion.forward_speed < 0.14166668f)) {
                g_hero.motion.velocity[0] = (f32) (g_hero.motion.velocity[0] + (FastCos(g_hero.motion.rot[2]) * 0.020000001f));
                g_hero.motion.velocity[1] = (f32) (g_hero.motion.velocity[1] + (FastSin(g_hero.motion.rot[2]) * 0.020000001f));
                qcopy(g_hero.motion.resolved_velocity_xy, g_hero.motion.velocity);
            }
            hero_steer_reference_point();
        } else {
            if (g_hero.state_timer > strike_start_time) {
                hero_approach_speed(0.05277778f, 0.025f);
            }
            if (g_hero.heading_locked != 0) {
                hero_compute_push_direction(g_hero.attack_target_yaw);
            } else {
                hero_compute_push_direction(99999.0f);
            }
        }
        if (g_hero.state.current == HERO_STATE_WALLOPER_ATTACK) {
            hit_time = g_hero.state_timer;
            if ((hit_time > strike_start_time) && (hit_time < 0x16)) {
                weapon_moby = g_hero.items[0].moby;
                if (weapon_moby != 0) {
                    hit_origin = &g_hero.motion;
                    v30[0] = 2.0f * FastCos(g_hero.motion.rot[2]);
                    v30[1] = 2.0f * FastSin(g_hero.motion.rot[2]);
                    v30[2] = 1.3f;
                    make_hit_descriptor((s32)((VecQuad*)v0), (s32) g_hero.moby, 0x30000, 3.0f, (s32) ((VecQuad*)v30));
                    (*(u8*)((u8*)v10+9)) = 3;
                    v0[3] = HIT_PUSH_MARK;
                    (*(u8*)((u8*)v10+8)) = 0;
                    hit_yaw = g_hero.motion.rot[2];
                    (*(u16*)((u8*)v10+10)) = (*(u16*)((s8 *)(weapon_moby) + 0xAA));
                    v40[0] = FastCos(hit_yaw) * 0.8f;
                    hit_y_ahead = FastSin(hit_yaw) * 0.8f;
                    v40[2] = 0.55f;
                    v40[1] = hit_y_ahead;
                    FastVecAdd((s32) v40, (s32) v40, (s32) hit_origin);
                    part_emit_effects_at_nearby_mobys((s32) weapon_moby, coll_process_hit(0.8f, (s32) v40, 0, (s32) weapon_moby, (s32)((VecQuad*)v0)));
                    hit_yaw = FastAddRotations(g_hero.motion.rot[2], -0.8726647f);
                    v40[0] = FastCos(hit_yaw) * 0.8f;
                    hit_y_right = FastSin(hit_yaw) * 0.8f;
                    v40[2] = 0.55f;
                    v40[1] = hit_y_right;
                    FastVecAdd((s32) v40, (s32) v40, (s32) hit_origin);
                    part_emit_effects_at_nearby_mobys((s32) weapon_moby, coll_process_hit(0.8f, (s32) v40, 0, (s32) g_hero.moby, (s32)((VecQuad*)v0)));
                    hit_yaw = FastAddRotations(g_hero.motion.rot[2], 0.8726647f);
                    v40[0] = FastCos(hit_yaw) * 0.8f;
                    hit_y_left = FastSin(hit_yaw) * 0.8f;
                    v40[2] = 0.55f;
                    v40[1] = hit_y_left;
                    FastVecAdd((s32) v40, (s32) v40, (s32) hit_origin);
                    part_emit_effects_at_nearby_mobys((s32) weapon_moby, coll_process_hit(0.8f, (s32) v40, 0, (s32) weapon_moby, (s32)((VecQuad*)v0)));
                }
            }
        }
        if (g_hero.state_timer >= 0xB) {
            hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        }
        hero_slide_along_wall(1);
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
        shallow_wading = 0;
        if ((g_hero.in_water != 0) && (g_hero.water_depth < 0.25f)) {
            shallow_wading = 1;
        }
        if ((g_hero.wading != 0) || (shallow_wading != 0)) {
            if (g_hero.motion.flat_speed > 0.016666668f) {
                part_emit_hero_side_particles(0, 2);
            }
            if (g_hero.motion.flat_speed > 0.008333334f) {
                part_emit_hero_trail_spark(2, 4);
            }
            EmitHeroRandomizedMotionEffects(5, 2, 0);
        }
        if (g_hero.locked_on == 0) {
            if (g_hero.motion.flat_speed < 0.028333336f) {
                g_hero.run_turning = 1U;
                if ((math_fabs(g_hero.motion.yaw_error) > 2.0943954f) && (g_hero.stick_magnitude == 1.0f)) {
                    g_hero.run_quick_turn = 1U;
                }
            }
            recent_stick_yaw = ReadPadFloatHistory(1);
            if ((FastDiffRots(recent_stick_yaw, ReadPadFloatHistory(7)) > 1.9198624f) && (math_fabs(g_hero.motion.yaw_error) > 1.2217306f) && (g_hero.stick_magnitude == 1.0f)) {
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
            hero_update_target_speed();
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
            external_push = g_hero.move_impulse;
            hero_build_move_impulse(0.7f, 0.0f);
            (*(VecQuad*)v0) = *(VecQuad *)g_hero.move_impulse;
            pushed_speed = g_hero.target_speed + hero_get_speed_along_forward((s32)((VecQuad*)v0));
            g_hero.target_speed = pushed_speed;
            if (pushed_speed < 0.011666667f) {
                g_hero.target_speed = 0.011666667f;
            }
            vec_clear_128((s32) external_push);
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
                turn_sharpness = math_fabs(g_hero.motion.yaw_error);
                if (((g_hero.stick_magnitude < 0.9f) || ((g_hero.item_anim_held != 0) && (g_hero.run_quick_turn == 0))) && (turn_sharpness > 0.78539824f)) {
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
        run_accel = accel_scale * 0.005f;
        run_decel = 0.0055555557f;
        if (g_hero.run_quick_turn != 0) {
            skid_scale = 2.617994f - g_hero.motion.yaw_error;
            if (skid_scale > 1.0f) {
                skid_scale = 1.0f;
            }
            if (skid_scale < 0.2f) {
                skid_scale = 0.2f;
            }
            run_decel = 0.004722222f;
            g_hero.target_speed = (f32) (g_hero.target_speed * skid_scale);
        }
        slow_turn_sharpness = math_fabs(g_hero.motion.yaw_error);
        if ((g_hero.stick_magnitude < 0.75f) && (slow_turn_sharpness > 0.6108653f)) {
            turn_slow_scale = 1.0f - (slow_turn_sharpness * 0.4f);
            if (turn_slow_scale < 0.0f) {
                turn_slow_scale = 0.0f;
            }
            g_hero.target_speed = (f32) (g_hero.target_speed * turn_slow_scale);
        }
        hero_approach_speed(run_accel, run_decel);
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
        hero_slide_along_wall(1);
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
    /* Fast movement at speed 0.19 with the stick steering and anything touched ahead being hit;
       probably a boost or charge. */
    case HERO_STATE_CHARGE_BOOTS:                                      /* switch 1 */
        snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        hero_resolve_stick_direction(1.0f, 0);
        g_hero.target_speed = 0.19166668f;
        pad_clamp_stick_to_unit_range((s32)((VecQuad*)v0), (s32) ((char *)&g_hero + 0x9F0), 0.17f);
        turn_step = (g_hero.stick_magnitude * 0.020362178f) * v0[0];
        if ((*(s32*)&g_hero_l20_lock_flag_a) == 0) {
            if (g_hero.state_timer < 0x3C) {
                turn_step *= 0.1f;
                g_hero.target_speed = 0.5f;
            }
        }
        if (g_hero.stick_magnitude > 0.2f) {
            hero_rotate_matrix(0.0f, 0.0f, turn_step);
        }
        hero_approach_speed(0.027777778f, 0.004166667f);
        hero_compute_push_direction(99999.0f);
        if ((*(s32*)&g_hero_l20_lock_flag_a) != 0) {
            qcopy(v10, g_hero.ground_point);
            hero_apply_mode_transform_reversed((s32) ((VecQuad*)v10), (s32) ((VecQuad*)v10), 0.17f);
            vec_spring_to_target((s32) g_hero.motion.pos, (s32) ((VecQuad*)v10), (s32) ((char *)&g_hero + 0xA00), 0.04f, 0.3f, 0.125f);
        } else {
            math_spring_float_to_goal((s32) &g_hero.motion.pos[2], (s32) ((char *)&g_hero + 0xA00), g_hero.ground_z + 0.17f, 0.04f, 0.3f, 0.125f);
        }
        FastVecScale((s32) ((VecQuad*)v10), (s32)g_hero.motion.displacement, 3.0f);
        FastVecAdd((s32) ((VecQuad*)v10), (s32) ((VecQuad*)v10), (s32)g_hero.motion.body_center);
        hit_count = coll_process_hit(0.57f, (s32) ((VecQuad*)v10), 0, (s32) g_hero.moby, 0);
        if (hit_count != 0) {
            FastVecScale((s32) ((VecQuad*)v20), (s32)g_hero.motion.displacement, 7.0f);
            for (i = 0; i < hit_count; i++) {
                if (moby_is_in_special_class_range(((s32 *)g_special_moby_table)[i]) != 0) {
                    moby_queue_hit(((s32 *)g_special_moby_table)[i], (s32) g_hero.moby, 0x10000, (s32) &g_hero.motion, (s32) ((VecQuad*)v20), 1.0f);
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
        ((HeroView *)g_hero_l20_state_alias)->f[0x60/4] = (f32) -lean;
        ((HeroView *)g_hero_l20_state_alias)->f[0x278/4] = half_lean;
        ((HeroView *)g_hero_l20_state_alias)->f[0x1C8/4] = half_lean;
        break;
    case HERO_STATE_ICE_RUN:                                      /* switch 1 */
        hero_steer_reference_point();
        cam_set_limits_first(0.04f, 0.2f);
        cam_set_limits_second(0.04f, 0.2f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        anim_id = (hero_moby->next_seq);
        if (anim_id == 0x37) {
            lean_limit = 1.4f;
            turn_lean = g_hero.motion.yaw_error;
            if ((turn_lean > 1.4f) || (lean_limit = -1.4f, (turn_lean < -1.4f))) {
                turn_lean = lean_limit;
            }
            ((HeroView *)g_hero_l20_state_alias)->f[0x60/4] = (f32) (turn_lean * -0.14f);
            ((HeroView *)g_hero_l20_state_alias)->f[0x118/4] = (f32) (turn_lean * 0.3f);
            ((HeroView *)g_hero_l20_state_alias)->f[0x1C0/4] = (f32) (turn_lean * -0.22f);
            ((HeroView *)g_hero_l20_state_alias)->f[0x278/4] = (f32) (turn_lean * 0.4f);
            ((HeroView *)g_hero_l20_state_alias)->f[0x274/4] = (f32) (math_fabs(turn_lean) * -0.09f);
            ((HeroView *)g_hero_l20_state_alias)->f[0x270/4] = (f32) (math_fabs(turn_lean) * 0.08f);
        } else if (anim_id == 0x66) {
            motion_yaw = FastAddRotations(fast_subtract_rotations(fast_arc_tan(g_hero.motion.displacement[0], g_hero.motion.displacement[1]), g_hero.motion.rot[2]), 3.1415927f);
            lean_amount = g_hero.motion.flat_speed * 6.9813175f;
            if (lean_amount > 0.43633235f) {
                lean_amount = 0.43633235f;
            }
            lean_side = FastCos(motion_yaw) * lean_amount;
            lean_forward = -FastSin(motion_yaw);
            ((HeroView *)g_hero_l20_state_alias)->f[0x114/4] = lean_side;
            ((HeroView *)g_hero_l20_state_alias)->f[0x110/4] = (f32) (lean_forward * lean_amount);
        }
        if (g_hero.air_frames != 0) {
            pull_rate = 0.0069444445f;
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32) g_hero.motion.displacement, pull_rate);
        } else {
            g_hero.motion.velocity[2] = 0.0f;
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.041666668f);
            break;
        }
        break;
    case HERO_STATE_SLIDE:                                      /* switch 1 */
        temp_v1_26 = (*(s32*)&g_current_map_index);
        if (temp_v1_26 == 0) {
            snd_update_slot_object(2, (s32) g_hero.moby, 0x13);
            var_v0_6 = g_current_map_index;
        } else {
            if (temp_v1_26 != 1) {
                snd_update_slot_object(2, (s32) g_hero.moby, 6);
            }
            var_v0_6 = (*(s32*)&g_current_map_index);
        }
        if ((u32) var_v0_6 < 2U) {
            EmitHeroRandomizedMotionEffects(4, 2, 1);
        } else {
            EmitHeroRandomizedMotionEffects(4, 2, 0);
            v0[0] = g_hero.motion.pos[0] + math_random_float_range(-0.25f, 0.25f);
            v0[1] = g_hero.motion.pos[1] + math_random_float_range(-0.25f, 0.25f);
            v0[2] = g_hero.motion.pos[2] + math_random_float_range(-0.1f, 0.4f);
            FastVecScale((s32) ((VecQuad*)v10), (s32) g_hero.motion.displacement, 0.9f);
            v10[0] += math_random_float_range(-0.011666667f, 0.011666667f);
            v10[1] += math_random_float_range(-0.011666667f, 0.011666667f);
            v10[2] = M2C_BITWISE(f32, v10[2]) + math_random_float_range(0.016666668f, 0.033333335f);
            part_spawn_two_point_effect((s32)((VecQuad*)v0), (s32) ((VecQuad*)v10), math_random_float_range(37800.0f, 75600.0f));
        }
        g_hero.motion.move_yaw = (f32) g_hero.slide_yaw;
        temp_f20_11 = g_hero.motion.rot[2];
        hero_steer_heading(0, 0.033f, 0.3f, 0.069813184f);
        var_f21_6 = FastDiffRots(g_hero.motion.rot[2], temp_f20_11);
        vec_clear_128((s32) g_hero.motion.velocity);
        hero_shrink_vector_by_amount(0.0019444445f);
        temp_f0_22 = g_hero.motion.displacement[2] - 0.013888889f;
        g_hero.motion.velocity[2] = temp_f0_22;
        if (temp_f0_22 > -0.011111111f) {
            g_hero.motion.velocity[2] = -0.011111111f;
        }
        if (var_f21_6 > 0.023271061f) {
            var_f21_6 = 0.023271061f;
        }
        temp_f20_12 = var_f21_6 * 9.0f;
        math_approach_with_velocity((s32) g_hero.motion.rot, temp_f20_12 * 0.5f, (s32) &g_hero.roll_spring_velocity, 0.007f, 0.17f, 0.020362178f, 0);
        math_approach_with_velocity((s32) &g_hero.motion.rot[1], -g_hero.slide_pitch, (s32) &g_hero.slide_pitch_vel, 0.035f, 0.3f, 0.031997707f, 0);
        cam_set_limits_second(0.009f, 0.22f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        ((HeroView *)g_hero_l20_state_alias)->f[0x118/4] = (f32) (temp_f20_12 * 2.1f);
        ((HeroView *)g_hero_l20_state_alias)->f[0x110/4] = (f32) (temp_f20_12 * 3.5f);
        break;
    /* Probably grind rails: the hero follows the spline at 0x630, speeds up or slows with its
       slope, leans into curves and can switch to the second spline at 0x664. */
    case HERO_STATE_GRIND:                                      /* switch 1 */
    case HERO_STATE_GRIND_JUMP:                                      /* switch 1 */
    case HERO_STATE_GRIND_RAIL_TRANSFER:                                      /* switch 1 */
    case HERO_STATE_GRIND_ATTACK:                                      /* switch 1 */
    case HERO_STATE_GRIND_HURT:                                      /* switch 1 */
        rail_state_sound = g_hero.state.current;
        if (((u32) (rail_state_sound - 0x28) >= 2U) && (rail_state_sound != HERO_STATE_GRIND_HURT)) {
            snd_update_slot_object(0, (s32) g_hero.moby, 0);
        } else {
            rail_voice = g_hero.sound_slots[0];
            if (rail_voice != -1) {
                rail_voice_record = VOICE_ROW(rail_voice);
                if (((s32)rail_voice_record->voice.moby) == g_hero.moby) {
                    if ((rail_voice_record->voice.state) != VOICE_FREE) {
                        snd_stop_voice(rail_voice);
                    }
                }
            }
            g_hero.sound_slots[0] = -1;
        }
        rail_state_sparks = g_hero.state.current;
        if ((rail_state_sparks == HERO_STATE_GRIND) || (rail_state_sparks == HERO_STATE_GRIND_ATTACK)) {
            qcopy(v0, g_hero.motion.pos);
            spark_yaw = FastAddRotations(g_hero.rail_dir_yaw, math_random_signed_float_range(0.0f, 0.52359885f));
            spark_speed = math_random_float_range(0.06666667f, 0.116666675f);
            v10[0] = FastCos(spark_yaw) * spark_speed;
            spark_velocity_y = FastSin(spark_yaw) * spark_speed;
            v10[2] = 0.0f;
            v10[1] = spark_velocity_y;
            v10[2] = math_random_float_range(0.050000004f, 0.083333336f);
            v10[3] = -0.008333334f;
            part_spawn_white_flash((s32)((VecQuad*)v0), (s32) ((VecQuad*)v10), 0, -1.0f);
        }
        held_item = (void *)g_hero.items[0].item_id;
        rail_steer_enabled = 0;
        use_aim_pose = ((&g_item_l20_record_table[g_item_slot_to_record[(s32)held_item]])->hold_type != 0);
        if ((s32)held_item == 0xD) {
            use_aim_pose = 0;
        }
        if (use_aim_pose != 0) {
            rail_steer_enabled = g_hero.item_anim_held != 0;
        }
        rail_hero_position = &g_hero.motion;
        find_nearest_path_point((s32)g_hero.rail_spline, (s32) rail_hero_position, (s32) g_hero.rail_point, (s32) &g_hero.rail_segment, (s32) &g_hero.rail_seg_frac, g_hero.rail_spline_loops, 999.0f, 2.0f, 2.5f);
        if (g_hero.rail_switching != 0) {
            find_nearest_path_point((s32)g_hero.transfer_from_spline, (s32) rail_hero_position, (s32) g_hero.prev_rail_point, (s32) &g_hero.prev_rail_segment, (s32) &g_hero.prev_rail_seg_frac, g_hero.transfer_from_loops, 999.0f, 2.0f, 2.5f);
        }
        high_on_rail = 0;
        if (g_hero.ground_distance > 1.0699999f) {
            rail_state_height = g_hero.state.current;
            if ((rail_state_height != HERO_STATE_GRIND_JUMP) && (rail_state_height != HERO_STATE_GRIND_HURT) && (g_hero.rail_switching == 0)) {
                high_on_rail = g_hero.control_mode_timer >= 0x1F;
            }
        }
        if (high_on_rail != 0) {
            g_hero.unk_6C8 = (s32) (g_hero.unk_6C8 + 1);
        } else {
            g_hero.unk_6C8 = 0;
        }
        rail_end_frames = g_hero.rail_off_frames;
        if (((rail_end_frames != 0) && ((g_hero.rail_off_frames = rail_end_frames + 1) != 0)) || (high_on_rail != 0)) {
            qcopy(g_hero.motion.velocity, g_hero.motion.resolved_velocity);
            hero_rail = ((void*)((char *)&g_hero + 0xF0)) - 0xF0;
            if ((u32) ((*(s32*)((s8 *)(hero_rail) + 0x2294)) - 0x28) < 2U) {
                ApplyHeroGravityAndJumpMotion();
            } else {
                (*(f32*)((s8 *)(hero_rail) + 0xF8)) = (f32) ((*(f32*)((s8 *)(hero_rail) + 0xF8)) - 0.0061111115f);
            }
        } else {
            rail_direction = (f32) g_hero.grind_direction;
            rail_step = g_hero.grind_speed * rail_direction;
            if (g_hero.state.current == HERO_STATE_GRIND_HURT) {
                rail_step = g_hero.grind_recoil_speed * rail_direction;
            }
            Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32)((VecQuad*)v0), (s32) &g_hero.rail_segment, (s32) &g_hero.rail_seg_frac, g_hero.rail_spline_loops, rail_step);
            if (g_hero.rail_switching != 0) {
                Spline_AdvanceByDistance((s32)g_hero.transfer_from_spline, (s32) ((VecQuad*)v10), (s32) &g_hero.prev_rail_segment, (s32) &g_hero.prev_rail_seg_frac, g_hero.transfer_from_loops, rail_step);
            }
            if (g_hero.control_mode_timer >= 0x5B) {
                look_ahead_distance = g_hero.motion.full_speed * 30.0f;
                qcopy(v20, g_hero.motion.pos);
                ahead_point_index = g_hero.rail_segment;
                ahead_point_offset = g_hero.rail_seg_frac;
                ahead_result = Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32) ((VecQuad*)v20), (s32) &ahead_point_index, (s32) &ahead_point_offset, g_hero.rail_spline_loops, look_ahead_distance);
                qcopy(v30, g_hero.motion.pos);
                ahead_point_index = g_hero.rail_segment;
                ahead_point_offset = g_hero.rail_seg_frac;
                if ((((ahead_result | Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32) ((VecQuad*)v30), (s32) &ahead_point_index, (s32) &ahead_point_offset, g_hero.rail_spline_loops, look_ahead_distance + 0.1f)) == 0) || (g_hero.rail_spline_loops != 0)) && (g_hero.state.current == HERO_STATE_GRIND)) {
                    rail_curve_lean = fast_subtract_rotations(g_hero.rail_dir_yaw, fast_arc_tan(v30[0] - v20[0], v30[1] - v20[1])) * 0.47f;
                    if (rail_curve_lean > 0.78539824f) {
                        rail_curve_lean = 0.78539824f;
                    }
                    if (rail_curve_lean < -0.78539824f) {
                        rail_curve_lean = -0.78539824f;
                    }
                    cam_set_limits_first(0.03f, 0.2f);
                    if (g_hero.grind_anim_variant != 0) {
                        (*(f32*)&g_hero_l20_signed_scalar) = -rail_curve_lean;
                    } else {
                        (*(f32*)&g_hero_l20_signed_scalar) = rail_curve_lean;
                    }
                }
            }
            rail_state_pitch = g_hero.state.current;
            if ((rail_state_pitch != HERO_STATE_GRIND_JUMP) && (rail_state_pitch != HERO_STATE_GRIND_HURT) && (rail_state_pitch != HERO_STATE_GRIND_RAIL_TRANSFER)) {
                (*(f32*)&g_hero_speed_blend_value) = fast_arc_tan(vec_length_xy((s32) g_hero.motion.displacement), g_hero.motion.displacement[2]);
            }
            if (use_aim_pose != 0) {
                k03 = 0.3f;
                cam_set_limits_fourth(0.017f, k03);
                cam_set_limits_second(0.027f, k03);
                cam_set_limits_third(0.027f, k03);
                aim_moby = (s32)g_hero.grind_look_moby;
                if (aim_moby != 0) {
                    FastVecSub((s32) ((VecQuad*)v20), aim_moby + 0x10, (s32) g_hero.motion.pos);
                    matrix_mul_vec3((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), (s32) g_hero.inv_rot_matrix);
                    aim_angle = fast_arc_tan(v20[0], v20[1]);
                    if ((*(u8*)((s8 *)((char *)g_hero.moby) + 0x42)) == 0x31) {
                        aim_angle = fast_subtract_rotations(aim_angle, 1.5707965f);
                        aim_twist_scale = 0.2f;
                    } else {
                        aim_angle = fast_subtract_rotations(aim_angle, -1.5707965f);
                        aim_twist_scale = 0.5f;
                    }
                    ((HeroView *)g_hero_l20_state_alias)->f[0x1C8/4] = (f32) (aim_angle * aim_twist_scale);
                    ((HeroView *)g_hero_l20_state_alias)->f[0x278/4] = (f32) (aim_angle * k03);
                } else {
                    aim_anim_id = (*(u8*)((s8 *)((char *)g_hero.moby) + 0x43));
                    if (aim_anim_id == 0x31) {
                        arm_lean_gain = 0.58823526f;
                        arm_angle = FastAddRotations(-0.8203048f, g_hero.rail_lean);
                        arm_base_angle = 0.73303837f;
                        ((HeroView *)g_hero_l20_state_alias)->f[0x278/4] = arm_angle;
                        ((HeroView *)g_hero_l20_state_alias)->f[0x118/4] = FastAddRotations(arm_base_angle, g_hero.rail_lean * arm_lean_gain);
                        ((HeroView *)g_hero_l20_state_alias)->f[0x1C8/4] = FastAddRotations(arm_base_angle, g_hero.rail_lean * arm_lean_gain);
                    } else if (aim_anim_id == 0x48) {
                        arm_lean_gain = 0.5f;
                        arm_angle = FastAddRotations(0.13962635f, g_hero.rail_lean);
                        arm_base_angle = -0.06981318f;
                        ((HeroView *)g_hero_l20_state_alias)->f[0x278/4] = arm_angle;
                        ((HeroView *)g_hero_l20_state_alias)->f[0x118/4] = FastAddRotations(arm_base_angle, g_hero.rail_lean * arm_lean_gain);
                        ((HeroView *)g_hero_l20_state_alias)->f[0x1C8/4] = FastAddRotations(arm_base_angle, g_hero.rail_lean * arm_lean_gain);
                    } else if (aim_anim_id == 0x47) {
                        arm_lean_gain = 0.58823526f;
                        arm_angle = FastAddRotations(-0.8203048f, g_hero.rail_lean);
                        arm_base_angle = 0.73303837f;
                        ((HeroView *)g_hero_l20_state_alias)->f[0x278/4] = arm_angle;
                        ((HeroView *)g_hero_l20_state_alias)->f[0x118/4] = FastAddRotations(arm_base_angle, g_hero.rail_lean * arm_lean_gain);
                        ((HeroView *)g_hero_l20_state_alias)->f[0x1C8/4] = FastAddRotations(arm_base_angle, g_hero.rail_lean * arm_lean_gain);
                    }
                }
            }
            next_point_index = path_advance_index((s32)g_hero.rail_spline, g_hero.rail_segment, g_hero.grind_direction, g_hero.rail_spline_loops);
            FastVecSub((s32) ((VecQuad*)v20), (s32) &((VecQuad *)g_hero.rail_spline)[next_point_index + 1], (s32)((VecQuad*)v0));
            if (FastVecLength((s32) ((VecQuad*)v20)) < 0.001f) {
                if (g_hero.rail_segment == next_point_index) {
                    g_hero.rail_off_frames = 1;
                } else {
                    goto block_807;
                }
            } else {
                g_hero.rail_dir_yaw = fast_arc_tan(v20[0], v20[1]);
                g_hero.rail_pitch = fast_arc_tan(vec_length_xy((s32) ((VecQuad*)v20)), M2C_BITWISE(f32, v20[2]));
block_807:
                g_hero.motion.move_yaw = FastAddRotations(g_hero.rail_dir_yaw, g_hero.grind_yaw_offset);
                hero_steer_heading(0, 0.015f, 0.15f, 0.10471977f);
                rail_state_motion = g_hero.state.current;
                if ((((u32) (rail_state_motion - 0x28) < 2U) && (g_hero.frames_since_landing == 0)) || (rail_state_motion == HERO_STATE_GRIND_HURT)) {
                    if (g_hero.rail_gap_jump != 0) {
                        yaw_to_point = fast_arc_tan(g_hero.jump_target_pos[0] - g_hero.motion.pos[0], g_hero.jump_target_pos[1] - g_hero.motion.pos[1]);
                        if (FastDiffRots(g_hero.motion.rot[2], yaw_to_point) < 1.5707965f) {
                            g_hero.motion.move_yaw = yaw_to_point;
                            hero_steer_heading(0, 0.04f, 0.2f, 0.10471977f);
                        }
                    }
                    if ((g_hero.rail_switching != 0) && (g_hero.rail_transfer_frames < 0x31)) {
                        FastVecSub((s32) ((VecQuad*)v20), (s32)((VecQuad*)v0), (s32) ((VecQuad*)v10));
                        switch_frames = g_hero.rail_transfer_frames + 1;
                        g_hero.rail_transfer_frames = switch_frames;
                        FastVecScale((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), (f32) switch_frames * 0.020833334f);
                        prev_switch_fraction = (f32) (g_hero.rail_transfer_frames - 1) * 0.020833334f;
                        FastVecSub((s32) ((VecQuad*)v30), (s32)((VecQuad*)v0), (s32) ((VecQuad*)v10));
                        FastVecScale((s32) ((VecQuad*)v30), (s32) ((VecQuad*)v30), prev_switch_fraction);
                        g_hero.motion.pos[2] = (f32) (g_hero.motion.pos[2] + (M2C_BITWISE(f32, v20[2]) - v30[2]));
                        FastVecAdd((s32) ((VecQuad*)v30), (s32) ((VecQuad*)v10), (s32) ((VecQuad*)v20));
                        FastVecSub((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v30), (s32) g_hero.motion.pos);
                        g_hero.motion.velocity[0] = v20[0];
                        g_hero.motion.velocity[1] = v20[1];
                        FastVecSub((s32) ((VecQuad*)v20), (s32)((VecQuad*)v0), (s32) g_hero.rail_point);
                        rail_point_z = g_hero.rail_point[2];
                        moved_z = g_hero.motion.pos[2] + M2C_BITWISE(f32, v20[2]);
                        g_hero.motion.pos[2] = moved_z;
                        if (moved_z < rail_point_z) {
                            if (g_hero.rail_transfer_frames < 0x31) {
                                if (moved_z < rail_point_z) {
                                    g_hero.motion.pos[2] = rail_point_z;
                                }
                            }
                        }
                    } else {
                        FastVecSub((s32) ((VecQuad*)v20), (s32)((VecQuad*)v0), (s32)g_hero.rail_point);
                        g_hero.motion.velocity[0] = v20[0];
                        g_hero.motion.velocity[1] = v20[1];
                        g_hero.motion.pos[2] = (f32) (g_hero.motion.pos[2] + M2C_BITWISE(f32, v20[2]));
                        FastVecSub((s32) ((VecQuad*)v30), (s32)g_hero.rail_point, (s32)g_hero.motion.pos);
                        v30[2] = 0.0f;
                        if (FastVecLength((s32) ((VecQuad*)v30)) > 0.016666668f) {
                            vec_scale_to_length((s32) ((VecQuad*)v30), (s32) ((VecQuad*)v30), 0.016666668f);
                        }
                        g_hero.motion.pos[0] = (f32) (g_hero.motion.pos[0] + v30[0]);
                        g_hero.motion.pos[1] = (f32) (g_hero.motion.pos[1] + v30[1]);
                    }
                    if (g_hero.state.current == HERO_STATE_GRIND_HURT) {
                        g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - 0.006388889f);
                    } else {
                        ApplyHeroGravityAndJumpMotion();
                    }
                } else {
                    g_hero.rail_switching = 0;
                    rail_lean_target = 0.0f;
                    if ((g_hero.stick_magnitude > 0.2f) && (rail_steer_enabled != 0)) {
                        hero_resolve_stick_direction(1.0f, 0);
                        rail_lean_target = fast_subtract_rotations(g_hero.motion.move_yaw, g_hero.rail_dir_yaw);
                        if (rail_lean_target > 0.78539824f) {
                            rail_lean_target = 0.78539824f;
                        } else if (rail_lean_target < -0.78539824f) {
                            rail_lean_target = -0.78539824f;
                        }
                    }
                    math_approach_with_velocity((s32)&g_hero.rail_lean, rail_lean_target, (s32)&g_hero.grind_lean_vel, 0.015f, 0.3f, 0.0f, 0);
                    ApproachValue((s32)&g_hero.grind_base_speed, 0.20000002f, 0.004166667f);
                    slope_point_index = g_hero.rail_segment;
                    slope_point_offset = g_hero.rail_seg_frac;
                    qcopy(v20, g_hero.motion.pos);
                    Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32) ((VecQuad*)v20), (s32) &slope_point_index, (s32) &slope_point_offset, g_hero.rail_spline_loops, 0.3f);
                    rail_slope = fast_arc_tan(vec_distance_xy((s32)g_hero.rail_point, (s32) ((VecQuad*)v20)), M2C_BITWISE(f32, v20[2]) - g_hero.rail_point[2]);
                    if (rail_slope > 0.0f) {
                        slope_boost_target = rail_slope * -0.07957746f;
                        if (rail_slope > 0.26179942f) {
                            g_hero.grind_pose = 0;
                        } else if ((rail_slope < 0.13962635f) && (g_hero.grind_pose == 0)) {
                            g_hero.grind_pose = -1;
                        }
                    } else {
                        slope_boost_target = -rail_slope * 0.38197184f;
                        if (rail_slope < -0.19198623f) {
                            g_hero.grind_pose = 1;
                        } else if ((rail_slope > -0.122173056f) && (g_hero.grind_pose == 1)) {
                            g_hero.grind_pose = -1;
                        }
                    }
                    if (g_hero.grind_slope_speed < slope_boost_target) {
                        ApproachValue((s32) &g_hero.grind_slope_speed, slope_boost_target, 0.0022222223f);
                    } else {
                        ApproachValue((s32) &g_hero.grind_slope_speed, slope_boost_target, 0.00055555557f);
                    }
                    if (g_hero.grind_slope_speed > 0.20000002f) {
                        g_hero.grind_slope_speed = 0.20000002f;
                    }
                    if (g_hero.grind_slope_speed < -0.041666668f) {
                        g_hero.grind_slope_speed = -0.041666668f;
                    }
                    rail_speed = g_hero.grind_base_speed + g_hero.grind_slope_speed;
                    g_hero.grind_speed = rail_speed;
                    if (rail_speed < 0.0f) {
                        g_hero.grind_speed = 0.0f;
                    }
                    rail_point = g_hero.rail_point;
                    FastVecSub((s32) g_hero.motion.velocity, (s32)((VecQuad*)v0), (s32) rail_point);
                    rail_rider_position = &g_hero.motion;
                    FastVecSub((s32) ((VecQuad*)v20), (s32) rail_point, (s32) rail_rider_position);
                    spring_offset = -FastVecLength((s32) ((VecQuad*)v20));
                    math_spring_float_to_goal((s32) &spring_offset, (s32) &g_hero.rail_pull_speed, 0.0f, 0.03f, 0.3f, 0.116666675f);
                    offset_length = FastVecLength((s32) ((VecQuad*)v20));
                    if (offset_length < g_hero.rail_pull_speed) {
                        g_hero.rail_pull_speed = offset_length;
                    }
                    spring_length = g_hero.rail_pull_speed;
                    if (spring_length < offset_length) {
                        vec_scale_to_length((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), spring_length);
                    }
                    FastVecAdd((s32) rail_rider_position, (s32) rail_rider_position, (s32) ((VecQuad*)v20));
                    rail_hero_z = g_hero.motion.pos[2];
                    rail_floor_z = g_hero.rail_point[2];
                    if (rail_hero_z < rail_floor_z) {
                        if (g_hero.ground_distance < 1.0f) {
                            if (rail_hero_z < rail_floor_z) {
                                g_hero.motion.pos[2] = rail_floor_z;
                            }
                        }
                    }
                }
                if (g_hero.state.current == HERO_STATE_GRIND_ATTACK) {
                    if (g_hero.state_timer < 0x14) {
                        swat_yaw = FastAddRotations(g_hero.rail_dir_yaw, math_random_signed_float_range(0.3490659f, 0.6108653f));
                        probe_point[0] = FastCos(swat_yaw);
                        probe_point[1] = FastSin(swat_yaw);
                        probe_point[2] = 0.0f;
                        make_hit_descriptor((s32) ((VecQuad*)v20), (s32) g_hero.moby, 0x10000, 1.0f, (s32) probe_point);
                        qcopy(ledge_edge, g_hero.motion.pos);
                        ledge_edge[2] += 0.6f;
                        coll_process_hit(1.0f, (s32) ((VecQuad*)ledge_edge), 0x10, (s32) g_hero.moby, (s32) ((VecQuad*)v20));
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
    case HERO_STATE_CLANK_LEDGE_HANG_ENTRY:                                      /* switch 1 */
    case HERO_STATE_CLANK_LEDGE_HANG:                                      /* switch 1 */
        FastVecSub((s32)g_hero.motion.move_dir, (s32)g_hero.ledge_hang_pos, (s32)g_hero.unk_550);
        g_hero.motion.move_yaw = fast_arc_tan(g_hero.motion.move_dir[0], g_hero.motion.move_dir[1]);
        hero_steer_heading(0, 0.02f, 0.2f, 0.078539826f);
        FastVecSub((s32)g_hero.motion.velocity, (s32)g_hero.unk_550, (s32)g_hero.motion.pos);
        vec_clamp_length((s32)g_hero.motion.velocity, 0.028333336f);
        ApproachValue((s32)&g_hero.ledge_smoothed_z, g_hero.motion.pos[2], 0.050000004f);
        break;
    case HERO_STATE_LEDGE_SHIMMY_POSITIVE_YAW:                                      /* switch 1 */
    case HERO_STATE_LEDGE_SHIMMY_NEGATIVE_YAW:                                      /* switch 1 */
        FastVecSub((s32)g_hero.motion.move_dir, (s32)g_hero.ledge_hang_pos, (s32)g_hero.unk_550);
        g_hero.motion.move_yaw = fast_arc_tan(g_hero.motion.move_dir[0], g_hero.motion.move_dir[1]);
        hero_steer_heading(0, 0.02f, 0.2f, 0.078539826f);
        FastVecSub((s32) ((VecQuad*)ledge_edge), (s32)g_hero.ledge_hang_pos, (s32)g_hero.unk_550);
        vec_clear_128((s32)g_hero.motion.velocity);
        if (g_hero.state.current == HERO_STATE_LEDGE_SHIMMY_POSITIVE_YAW) {
            FastVecCross((s32) v40, (s32)g_hero.gravity_dir, (s32) ((VecQuad*)ledge_edge));
        } else {
            FastVecCross((s32) v40, (s32) ((VecQuad*)ledge_edge), (s32)g_hero.gravity_dir);
        }
        vec_scale_to_length((s32) v40, (s32) v40, 0.2f);
        FastVecAdd((s32) probe_point, (s32)g_hero.motion.pos, (s32) v40);
        if ((hero_find_ledge_grab((s32)&g_hero.motion, (s32)g_hero.motion.rot, 0) != 0) && (hero_find_ledge_grab((s32) probe_point, (s32)g_hero.motion.rot, (s32)((VecQuad*)v0)) != 0)) {
            FastVecSub((s32)g_hero.motion.velocity, (s32)((VecQuad*)v0), (s32)g_hero.motion.pos);
            table_offset = FloatToInt(g_hero.anim_frame) * 4;
            table_base = (s32)g_hero_state_machine_bytes;
            vec_scale_to_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, *(f32*)(table_offset + table_base) * 0.5f);
        }
        break;
    case HERO_STATE_SLIP:                                      /* switch 1 */
        g_hero.motion.move_yaw = g_hero.downhill_yaw;
        g_hero.target_speed = 0.09166667f;
        ApproachHeroVelocity(0.0069444445f);
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.005f);
        break;
    case HERO_STATE_FALL:                                       /* switch 1 */
    case HERO_STATE_GRAPPLE_SWING_FALL:                                      /* switch 1 */
        if (g_hero.state.current == HERO_STATE_GRAPPLE_SWING_FALL) {
            tilt_target = 0.0f;
            if (g_hero.ground_distance > 4.0f) {
                tilt_target = 0.43633235f;
            }
            qcopy(v0, g_hero.motion.rot);
            math_approach_with_velocity((s32) &v0[1], tilt_target, (s32) &g_hero.motion.rot_spring_vel[1], 0.02f, 0.3f, 0.043633237f, 0);
            math_approach_with_velocity((s32)((VecQuad*)v0), 0.0f, (s32) g_hero.motion.rot_spring_vel, 0.02f, 0.3f, 0.043633237f, 0);
            hero_start_pose_offset(g_hero.motion.rot_spring_vel[0], g_hero.motion.rot_spring_vel[1], 0.0f);
            if (g_hero.ground_distance > 1.0f) {
                g_hero.state.step = 1;
            }
        }
        hero_update_target_speed();
        if (g_hero.move_lock_timer == 0) {
            hero_update_airborne_steering();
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
        drift_velocity = g_hero.motion.velocity;
        ApproachValue((s32) &g_hero.fatal_fall_roll_rate, g_hero.pivot_rot_x_target, 0.0024240687f);
        ApproachValue((s32) &g_hero.fixed_pivot_rot_y, g_hero.fatal_fall_tumble_target_y, 0.0024240687f);
        hero_start_pose_offset(g_hero.fatal_fall_roll_rate, g_hero.fixed_pivot_rot_y, 0.0f);
        func_L00_002EE4D8((s32) drift_velocity, (s32) drift_velocity, vec_length_xy((s32) drift_velocity) * 0.9f);
        hero_apply_mode_transform((s32) drift_velocity, (s32) drift_velocity, g_hero.fall_state_gravity);
        if (cam_get_view_space_height((s32) drift_velocity) < -0.8333334f) {
            cam_set_view_space_height((s32) drift_velocity, (s32) drift_velocity, -0.8333334f);
        }
        break;
    /* Hover with a gauge: holding the 0x40 button thrusts while the value at 0x5B0 drains. */
    case HERO_STATE_LEVITATOR:                                      /* switch 1 */
        snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        gauge_sweep = (f32) math_lerp_int(0x2D0, 0xB4, g_hero.levitator_power * 0.02f) * 0.00029088825f;
        gauge_popup_show(2, math_update_angle_and_blend((s32) ((char *)&g_hero + 0x5A0), 0x60FFFFFF, 0x40FFC0A0, gauge_sweep), 0, 1.0f - (g_hero.levitator_power * 0.02f));
        thrust_held = (s32) ((PadDwords *)&g_pad_state)->held_pressed.l & PAD_CROSS;
        if (g_hero.levitator_power == 0.0f) {
            thrust_held = 0;
        }
        if (thrust_held != 0) {
            ApproachValue((s32) &g_hero.levitator_power, 0.0f, 0.1f);
            thrust_velocity = g_hero.motion.velocity;
            cam_offset_point_in_view_space((s32) thrust_velocity, (s32) thrust_velocity, 0.025f);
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
        hover_vertical_speed = cam_get_view_space_height((s32)g_hero.motion.velocity);
        if ((g_hero.levitator_power > 25.0f) && (g_hero.levitator_low_frames < 0x5A) && (hover_vertical_speed < 0.0f) && (hover_height = g_hero.ground_distance, (hover_height < 1.2f))) {
            fall_damping = (hover_height - 0.25f) * 1.0526315f;
            g_hero.levitator_low_frames = (s16) ((u16) g_hero.levitator_low_frames + 1);
            if (fall_damping < 0.0f) {
                fall_damping = 0.0f;
            }
            cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, hover_vertical_speed * fall_damping);
            if (g_hero.ground_distance < 0.25f) {
                math_spring_float_to_goal((s32)&g_hero.motion.pos[2], (s32)&g_hero.levitator_power_vel, g_hero.ground_z + 0.25f, 0.027f, 0.3f, 0.083333336f);
            }
        } else if (hover_vertical_speed > 0.0f) {
            g_hero.levitator_low_frames = 0;
        }
        (*(f32*)&g_camera_l20_view_height) = cam_get_view_space_height((s32)g_hero.motion.velocity);
        hero_apply_mode_pose_offsets();
        hero_resolve_stick_direction(g_hero.stick_magnitude * 0.20000002f, 0);
        if (g_hero.stick_magnitude < 0.2f) {
            g_hero.motion.move_yaw = (f32) g_hero.motion.rot[2];
        }
        hero_steer_heading(0, 0.027f, 0.3f, g_hero.stick_magnitude * 0.087266475f);
        hover_accel = 0.0013888889f;
        if (g_hero.stick_magnitude < 0.2f) {
            hover_accel = 0.00055555557f;
        }
        ApproachHeroVelocity(hover_accel);
        break;
    case HERO_STATE_PACK_GLIDE:                                       /* switch 1 */
        if (hero_slot_item_id(3) == ITEM_HELI_PACK) {
            item_voice = g_hero.sound_slots[4];
            if (item_voice != -1) {
                item_voice_slot = VOICE_ROW(item_voice);
                if ((((s32)item_voice_slot->voice.moby) == g_hero.moby) && ((item_voice_slot->voice.state) != VOICE_FREE)) {
                    snd_stop_voice(item_voice);
                }
            }
            g_hero.sound_slots[4] = -1;
            snd_update_slot_object(3, (s32) g_hero.moby, 2);
        } else {
            jump_voice = g_hero.sound_slots[3];
            if (jump_voice != -1) {
                jump_voice_slot = VOICE_ROW(jump_voice);
                if ((((s32)jump_voice_slot->voice.moby) == g_hero.moby) && ((jump_voice_slot->voice.state) != VOICE_FREE)) {
                    snd_stop_voice(jump_voice);
                }
            }
            g_hero.sound_slots[3] = -1;
            snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        }
        glide_speed = 0.050000004f;
        if (g_hero.items[3].item_id == ITEM_THRUSTER_PACK) {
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
        glide_velocity = g_hero.motion.velocity;
        glide_vertical_speed = cam_get_view_space_height((s32) glide_velocity);
        hero_resolve_stick_direction(glide_speed, 0);
        hero_steer_heading(0, 0.025f, 0.3f, 0.20943955f);
        hero_approach_speed(0.004166667f, 0.0019444445f);
        hero_compute_push_direction(99999.0f);
        hero_apply_mode_pose_offsets();
        cam_project_vector_onto_view_plane((s32) glide_velocity, (s32) glide_velocity);
        math_spring_float_to_goal((s32) &glide_vertical_speed, (s32) ((char *)&g_hero + 0xA98), -glide_speed * sink_ratio, 0.025f, 0.3f, 0.28333336f);
        hero_apply_mode_transform((s32) glide_velocity, (s32) glide_velocity, -glide_vertical_speed);
        glide_z = g_hero.motion.pos[2];
        if (glide_z < g_hero.smoothed_ground_z) {
            ApproachValue((s32) &g_hero.smoothed_ground_z, glide_z, 0.06666667f);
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
        if (g_hero.state.current == HERO_STATE_WATER_JUMP) {
            if (g_hero.state_timer == 0x14) {
                part_emit_hero_dust_and_debris(3, 0x10, 1);
                if (g_ripple_surface != 0) {
                    RippleDisturb(g_ripple_surface, g_ripple_surface_data, 0, g_hero.motion.pos[0], g_hero.motion.pos[1], 0.4f, 0.35f);
                }
            }
            landing_anim_time = g_hero.anim_frame;
            if ((landing_anim_time >= 4.0f) && (landing_anim_time <= 7.0f)) {
                EmitHeroRandomizedMotionEffects(7, 0, 0);
            }
        }
        takeoff_time = g_hero.takeoff_frame;
        jump_time = g_hero.state_timer;
        if (jump_time == takeoff_time) {
            qcopy(g_hero.fall_look_point, g_hero.motion.pos);
        }
        if ((g_hero.frames_since_landing != 0) || ((jump_time < takeoff_time) && (jump_state = g_hero.state.current, (jump_state != HERO_STATE_HIGH_JUMP)) && (jump_state != HERO_STATE_PACK_LONG_JUMP) && (jump_state != HERO_STATE_JUMP_12) && (jump_state != HERO_STATE_WALL_JUMP) && (jump_state != HERO_STATE_LEDGE_JUMP) && (jump_state != HERO_STATE_JUMP_137) && (jump_state != HERO_STATE_CLANK_LEDGE_JUMP))) {
            if (g_hero.jump_from_ice != 0) {
                hero_steer_reference_point();
                if ((g_hero.state.current == HERO_STATE_PACK_JUMP) && (g_hero.state_timer < 0xA) && (g_hero.motion.forward_speed < 0.116666675f)) {
                    g_hero.motion.velocity[0] = (f32) (g_hero.motion.velocity[0] + (FastCos(g_hero.motion.rot[2]) * 0.011666667f));
                    g_hero.motion.velocity[1] = (f32) (g_hero.motion.velocity[1] + (FastSin(g_hero.motion.rot[2]) * 0.011666667f));
                    qcopy(g_hero.motion.resolved_velocity_xy, g_hero.motion.velocity);
                }
            } else {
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
                    flip_time = g_hero.state_timer;
                    if (flip_time < (g_hero.takeoff_frame + 4)) {
                        cam_offset_point_by_side_direction((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, (f32) flip_time * 0.0044444446f);
                    }
                }
                if (g_hero.state.current == HERO_STATE_PACK_JUMP) {
                    long_jump_time = g_hero.state_timer;
                    if (long_jump_time < 0x22) {
                        cam_offset_point_by_side_direction((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, (f32) long_jump_time * 0.014722222f);
                    }
                }
                if ((g_hero.state_timer < 0xA) && (g_hero.stick_magnitude > 0.2f)) {
                    qcopy(v0, g_hero.motion.pos);
                    cam_offset_point_in_view_space((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), 0.5f);
                    cam_offset_point_by_side_direction((s32) ((VecQuad*)v10), (s32)((VecQuad*)v0), 0.95f);
                    if (CollLine((s32)((VecQuad*)v0), (s32) ((VecQuad*)v10), 4, (s32) g_hero.moby, 0) != 0) {
                        g_hero.jump_blocked_ahead = 1;
                    }
                }
            }
        } else {
            hero_update_airborne_steering();
            if (g_hero.state.current == HERO_STATE_WATER_JUMP) {
                jump_velocity = g_hero.motion.velocity;
                jump_flat_speed = vec_length_xy((s32) jump_velocity);
                if (jump_flat_speed > 0.06166667f) {
                    jump_flat_speed = 0.06166667f;
                }
                vec_set_length_xy((s32) jump_velocity, (s32) jump_velocity, jump_flat_speed);
            }
        }
        ground_z = g_hero.ground_z;
        tracked_z = g_hero.smoothed_ground_z;
        if (tracked_z < ground_z) {
            raised_z = tracked_z + 0.10000001f;
            g_hero.smoothed_ground_z = raised_z;
            if (ground_z < raised_z) {
                g_hero.smoothed_ground_z = ground_z;
            }
        }
        hero_z = g_hero.motion.pos[2];
        if (hero_z < g_hero.smoothed_ground_z) {
            g_hero.smoothed_ground_z = hero_z;
        }
        if ((g_hero.takeoff_frame < g_hero.state_timer) && (cam_get_view_space_height((s32) g_hero.motion.velocity) < 0.001f) && ((g_hero.velocity_keys_active == 0) || (g_hero.state_timer > g_hero.velocity_keys_end_frame)) && ((g_hero.state.current != HERO_STATE_DOUBLE_JUMP) || (g_hero.state_timer >= 0x12))) {
            landing_value = g_hero.fall_gravity;
            g_hero.past_jump_apex = 1U;
            if (landing_value != 0.0f) {
                g_hero.jump_gravity = landing_value;
            }
        }
        if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            hero_apply_mode_pose_offsets();
        }
        if (g_hero.vehicle_mode == HERO_AS_CLANK) {
            UpdateHeroMotionResponseParameters();
        }
        final_state = g_hero.state.current;
        if ((final_state == HERO_STATE_PACK_LONG_JUMP) || (final_state == HERO_STATE_THRUSTER_JUMP)) {
            moby_update_transform_history_followers((s32) ((char *)&g_hero + 0x18E0), (g_hero.state_timer < 0xD) ? 0 : 2);
        }
        if (g_hero.state.current == HERO_STATE_BOUNCE_JUMP) {
            moby_update_transform_history_followers((s32) ((char *)&g_hero + 0x18E0), (g_hero.state_timer < 0xE) ? 0 : 2);
        }
        if (g_hero.state.current == HERO_STATE_PACK_LONG_JUMP) {
            if (g_hero.state_timer >= 9) {
                if (g_hero.anim_frame < 28.0f) {
                    hero_build_relative_point((s32)((VecQuad*)v0), 1, 0.8f, 0.0f, 0.3f);
                    swipe_hit_count = coll_process_hit(0.9f, (s32)((VecQuad*)v0), 0, (s32) g_hero.moby, 0);
                    if (swipe_hit_count != 0) {
                        FastVecScale((s32) ((VecQuad*)v10), (s32) g_hero.motion.displacement, 7.0f);
                        for (j = 0; j < swipe_hit_count; j++) {
                            if (moby_is_in_special_class_range(((s32 *)g_special_moby_table)[j]) != 0) {
                                moby_queue_hit(((s32 *)g_special_moby_table)[j], (s32) g_hero.moby, 0x10000, (s32) &g_hero.motion, (s32) ((VecQuad*)v10), 1.0f);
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
    /* A decaying slide: keeps the current flat velocity and reduces it by friction. */
    case HERO_STATE_HURT:                                      /* switch 1 */
        slide_speed = cam_get_view_space_vector_length((s32)g_hero.motion.velocity);
        slide_friction = 0.0011111111f;
        if ((g_hero.air_frames == 0) && (g_hero.state_timer >= 0xB)) {
            slide_friction = 0.0027777778f;
        }
        slide_speed = slide_speed - slide_friction;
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
        FastVecSub((s32)((VecQuad*)v0), (s32)g_hero.target_pose, (s32)g_hero.motion.pos);
        g_hero.motion.move_yaw = fast_arc_tan(v0[0], v0[1]);
        goal_distance = vec_length_xy((s32)((VecQuad*)v0));
        if (goal_distance > 0.2f) {
            hero = &g_hero;
            hero->stick_magnitude = 1.0f;
            g_hero.motion.move_yaw = fast_arc_tan(v0[0], v0[1]);
            g_hero.target_speed = goal_distance;
            if (goal_distance < g_hero_l20_speed_params[0][2]) {
                g_hero.target_speed = g_hero_l20_speed_params[0][1] * 0.016666668f;
            } else {
                g_hero.target_speed = g_hero_l20_speed_params[1][1] * 0.016666668f;
            }
            if (g_hero.vehicle_mode == HERO_AS_CLANK) {
                g_hero.target_speed = 0.015000001f;
            }
        } else {
            g_hero.stick_magnitude = 1.0f;
            g_hero.motion.move_yaw = (f32) g_hero.target_pose[3];
            g_hero.target_speed = 0.0f;
        }
        accel_factor = 1.0f;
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
        hero_approach_speed(accel_factor * 0.005f, 0.0055555557f);
        hero_compute_push_direction(99999.0f);
        if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            hero_slide_along_wall(1);
        }
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.displacement, 0.0069444445f);
            hero_cancel_velocity_into_wall();
            break;
        }
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.015000001f);
        break;
    case HERO_STATE_BRAKE_AT_TARGET_POSITION:                                      /* switch 1 */
        FastVecSub((s32)((VecQuad*)v0), (s32)g_hero.target_pose, (s32)g_hero.motion.pos);
        if (FastVecDot((s32)((VecQuad*)v0), (s32)g_hero.motion.momentum) < 0.0f) {
            vec_clear_128((s32)g_hero.motion.momentum);
        }
        vec_clear_128((s32)g_hero.motion.velocity);
        hero_shrink_vector_by_amount(0.0075000003f);
        hero_slide_along_wall(0);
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
    case HERO_STATE_CLANK_BURN_DEATH:                                      /* switch 1 */
        vec_clear_128((s32)g_hero.motion.velocity);
        (*(f32*)((s8 *)((g_hero.motion.velocity)) + 8)) = -0.0058333334f;
        break;
    case HERO_STATE_CLANK_IDLE:                                      /* switch 1 */
    case HERO_STATE_CLANK_DYING:                                      /* switch 1 */
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        hero_resolve_stick_direction(1.0f, 0);
        g_hero.target_speed = 0.0f;
        hero_approach_speed(0.0f, 0.0035f);
        vec_clear_128((s32)g_hero.motion.velocity);
        hero_slide_along_wall(0);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) (g_hero.motion.velocity), (s32) g_hero.motion.resolved_velocity_z, 0.0069444445f);
            hero_cancel_velocity_into_wall();
            break;
        }
        hero_apply_mode_transform((s32) (g_hero.motion.velocity), (s32) (g_hero.motion.velocity), 0.015000001f);
        break;
    case HERO_STATE_CLANK_ATTACK:                                      /* switch 1 */
        g_hero.target_speed = 0.0f;
        attack_record = (s32) &g_hero_l20_action_table[g_hero.attack_record];
        attack_record_type = (*(s32*)((s8 *)(attack_record) + 4));
        switch (attack_record_type) {
        case 0:
            if (g_hero.anim_frame < 5.5f) {
                g_hero.target_speed = 0.058333337f;
            }
            break;
        case 1:
            if (g_hero.anim_frame < 5.5f) {
                g_hero.target_speed = 0.058333337f;
            }
            break;
        }
        if (g_hero.anim_changing == 0) {
            attack_anim_frame = g_hero.anim_frame;
            if ((f32) (*(s32*)((s8 *)(attack_record) + 0x1C)) <= attack_anim_frame) {
                if (attack_anim_frame <= (f32) (*(s32*)((s8 *)(attack_record) + 0x20))) {
                    joint_index = (((*(s32*)((s8 *)(attack_record) + 4)) ^ 1) == 0) ? 0 : 2;
                    moby_transform_joint_to_world((s32) g_hero.moby, joint_index, (s32) ((VecQuad*)v10));
                    moby_transform_joint_to_world((s32) g_hero.moby, joint_index | 1, (s32) ((VecQuad*)v20));
                    FastVecAdd((s32)((VecQuad*)v0), (s32) ((VecQuad*)v10), (s32) ((VecQuad*)v20));
                    FastVecScale((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), 0.5f);
                    coll_sweep_from_object((s32) g_hero.moby, (s32)((VecQuad*)v0), 0x10000, 0.25f, 1.0f, 1.0f, 0, 1, 0);
                }
            }
        }
        ApproachValue((s32)&g_hero.anim_speed, 1.0f, 0.2f);
        if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
            g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
            hero_steer_heading(0, 0.05f, 0.2f, 0.2821616f);
        } else {
            hero_l00_select_aim_target(5.0f, 0.78539824f, 0.78539824f);
        }
        hero_approach_speed(0.010277778f, 0.007777778f);
        if (g_hero.heading_locked != 0) {
            if (g_hero.gravity_mode == HERO_GRAVITY_TOWARD_REFERENCE_POINT) {
                hero_set_push_direction((s32) g_hero.melee_target_dir);
            } else {
                hero_compute_push_direction(g_hero.attack_target_yaw);
            }
        } else {
            hero_compute_push_direction(99999.0f);
        }
        if (g_hero.air_frames != 0) {
            g_hero.motion.velocity[2] = (f32) (g_hero.motion.displacement[2] - 0.0069444445f);
            hero_cancel_velocity_into_wall();
        } else {
            g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - 0.015000001f);
        }
        hero_try_surface_push_response(0.7f, 0.0f, 0.3f);
        break;
    case HERO_STATE_CLANK_GLIDE:                                      /* switch 1 */
        hero_resolve_stick_direction(0.033333335f, 0);
        hero_steer_heading(0, 0.04f, 0.2f, 0.14544412f);
        hero_approach_speed(0.004166667f, 0.0019444445f);
        hero_compute_push_direction(99999.0f);
        cam_project_vector_onto_view_plane((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity);
        hero_apply_mode_transform((s32) (g_hero.motion.velocity), (s32) (g_hero.motion.velocity), 0.024000002f);
        break;
    case HERO_STATE_CLANK_SLIP:                                      /* switch 1 */
        g_hero.motion.move_yaw = (f32) g_hero.downhill_yaw;
        g_hero.target_speed = 0.09166667f;
        ApproachHeroVelocity(0.0069444445f);
        transform_rate = 0.005f;
        transform_target = g_hero.motion.resolved_velocity_z;
        hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32) transform_target, transform_rate);
        break;
    case HERO_STATE_CLANK_FALL:                                      /* switch 1 */
        hero_resolve_stick_direction(0.050000004f, 0);
        if (g_hero.move_lock_timer == 0) {
            hero_update_airborne_steering();
        }
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0033333334f);
        if (g_hero.motion.velocity[2] < -0.16666667f) {
            g_hero.motion.velocity[2] = -0.16666667f;
        }
        break;
    case 0x44:                                      /* switch 1 */
        if (g_hero.motion.velocity[2] > 0.0f) {
            hero_start_pose_offset(0.0f, 0.20943955f, 0.0f);
        }
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0055555557f);
        break;
    case HERO_STATE_CLANK_RUN:                                      /* switch 1 */
    case 0x4C:                                      /* switch 1 */
        hero_resolve_stick_direction(0.050000004f, 0);
        run_turn_limit = 0.16580631f;
        run_turn_rate = 0.033f;
        if (g_hero.run_quick_turn != 0) {
            run_turn_limit = 0.19489513f;
            run_turn_rate = 0.037f;
        }
        hero_steer_heading(0, run_turn_rate, 0.15f, run_turn_limit);
        hero_approach_speed(0.005f, 0.0055555557f);
        if (g_hero.motion.flat_speed < 0.011666667f) {
            g_hero.run_turning = 1U;
            if ((math_fabs(g_hero.motion.yaw_error) > 1.7453294f) && (g_hero.stick_magnitude > 0.8f)) {
                g_hero.run_quick_turn = 1U;
            }
        }
        run_stick_yaw = ReadPadFloatHistory(0);
        if ((FastDiffRots(run_stick_yaw, ReadPadFloatHistory(2)) > 2.617994f) && (math_fabs(g_hero.motion.yaw_error) > 1.2217306f) && (g_hero.stick_magnitude > 0.8f)) {
            g_hero.run_quick_turn = 1U;
            g_hero.run_turning = 1U;
        }
        if (math_fabs(g_hero.motion.yaw_error) < 0.087266475f) {
            g_hero.run_turning = 0U;
        }
        if (g_hero.run_quick_turn != 0) {
            if (math_fabs(g_hero.motion.yaw_error) < 0.06981318f) {
                g_hero.run_quick_turn = 0U;
            }
            if (g_hero.run_quick_turn != 0) {
                run_skid_speed_cap = 0.050000004f - (math_fabs(g_hero.motion.yaw_error) * 0.02122066f);
                if (run_skid_speed_cap < 0.0f) {
                    run_skid_speed_cap = 0.0f;
                }
                if (run_skid_speed_cap < g_hero.target_speed) {
                    g_hero.target_speed = run_skid_speed_cap;
                }
            }
        }
        if (g_hero.run_turning != 0) {
            hero_compute_push_direction(g_hero.motion.move_yaw);
        } else {
            hero_compute_push_direction(99999.0f);
        }
        hero_slide_along_wall(1);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.0069444445f);
            hero_cancel_velocity_into_wall();
        } else {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.015000001f);
        }
        break;
    case HERO_STATE_CLANK_HURT:                                      /* switch 1 */
        brake_speed = vec_length_xy((s32)g_hero.motion.velocity);
        if (g_hero.air_frames != 0) {
            brake_speed = brake_speed * 0.99f;
        } else {
            brake_speed = brake_speed * 0.92f;
        }
        func_L00_002EE4D8((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, brake_speed);
        hero_brake = ((void*)((char *)&g_hero + 0xF0)) - 0xF0;
        (*(s32*)((s8 *)(hero_brake) + 0xF8)) = 0;
        if ((*(s16*)((s8 *)(hero_brake) + 0x34E)) != 0) {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)((char *)&g_hero + 0xF0) + 0x30, 0.0061111115f);
        } else {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.004f);
        }
        break;
    case HERO_STATE_CLANK_LEDGE_SHIMMY_YAW_PLUS_90:                                      /* switch 1 */
    case HERO_STATE_CLANK_LEDGE_SHIMMY_YAW_MINUS_90:                                      /* switch 1 */
        g_hero.anim_speed = 1.3f;
        FastVecSub((s32)g_hero.motion.move_dir, (s32)g_hero.ledge_hang_pos, (s32)g_hero.unk_550);
        g_hero.motion.move_yaw = fast_arc_tan(g_hero.motion.move_dir[0], g_hero.motion.move_dir[1]);
        hero_steer_heading(0, 0.02f, 0.2f, 0.078539826f);
        FastVecSub((s32) ((VecQuad*)ledge_edge), (s32)g_hero.ledge_hang_pos, (s32)g_hero.unk_550);
        vec_clear_128((s32) g_hero.motion.velocity);
        if (g_hero.state.current == HERO_STATE_CLANK_LEDGE_SHIMMY_YAW_PLUS_90) {
            FastVecCross((s32) v40, (s32) g_hero.gravity_dir, (s32) ((VecQuad*)ledge_edge));
        } else {
            FastVecCross((s32) v40, (s32) ((VecQuad*)ledge_edge), (s32) g_hero.gravity_dir);
        }
        vec_scale_to_length((s32) v40, (s32) v40, 0.2f);
        FastVecAdd((s32) probe_point, (s32)g_hero.motion.pos, (s32) v40);
        if ((hero_find_ledge_grab((s32)&g_hero.motion, (s32)g_hero.motion.rot, 0) != 0) && (hero_find_ledge_grab((s32) probe_point, (s32)g_hero.motion.rot, (s32)((VecQuad*)v0)) != 0)) {
            FastVecSub((s32)g_hero.motion.velocity, (s32)((VecQuad*)v0), (s32)g_hero.motion.pos);
            vec_scale_to_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, g_hero_l20_speed_scale_table[FloatToInt(g_hero.anim_frame)] * 0.5f);
            break;
        }
        break;
    case 0x8D:                                      /* switch 1 */
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        if (((*(s32*)&g_hero_hazard_flag) == 0) && (g_hero.state.current != HERO_STATE_STAND_STILL)) {
            shot_velocity = g_hero.motion.velocity;
            hero_update_held_grab();
            hero_resolve_stick_direction(1.0f, 0);
            g_hero.target_speed = 0.0f;
            hero_approach_speed(0.0f, 0.0035f);
            vec_clear_128((s32) shot_velocity);
            hero_slide_along_wall(0);
            if (g_hero.air_frames != 0) {
                hero_apply_mode_transform((s32) shot_velocity, (s32) g_hero.motion.resolved_velocity_z, 0.0069444445f);
                hero_cancel_velocity_into_wall();
                break;
            }
            hero_apply_mode_transform((s32) shot_velocity, (s32) shot_velocity, 0.015000001f);
            break;
        }
        break;
    case HERO_STATE_DEATH_145:                                      /* switch 1 */
        if (g_hero.move_lock_timer < 0xA) {
            if (g_hero_hazard_flag == 0) {
                if (g_hero.state.current != HERO_STATE_STAND_STILL) {
                    g_hero.move_lock_timer = 0x28;
                    g_hero.state.control_mode = HERO_MODE_IDLE;
                    g_hero.camera_id = HERO_CAMERA_FOLLOW;
                    hero_exit_vehicle_mode(0);
                    FadeToBlack(0x10);
                    g_hero.fall_fade_pending = 1;
                }
            }
        }
        break;
    case HERO_STATE_ATTACK_147:                                      /* switch 1 */
        if (((*(s32*)&g_hero_hazard_flag) == 0) && (g_hero.state.current != HERO_STATE_STAND_STILL)) {
            g_hero.target_speed = 0.0f;
            hero_approach_speed(0.010277778f, 0.007777778f);
            hero_compute_push_direction(99999.0f);
            if (g_hero.air_frames != 0) {
                g_hero.motion.velocity[2] = (f32) (g_hero.motion.displacement[2] - 0.0069444445f);
                hero_cancel_velocity_into_wall();
            } else {
                g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - 0.015000001f);
            }
            hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
            if (shooter_update_ranged_attack((s32) hero_moby) != 0) {
                hero_l20_set_move_state(0x8D, 1);
            }
        }
        break;
    case 0x94:                                      /* switch 1 */
        if (((*(s32*)&g_hero_hazard_flag) == 0) && (g_hero.state.current != HERO_STATE_STAND_STILL)) {
            g_hero.motion.move_yaw = g_hero.downhill_yaw;
            g_hero.target_speed = 0.09166667f;
            ApproachHeroVelocity(0.0069444445f);
                    hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.005f);
            break;
        }
        break;
    case 0x8F:                                      /* switch 1 */
        if (((*(s32*)&g_hero_hazard_flag) == 0) && (g_hero.state.current != HERO_STATE_STAND_STILL)) {
            hero_update_held_grab();
            hero_resolve_stick_direction(0.09583334f, 0);
            if (g_hero.move_lock_timer == 0) {
                hero_update_airborne_steering();
            }
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0033333334f);
            if (g_hero.motion.velocity[2] < -0.16666667f) {
                g_hero.motion.velocity[2] = -0.16666667f;
            }
        }
        break;
    case 0x8E:                                      /* switch 1 */
        if (((*(s32*)&g_hero_hazard_flag) == 0) && (g_hero.state.current != HERO_STATE_STAND_STILL)) {
            hero_resolve_stick_direction(0.09583334f, 0);
            hero_update_held_grab();
            if (g_hero.locked_on != 0) {
                hero_update_turn_from_anim();
            } else {
                g_hero.lock_yaw = (f32) g_hero.motion.rot[2];
                qcopy(g_hero.items[6].lock_dir, g_hero.rot_matrix);
                shot_turn_limit = 0.10762865f;
                shot_turn_rate = 0.033f;
                if (g_hero.run_quick_turn != 0) {
                    shot_turn_limit = 0.13671748f;
                    shot_turn_rate = 0.037f;
                }
                hero_steer_heading(0, shot_turn_rate, 0.15f, shot_turn_limit);
            }
            hero_approach_speed(0.005f, 0.0055555557f);
            if (g_hero.motion.flat_speed < 0.011666667f) {
                g_hero.run_turning = 1U;
                if ((math_fabs(g_hero.motion.yaw_error) > 1.7453294f) && (g_hero.stick_magnitude > 0.8f)) {
                    g_hero.run_quick_turn = 1U;
                }
            }
            shot_stick_yaw = ReadPadFloatHistory(0);
            if ((FastDiffRots(shot_stick_yaw, ReadPadFloatHistory(2)) > 2.617994f) && (math_fabs(g_hero.motion.yaw_error) > 1.2217306f) && (g_hero.stick_magnitude > 0.8f)) {
                g_hero.run_quick_turn = 1U;
                g_hero.run_turning = 1U;
            }
            if (math_fabs(g_hero.motion.yaw_error) < 0.087266475f) {
                g_hero.run_turning = 0U;
            }
            if (g_hero.run_quick_turn != 0) {
                if (math_fabs(g_hero.motion.yaw_error) < 0.06981318f) {
                    g_hero.run_quick_turn = 0U;
                }
                if (g_hero.run_quick_turn != 0) {
                    shot_skid_speed_cap = 0.09583334f - (math_fabs(g_hero.motion.yaw_error) * 0.02122066f);
                    if (shot_skid_speed_cap < 0.0f) {
                        shot_skid_speed_cap = 0.0f;
                    }
                    if (shot_skid_speed_cap < g_hero.target_speed) {
                        g_hero.target_speed = shot_skid_speed_cap;
                    }
                }
            }
            if (g_hero.locked_on != 0) {
                hero_set_push_direction((s32) g_hero.items[6].lock_dir);
            } else {
                hero_set_push_direction((s32) g_hero.motion.move_dir);
            }
            hero_slide_along_wall(1);
            if (g_hero.air_frames != 0) {
                hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.0069444445f);
                hero_cancel_velocity_into_wall();
                break;
            }
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.015000001f);
            break;
        }
        break;
    case 0x90:                                      /* switch 1 */
        if ((g_hero_hazard_flag == 0) && (g_hero.state.current != HERO_STATE_STAND_STILL)) {
            shot_brake_speed = vec_length_xy((s32)g_hero.motion.velocity);
            if (g_hero.air_frames != 0) {
                shot_brake_speed = shot_brake_speed * 0.99f;
            } else {
                shot_brake_speed = shot_brake_speed * 0.92f;
            }
            func_L00_002EE4D8((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, shot_brake_speed);
            hero_shot_brake = ((void*)((char *)&g_hero + 0xF0)) - 0xF0;
            (*(s32*)((s8 *)(hero_shot_brake) + 0xF8)) = 0;
            if ((*(s16*)((s8 *)(hero_shot_brake) + 0x34E)) != 0) {
                hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)((char *)&g_hero + 0xF0) + 0x30, 0.0061111115f);
            } else {
                hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.004f);
            }
        }
        break;
    case HERO_STATE_CRANK:                                      /* switch 1 */
        if ((*(u8*)((s8 *)((char *)g_hero.moby) + 0x43)) == 0x44) {
            hero_steer_heading(0, 0.137f, 0.25f, 0.20362177f);
        } else {
            hero_steer_heading(0, 1.0f, 0.1f, 0.40724355f);
        }
        break;
    case 0x60:                                      /* switch 1 */
    case HERO_STATE_CUTSCENE:                                      /* switch 1 */
        vec_clear_128((s32)g_hero.motion.velocity);
        break;
    }
    if (entry_substate != g_hero.state.step) {
        g_hero.step_frames = 0;
    }
    if (entry_anim != (hero_moby->next_seq)) {
        g_hero.anim_seq_frames = 0;
    }
}

