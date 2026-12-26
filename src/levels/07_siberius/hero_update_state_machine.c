#include "names.h"
/* func_L07_002B8618 (Siberius): the hero state handler, a 147-way switch on the state at
   0x2294 (19632 bytes, level 7 only).  One function: one prologue, one return.  It is
   func_L16_002B9FF0 (Snivelak) without the states 0x27-0x2A, 0x3E and 0x79, with the bodies
   for 0x30, 0x37 and 0x7C taken from func_L20_002CD928.  Ported by renaming the per-level
   symbols and pruning.

   Flags (config/cflags.txt) are those of func_L20_002CD928, which state 0x7C needs: -g,
   -ffast-math, -frac2-zero-ti-por, -frac2-keep-block-order, -frac2-no-null-pointer-checks,
   -frac2-hazard-labels. */

#include "common.h"
#include "structs/voice.h"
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
extern f32 g_hero_l07_speed_thresholds[][4] MACRO_ADDR;
extern s32 g_hero_l07_lock_flag MACRO_ADDR;
extern u8 g_hero_state_bytes[];
extern s32 g_beam_uv_offsets MACRO_ADDR;
extern s32 g_level_unused_word_a MACRO_ADDR;
extern s32 g_level_unused_word_b MACRO_ADDR;
extern s32 g_level_unused_word_c MACRO_ADDR;
extern u8 g_hero_l07_state_block[];
extern u8 g_hero_state_block_b[];
extern u8 g_hero_l07_view_height[];
extern u8 g_hit_object_list[];
extern u8 g_hero_l07_tuning_params[];
extern u8 g_level_unused_bytes_a[];
extern u8 g_level_unused_bytes_b[];
extern Rec2C g_hero_state_info_table[];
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
/* Runs the hero's behaviour every frame for the current state, such as walking, jumping, swimming or falling. */
void hero_l07_update_state_machine(void) {
    f32 accel_scale;
    s32 lim67;
    s32 *cnt32;
    Hero *hero_ptr;
    f32 v0[4] __attribute__((aligned(16)));
    f32 v10[4] __attribute__((aligned(16)));
    f32 v20[4] __attribute__((aligned(16)));
    f32 v30[4] __attribute__((aligned(16)));
    f32 v40[4] __attribute__((aligned(16)));
    f32 v50[4] __attribute__((aligned(16)));
    f32 v60[8] __attribute__((aligned(16)));
    f32 local_frame[16] __attribute__((aligned(16)));
    f32 anchor_offset[4] __attribute__((aligned(16)));
    f32 side_offset[4] __attribute__((aligned(16)));
    f32 stick_turn;
    f32 k03;
    s32 next_anim;
    s32 next_anim_blend;
    f32 speed_accel;
    void *pending_impulse;
    void* target_s23;
    void* velocity_s74;
    f32 var_f12_16_u2;
    void* var_a1_5_u2;
    s32 var_a0_2_u2;
    void* var_s0_3_u2;
    s32 var_v0_8_u2;
    s32 var_v1_4_u2;
    void* var_a0_13_u2;
    s32 var_a0_2_u3;
    void* var_s0_3_u3;
    s32 hit_start_frame;
    s32 trail_switch_frame;
    s32 gravity_start_frame;
    s32 trail_mode;
    f32 k02;
    s32 cntA40;

    f32 spE0;
    f32 spE4;
    f32 solve_root;
    f32 solve_root_other;
    f32 swing_speed;
    f32 horizontal_speed;
    f32 vertical_speed_s14;
    s32 spFC;
    f32 sp100;
    s32 sp104;
    f32 sp108;
    f32 sp10C;
    f32 vertical_speed_s8;
    s32 prev_substate;
    s32 prev_anim;
    s32 sp11C;
    f32 turn_anim_rate;
    f32 side_angle;
    f32 side_offset_y;
    f32 swing_speed_2d;
    f32 swing_push_y;
    f32 target_distance_s14;
    f32 swing_point_y;
    f32 temp_f0_16;
    f32 swing_point_y_2;
    f32 temp_f0_18;
    f32 swing_point_y_3;
    f32 half_lean;
    f32 temp_f0_21;
    f32 fall_speed;
    f32 temp_f0_23;
    f32 temp_f0_24;
    f32 temp_f0_25;
    f32 temp_f0_26;
    f32 temp_f0_27;
    f32 temp_f0_28;
    f32 raised_floor_z;
    f32 temp_f0_2;
    f32 flat_distance;
    f32 temp_f0_3;
    f32 target_distance_s24;
    f32 offset_y_s24;
    f32 frames_left;
    f32 roll_target;
    f32 push_y;
    f32 speed_now;
    f32 max_speed;
    f32 temp_f12_2;
    f32 temp_f12_3;
    f32 vertical_speed_hover;
    f32 hero_height;
    f32 temp_f12_6;
    f32 temp_f12_7;
    f32 temp_f1;
    f32 temp_f1_10;
    f32 temp_f1_11;
    f32 sink_factor_override;
    f32 temp_f1_13;
    f32 ground_z;
    f32 hero_z;
    f32 temp_f1_16;
    f32 temp_f1_17;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 ground_height_s14;
    f32 anim_frame_s13;
    f32 turn_amount_s13;
    f32 speed_with_impulse;
    f32 temp_f20;
    f32 temp_f20_10;
    f32 prev_yaw;
    f32 glide_lean;
    f32 temp_f20_13;
    f32 temp_f20_14;
    f32 temp_f20_15;
    f32 saved_stick_speed;
    f32 temp_f20_17;
    f32 temp_f20_18;
    f32 temp_f20_19;
    f32 temp_f20_2;
    f32 drag_amount;
    f32 prev_rope_length;
    f32 rope_length_change;
    f32 swing_period_frames;
    f32 temp_f20_7;
    f32 reach_error;
    f32 stick_angle;
    f32 temp_f21;
    f32 temp_f21_2;
    f32 temp_f21_3;
    f32 temp_f22;
    f32 swing_yaw;
    f32 temp_f22_3;
    f32 prev_vertical_speed;
    f32 temp_f2;
    f32 stick_turn_amount;
    f32 turn_amount;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 ground_height_hover;
    f32 floor_z;
    f32 temp_f3;
    f32 var_f0;
    f32 hover_damping;
    f32 var_f0_11;
    f32 decel_s16;
    f32 var_f0_13;
    f32 var_f0_14;
    f32 var_f0_15;
    f32 var_f0_2;
    f32 turn_needed_other_way;
    f32 attack_reach;
    f32 turn_needed_s13;
    f32 var_f0_6;
    f32 var_f0_7;
    f32 var_f0_8;
    f32 var_f0_9;
    f32 ramp_scale;
    f32 var_f12_10;
    f32 var_f12_11;
    f32 target_gap;
    f32 var_f12_14;
    f32 lunge_scale;
    f32 var_f12_16;
    f32 var_f12_17;
    f32 pose_pitch_target;
    f32 hover_accel;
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
    f32 frames_to_stop;
    f32 skid_scale;
    f32 turn_slowdown;
    f32 var_f1_4;
    f32 var_f1_5;
    f32 decel;
    f32 var_f20_10;
    f32 var_f20_11;
    f32 var_f20_12;
    f32 speed_s16;
    f32 target_yaw;
    f32 anchor_yaw;
    f32 push_strength;
    f32 max_fall_speed;
    f32 turn_needed;
    f32 accel_factor;
    f32 decel_rate;
    f32 var_f20_9;
    f32 rise_speed;
    f32 var_f21_2;
    f32 reach_window;
    f32 turn_rate;
    f32 var_f21_5;
    f32 yaw_change;
    f32 var_f21_7;
    f32 max_lunge_scale;
    f32 move_speed;
    f32 sink_factor;
    f32 var_f2;
    f32 max_turn_speed;
    f32 lean_amount;
    f32 var_f2_4;
    f32 var_f2_5;
    s16 takeoff_frame;
    s32 temp_v0_4;
    s16 pending_swing;
    s32 temp_v1_10;
    s32 temp_v1_9;
    s32 temp_a0_21;
    s32 turn_anim;
    s32 follower_moby;
    s32 temp_a0_7;
    s32 temp_a0_8;
    s32 temp_a0_9;
    s32 temp_a1_3;
    s32 attack_target_s14;
    s32 attack_target_s13;
    s32 temp_a1_7;
    s32 state_frames_jump;
    s32 temp_a2;
    s32 temp_a2_2;
    s32 voice_slot_weapon;
    s32 voice_slot_default;
    s32 temp_s0_5;
    s32 temp_s0_9;
    s32 temp_s7;
    s32 new_moby;
    s32 hit_count;
    s32 temp_v0_13;
    s32 temp_v0_14;
    s32 temp_v0_15;
    s32 temp_v0_16;
    s32 hit_count_s10;
    s32 temp_v0_2;
    s32 temp_v1_12;
    s32 temp_v1_14;
    s32 substate_s24;
    s32 state_frames_s14;
    s32 attack_kind;
    s32 attack_kind_2;
    s32 state_frames_s1f;
    s32 temp_v1_23;
    s32 state_frames_air_s1f;
    s32 map_index;
    s32 state_frames_s9;
    s32 state_frames_sa;
    s32 moby_flags_s7c;
    s32 temp_v1_5;
    s32 moby_fade_s7c;
    s32 temp_v1_7;
    s32 temp_v1_8;
    s32 var_a0;
    s32 var_a0_10;
    s32 var_a0_11;
    s32 boost_held;
    s32 velocity_stop;
    s32 var_a0_4;
    s32 var_a0_5;
    s32 skip_aim;
    s32 should_aim;
    s32 var_a1_2;
    s32 var_a2;
    s32 hit_index;
    s32 hit_index_s10;
    s32 var_s1;
    s32 force_lunge;
    s32 turn_other_way;
    s32 below_anchor;
    s32 var_v0;
    s32 var_v0_2;
    s32 swinging_forward;
    s32 var_v0_5;
    s32 map_index_now;
    s32 var_v0_7;
    s32 speed_table_offset;
    s32 var_v1;
    s32 var_v1_2;
    s32 should_aim_s13;
    s32 speed_table;
    s32* var_s1_4;
    s32* var_s1_6;
    u16 temp_v0_3;
    u16 temp_v1_11;
    u16 temp_v1_2;
    u32 temp_a0;
    u32 state_idle;
    u32 temp_v1_13;
    u32 temp_v1_27;
    u32 temp_v1_28;
    u32 temp_v1_29;
    u32 temp_v1_30;
    u32 temp_v1_31;
    u32 jump_state;
    u32 jump_state_2;
    u32 state_stop;
    u32 var_a1_3;
    u8 temp_a0_14;
    u8 moby_anim_s4;
    u8 temp_v1_25;
    u8 var_a0_6;
    void* velocity_push;
    void* temp_a0_11;
    void* velocity_s13;
    void* temp_a0_13;
    void* velocity_boost;
    VoicePoolRow *voice_record_weapon;
    VoicePoolRow *voice_record_default;
    Moby *moby_stop;
    void* temp_a0_6;
    void* moby_s7c;
    void* carrier_moby;
    void* temp_a1_6;
    Moby *hero_moby;
    Hero *hero_s7c;
    f32 pitch_to_target;
    f32 gauge_angle;
    f32 min_swing_speed;
    void* heroA30;
    void* anchor_pvars_2;
    void* velocity_rise;
    void* aim_dir;
    void* history_record;
    void* temp_s0_6;
    void* velocity_s8;
    void* temp_s0_8;
    void* temp_s1;
    void* velocity_s2b;
    void* velocity_clamp;
    void* velocity_fall;
    void* position_s13;
    void* position_s1f;
    void* temp_s1_7;
    void* temp_s1_8;
    void* temp_s2;
    void* position_s2b;
    void* attack_entry;
    void* weapon_moby;
    void* temp_s2_5;
    void* temp_s4;
    void* velocity_swing;
    void* position_swing;
    Moby *moby_swing_back;
    void* target_s24;
    void* anchor_pvars;
    void* anchor_moby_2;
    Moby *moby_swing_fwd;
    Moby *moby_s2f;
    Moby *anchor_moby;
    void* temp_v1_32;
    void* temp_v1_37;
    void* temp_v1_38;
    void* temp_v1_39;
    void* var_a0_13;
    void* var_a0_7;
    void* var_a1_5;
    void* velocity_s16;
    void* velocity_s6;
    void* target_s8a;

    /* Remember the sub-state and animation on entry, so that their timers restart below if a
       state changes them. */
    prev_substate = g_hero.state.step;
    hero_moby = g_hero.moby;
    prev_anim = (s32) (hero_moby->next_seq);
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
        state_idle = g_hero.state.current;
        if ((state_idle == HERO_STATE_LOOK) || (state_idle == HERO_STATE_LOOK_WITH_WEAPON)) {
            if (g_hero.hide_hero != 0) {
                (*(VecQuad*)v0) = 0;
                v0[0] = 1.0f;
                matrix_mul_vec3((s32) g_hero.motion.move_dir, (s32)((VecQuad*)v0), (s32)&g_hero_state_block_b[0x218]);
                g_hero.motion.move_yaw = ((HeroView *)g_hero_state_block_b)->f[0];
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
            if ((g_hero.stick_magnitude > 0.2f) || (moby_anim_s4 = (*(u8*)((s8 *)((char *)g_hero.moby) + 0x43)), (moby_anim_s4 == 0xE)) || (moby_anim_s4 == 0xF)) {
                if (g_hero.state.current == HERO_STATE_CROUCH) {
                    hero_steer_heading(0, 0.002f, 0.07f, 0.1163553f);
                }
                if (math_fabs(g_hero.motion.yaw_rate) > 0.0058177654f) {
                    turn_anim = g_hero.motion.yaw_rate < 0.0f;
                    turn_anim += 0xE;
                    if ((*(u8*)((s8 *)((char *)g_hero.moby) + 0x43)) != turn_anim) {
                        set_hero_animation(turn_anim, 0, 5.0f);
                    }
                    turn_anim_rate = math_fabs(g_hero.motion.yaw_rate) * 18.093401f;
                    g_hero.anim_speed = turn_anim_rate;
                    if (turn_anim_rate < 0.55f) {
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
            state_stop = g_hero.state.current;
            g_hero.target_speed = 0.0f;
            if (state_stop == HERO_STATE_STOP) {
                ramp_scale = g_hero.motion.move_slope + 1.0f;
                if (ramp_scale > 1.0f) {
                    ramp_scale = 1.0f;
                }
                moby_stop = g_hero.moby;
                decel = ramp_scale * 0.0075000003f;
                g_hero.stop_decel = decel;
                if ((moby_stop->seq) == (moby_stop->next_seq)) {
                    frames_to_stop = g_hero.motion.flat_speed / decel;
                    if ((frames_to_stop > 5.0f) && ((f32) (moby_stop->next_frame) < 5.5f)) {
                        AdjustHeroAnimationSpeedForTargetFrame(13.0f, frames_to_stop, 0.5f, -1.0f);
                        if (g_hero.anim_speed > 1.1f) {
                            g_hero.anim_speed = 1.1f;
                        }
                    } else if ((f32) (*(u8*)((s8 *)((char *)g_hero.moby) + 0x41)) > 6.5f) {
                        g_hero.anim_speed = 1.0f;
                    }
                }
            } else if (state_stop == HERO_STATE_CROUCH) {
                decel = 0.0075000003f;
            } else {
                decel = 0.004916667f;
            }
            hero_approach_speed(0.0f, decel);
            vec_clear_128((s32)g_hero.motion.velocity);
            hero_shrink_vector_by_amount(decel);
            if ((g_hero.on_magnet_ground != 0) && (g_status_flag_b[3] != 0)) {
                velocity_stop = (s32)g_hero.motion.velocity;
                if (g_hero.ground_distance > 0.2f) {
                    hero_apply_mode_transform(velocity_stop, velocity_stop + 0x30, 0.0061111115f);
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
    case HERO_STATE_FREEZE_IN_WATER:                                      /* switch 1 */
        hero_s7c = &g_hero;
        if (*(s32 *)((char *)(u8 *)hero_s7c + 0x7A4) == 0) {
            new_moby = CreateMoby(0x52A);
            *(s32 *)((char *)(u8 *)hero_s7c + 0x7A4) = new_moby;
            if (*(s32 *)((char *)(u8 *)hero_s7c + 0x7A4) != 0) {
            qcopy((u8 *)new_moby + 0x10, hero_s7c->motion.pos);
            qcopy((u8 *)new_moby + 0xF0, hero_s7c->motion.rot);
            (*(s16*)((s8 *)(new_moby) + 0x32)) = 0x40;
            (*(s8*)((s8 *)(*(s32 *)((char *)(u8 *)hero_s7c + 0x7A4)) + 0x31)) = 1;
            (*(s8*)((s8 *)(*(s32 *)((char *)(u8 *)hero_s7c + 0x7A4)) + 0x30)) = 0;
            (*(u8*)((s8 *)(*(s32 *)((char *)(u8 *)hero_s7c + 0x7A4)) + 0x23)) = 0U;
            moby_flags_s7c = *(s32 *)((char *)(u8 *)hero_s7c + 0x7A4);
            (*(u16*)((s8 *)(moby_flags_s7c) + 0x34)) = (u16) ((*(u16*)((s8 *)(moby_flags_s7c) + 0x34)) | 0x800);
            func_002A0F48(*(s32 *)((char *)(u8 *)hero_s7c + 0x7A4));
            PlayMobySound(0, 0, *(s32 *)((char *)(u8 *)hero_s7c + 0x7A4));
            }
        }
        if (*(s32 *)((char *)(u8 *)hero_s7c + 0x7A4) != 0) {
        (*(u8*)((s8 *)(*(s32 *)((char *)(u8 *)hero_s7c + 0x7A4)) + 0x23)) += FloatToInt(5.0f);
        moby_fade_s7c = *(s32 *)((char *)(u8 *)hero_s7c + 0x7A4);
        if ((u8) (*(u8*)((s8 *)(moby_fade_s7c) + 0x23)) >= 0x81U) {
            (*(u8*)((s8 *)(moby_fade_s7c) + 0x23)) = 0x80U;
        }
        follower_moby = *(s32 *)((char *)(u8 *)hero_s7c + 0x7A4);
        moby_s7c = hero_s7c->moby;
        qcopy((u8 *)follower_moby + 0x10, (u8 *)moby_s7c + 0x10);
        qcopy((u8 *)follower_moby + 0xF0, (u8 *)moby_s7c + 0xF0);
        func_002A0F48(follower_moby);
        }
        g_hero.motion.velocity[2] = 0.0f;
        func_L00_002EE4D8((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, vec_length_xy((s32)g_hero.motion.velocity) * 0.92f);
        hero_update_height_offset();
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
            moby_s2f = g_hero.moby;
            if (((moby_s2f->anim_flags) & 2) && ((moby_s2f->seq) == 0x36)) {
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
        target_s8a = g_hero.pull_target;
        if (target_s8a != 0) {
            g_hero.motion.move_yaw = fast_arc_tan((*(f32*)((s8 *)(target_s8a) + 0x10)) - (hero_moby->position[0]), (*(f32*)((s8 *)(target_s8a) + 0x14)) - (hero_moby->position[1]));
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
        target_s23 = g_hero.grapple_target;
        if (target_s23 != 0) {
            g_hero.motion.move_yaw = fast_arc_tan((*(f32*)((s8 *)(target_s23) + 0x10)) - (hero_moby->position[0]), (*(f32*)((s8 *)(target_s23) + 0x14)) - (hero_moby->position[1]));
            hero_steer_heading(0, 0.02f, 0.15f, 0.10471977f);
        }
        break;
    case HERO_STATE_GRAPPLE_PULL:                                      /* switch 1 */
        qcopy(v0, g_hero.grapple_target->position);
        target_distance_s24 = fast_vec_dist((s32) g_hero.motion.pos, (s32)((VecQuad*)v0));
        g_hero.grapple_distance = target_distance_s24;
        g_hero.target_arrival_frames = 60.0f;
        if (g_hero.grapple_pull_speed > 0.0f) {
            g_hero.target_arrival_frames = (f32) (target_distance_s24 / g_hero.motion.full_speed);
        }
        substate_s24 = g_hero.state.step;
        if (substate_s24 == 0) {
            ApproachValue((s32) &g_hero.grapple_pull_speed, 0.45000002f, 0.022222223f);
            target_s24 = g_hero.grapple_target;
            target_yaw = fast_arc_tan((*(f32*)((s8 *)(target_s24) + 0x10)) - (hero_moby->position[0]), (*(f32*)((s8 *)(target_s24) + 0x14)) - (hero_moby->position[1]));
            if (g_hero.platform_moby != 0) {
                if (FastDiffRots(g_hero.motion.rot[2], target_yaw) > 1.5707964f) {
                    target_yaw = FastAddRotations(target_yaw, 3.1415927f);
                }
            }
            g_hero.motion.move_yaw = target_yaw;
            hero_steer_heading(0, 0.03f, 0.15f, 0.12217307f);
        } else if (substate_s24 == 1) {
            ApproachValue((s32) &g_hero.grapple_pull_speed, 0.0f, 0.011666667f);
        }
        if ((math_solve_quadratic((s32) &solve_root, (s32) &solve_root_other, -0.0058333334f, g_hero.grapple_pull_speed, 1.9f - g_hero.grapple_distance) > 0) && (solve_root > 0.0f)) {
            g_hero.target_arrival_frames = solve_root;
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
        offset_y_s24 = FastSin(FastAddRotations(g_hero.motion.rot[2], -1.5707965f)) * -0.57f;
        v20[2] = 0;
        v20[1] = offset_y_s24;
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
    case HERO_STATE_GRAPPLE_SWING:                                      /* switch 1 */
        if ((g_hero.anim_flags & 2) && ((hero_moby->next_seq) == 0x34)) {
            set_hero_animation(0x35, 0xA, 12.0f);
            g_hero.anim_speed = 0.3f;
        }
        anchor_moby = g_hero.swing_target_moby;
        prev_vertical_speed = g_hero.motion.velocity[2];
        if (anchor_moby != 0) {
            anchor_pvars = (anchor_moby->pvars);
            if ((anchor_pvars != 0) && ((*(s32*)((s8 *)(anchor_pvars) + 0x34)) != 0)) {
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
        vec_clear_128((s32) ((VecQuad*)v20));
        v20[2] = g_hero.motion.rot[2];
        euler_to_matrix((s32) ((VecQuad*)v40), (s32) ((VecQuad*)v20));
        matrix_from_basis_rows((s32) ((VecQuad*)local_frame), (s32) ((VecQuad*)v40));
        transform_vector((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), (s32) ((VecQuad*)local_frame));
        v10[0] = -fast_arc_tan(square_root((v0[0] * v0[0]) + (v0[2] * v0[2])), v0[1]);
        roll_target = fast_arc_tan(v0[2], v0[0]);
        v10[1] = roll_target;
        math_approach_with_velocity((s32) &g_hero.motion.rot[1], roll_target, (s32) &g_hero.motion.rot_spring_vel[1], 0.04f, 0.2f, 0.15998854f, 0);
        math_approach_with_velocity((s32) g_hero.motion.rot, v10[0], (s32) g_hero.motion.rot_spring_vel, 0.04f, 0.2f, 0.15998854f, 0);
        below_anchor = g_hero.motion.pos[2] < (*(f32*)((s8 *)((char *)g_hero.swing_target_moby) + 0x18));
        if (g_hero.swing_hooked != 0) {
            if ((below_anchor != 0) && (g_hero.state_timer >= 0x29) && (g_hero.stick_magnitude > 0.25f)) {
                hero_resolve_stick_direction(1.0f, 0);
                push_strength = g_hero.stick_magnitude * 0.0035f;
                if (push_strength > 0.083333336f) {
                    push_strength = 0.083333336f;
                }
                v30[0] = FastCos(g_hero.motion.move_yaw) * push_strength;
                push_y = FastSin(g_hero.motion.move_yaw) * push_strength;
                velocity_push = g_hero.motion.velocity;
                (*(s32*)&v30[2]) = 0;
                v30[1] = push_y;
                FastVecAdd((s32) velocity_push, (s32) velocity_push, (s32) ((VecQuad*)v30));
            }
            if (g_hero.swing_hooked != 0) {
                position_s2b = &g_hero.motion;
                if ((vec_distance_xy((s32) position_s2b, (s32) g_hero.swing_target_moby->position) < (g_hero.swing_rest_length * 1.57f)) || (g_hero.ground_distance > 1.5f)) {
                    velocity_s2b = g_hero.motion.velocity;
                    hero_apply_mode_transform((s32) velocity_s2b, (s32) g_hero.motion.displacement, 0.011111111f);
                    if ((g_hero.swing_entry_push != 0) && (cam_get_view_space_height((s32) velocity_s2b) > 0.0f)) {
                        FastVecSub((s32) ((VecQuad*)v30), (s32) position_s2b, (s32) g_hero.swing_target_moby->position);
                        hero_apply_mode_transform((s32) velocity_s2b, (s32) velocity_s2b, 0.015833333f);
                    }
                }
                drag_amount = FastVecLength((s32)g_hero.motion.velocity) * 0.00025f;
                FastVecScale((s32) ((VecQuad*)v30), (s32)g_hero.motion.velocity, -1.0f);
                vec_scale_to_length((s32) ((VecQuad*)v30), (s32) ((VecQuad*)v30), drag_amount);
                FastVecAdd((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, (s32) ((VecQuad*)v30));
            }
        }
        anchor_moby_2 = g_hero.swing_target_moby;
        if (anchor_moby_2 != 0) {
            anchor_pvars_2 = (*(void**)((s8 *)(anchor_moby_2) + 0x68));
            velocity_clamp = g_hero.motion.velocity;
            if (anchor_pvars_2 != 0) {
                speed_now = FastVecLength((s32) velocity_clamp);
                max_speed = (*(f32*)((s8 *)(anchor_pvars_2) + 0xC));
                swing_speed = speed_now;
                if (max_speed < speed_now) {
                    ApproachValue((s32) &swing_speed, max_speed, 0.004166667f);
                    vec_scale_to_length((s32) velocity_clamp, (s32) velocity_clamp, swing_speed);
                }
            }
        }
        side_angle = FastAddRotations(g_hero.motion.rot[2], -1.5707965f);
        position_swing = &g_hero.motion;
        velocity_swing = g_hero.motion.velocity;
        side_offset[0] = FastCos(side_angle) * 0.15f;
        side_offset_y = FastSin(side_angle) * 0.15f;
        (*(s32*)&side_offset[2]) = 0;
        side_offset[1] = side_offset_y;
        FastVecAdd((s32) side_offset, (s32) side_offset, (s32) position_swing);
        FastVecAdd((s32) ((VecQuad*)v30), (s32) side_offset, (s32) velocity_swing);
        FastVecSub((s32) ((VecQuad*)anchor_offset), (s32) ((VecQuad*)v30), (s32) g_hero.swing_target_moby->position);
        vec_scale_to_length((s32) ((VecQuad*)anchor_offset), (s32) ((VecQuad*)anchor_offset), g_hero.swing_length);
        FastVecAdd((s32) ((VecQuad*)v30), (s32) g_hero.swing_target_moby->position, (s32) ((VecQuad*)anchor_offset));
        FastVecSub((s32) velocity_swing, (s32) ((VecQuad*)v30), (s32) side_offset);
        prev_rope_length = g_hero.swing_length;
        math_spring_float_to_goal((s32) &g_hero.swing_length, (s32) &g_hero.swing_length_vel, g_hero.swing_rest_length, g_hero.swing_rope_spring_k, g_hero.swing_rope_damping, g_hero.swing_rope_max_speed);
        rope_length_change = g_hero.swing_length - prev_rope_length;
        if (g_hero.swing_length < FastVecLength((s32) ((VecQuad*)anchor_offset))) {
            vec_scale_to_length((s32) ((VecQuad*)anchor_offset), (s32) ((VecQuad*)anchor_offset), rope_length_change);
            FastVecAdd((s32) position_swing, (s32) position_swing, (s32) ((VecQuad*)anchor_offset));
        }
        if ((g_hero.swing_entry_push != 0) && (below_anchor != 0)) {
            min_swing_speed = 0.23333335f;
            swing_speed_2d = vec_length_xy((s32) velocity_swing);
            horizontal_speed = swing_speed_2d;
            if (swing_speed_2d < min_swing_speed) {
                math_spring_float_to_goal((s32) &horizontal_speed, (s32) &g_hero.swing_push_speed, min_swing_speed, 0.047f, 0.3f, 0.0f);
                v30[0] = FastCos(g_hero.swing_yaw) * g_hero.swing_push_speed;
                swing_push_y = FastSin(g_hero.swing_yaw);
                v30[2] = 0.0f;
                v30[1] = swing_push_y * g_hero.swing_push_speed;
                FastVecAdd((s32) velocity_swing, (s32) velocity_swing, (s32) ((VecQuad*)v30));
            }
        }
        if ((g_hero.swing_hooked != 0) && (g_hero.air_frames != 0) && (((prev_vertical_speed < 0.0f) && (g_hero.motion.velocity[2] > 0.0f)) || (g_hero.swing_anim_dir != 0))) {
            g_hero.swing_entry_push = 0;
            swing_period_frames = square_root(g_hero.swing_rest_length / g_hero.swing_gravity) * 3.1415927f;
            pending_swing = g_hero.swing_anim_dir;
            if (pending_swing != 0) {
                swinging_forward = pending_swing == 1;
            } else {
                (*(VecQuad*)v30) = *(VecQuad *)g_hero.motion.displacement;
                swinging_forward = hero_get_speed_along_forward((s32) ((VecQuad*)v30)) > 0.0f;
            }
            if (swinging_forward != 0) {
                if ((hero_moby->next_seq) != 0x35) {
                    set_hero_animation(0x35, 6, 17.0f);
                    g_hero.swing_anim_dir = 1;
                } else {
                    moby_swing_fwd = g_hero.moby;
                    if ((moby_swing_fwd->seq) == (moby_swing_fwd->next_seq)) {
                        AdjustHeroAnimationSpeedForTargetFrame(42.0f, swing_period_frames, 0.5f, -1.0f);
                        g_hero.swing_anim_dir = 0;
                    }
                }
            } else if ((hero_moby->next_seq) != 0x35) {
                set_hero_animation(0x35, 0x15, 9.0f);
                g_hero.swing_anim_dir = 2;
            } else {
                moby_swing_back = g_hero.moby;
                if ((moby_swing_back->seq) == (moby_swing_back->next_seq)) {
                    AdjustHeroAnimationSpeedForTargetFrame(12.0f, swing_period_frames, 0.5f, -1.0f);
                    g_hero.swing_anim_dir = 0;
                }
            }
        }
        break;
    case HERO_STATE_WRENCH_SLAM:                                      /* switch 1 */
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_state_info_table[g_hero.attack_record].w[0x18/4])) {
            *(s8 *)((char *)&g_hero + 0x1239) = 2;
        }
        g_hero.target_speed = 0.0f;
        force_lunge = 0;
        if ((*(s64 *)&g_hero.ground_type & (0xFFFFULL << 40)) || (g_hero.on_deadly_ground != 0) || (g_hero.ground_distance > 4.0f)) {
            force_lunge = 1;
        }
        attack_target_s14 = (s32)g_hero.melee_target;
        if (attack_target_s14 != 0) {
            FastVecSub((s32)((VecQuad*)v0), attack_target_s14 + 0x10, (s32) g_hero.motion.pos);
            target_distance_s14 = cam_get_view_space_vector_length((s32)((VecQuad*)v0));
            if (((target_distance_s14 > 2.0f) && (target_distance_s14 < 5.0f)) || (force_lunge != 0)) {
                g_hero.target_speed = 0.075f;
            }
            hero_approach_speed(0.0069444445f, 0.0069444445f);
            vec_scale_to_length((s32) ((VecQuad*)v10), (s32)((u8 *)&g_hero), g_hero.ground_speed);
            cam_set_view_space_vector_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0f);
            FastVecAdd((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, (s32) ((VecQuad*)v10));
        } else {
            if ((force_lunge != 0) && (g_hero.state_timer < 0x46)) {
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
        ground_height_s14 = g_hero.ground_distance;
        rise_speed = 0.12833333f;
        if (ground_height_s14 > 2.25f) {
            rise_speed = 0.064166665f;
        } else if (ground_height_s14 > 1.8f) {
            rise_speed = 0.08983333f;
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
                ((HeroView *)g_hero_l07_state_block)->f[0x180/4] = 0.1f;
                ((HeroView *)g_hero_l07_state_block)->i[0x188/4] = 0x1E;
                g_hero.charge_hit_timer = 0x23;
                ((HeroView *)g_hero_l07_state_block)->i[0x16C/4] = 0;
            }
        }
        state_frames_s14 = g_hero.state_timer;
        gravity_start_frame = 0xE;
        if (state_frames_s14 < 9) {
            velocity_rise = g_hero.motion.velocity;
            vertical_speed_s14 = cam_get_view_space_height((s32) velocity_rise);
            ApproachValue((s32) &vertical_speed_s14, rise_speed, 0.041666668f);
            cam_set_view_space_height((s32) velocity_rise, (s32) velocity_rise, vertical_speed_s14);
        } else if (state_frames_s14 > gravity_start_frame) {
            velocity_fall = g_hero.motion.velocity;
            hero_apply_mode_transform((s32) velocity_fall, (s32) velocity_fall, 0.036111113f);
            if (cam_get_view_space_height((s32) velocity_fall) < 0.0f) {
                g_hero.slam_descending = 1.0f;
            }
            max_fall_speed = -0.6166667f;
            if (g_hero_l07_lock_flag != 0) {
                max_fall_speed = -1.1666667f;
            }
            if (cam_get_view_space_height((s32) velocity_fall) < max_fall_speed) {
                cam_set_view_space_height((s32) velocity_fall, (s32) velocity_fall, max_fall_speed);
            }
        }
        break;
    case HERO_STATE_WRENCH_THROW:                                      /* switch 1 */
    case HERO_STATE_AIMED_ATTACK:                                      /* switch 1 */
        g_hero.target_speed = 0.0f;
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_state_info_table[g_hero.attack_record].w[0x18/4])) {
            *(s8 *)((char *)&g_hero + 0x1239) = 2;
        }
        skip_aim = (g_hero.state.prev == HERO_STATE_LOOK) && (g_hero.state.prev_timer >= 0x15);
        if (skip_aim == 0) {
            if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
                turn_other_way = 0;
                if (g_hero.gravity_mode != HERO_GRAVITY_WORLD_DOWN) {
                    aim_dir = g_hero.melee_target_dir;
                    turn_needed = hero_get_direction_angle_delta((s32) aim_dir, 0);
                    turn_needed_other_way = hero_get_direction_angle_delta((s32) aim_dir, 1);
                } else {
                    turn_needed = fast_subtract_rotations(g_hero.attack_target_yaw, g_hero.motion.rot[2]);
                    turn_needed_other_way = math_shortest_angle_delta(1, g_hero.attack_target_yaw, g_hero.motion.rot[2]);
                }
                if (turn_needed_other_way < 4.3633237f) {
                    turn_other_way = 1;
                }
                if (turn_needed > 0.0f) {
                    g_hero.anim_speed = (f32) (1.0f / (turn_needed_other_way + 1.0f));
                }
                g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
                qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
                if (turn_other_way != 0) {
                    hero_steer_heading(1, 0.057f, 0.2f, 0.2821616f);
                } else {
                    hero_steer_heading(0, 0.057f, 0.2f, 0.2821616f);
                }
            } else {
                    should_aim = 1;
                    if ((g_hero.state.current == HERO_STATE_AIMED_ATTACK) && (g_hero.state_timer >= 0xC)) {
                        should_aim = 0;
                    } else if ((g_hero.anim_changing == 0) && (g_hero.anim_frame > 6.0f)) {
                        should_aim = 0;
                    }
                    if (should_aim != 0) {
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
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_state_info_table[g_hero.attack_record].w[0x20/4])) {
            *(s8 *)((char *)&g_hero + 0x1239) = 2;
        }
        attack_target_s13 = (s32)g_hero.melee_target;
        g_hero.target_speed = 0.0f;
        attack_entry = (g_hero.attack_record * 0x2C) + (s32)g_hero_state_info_table;
        if ((attack_target_s13 != 0) && (g_hero.state_timer < 4)) {
            position_s13 = &g_hero.motion;
            target_gap = vec_distance_xy(attack_target_s13 + 0x10, (s32) position_s13);
            if ((*(s32*)&g_hero_l07_lock_flag) != 0) {
                target_gap = fast_vec_dist((s32)g_hero.melee_target + 0x10, (s32) position_s13);
            }
            target_gap = target_gap - 0.5f;
            if (target_gap < 0.0f) {
                target_gap = 0.0f;
            }
            attack_kind = (*(s32*)((s8 *)(attack_entry) + 4));
            if (attack_kind == 0) {
                attack_reach = 0.75f;
                reach_window = 0.8f;
                max_lunge_scale = 4.0f;
            } else if (attack_kind == 1) {
                attack_reach = 0.6f;
                reach_window = 1.7f;
                max_lunge_scale = 4.0f;
            } else {
                attack_reach = 1.3f;
                reach_window = 1.7f;
                max_lunge_scale = 1.9f;
            }
            reach_error = target_gap - attack_reach;
            if (math_fabs(reach_error) < (reach_window + 3.0f)) {
                lunge_scale = reach_error * 1.1111112f;
                if (max_lunge_scale < lunge_scale) {
                    lunge_scale = max_lunge_scale;
                }
                if (lunge_scale > 1.0f) {
                    g_hero.speed_scale = lunge_scale;
                }
            }
        }
        attack_kind_2 = (*(s32*)((s8 *)(attack_entry) + 4));
        switch (attack_kind_2) {
        case 0:
            if (g_hero.anim_frame < 18.0f) {
                g_hero.target_speed = g_hero.speed_scale * 0.07333334f;
            }
            break;
        case 1:
            anim_frame_s13 = g_hero.anim_frame;
            if ((g_hero.anim_changing != 0) || (anim_frame_s13 < 9.0f)) {
                if (anim_frame_s13 > 8.0f) {
                    g_hero.target_speed = g_hero.speed_scale * 0.050000004f;
                } else if (anim_frame_s13 > 7.0f) {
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
            turn_needed_s13 = hero_get_direction_angle_delta((s32)g_hero.melee_target_dir, 0);
        } else {
            turn_needed_s13 = fast_subtract_rotations(g_hero.attack_target_yaw, g_hero.motion.rot[2]);
        }
        turn_amount_s13 = math_fabs(turn_needed_s13);
        if (((*(s32*)((s8 *)(attack_entry) + 4)) == 1) && (turn_needed_s13 > 0.0f)) {
            g_hero.anim_speed = (f32) (1.0f / (turn_amount_s13 + 1.0f));
        }
        g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
        qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
        hero_steer_heading(0, 0.05f, 0.2f, 0.2821616f);
    } else {
        should_aim_s13 = 1;
        if (((*(s32*)((s8 *)(attack_entry) + 4)) == 1) && (g_hero.anim_changing == 0) && (g_hero.anim_frame > 7.0f)) {
            should_aim_s13 = 0;
        }
        if (should_aim_s13 != 0) {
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
            velocity_s13 = g_hero.motion.velocity;
            hero_apply_mode_transform((s32) velocity_s13, (s32) velocity_s13, 0.015000001f);
        }
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
            break;
    case HERO_STATE_WALL_BONK:                                      /* switch 1 */
        ApproachValue((s32)&g_hero.ground_speed, 0.0f, 0.006666667f);
        if ((*(s32*)&g_hero_l07_lock_flag) != 0) {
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
        hit_start_frame = 0xA;
        trail_switch_frame = 0x12;
        state_frames_s1f = g_hero.state_timer;
        g_hero.target_speed = 0.0f;
        if (state_frames_s1f > hit_start_frame) {
            if (state_frames_s1f < 0x12) {
                g_hero.target_speed = 0.3f;
            }
        }
        if ((g_hero.state_timer == 8) && (g_hero.motion.platform_speed < 0.33333334f)) {
            history_record = (char *)&g_hero + 0x18E0;
            level_init_pending_slot((s32) g_hero.moby, (s32) history_record);
            level_append_record_to_table((s32) history_record, 0x30, 2, 0.0f);
            level_append_record_to_table((s32) history_record, 0x17, 4, 0.0f);
            level_append_record_to_table((s32) history_record, 0xC, 6, 0.0f);
        }
        trail_mode = (g_hero.state_timer > trail_switch_frame) ? 5 : 0;
        moby_update_transform_history_followers((s32) ((char *)&g_hero + 0x18E0), trail_mode);
        if (g_hero.state_timer > hit_start_frame) {
            hero_approach_speed(0.05277778f, 0.025f);
        }
        if (g_hero.heading_locked != 0) {
            hero_compute_push_direction(g_hero.attack_target_yaw);
        } else {
            hero_compute_push_direction(99999.0f);
        }
        if (g_hero.state.current == HERO_STATE_WALLOPER_ATTACK) {
            state_frames_air_s1f = g_hero.state_timer;
            if ((state_frames_air_s1f > hit_start_frame) && (state_frames_air_s1f < 0x16)) {
                weapon_moby = g_hero.items[0].moby;
                if (weapon_moby != 0) {
                    position_s1f = &g_hero.motion;
                    v30[0] = 2.0f * FastCos(g_hero.motion.rot[2]);
                    v30[1] = 2.0f * FastSin(g_hero.motion.rot[2]);
                    v30[2] = 1.3f;
                    make_hit_descriptor((s32)((VecQuad*)v0), (s32) g_hero.moby, 0x30000, 3.0f, (s32) ((VecQuad*)v30));
                    (*(u8*)((u8*)v10+9)) = 3;
                    v0[3] = HIT_PUSH_MARK;
                    (*(u8*)((u8*)v10+8)) = 0;
                    swing_yaw = g_hero.motion.rot[2];
                    (*(u16*)((u8*)v10+10)) = (*(u16*)((s8 *)(weapon_moby) + 0xAA));
                    v40[0] = FastCos(swing_yaw) * 0.8f;
                    swing_point_y = FastSin(swing_yaw) * 0.8f;
                    v40[2] = 0.55f;
                    v40[1] = swing_point_y;
                    FastVecAdd((s32) v40, (s32) v40, (s32) position_s1f);
                    part_emit_effects_at_nearby_mobys((s32) weapon_moby, coll_process_hit(0.8f, (s32) v40, 0, (s32) weapon_moby, (s32)((VecQuad*)v0)));
                    swing_yaw = FastAddRotations(g_hero.motion.rot[2], -0.8726647f);
                    v40[0] = FastCos(swing_yaw) * 0.8f;
                    swing_point_y_2 = FastSin(swing_yaw) * 0.8f;
                    v40[2] = 0.55f;
                    v40[1] = swing_point_y_2;
                    FastVecAdd((s32) v40, (s32) v40, (s32) position_s1f);
                    part_emit_effects_at_nearby_mobys((s32) weapon_moby, coll_process_hit(0.8f, (s32) v40, 0, (s32) g_hero.moby, (s32)((VecQuad*)v0)));
                    swing_yaw = FastAddRotations(g_hero.motion.rot[2], 0.8726647f);
                    v40[0] = FastCos(swing_yaw) * 0.8f;
                    swing_point_y_3 = FastSin(swing_yaw) * 0.8f;
                    v40[2] = 0.55f;
                    v40[1] = swing_point_y_3;
                    FastVecAdd((s32) v40, (s32) v40, (s32) position_s1f);
                    part_emit_effects_at_nearby_mobys((s32) weapon_moby, coll_process_hit(0.8f, (s32) v40, 0, (s32) weapon_moby, (s32)((VecQuad*)v0)));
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
            stick_angle = ReadPadFloatHistory(1);
            if ((FastDiffRots(stick_angle, ReadPadFloatHistory(7)) > 1.9198624f) && (math_fabs(g_hero.motion.yaw_error) > 1.2217306f) && (g_hero.stick_magnitude == 1.0f)) {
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
            pending_impulse = g_hero.move_impulse;
            hero_build_move_impulse(0.7f, 0.0f);
            (*(VecQuad*)v0) = *(VecQuad *)g_hero.move_impulse;
            speed_with_impulse = g_hero.target_speed + hero_get_speed_along_forward((s32)((VecQuad*)v0));
            g_hero.target_speed = speed_with_impulse;
            if (speed_with_impulse < 0.011666667f) {
                g_hero.target_speed = 0.011666667f;
            }
            vec_clear_128((s32) pending_impulse);
        }
        accel_factor = 1.0f;
        if (g_hero.locked_on != 0) {
            hero_update_turn_from_anim();
        } else {
            g_hero.lock_yaw = (f32) g_hero.motion.rot[2];
            qcopy(g_hero.items[6].lock_dir, g_hero.rot_matrix);
            if ((g_hero.state.step == 1) && (g_hero.run_quick_turn == 0) && (g_hero.item_anim_held == 0)) {
                hero_steer_heading(0, 0.02f, 0.17f, 0.16580631f);
            } else {
                stick_turn_amount = math_fabs(g_hero.motion.yaw_error);
                if (((g_hero.stick_magnitude < 0.9f) || ((g_hero.item_anim_held != 0) && (g_hero.run_quick_turn == 0))) && (stick_turn_amount > 0.78539824f)) {
                    accel_factor = 0.0f;
                }
                hero_set_turn_rates();
            }
        }
        hero_apply_mode_pose_offsets();
        UpdateHeroLeanAndSwayParameters();
        if (g_hero.run_quick_turn != 0) {
            max_turn_speed = 0.09916667f - (math_fabs(g_hero.motion.yaw_error) * 0.029178405f);
            if (max_turn_speed < 0.0f) {
                max_turn_speed = 0.0f;
            }
            if (max_turn_speed < g_hero.target_speed) {
                g_hero.target_speed = max_turn_speed;
            }
        }
        speed_accel = accel_factor * 0.005f;
        decel_rate = 0.0055555557f;
        if (g_hero.run_quick_turn != 0) {
            skid_scale = 2.617994f - g_hero.motion.yaw_error;
            if (skid_scale > 1.0f) {
                skid_scale = 1.0f;
            }
            if (skid_scale < 0.2f) {
                skid_scale = 0.2f;
            }
            decel_rate = 0.004722222f;
            g_hero.target_speed = (f32) (g_hero.target_speed * skid_scale);
        }
        turn_amount = math_fabs(g_hero.motion.yaw_error);
        if ((g_hero.stick_magnitude < 0.75f) && (turn_amount > 0.6108653f)) {
            turn_slowdown = 1.0f - (turn_amount * 0.4f);
            if (turn_slowdown < 0.0f) {
                turn_slowdown = 0.0f;
            }
            g_hero.target_speed = (f32) (g_hero.target_speed * turn_slowdown);
        }
        hero_approach_speed(speed_accel, decel_rate);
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
        pad_clamp_stick_to_unit_range((s32)((VecQuad*)v0), (s32) ((char *)&g_hero + 0x9F0), 0.17f);
        turn_rate = (g_hero.stick_magnitude * 0.020362178f) * v0[0];
        if ((*(s32*)&g_hero_l07_lock_flag) == 0) {
            if (g_hero.state_timer < 0x3C) {
                turn_rate *= 0.1f;
                g_hero.target_speed = 0.5f;
            }
        }
        if (g_hero.stick_magnitude > 0.2f) {
            hero_rotate_matrix(0.0f, 0.0f, turn_rate);
        }
        hero_approach_speed(0.027777778f, 0.004166667f);
        hero_compute_push_direction(99999.0f);
        if ((*(s32*)&g_hero_l07_lock_flag) != 0) {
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
            for (hit_index = 0; hit_index < hit_count; hit_index++) {
                if (moby_is_in_special_class_range(((s32 *)g_hit_object_list)[hit_index]) != 0) {
                    moby_queue_hit(((s32 *)g_hit_object_list)[hit_index], (s32) g_hero.moby, 0x10000, (s32) &g_hero.motion, (s32) ((VecQuad*)v20), 1.0f);
                }
            }
        }
        cam_set_limits_first(0.017f, 0.3f);
        cam_set_limits_third(0.025f, 0.3f);
        cam_set_limits_fourth(0.03f, 0.27f);
        lean_amount = turn_rate * 27.0f;
        if (lean_amount > 1.7f) {
            lean_amount = 1.7f;
        } else if (lean_amount < -1.7f) {
            lean_amount = -1.7f;
        }
        half_lean = lean_amount * 0.5f;
        ((HeroView *)g_hero_l07_tuning_params)->f[0x60/4] = (f32) -lean_amount;
        ((HeroView *)g_hero_l07_tuning_params)->f[0x278/4] = half_lean;
        ((HeroView *)g_hero_l07_tuning_params)->f[0x1C8/4] = half_lean;
        break;
    case HERO_STATE_SLIDE:                                      /* switch 1 */
        map_index = (*(s32*)&g_current_map_index);
        if (map_index == 0) {
            snd_update_slot_object(2, (s32) g_hero.moby, 0x13);
            map_index_now = g_current_map_index;
        } else {
            if (map_index != 1) {
                snd_update_slot_object(2, (s32) g_hero.moby, 6);
            }
            map_index_now = (*(s32*)&g_current_map_index);
        }
        if ((u32) map_index_now < 2U) {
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
        prev_yaw = g_hero.motion.rot[2];
        hero_steer_heading(0, 0.033f, 0.3f, 0.069813184f);
        yaw_change = FastDiffRots(g_hero.motion.rot[2], prev_yaw);
        vec_clear_128((s32) g_hero.motion.velocity);
        hero_shrink_vector_by_amount(0.0019444445f);
        fall_speed = g_hero.motion.displacement[2] - 0.013888889f;
        g_hero.motion.velocity[2] = fall_speed;
        if (fall_speed > -0.011111111f) {
            g_hero.motion.velocity[2] = -0.011111111f;
        }
        if (yaw_change > 0.023271061f) {
            yaw_change = 0.023271061f;
        }
        glide_lean = yaw_change * 9.0f;
        math_approach_with_velocity((s32) g_hero.motion.rot, glide_lean * 0.5f, (s32) &g_hero.roll_spring_velocity, 0.007f, 0.17f, 0.020362178f, 0);
        math_approach_with_velocity((s32) &g_hero.motion.rot[1], -g_hero.slide_pitch, (s32) &g_hero.slide_pitch_vel, 0.035f, 0.3f, 0.031997707f, 0);
        cam_set_limits_second(0.009f, 0.22f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        ((HeroView *)g_hero_l07_tuning_params)->f[0x118/4] = (f32) (glide_lean * 2.1f);
        ((HeroView *)g_hero_l07_tuning_params)->f[0x110/4] = (f32) (glide_lean * 3.5f);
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
        FastVecSub((s32) ((VecQuad*)v60), (s32)g_hero.ledge_hang_pos, (s32)g_hero.unk_550);
        vec_clear_128((s32)g_hero.motion.velocity);
        if (g_hero.state.current == HERO_STATE_LEDGE_SHIMMY_POSITIVE_YAW) {
            FastVecCross((s32) v40, (s32)g_hero.gravity_dir, (s32) ((VecQuad*)v60));
        } else {
            FastVecCross((s32) v40, (s32) ((VecQuad*)v60), (s32)g_hero.gravity_dir);
        }
        vec_scale_to_length((s32) v40, (s32) v40, 0.2f);
        FastVecAdd((s32) v50, (s32)g_hero.motion.pos, (s32) v40);
        if ((ProbeLedgeGrab((s32)&g_hero.motion, (s32)g_hero.motion.rot, 0) != 0) && (ProbeLedgeGrab((s32) v50, (s32)g_hero.motion.rot, (s32)((VecQuad*)v0)) != 0)) {
            FastVecSub((s32)g_hero.motion.velocity, (s32)((VecQuad*)v0), (s32)g_hero.motion.pos);
            speed_table_offset = FloatToInt(g_hero.anim_frame) * 4;
            speed_table = (s32)g_hero_state_bytes;
            vec_scale_to_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, *(f32*)(speed_table_offset + speed_table) * 0.5f);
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
            pose_pitch_target = 0.0f;
            if (g_hero.ground_distance > 4.0f) {
                pose_pitch_target = 0.43633235f;
            }
            qcopy(v0, g_hero.motion.rot);
            math_approach_with_velocity((s32) &v0[1], pose_pitch_target, (s32) &g_hero.motion.rot_spring_vel[1], 0.02f, 0.3f, 0.043633237f, 0);
            math_approach_with_velocity((s32)((VecQuad*)v0), 0.0f, (s32) g_hero.motion.rot_spring_vel, 0.02f, 0.3f, 0.043633237f, 0);
            hero_start_pose_offset(g_hero.motion.rot_spring_vel[0], g_hero.motion.rot_spring_vel[1], 0.0f);
            if (g_hero.ground_distance > 1.0f) {
                g_hero.state.step = 1;
            }
        }
        hero_refresh_speed_from_timer();
        if (g_hero.move_lock_timer == 0) {
            UpdateHeroVelocityForStateWithYawSpring();
        }
        velocity_s6 = g_hero.motion.velocity;
        hero_apply_mode_pose_offsets();
        hero_build_move_impulse(0.7f, 0.0f);
        hero_apply_mode_transform((s32) velocity_s6, (s32) velocity_s6, g_hero.fall_state_gravity);
        if (cam_get_view_space_height((s32) velocity_s6) < -0.8333334f) {
            cam_set_view_space_height((s32) velocity_s6, (s32) velocity_s6, -0.8333334f);
        }
        break;
    case HERO_STATE_FATAL_FALL:                                      /* switch 1 */
        g_hero.item_use_locked = 1;
        velocity_s74 = g_hero.motion.velocity;
        ApproachValue((s32) &g_hero.fatal_fall_roll_rate, g_hero.pivot_rot_x_target, 0.0024240687f);
        ApproachValue((s32) &g_hero.fixed_pivot_rot_y, g_hero.fatal_fall_tumble_target_y, 0.0024240687f);
        hero_start_pose_offset(g_hero.fatal_fall_roll_rate, g_hero.fixed_pivot_rot_y, 0.0f);
        func_L00_002EE4D8((s32) velocity_s74, (s32) velocity_s74, vec_length_xy((s32) velocity_s74) * 0.9f);
        hero_apply_mode_transform((s32) velocity_s74, (s32) velocity_s74, g_hero.fall_state_gravity);
        if (cam_get_view_space_height((s32) velocity_s74) < -0.8333334f) {
            cam_set_view_space_height((s32) velocity_s74, (s32) velocity_s74, -0.8333334f);
        }
        break;
    case HERO_STATE_LEVITATOR:                                      /* switch 1 */
        snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        gauge_angle = (f32) math_lerp_int(0x2D0, 0xB4, g_hero.levitator_power * 0.02f) * 0.00029088825f;
        gauge_popup_show(2, math_update_angle_and_blend((s32) ((char *)&g_hero + 0x5A0), 0x60FFFFFF, 0x40FFC0A0, gauge_angle), 0, 1.0f - (g_hero.levitator_power * 0.02f));
        boost_held = (s32) ((PadDwords *)&g_pad_state)->held_pressed.l & PAD_CROSS;
        if (g_hero.levitator_power == 0.0f) {
            boost_held = 0;
        }
        if (boost_held != 0) {
            ApproachValue((s32) &g_hero.levitator_power, 0.0f, 0.1f);
            velocity_boost = g_hero.motion.velocity;
            cam_offset_point_in_view_space((s32) velocity_boost, (s32) velocity_boost, 0.025f);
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
        vertical_speed_hover = cam_get_view_space_height((s32)g_hero.motion.velocity);
        if ((g_hero.levitator_power > 25.0f) && (g_hero.levitator_low_frames < 0x5A) && (vertical_speed_hover < 0.0f) && (ground_height_hover = g_hero.ground_distance, (ground_height_hover < 1.2f))) {
            hover_damping = (ground_height_hover - 0.25f) * 1.0526315f;
            g_hero.levitator_low_frames = (s16) ((u16) g_hero.levitator_low_frames + 1);
            if (hover_damping < 0.0f) {
                hover_damping = 0.0f;
            }
            cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, vertical_speed_hover * hover_damping);
            if (g_hero.ground_distance < 0.25f) {
                math_spring_float_to_goal((s32)&g_hero.motion.pos[2], (s32)&g_hero.levitator_power_vel, g_hero.ground_z + 0.25f, 0.027f, 0.3f, 0.083333336f);
            }
        } else if (vertical_speed_hover > 0.0f) {
            g_hero.levitator_low_frames = 0;
        }
        (*(f32*)&g_hero_l07_view_height) = cam_get_view_space_height((s32)g_hero.motion.velocity);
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
        hero_approach_velocity(hover_accel);
        break;
    case HERO_STATE_PACK_GLIDE:                                       /* switch 1 */
        if (hero_slot_item_id(3) == ITEM_HELI_PACK) {
            voice_slot_weapon = g_hero.sound_slots[4];
            if (voice_slot_weapon != -1) {
                voice_record_weapon = VOICE_ROW(voice_slot_weapon);
                if ((((s32)voice_record_weapon->voice.moby) == g_hero.moby) && ((voice_record_weapon->voice.state) != VOICE_FREE)) {
                    snd_stop_voice(voice_slot_weapon);
                }
            }
            g_hero.sound_slots[4] = -1;
            snd_update_slot_object(3, (s32) g_hero.moby, 2);
        } else {
            voice_slot_default = g_hero.sound_slots[3];
            if (voice_slot_default != -1) {
                voice_record_default = VOICE_ROW(voice_slot_default);
                if ((((s32)voice_record_default->voice.moby) == g_hero.moby) && ((voice_record_default->voice.state) != VOICE_FREE)) {
                    snd_stop_voice(voice_slot_default);
                }
            }
            g_hero.sound_slots[3] = -1;
            snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        }
        move_speed = 0.050000004f;
        if (g_hero.items[3].item_id == ITEM_THRUSTER_PACK) {
            move_speed = 0.083333336f;
        }
        sink_factor = 0.72f;
        sink_factor_override = g_hero.glide_boost;
        if (g_hero.hover_active != 0) {
            move_speed = 0.12833333f;
            sink_factor = 0.98640007f;
        }
        if (sink_factor_override != 0.0f) {
            sink_factor = sink_factor_override;
        }
        velocity_s8 = g_hero.motion.velocity;
        vertical_speed_s8 = cam_get_view_space_height((s32) velocity_s8);
        hero_resolve_stick_direction(move_speed, 0);
        hero_steer_heading(0, 0.025f, 0.3f, 0.20943955f);
        hero_approach_speed(0.004166667f, 0.0019444445f);
        hero_compute_push_direction(99999.0f);
        hero_apply_mode_pose_offsets();
        cam_project_vector_onto_view_plane((s32) velocity_s8, (s32) velocity_s8);
        math_spring_float_to_goal((s32) &vertical_speed_s8, (s32) ((char *)&g_hero + 0xA98), -move_speed * sink_factor, 0.025f, 0.3f, 0.28333336f);
        hero_apply_mode_transform((s32) velocity_s8, (s32) velocity_s8, -vertical_speed_s8);
        hero_height = g_hero.motion.pos[2];
        if (hero_height < g_hero.smoothed_ground_z) {
            ApproachValue((s32) &g_hero.smoothed_ground_z, hero_height, 0.06666667f);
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
        takeoff_frame = g_hero.takeoff_frame;
        state_frames_jump = g_hero.state_timer;
        if (state_frames_jump == takeoff_frame) {
            qcopy(g_hero.fall_look_point, g_hero.motion.pos);
        }
        if ((g_hero.frames_since_landing != 0) || ((state_frames_jump < takeoff_frame) && (jump_state = g_hero.state.current, (jump_state != HERO_STATE_HIGH_JUMP)) && (jump_state != HERO_STATE_PACK_LONG_JUMP) && (jump_state != HERO_STATE_JUMP_12) && (jump_state != HERO_STATE_WALL_JUMP) && (jump_state != HERO_STATE_LEDGE_JUMP) && (jump_state != HERO_STATE_JUMP_137) && (jump_state != HERO_STATE_CLANK_LEDGE_JUMP))) {
            hero_steer_heading(0, 0.015f, 0.2f, 0.2501639f);
            saved_stick_speed = g_hero.ground_speed;
            if ((u8) g_hero.frames_since_landing >= 2U) {
                g_hero.ground_speed = (f32) (saved_stick_speed * 0.4f);
            }
            if (g_hero.locked_on != 0) {
                hero_compute_push_direction(g_hero.lock_yaw);
            } else {
                hero_compute_push_direction(99999.0f);
            }
            g_hero.ground_speed = saved_stick_speed;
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
                state_frames_s9 = g_hero.state_timer;
                if (state_frames_s9 < (g_hero.takeoff_frame + 4)) {
                    cam_offset_point_by_side_direction((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, (f32) state_frames_s9 * 0.0044444446f);
                }
            }
            if (g_hero.state.current == HERO_STATE_PACK_JUMP) {
                state_frames_sa = g_hero.state_timer;
                if (state_frames_sa < 0x22) {
                    cam_offset_point_by_side_direction((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, (f32) state_frames_sa * 0.014722222f);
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
        } else {
            UpdateHeroVelocityForStateWithYawSpring();
        }
        ground_z = g_hero.ground_z;
        floor_z = g_hero.smoothed_ground_z;
        if (floor_z < ground_z) {
            raised_floor_z = floor_z + 0.10000001f;
            g_hero.smoothed_ground_z = raised_floor_z;
            if (ground_z < raised_floor_z) {
                g_hero.smoothed_ground_z = ground_z;
            }
        }
        hero_z = g_hero.motion.pos[2];
        if (hero_z < g_hero.smoothed_ground_z) {
            g_hero.smoothed_ground_z = hero_z;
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
        jump_state_2 = g_hero.state.current;
        if ((jump_state_2 == HERO_STATE_PACK_LONG_JUMP) || (jump_state_2 == HERO_STATE_THRUSTER_JUMP)) {
            moby_update_transform_history_followers((s32) ((char *)&g_hero + 0x18E0), (g_hero.state_timer < 0xD) ? 0 : 2);
        }
        if (g_hero.state.current == HERO_STATE_BOUNCE_JUMP) {
            moby_update_transform_history_followers((s32) ((char *)&g_hero + 0x18E0), (g_hero.state_timer < 0xE) ? 0 : 2);
        }
        if (g_hero.state.current == HERO_STATE_PACK_LONG_JUMP) {
            if (g_hero.state_timer >= 9) {
                if (g_hero.anim_frame < 28.0f) {
                    hero_build_relative_point((s32)((VecQuad*)v0), 1, 0.8f, 0.0f, 0.3f);
                    hit_count_s10 = coll_process_hit(0.9f, (s32)((VecQuad*)v0), 0, (s32) g_hero.moby, 0);
                    if (hit_count_s10 != 0) {
                        FastVecScale((s32) ((VecQuad*)v10), (s32) g_hero.motion.displacement, 7.0f);
                        for (hit_index_s10 = 0; hit_index_s10 < hit_count_s10; hit_index_s10++) {
                            if (moby_is_in_special_class_range(((s32 *)g_hit_object_list)[hit_index_s10]) != 0) {
                                moby_queue_hit(((s32 *)g_hit_object_list)[hit_index_s10], (s32) g_hero.moby, 0x10000, (s32) &g_hero.motion, (s32) ((VecQuad*)v10), 1.0f);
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
        speed_s16 = cam_get_view_space_vector_length((s32)g_hero.motion.velocity);
        decel_s16 = 0.0011111111f;
        if ((g_hero.air_frames == 0) && (g_hero.state_timer >= 0xB)) {
            decel_s16 = 0.0027777778f;
        }
        speed_s16 = speed_s16 - decel_s16;
        if (speed_s16 < 0.0f) {
            speed_s16 = 0.0f;
        }
        if (g_hero.on_magnet_ground != 0) {
            hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        }
        velocity_s16 = g_hero.motion.velocity;
        cam_set_view_space_vector_length((s32) velocity_s16, (s32) velocity_s16, speed_s16);
        hero_apply_mode_transform((s32) velocity_s16, (s32) velocity_s16, 0.004f);
        break;
    case HERO_STATE_SURFACE_HURT:                                      /* switch 1 */
        qzero(g_drive_velocity_view);
        g_hero.motion.velocity[2] = -0.38333336f;
        break;
    case HERO_STATE_APPROACH_TARGET_POSE:                                      /* switch 1 */
        FastVecSub((s32)((VecQuad*)v0), (s32)g_hero.target_pose, (s32)g_hero.motion.pos);
        g_hero.motion.move_yaw = fast_arc_tan(v0[0], v0[1]);
        flat_distance = vec_length_xy((s32)((VecQuad*)v0));
        if (flat_distance > 0.2f) {
            hero_ptr = &g_hero;
            hero_ptr->stick_magnitude = 1.0f;
            g_hero.motion.move_yaw = fast_arc_tan(v0[0], v0[1]);
            g_hero.target_speed = flat_distance;
            if (flat_distance < g_hero_l07_speed_thresholds[0][2]) {
                g_hero.target_speed = g_hero_l07_speed_thresholds[0][1] * 0.016666668f;
            } else {
                g_hero.target_speed = g_hero_l07_speed_thresholds[1][1] * 0.016666668f;
            }
            if (g_hero.vehicle_mode == HERO_AS_CLANK) {
                g_hero.target_speed = 0.015000001f;
            }
        } else {
            g_hero.stick_magnitude = 1.0f;
            g_hero.motion.move_yaw = (f32) g_hero.target_pose[3];
            g_hero.target_speed = 0.0f;
        }
        accel_scale = 1.0f;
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
        hero_approach_speed(accel_scale * 0.005f, 0.0055555557f);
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
        FastVecSub((s32)((VecQuad*)v0), (s32)g_hero.target_pose, (s32)g_hero.motion.pos);
        if (FastVecDot((s32)((VecQuad*)v0), (s32)g_hero.motion.momentum) < 0.0f) {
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
        (*(f32*)((s8 *)((g_hero.motion.velocity)) + 8)) = -0.016666668f;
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
    if (prev_substate != g_hero.state.step) {
        g_hero.step_frames = 0;
    }
    if (prev_anim != (hero_moby->next_seq)) {
        g_hero.anim_seq_frames = 0;
    }
}

