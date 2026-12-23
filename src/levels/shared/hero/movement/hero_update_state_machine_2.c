/* func_L13_002C5760: the hero's per-frame state handler, the twin of func_L20_002CD928 (see
   src/levels/20_yeedil/hero_update_state_machine.c for what each flag in this unit's config/cflags.txt line is for).
   One function: one prologue, one return, a switch on the state at 0x2294. */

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
/* Per-frame update of the hero (Ratchet): reads the controller and runs the hero's state machine
   (walking, jumping, swimming, weapons and so on) for this level. */
void hero_l13_update_state_machine(void) {
    f32 accel_scale;
    s32 bubble_divisor;
    s32 *cnt32;
    Hero *hero_ptr;
    f32 v0[4] __attribute__((aligned(16)));
    f32 v10[4] __attribute__((aligned(16)));
    f32 v20[4] __attribute__((aligned(16)));
    f32 v30[4] __attribute__((aligned(16)));
    f32 v40[4] __attribute__((aligned(16)));
    f32 v50[4] __attribute__((aligned(16)));
    f32 v60[4] __attribute__((aligned(16)));
    f32 local_frame[16] __attribute__((aligned(16)));
    f32 push_vec[4] __attribute__((aligned(16)));
    f32 anchor_offset[4] __attribute__((aligned(16)));
    f32 side_offset[4] __attribute__((aligned(16)));
    f32 turn_rate;
    f32 cam_damping;
    s32 next_anim;
    s32 next_anim_blend;
    f32 speed_accel;
    void *pending_impulse;
    void* target_s23;
    void* velocity_s74;
    f32 rate_s4e;
    void* wall_normal_s4e;
    s32 i_val4;
    void* i_val5;
    s32 i_val6;
    s32 i_val7;
    void* i_val8;
    s32 i_val9;
    void* i_val10;
    s32 hit_start_frame;
    s32 trail_switch_frame;
    s32 gravity_start_frame;
    s32 trail_mode;
    f32 min_turn_scale;
    s32 turn_hold_frames;

    f32 speed_s33;
    f32 speed_s67;
    f32 solve_root;
    f32 solve_root_other;
    f32 clamped_speed;
    f32 swing_speed;
    f32 vertical_speed_s14;
    s32 probe_segment;
    f32 probe_segment_pos;
    s32 ahead_segment;
    f32 ahead_segment_pos;
    f32 tether_distance;
    f32 vertical_speed_s8;
    s32 prev_substate;
    s32 prev_anim;
    s32 rail_steer_enabled;
    f32 anim_rate;
    f32 side_angle;
    f32 side_offset_y;
    f32 planar_speed;
    f32 swing_dir_y;
    f32 target_distance;
    f32 swing_offset_y;
    f32 f_temp8;
    f32 swing_offset_y_2;
    f32 f_temp10;
    f32 swing_offset_y_3;
    f32 arm_lean_s7b;
    f32 slide_tilt_y;
    f32 falling_speed;
    f32 spray_vel_y;
    f32 slope_angle;
    f32 rail_speed;
    f32 rail_gap;
    f32 yaw_to_jump;
    f32 hit_angle;
    f32 raised_tracked_z;
    f32 arm_roll;
    f32 distance_to_goal;
    f32 velocity_y_s35;
    f32 anchor_distance;
    f32 hand_offset_y;
    f32 frames_to_anchor;
    f32 swing_yaw;
    f32 push_y;
    f32 speed_now;
    f32 max_speed;
    f32 look_yaw;
    f32 tether_limit;
    f32 vertical_velocity_s82;
    f32 hero_z_s8;
    f32 ground_speed_s42;
    f32 f_temp37;
    f32 f_temp38;
    f32 rail_direction;
    f32 hop_z;
    f32 sink_scale_override;
    f32 anim_frame_s12;
    f32 ground_z;
    f32 hero_z;
    f32 landing_param;
    f32 anim_frame_s4d;
    f32 anim_frame_s32;
    f32 arm_lean;
    f32 anim_frame_s35;
    f32 target_distance_2d;
    f32 ground_height_s14;
    f32 anim_frame_s13;
    f32 turn_amount_s13;
    f32 forward_speed;
    f32 prev_pitch;
    f32 slide_tilt_x;
    f32 prev_yaw;
    f32 lean_amount;
    f32 spray_angle;
    f32 lookahead_distance;
    f32 prev_hop_fraction;
    f32 saved_speed;
    f32 f_temp63;
    f32 old_stick_angle_s40;
    f32 f_temp65;
    f32 swing_speed_s35;
    f32 drag_amount;
    f32 prev_rope_length;
    f32 rope_length_change;
    f32 swing_period_frames;
    f32 backward_yaw;
    f32 reach_error;
    f32 old_stick_angle;
    f32 swing_heading;
    f32 target_roll;
    f32 spray_speed;
    f32 pitch_delta;
    f32 swing_angle;
    f32 slide_angle;
    f32 prev_vertical_speed;
    f32 lean_angle;
    f32 abs_heading_error_s2;
    f32 abs_heading_error_2;
    f32 rail_z_snap;
    f32 rail_height;
    f32 ground_height_s82;
    f32 tracked_z;
    f32 z_snap;
    f32 f_val2;
    f32 vertical_scale_s82;
    f32 capped_speed;
    f32 forward_decel;
    f32 f_val6;
    f32 f_val7;
    f32 f_val8;
    f32 min_speed_scale;
    f32 turn_needed_other_way;
    f32 attack_reach;
    f32 turn_needed_s13;
    f32 heading_error_limit;
    f32 f_val14;
    f32 rail_arm_angle;
    f32 steer_offset;
    f32 ramp_scale;
    f32 f_val18;
    f32 f_val19;
    f32 target_gap;
    f32 f_val21;
    f32 lunge_scale;
    f32 wall_rate;
    f32 slope_speed_target;
    f32 glide_pitch;
    f32 approach_rate;
    f32 f_val27;
    f32 turn_accel_s40;
    f32 f_val29;
    f32 target_pitch_rate;
    f32 left_turn_scale;
    f32 right_turn_scale;
    f32 swing_speed_s32;
    f32 target_lean;
    f32 f_val35;
    f32 max_turn_rate_s40;
    f32 f_val37;
    f32 frames_to_stop;
    f32 skid_speed_scale;
    f32 turn_speed_scale;
    f32 look_scale;
    f32 f_val42;
    f32 decel;
    f32 rail_step;
    f32 rail_bank;
    f32 rail_arm_base;
    f32 forward_speed_s16;
    f32 yaw_to_target;
    f32 grapple_yaw;
    f32 push_strength;
    f32 max_fall_speed;
    f32 turn_needed;
    f32 accel_factor;
    f32 decel_s2;
    f32 clamped_heading_error;
    f32 rise_speed;
    f32 backward_push;
    f32 reach_window;
    f32 turn_input;
    f32 slide_tilt;
    f32 yaw_change;
    f32 rail_arm_scale;
    f32 max_lunge_scale;
    f32 stick_turn_scale;
    f32 sink_scale;
    f32 stick_speed_scale;
    f32 skid_speed_cap;
    f32 lean_from_turn;
    f32 skid_speed_cap_s40;
    f32 f_val70;
    s16 jump_start_frame;
    s32 i_temp2;
    s16 pending_swing;
    s32 full_turn_frames;
    s32 right_turn_frames;
    s32 attack_kind_s4d;
    s32 turn_anim;
    s32 spawned_moby_pos;
    s32 effect_level_s32;
    s32 effect_level_s73;
    s32 effect_level_s35;
    s32 target_s14;
    s32 target_s14_air;
    s32 attack_target;
    s32 rail_look_target;
    s32 jump_state_frames;
    s32 voice_s34;
    s32 voice_s27;
    s32 voice_s8;
    s32 voice_s8_alt;
    s32 lookahead_result;
    s32 hit_joint;
    s32 item_has_rail_boost;
    s32 spawned_moby;
    s32 hit_count;
    s32 rail_end_frames;
    s32 i_temp27;
    s32 next_rail_point;
    s32 hop_frames;
    s32 swing_hit_count;
    s32 water_frames;
    s32 frame_now;
    s32 state_frames_s67;
    s32 substate_s24;
    s32 state_frames_s14;
    s32 attack_kind;
    s32 attack_kind_2;
    s32 state_frames_s1f;
    s32 state_frames_air_s1f;
    s32 state_frames_hit_s1f;
    s32 map_index;
    s32 state_frames_s09;
    s32 state_frames_s10;
    s32 spawned_moby_flags;
    s32 i_temp45;
    s32 spawned_moby_alpha;
    s32 state_frames_s33;
    s32 substate_s32;
    s32 i_val11;
    s32 i_val12;
    s32 force_slide_fx;
    s32 button_held;
    s32 velocity_s3;
    s32 bubble_delay_min;
    s32 i_val17;
    s32 skip_aim;
    s32 should_aim;
    s32 bubble_delay_max;
    s32 force_rail_drop;
    s32 hit_index;
    s32 swing_hit_index;
    s32 bubble_index;
    s32 force_lunge_air;
    s32 turn_other_way;
    s32 below_anchor;
    s32 i_val28;
    s32 bubble_delay;
    s32 swinging_forward;
    s32 i_val31;
    s32 map_index_now;
    s32 i_val33;
    s32 table_offset;
    s32 i_val35;
    s32 force_lunge;
    s32 should_aim_s13;
    s32 speed_table;
    s32* i_val39;
    s32* i_val40;
    u16 i_temp49;
    u16 full_turn_stat;
    u16 i_temp51;
    u32 i_temp52;
    u32 state_s0;
    u32 state_s32;
    u32 state_s27;
    u32 state_s27_launch;
    u32 state_rail;
    u32 state_rail_blend;
    u32 state_rail_steer;
    u32 state_jump;
    u32 state_air;
    u32 state_walk;
    u32 i_val41;
    u8 anim_rail;
    u8 anim_s4;
    u8 anim_s2e;
    u8 i_val42;
    void* velocity_push;
    void* velocity_s14;
    void* velocity_s13;
    void* voice_entry_s27;
    void* velocity_s82;
    void* voice_entry_s8;
    void* voice_entry_s8_alt;
    void* moby_walk;
    void* voice_entry_s34;
    void* hero_moby_s7c;
    void* vehicle_moby;
    void* held_item;
    void* hero_moby;
    void* hero_s7c;
    f32 pitch_to_target;
    f32 gauge_angle;
    f32 min_swing_speed;
    void* hero_bubble;
    void* grapple_pvars_2;
    void* velocity_rise;
    void* aim_dir;
    void* trail_history;
    void* rail_point;
    void* velocity_s8;
    void* velocity_s12;
    void* velocity_s73;
    void* velocity_swing;
    void* velocity_clamp;
    void* velocity_fall;
    void* position_s13;
    void* position_s1f;
    void* position_rail;
    void* i_temp92;
    void* hero_s67;
    void* position_swing;
    void* attack_entry;
    void* weapon_moby;
    void* position_rail_snap;
    void* water_moby;
    void* velocity_s2b;
    void* position_s2b;
    void* moby_swing_back;
    void* target_s24;
    void* grapple_pvars;
    void* grapple_moby_2;
    void* moby_swing_fwd;
    void* moby_s2f;
    void* grapple_moby;
    void* hero_rail;
    void* attack_entry_s4d;
    void* hero_s42;
    void* i_temp111;
    void* i_val43;
    void* i_val44;
    void* i_val45;
    void* velocity_s16;
    void* velocity_s2c;
    void* target_s8a;

    /* Remember the sub-state and animation so their frame counters can be reset at the end if
       they change. */
    prev_substate = ((Hero *)g_hero_state)->i[0x2298/4];
    hero_moby = ((Hero *)g_hero_state)->ptr[0x2290/4];
    prev_anim = (s32) M2C_FIELD(hero_moby, u8* , 0x43);
    /* 0x2294 is the current hero state, 0x2298 its sub-state and 0x1B8 probably the number of
       frames spent in it. */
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
        state_s0 = ((Hero *)g_hero_state)->u[0x2294/4];
        if ((state_s0 == 1) || (state_s0 == 0x1D)) {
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
            if ((((Hero *)g_hero_state)->f[0x24B8/4] > 0.2f) || (anim_s4 = M2C_FIELD(((Hero *)g_hero_state)->ptr[0x2290/4], u8* , 0x43), (anim_s4 == 0xE)) || (anim_s4 == 0xF)) {
                if (((Hero *)g_hero_state)->u[0x2294/4] == 4) {
                    hero_steer_heading(0, 0.002f, 0.07f, 0.1163553f);
                }
                if (math_fabs(((Hero *)g_hero_state)->f[0x1A4/4]) > 0.0058177654f) {
                    turn_anim = ((Hero *)g_hero_state)->f[0x1A4/4] < 0.0f;
                    turn_anim += 0xE;
                    if (M2C_FIELD(((Hero *)g_hero_state)->ptr[0x2290/4], u8* , 0x43) != turn_anim) {
                        set_hero_animation(turn_anim, 0, 5.0f);
                    }
                    anim_rate = math_fabs(((Hero *)g_hero_state)->f[0x1A4/4]) * 18.093401f;
                    ((Hero *)g_hero_state)->f[0xC20/4] = anim_rate;
                    if (anim_rate < 0.55f) {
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
            state_walk = ((Hero *)g_hero_state)->u[0x2294/4];
            ((Hero *)g_hero_state)->f[0x1B0/4] = 0.0f;
            if (state_walk == 3) {
                ramp_scale = ((Hero *)g_hero_state)->f[0x17C/4] + 1.0f;
                if (ramp_scale > 1.0f) {
                    ramp_scale = 1.0f;
                }
                moby_walk = ((Hero *)g_hero_state)->ptr[0x2290/4];
                decel = ramp_scale * 0.0075000003f;
                ((Hero *)g_hero_state)->f[0x24AC/4] = decel;
                if (M2C_FIELD(moby_walk, u8* , 0x42) == M2C_FIELD(moby_walk, u8* , 0x43)) {
                    frames_to_stop = ((Hero *)g_hero_state)->f[0x174/4] / decel;
                    if ((frames_to_stop > 5.0f) && ((f32) M2C_FIELD(moby_walk, u8* , 0x41) < 5.5f)) {
                        AdjustHeroAnimationSpeedForTargetFrame(13.0f, frames_to_stop, 0.5f, -1.0f);
                        if (((Hero *)g_hero_state)->f[0xC20/4] > 1.1f) {
                            ((Hero *)g_hero_state)->f[0xC20/4] = 1.1f;
                        }
                    } else if ((f32) M2C_FIELD(((Hero *)g_hero_state)->ptr[0x2290/4], u8* , 0x41) > 6.5f) {
                        ((Hero *)g_hero_state)->f[0xC20/4] = 1.0f;
                    }
                }
            } else if (state_walk == 4) {
                decel = 0.0075000003f;
                if (((Hero *)g_hero_state)->b[0x1492] != 0) {
                    decel = 0.00047222225f;
                }
            } else {
                decel = 0.004916667f;
            }
            hero_approach_speed(0.0f, decel);
            vec_clear_128((s32)(g_hero_state + 0xF0));
            hero_shrink_vector_by_amount(decel);
            if ((((Hero *)g_hero_state)->b[0x1497] != 0) && (g_status_flag_b[3] != 0)) {
                velocity_s3 = (s32)(g_hero_state + 0xF0);
                if (((Hero *)g_hero_state)->f[0x31C/4] > 0.2f) {
                    hero_apply_mode_transform(velocity_s3, velocity_s3 + 0x30, 0.0061111115f);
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
    /* Creates a moby of class 0x52A over the hero and fades it in, probably an overlay effect. */
    case 0x7C:                                      /* switch 1 */
        hero_s7c = (void*)g_hero_state;
        if (((Hero *)hero_s7c)->i[0x7A4/4] == 0) {
            spawned_moby = CreateMoby(0x52A);
            ((Hero *)hero_s7c)->i[0x7A4/4] = spawned_moby;
            if (((Hero *)hero_s7c)->i[0x7A4/4] != 0) {
            qcopy((u8 *)spawned_moby + 0x10, &((Hero *)hero_s7c)->q[0x80/16]);
            qcopy((u8 *)spawned_moby + 0xF0, &((Hero *)hero_s7c)->q[0x90/16]);
            M2C_FIELD(spawned_moby, s16* , 0x32) = 0x40;
            M2C_FIELD(((Hero *)hero_s7c)->i[0x7A4/4], s8* , 0x31) = 1;
            M2C_FIELD(((Hero *)hero_s7c)->i[0x7A4/4], s8* , 0x30) = 0;
            M2C_FIELD(((Hero *)hero_s7c)->i[0x7A4/4], u8* , 0x23) = 0U;
            spawned_moby_flags = ((Hero *)hero_s7c)->i[0x7A4/4];
            M2C_FIELD(spawned_moby_flags, u16* , 0x34) = (u16) (M2C_FIELD(spawned_moby_flags, u16* , 0x34) | 0x800);
            func_002A0F48(((Hero *)hero_s7c)->i[0x7A4/4]);
            PlayMobySound(0, 0, ((Hero *)hero_s7c)->i[0x7A4/4]);
            }
        }
        if (((Hero *)hero_s7c)->i[0x7A4/4] != 0) {
        M2C_FIELD(((Hero *)hero_s7c)->i[0x7A4/4], u8* , 0x23) += FloatToInt(5.0f);
        spawned_moby_alpha = ((Hero *)hero_s7c)->i[0x7A4/4];
        if ((u8) M2C_FIELD(spawned_moby_alpha, u8* , 0x23) >= 0x81U) {
            M2C_FIELD(spawned_moby_alpha, u8* , 0x23) = 0x80U;
        }
        spawned_moby_pos = ((Hero *)hero_s7c)->i[0x7A4/4];
        hero_moby_s7c = ((Hero *)hero_s7c)->ptr[0x2290/4];
        qcopy((u8 *)spawned_moby_pos + 0x10, (u8 *)hero_moby_s7c + 0x10);
        qcopy((u8 *)spawned_moby_pos + 0xF0, (u8 *)hero_moby_s7c + 0xF0);
        func_002A0F48(spawned_moby_pos);
        }
        ((Hero *)g_hero_state)->f[0xF8/4] = 0.0f;
        func_L00_002EE4D8((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), vec_length_xy((s32)(g_hero_state + 0xF0)) * 0.92f);
        hero_update_height_offset();
        break;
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
            voice_s34 = ((Hero *)g_hero_state)->i[0x2440/4];
            if (voice_s34 != -1) {
                voice_entry_s34 = (voice_s34 * 0x70) + (s32)g_sound_state;
                if (M2C_FIELD(voice_entry_s34, s32* , 0x88) == ((Hero *)g_hero_state)->ptr[0x2290/4]) {
                    if (M2C_FIELD(voice_entry_s34, u8* , 0x74) != 0) {
                        snd_stop_voice(voice_s34);
                    }
                }
            }
            ((Hero *)g_hero_state)->i[0x2440/4] = -1;
        }
        if (((Hero *)g_hero_state)->h[0xA4A/2] != 0) {
            FastDecTimer((s32) (((void*)g_hero_state) + 0xA4A));
            effect_level_s32 = (s32) ((u16) ((Hero *)g_hero_state)->h[0xA4A/2] << 0x10) >> 0x12;
            EmitHeroRandomizedMotionEffects((effect_level_s32 >= 9) ? 8 : effect_level_s32, 0, 0);
        }
        if ((((Hero *)g_hero_state)->u[0x2294/4] == 0x32) && (((Hero *)g_hero_state)->i[0xC2C/4] == 0)) {
            anim_frame_s32 = ((Hero *)g_hero_state)->f[0xC38/4];
            if (anim_frame_s32 > 0.0f) {
                if (anim_frame_s32 < 10.0f) {
                    EmitHeroRandomizedMotionEffects(4, 1, 0);
                }
            }
        }
        if (((Hero *)g_hero_state)->u[0x2294/4] == 0x33) {
            if (((Hero *)g_hero_state)->i[0x22A0/4] == 0x34) {
                state_frames_s33 = ((Hero *)g_hero_state)->i[0x1B8/4];
                if (state_frames_s33 < 0xF) {
                    EmitHeroRandomizedMotionEffects(((s32) (0x14 - state_frames_s33) / 3) + 1, 1, 0);
                }
            }
        }
        substate_s32 = ((Hero *)g_hero_state)->i[0x2298/4];
        if (substate_s32 == 1) {
            if (((Hero *)g_hero_state)->i[0x1B8/4] == substate_s32) {
                part_emit_hero_dust_and_debris(3, 0x10, 0);
                if (g_ripple_surface != 0) {
                    RippleDisturb(g_ripple_surface, g_ripple_surface_data, 0, ((Hero *)g_hero_state)->f[0x80/4], ((Hero *)g_hero_state)->f[0x84/4], 0.4f, -0.3f);
                }
                ((Hero *)g_hero_state)->h[0xA4A/2] = 0x46;
            }
            water_frames = ((Hero *)g_hero_state)->i[0xA20/4] + 1;
            ((Hero *)g_hero_state)->i[0xA20/4] = water_frames;
            if (water_frames >= 0x29) {
                ((Hero *)g_hero_state)->i[0x2298/4] = 0;
            }
        }
        turn_rate = 0.011635531f;
        turn_rate += (((Hero *)g_pad_state)->f[0x12C/4] > ((Hero *)g_pad_state)->f[0x128/4] ? ((Hero *)g_pad_state)->f[0x12C/4] : ((Hero *)g_pad_state)->f[0x128/4]) * 0.008726647f;
        target_pitch_rate = 0.0f;
        min_turn_scale = 0.2f;
        if ((((((Hero *)g_pad_state)->d[0x1A0/8] & 0xC0) == 0x80)) || (((Hero *)g_hero_state)->i[0x2298/4] == 1)) {
            right_turn_scale = ((Hero *)g_pad_state)->f[0x12C/4] * 1.5f;
            if (right_turn_scale > 1.0f) {
                right_turn_scale = 1.0f;
            }
            if (right_turn_scale < min_turn_scale) {
                right_turn_scale = min_turn_scale;
            }
            if (((Hero *)g_pad_state)->i[0x1DC/4] != 0x79) {
                right_turn_frames = ((Hero *)g_hero_state)->uh[0xA42/2] + 1;
                ((Hero *)g_hero_state)->uh[0xA40/2] = 0U;
                right_turn_scale = ((f32) (s16) right_turn_frames * 0.025f) + 0.5f;
                ((Hero *)g_hero_state)->uh[0xA42/2] = (u16) right_turn_frames;
                if (right_turn_scale > 1.0f) {
                    right_turn_scale = 1.0f;
                }
            }
            if ((((Hero *)g_hero_state)->i[0x2298/4] == 1) && (right_turn_scale < 0.35f)) {
                right_turn_scale = 0.35f;
            }
            target_pitch_rate = right_turn_scale * 1.361357f;
        } else if ((s32) ((Hero *)g_pad_state)->d[0x1A0/8] & 0x40) {
            left_turn_scale = ((Hero *)g_pad_state)->f[0x128/4] * 1.5f;
            if (left_turn_scale > 1.0f) {
                left_turn_scale = 1.0f;
            }
            if (left_turn_scale < min_turn_scale) {
                left_turn_scale = min_turn_scale;
            }
            if (((Hero *)g_pad_state)->i[0x1DC/4] != 0x79) {
                turn_hold_frames = ((Hero *)g_hero_state)->uh[0xA40/2] + 1;
                ((Hero *)g_hero_state)->uh[0xA42/2] = 0U;
                ((Hero *)g_hero_state)->h[0xA40/2] = turn_hold_frames;
                left_turn_scale = ((f32) (s16) turn_hold_frames * 0.025f) + 0.5f;
                if (left_turn_scale > 1.0f) {
                    left_turn_scale = 1.0f;
                }
            }
            if ((f32) ((Hero *)g_hero_state)->i[0x24C0/4] < 1500.0f) {
                left_turn_scale = 1.0f;
            }
            target_pitch_rate = left_turn_scale * -1.361357f;
        } else {
            ((Hero *)g_hero_state)->uh[0xA40/2] = 0U;
            ((Hero *)g_hero_state)->uh[0xA42/2] = 0U;
        }
        if ((s32) ((Hero *)g_pad_state)->d[0x1A0/8] & 0x40) {
            ((Hero *)g_hero_state)->uh[0xA4E/2] = (u16) (((Hero *)g_hero_state)->uh[0xA4E/2] + 1);
            if (((Hero *)g_pad_state)->f[0x128/4] > 0.75f) {
                full_turn_frames = ((Hero *)g_hero_state)->uh[0xA4C/2] + 1;
                ((Hero *)g_hero_state)->h[0xA4C/2] = full_turn_frames;
                if ((s16) full_turn_frames >= 0x5B) {
                    full_turn_stat = ((Hero *)g_progress_statistics)->uh[0x84/2];
                    if (full_turn_stat <= 0xFFFEU) {
                        ((Hero *)g_progress_statistics)->uh[0x84/2] = (u16) (full_turn_stat + 1);
                    }
                }
                frame_now = (*(s32*)&g_frame_counter);
                if ((u32) ((Hero *)g_progress_statistics)->u[0x88/4] < (u32) frame_now) {
                    ((Hero *)g_progress_statistics)->u[0x88/4] = (u32) frame_now;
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
            hero_ptr = (Hero *)g_hero_state;
            if ((g_frame_l20_counter - hero_ptr->i[0xA54/4]) < 0x46) {
                hero_ptr->i[0xA50/4]++;
            }
            hero_ptr->i[0xA54/4] = g_frame_l20_counter;
        }
        if ((s16) ((Hero *)g_hero_state)->uh[0xA4E/2] >= 0x47) {
            ((Hero *)g_hero_state)->i[0xA50/4] = 0;
        }
        if ((s32) ((Hero *)g_pad_state)->d[0x1A0/8] & 0x80) {
            ((Hero *)g_hero_state)->i[0xA50/4] = 0;
        }
        if (((Hero *)g_hero_state)->u[0x2294/4] == 0x33) {
            target_pitch_rate = 0.0f;
        }
        prev_pitch = ((Hero *)g_hero_state)->f[0x94/4];
        math_approach_with_velocity((s32) (((void*)g_hero_state) + 0x94), target_pitch_rate, (s32) (((void*)g_hero_state) + 0xA28), 0.015f, 0.2f, turn_rate, 0);
        pitch_delta = fast_subtract_rotations(((Hero *)g_hero_state)->f[0x94/4], prev_pitch);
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
        stick_speed_scale = ((Hero *)g_hero_state)->f[0x24B8/4];
        if (((s32) ((Hero *)g_pad_state)->d[0x1A0/8] & 0xC0) || (((Hero *)g_hero_state)->i[0x2298/4] == 1)) {
            if (stick_speed_scale < 1.0f) {
                stick_speed_scale = 1.0f;
            }
        }
        if (((Hero *)g_hero_state)->f[0x24B8/4] > 0.15f) {
            min_speed_scale = 0.35f;
            if (((Hero *)g_hero_state)->u[0x2294/4] == 0x34) {
                min_speed_scale = 0.4f;
            }
            if (stick_speed_scale < min_speed_scale) {
                stick_speed_scale = min_speed_scale;
            }
        }
        if ((((Hero *)g_hero_state)->u[0x2294/4] != 0x34) || !((s32) ((Hero *)g_pad_state)->d[0x1A0/8] & 0xA)) {
            ((Hero *)g_hero_state)->f[0x1B0/4] = (f32) (((Hero *)g_hero_state)->f[0x1B0/4] * stick_speed_scale);
        }
        if (math_fast_float_d((s32)(g_hero_state + 0xA30)) != 0) {
            hero_bubble = (void*)g_hero_state;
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
            ((Hero *)hero_bubble)->i[0xA30/4] = math_random_int_range(bubble_delay_min, bubble_delay_max);
        }
        if (((Hero *)g_hero_state)->u[0x2294/4] == 0x34) {
            if (FastDecTimer((s32) (((void*)g_hero_state) + 0xA38)) != 0) {
                water_moby = ((Hero *)g_hero_state)->ptr[0x1310/4];
                if (water_moby != 0) {
                    if (M2C_FIELD(water_moby, s16* , 0xAA) == 0x261) {
                        for (bubble_index = 0; bubble_index < 4; bubble_index++) {
                            moby_transform_joint_to_world((s32) water_moby, bubble_index % 2, (s32)((TI128*)v0));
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
        swing_heading = FastAddRotations(-((Hero *)g_hero_state)->f[0x94/4], 0.0f);
        state_s32 = ((Hero *)g_hero_state)->u[0x2294/4];
        if (state_s32 == 0x34) {
            vec_build_spherical_offset((s32) (((void*)g_hero_state) + 0xF0), ((Hero *)g_hero_state)->f[0x1B4/4], ((Hero *)g_hero_state)->f[0x98/4], swing_heading);
        } else if (state_s32 == 0x32) {
            swing_speed_s32 = ((Hero *)g_hero_state)->f[0x1B4/4] * math_blend_table_entries_by_clock((s32)g_hero_l20_blend_table, 0x1E) * 5.0f;
            if ((((Hero *)g_hero_state)->i[0x22A0/4] == 0x34) && (((Hero *)g_hero_state)->i[0x1B8/4] < 0xF) && (swing_speed_s32 < 0.075f)) {
                swing_speed_s32 = 0.075f;
            }
            vec_build_spherical_offset((s32)(g_hero_state + 0xF0), swing_speed_s32, ((Hero *)g_hero_state)->f[0x98/4], swing_heading);
        } else if (state_s32 == 0x33) {
            speed_s33 = FastVecLength((s32) (((void*)g_hero_state) + 0x160));
            if (((Hero *)g_hero_state)->i[0x22A0/4] == 0x34) {
                ApproachValue((s32) &speed_s33, 0.0f, 0.0022222223f);
            } else {
                ApproachValue((s32) &speed_s33, 0.0f, 0.0011111111f);
            }
            vec_scale_to_length((s32)(g_hero_state + 0x160), (s32)(g_hero_state + 0x160), speed_s33);
            qcopy(&((Hero *)g_hero_state)->q[0xF0/16], &((Hero *)g_hero_state)->q[0x160/16]);
        }
        hero_slide_along_wall(0);
        target_roll = ((Hero *)g_hero_state)->f[0xA2C/4] * math_fast_sin_or_cos_a(swing_heading) * -7.0f;
        math_approach_with_velocity((s32) (((void*)g_hero_state) + 0x90), target_roll, (s32) (((void*)g_hero_state) + 0xA24), 0.007f, 0.17f, 0.020362178f, 0);
        cam_set_limits_second(0.009f, 0.22f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        lean_angle = pitch_delta * 47.0f;
        ((Hero *)g_hero_l20_state_alias)->f[0x114/4] = lean_angle;
        ((Hero *)g_hero_l20_state_alias)->f[0x118/4] = (f32) (target_roll * 1.5f);
        ((Hero *)g_hero_l20_state_alias)->f[0x110/4] = (f32) (target_roll * 1.4f);
        if (lean_angle > 0.8726647f) {
            ((Hero *)g_hero_l20_state_alias)->f[0x114/4] = 0.8726647f;
        } else if (lean_angle < -0.8726647f) {
            ((Hero *)g_hero_l20_state_alias)->f[0x114/4] = -0.8726647f;
        }
        arm_lean = pitch_delta * 40.0f;
        arm_roll = target_roll * 1.1f;
        ((Hero *)g_hero_l20_state_alias)->f[0x364/4] = 0.03f;
        ((Hero *)g_hero_l20_state_alias)->f[0x368/4] = 0.22f;
        ((Hero *)g_hero_l20_state_alias)->f[0x324/4] = arm_lean;
        ((Hero *)g_hero_l20_state_alias)->f[0x328/4] = arm_roll;
        ((Hero *)g_hero_l20_state_alias)->f[0x414/4] = 0.03f;
        ((Hero *)g_hero_l20_state_alias)->f[0x418/4] = 0.22f;
        ((Hero *)g_hero_l20_state_alias)->f[0x3D4/4] = arm_lean;
        ((Hero *)g_hero_l20_state_alias)->f[0x3D8/4] = arm_roll;
        break;
    case 0x73:                                      /* switch 1 */
        effect_level_s73 = 0xA - ((s32) ((Hero *)g_hero_state)->i[0x1B8/4] / 3);
        velocity_s73 = ((void*)g_hero_state) + 0xF0;
        EmitHeroRandomizedMotionEffects((effect_level_s73 >= 9) ? 8 : effect_level_s73, 0, 0);
        ((Hero *)g_hero_state)->f[0xF8/4] = 0.0f;
        func_L00_002EE4D8((s32) velocity_s73, (s32) velocity_s73, vec_length_xy((s32) velocity_s73) * 0.92f);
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
        speed_s67 = FastVecLength((s32)(g_hero_state + 0x160));
        ApproachValue((s32) &speed_s67, 0.0f, 0.0011111111f);
        vec_scale_to_length((s32)(g_hero_state + 0x160), (s32)(g_hero_state + 0x160), speed_s67);
        qcopy(&((Hero *)g_hero_state)->q[0xF0/16], &((Hero *)g_hero_state)->q[0x160/16]);
        if (math_fast_float_d((s32) (((void*)(g_hero_state + 0x160)) + 0x8D0)) == 2) {
            hero_s67 = ((void*)(g_hero_state + 0x160)) - 0x160;
            moby_transform_joint_to_world(M2C_FIELD(hero_s67, s32* , 0x2290), 4, (s32)((TI128*)v0));
            (*(TI128*)v20) = 0;
            v20[0] = 0.4f;
            matrix_mul_vec3((s32) ((TI128*)v20), (s32) ((TI128*)v20), M2C_FIELD(hero_s67, s32* , 0x2290) + 0xC0);
            FastVecAdd((s32)((TI128*)v0), (s32)((TI128*)v0), (s32) ((TI128*)v20));
            qcopy(v10, &((Hero *)g_hero_state)->q[0x110/16]);
            vec_scale_to_length((s32) ((TI128*)v20), (s32) ((TI128*)v20), 0.025000002f);
            FastVecAdd((s32) ((TI128*)v10), (s32) ((TI128*)v10), (s32) ((TI128*)v20));
            v10[2] += 0.033333335f;
            part_spawn_bubble((s32)((TI128*)v0), (s32) ((TI128*)v10), 25200.0f, -1.0f);
            state_frames_s67 = M2C_FIELD(hero_s67, s32* , 0x1B8);
            if (state_frames_s67 < 0x28) {
                bubble_divisor = 5;
                bubble_delay = math_random_int_range(2, bubble_divisor) + ((s32) M2C_FIELD(hero_s67, s32* , 0x1B8) / bubble_divisor);
                goto block_224;
            }
            if (state_frames_s67 >= 0x47) {
                bubble_delay = math_random_int_range(0xA, 0x14);
block_224:
                M2C_FIELD(hero_s67, s32* , 0xA30) = bubble_delay;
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
            effect_level_s35 = ((Hero *)g_hero_state)->h[0xA4A/2] >> 3;
            EmitHeroRandomizedMotionEffects((effect_level_s35 >= 7) ? 6 : effect_level_s35, 0, 0);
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
            swing_speed_s35 = ((Hero *)g_hero_state)->f[0x1B4/4] * math_blend_table_entries_by_clock((s32)g_hero_l20_blend_table, 0x1E) * 5.5f;
            ((Hero *)g_hero_state)->f[0xF0/4] = (f32) (math_fast_sin_or_cos_a(((Hero *)g_hero_state)->f[0x98/4]) * swing_speed_s35);
            velocity_y_s35 = math_fast_sin_or_cos_b(((Hero *)g_hero_state)->f[0x98/4]) * swing_speed_s35;
            ((Hero *)g_hero_state)->f[0xF8/4] = 0.0f;
            ((Hero *)g_hero_state)->f[0xF4/4] = velocity_y_s35;
        } else {
            ((Hero *)g_hero_state)->f[0x1B4/4] = 0.0f;
            vec_clear_128((s32)(g_hero_state + 0xF0));
        }
        if ((((Hero *)g_hero_state)->u[0x2294/4] == 0x35) && (((Hero *)g_hero_state)->i[0xC2C/4] == 0)) {
            anim_frame_s35 = ((Hero *)g_hero_state)->f[0xC38/4];
            if ((anim_frame_s35 > 0.0f) && (anim_frame_s35 < 10.0f)) {
                EmitHeroRandomizedMotionEffects(4, 1, 0);
            }
        }
        hero_shrink_vector_by_amount(0.0011666666f);
        hero_slide_along_wall(0);
        hero_update_height_offset();
        break;
    /* The hero just takes the position and rotation of the moby stored at 0x1830. */
    case 0x85:                                      /* switch 1 */
        vehicle_moby = ((Hero *)g_hero_state)->ptr[0x1830/4];
        qcopy(&((Hero *)g_hero_state)->q[0x80/16], (u8 *)vehicle_moby + 0x10);
        qcopy(&((Hero *)g_hero_state)->q[0x90/16], (u8 *)vehicle_moby + 0xF0);
        break;
    case 0x86:                                      /* switch 1 */
        FastVecScale((s32)((TI128*)v0), (s32)(g_hero_state + 0x2C0), -1.0f);
        target_lean = 0.0f;
        if (((Hero *)g_hero_state)->f[0x24B8/4] > 0.2f) {
            target_lean = -((Hero *)g_hero_state)->f[0x1FB4/4] * 0.75f;
        }
        math_spring_float_to_goal((s32)(g_hero_state + 0x7C0), (s32)(g_hero_state + 0x7C4), target_lean, 0.007f, 0.3f, 0.03f);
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
            moby_s2f = ((Hero *)g_hero_state)->ptr[0x2290/4];
            if ((M2C_FIELD(moby_s2f, u8* , 0x60) & 2) && (M2C_FIELD(moby_s2f, u8* , 0x42) == 0x36)) {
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
        target_s8a = ((Hero *)g_hero_state)->ptr[0xB10/4];
        if (target_s8a != 0) {
            ((Hero *)g_hero_state)->f[0x1A0/4] = mat_fast_helper_a(M2C_FIELD(target_s8a, f32* , 0x10) - M2C_FIELD(hero_moby, f32* , 0x10), M2C_FIELD(target_s8a, f32* , 0x14) - M2C_FIELD(hero_moby, f32* , 0x14));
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
        target_s23 = ((Hero *)g_hero_state)->ptr[0xAA4/4];
        if (target_s23 != 0) {
            ((Hero *)g_hero_state)->f[0x1A0/4] = mat_fast_helper_a(M2C_FIELD(target_s23, f32* , 0x10) - M2C_FIELD(hero_moby, f32* , 0x10), M2C_FIELD(target_s23, f32* , 0x14) - M2C_FIELD(hero_moby, f32* , 0x14));
            hero_steer_heading(0, 0.02f, 0.15f, 0.10471977f);
        }
        break;
    case 0x24:                                      /* switch 1 */
        qcopy(v0, (u8 *)((Hero *)g_hero_state)->ptr[0xAA4/4] + 0x10);
        anchor_distance = fast_vec_dist((s32) (((void*)g_hero_state) + 0x80), (s32)((TI128*)v0));
        ((Hero *)g_hero_state)->f[0xAB0/4] = anchor_distance;
        ((Hero *)g_hero_state)->f[0xAAC/4] = 60.0f;
        if (((Hero *)g_hero_state)->f[0xAA0/4] > 0.0f) {
            ((Hero *)g_hero_state)->f[0xAAC/4] = (f32) (anchor_distance / ((Hero *)g_hero_state)->f[0x170/4]);
        }
        substate_s24 = ((Hero *)g_hero_state)->i[0x2298/4];
        if (substate_s24 == 0) {
            ApproachValue((s32) (((void*)g_hero_state) + 0xAA0), 0.45000002f, 0.022222223f);
            target_s24 = ((Hero *)g_hero_state)->ptr[0xAA4/4];
            yaw_to_target = mat_fast_helper_a(M2C_FIELD(target_s24, f32* , 0x10) - M2C_FIELD(hero_moby, f32* , 0x10), M2C_FIELD(target_s24, f32* , 0x14) - M2C_FIELD(hero_moby, f32* , 0x14));
            if (((Hero *)g_hero_state)->i[0x3A0/4] != 0) {
                if (FastDiffRots(((Hero *)g_hero_state)->f[0x98/4], yaw_to_target) > 1.5707964f) {
                    yaw_to_target = FastAddRotations(yaw_to_target, 3.1415927f);
                }
            }
            ((Hero *)g_hero_state)->f[0x1A0/4] = yaw_to_target;
            hero_steer_heading(0, 0.03f, 0.15f, 0.12217307f);
        } else if (substate_s24 == 1) {
            ApproachValue((s32) (((void*)g_hero_state) + 0xAA0), 0.0f, 0.011666667f);
        }
        if ((math_solve_quadratic((s32) &solve_root, (s32) &solve_root_other, -0.0058333334f, ((Hero *)g_hero_state)->f[0xAA0/4], 1.9f - ((Hero *)g_hero_state)->f[0xAB0/4]) > 0) && (solve_root > 0.0f)) {
            ((Hero *)g_hero_state)->f[0xAAC/4] = solve_root;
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
        hand_offset_y = math_fast_sin_or_cos_b(FastAddRotations(((Hero *)g_hero_state)->f[0x98/4], -1.5707965f)) * -0.57f;
        v20[2] = 0;
        v20[1] = hand_offset_y;
        FastVecAdd((s32) ((TI128*)v20), (s32) ((TI128*)v20), (s32) (((void*)g_hero_state) + 0x80));
        FastVecSub((s32) ((TI128*)v10), (s32) (((Hero *)g_hero_state)->ptr[0xAA4/4] + 0x10), (s32) ((TI128*)v20));
        vec_scale_to_length((s32) (((void*)g_hero_state) + 0xF0), (s32) ((TI128*)v10), ((Hero *)g_hero_state)->f[0xAA0/4]);
        frames_to_anchor = ((Hero *)g_hero_state)->f[0xAAC/4];
        if (frames_to_anchor < 30.0f) {
            ((Hero *)g_hero_state)->f[0xF8/4] = (f32) (((Hero *)g_hero_state)->f[0xF8/4] - ((30.0f - frames_to_anchor) * 0.008055556f));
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
    case 0x2B:                                      /* switch 1 */
        if ((((Hero *)g_hero_state)->i[0xC28/4] & 2) && (M2C_FIELD(hero_moby, u8* , 0x43) == 0x34)) {
            set_hero_animation(0x35, 0xA, 12.0f);
            ((Hero *)g_hero_state)->f[0xC20/4] = 0.3f;
        }
        grapple_moby = ((Hero *)g_hero_state)->ptr[0xAD4/4];
        prev_vertical_speed = ((Hero *)g_hero_state)->f[0xF8/4];
        if (grapple_moby != 0) {
            grapple_pvars = M2C_FIELD(grapple_moby, void** , 0x68);
            if ((grapple_pvars != 0) && (M2C_FIELD(grapple_pvars, s32* , 0x34) != 0)) {
                grapple_yaw = M2C_FIELD(grapple_moby, f32* , 0xF8);
                if (FastDiffRots(grapple_yaw, ((Hero *)g_hero_state)->f[0x98/4]) > 90.0f) {
                    grapple_yaw = FastAddRotations(grapple_yaw, 3.1415927f);
                }
                math_approach_with_velocity((s32) (((void*)g_hero_state) + 0xAEC), grapple_yaw, (s32) (((void*)g_hero_state) + 0xAF8), 0.02f, 0.3f, 0.0f, 0);
            }
        }
        ((Hero *)g_hero_state)->f[0x1A0/4] = (f32) ((Hero *)g_hero_state)->f[0xAEC/4];
        hero_steer_heading(0, 0.02f, 0.3f, 0.078539826f);
        FastVecSub((s32)((TI128*)v0), (s32) (((Hero *)g_hero_state)->ptr[0xAD4/4] + 0x10), (s32) (((void*)g_hero_state) + 0x80));
        vec_scale_to_length((s32)((TI128*)v0), (s32)((TI128*)v0), 1.0f);
        if (v0[2] < 0.23f) {
            v0[2] = 0.23f;
        }
        vec_clear_128((s32) ((TI128*)v60));
        v60[2] = ((Hero *)g_hero_state)->f[0x98/4];
        euler_to_matrix((s32) ((TI128*)v20), (s32) ((TI128*)v60));
        matrix_from_basis_rows((s32) ((TI128*)local_frame), (s32) ((TI128*)v20));
        transform_vector((s32)((TI128*)v0), (s32)((TI128*)v0), (s32) ((TI128*)local_frame));
        v10[0] = -mat_fast_helper_a(square_root((v0[0] * v0[0]) + (v0[2] * v0[2])), v0[1]);
        swing_yaw = mat_fast_helper_a(v0[2], v0[0]);
        v10[1] = swing_yaw;
        math_approach_with_velocity((s32) (((void*)g_hero_state) + 0x94), swing_yaw, (s32) (((void*)g_hero_state) + 0xA4), 0.04f, 0.2f, 0.15998854f, 0);
        math_approach_with_velocity((s32) (((void*)g_hero_state) + 0x90), v10[0], (s32) (((void*)g_hero_state) + 0xA0), 0.04f, 0.2f, 0.15998854f, 0);
        below_anchor = ((Hero *)g_hero_state)->f[0x88/4] < M2C_FIELD(((Hero *)g_hero_state)->ptr[0xAD4/4], f32* , 0x18);
        if (((Hero *)g_hero_state)->h[0xADC/2] != 0) {
            if ((below_anchor != 0) && (((Hero *)g_hero_state)->i[0x1B8/4] >= 0x29) && (((Hero *)g_hero_state)->f[0x24B8/4] > 0.25f)) {
                hero_resolve_stick_direction(1.0f, 0);
                push_strength = ((Hero *)g_hero_state)->f[0x24B8/4] * 0.0035f;
                if (push_strength > 0.083333336f) {
                    push_strength = 0.083333336f;
                }
                push_vec[0] = math_fast_sin_or_cos_a(((Hero *)g_hero_state)->f[0x1A0/4]) * push_strength;
                push_y = math_fast_sin_or_cos_b(((Hero *)g_hero_state)->f[0x1A0/4]) * push_strength;
                velocity_push = ((void*)g_hero_state) + 0xF0;
                (*(s32*)&push_vec[2]) = 0;
                push_vec[1] = push_y;
                FastVecAdd((s32) velocity_push, (s32) velocity_push, (s32) ((TI128*)push_vec));
            }
            if (((Hero *)g_hero_state)->h[0xADC/2] != 0) {
                position_swing = ((void*)g_hero_state) + 0x80;
                if ((vec_distance_xy((s32) position_swing, (s32) (((Hero *)g_hero_state)->ptr[0xAD4/4] + 0x10)) < (((Hero *)g_hero_state)->f[0xAE0/4] * 1.57f)) || (((Hero *)g_hero_state)->f[0x31C/4] > 1.5f)) {
                    velocity_swing = ((void*)g_hero_state) + 0xF0;
                    hero_apply_mode_transform((s32) velocity_swing, (s32) (((void*)g_hero_state) + 0x110), 0.011111111f);
                    if ((((Hero *)g_hero_state)->h[0xAFE/2] != 0) && (cam_get_view_space_height((s32) velocity_swing) > 0.0f)) {
                        FastVecSub((s32) ((TI128*)push_vec), (s32) position_swing, (s32) (((Hero *)g_hero_state)->ptr[0xAD4/4] + 0x10));
                        hero_apply_mode_transform((s32) velocity_swing, (s32) velocity_swing, 0.015833333f);
                    }
                }
                drag_amount = FastVecLength((s32)(g_hero_state + 0xF0)) * 0.00025f;
                FastVecScale((s32) ((TI128*)push_vec), (s32)(g_hero_state + 0xF0), -1.0f);
                vec_scale_to_length((s32) ((TI128*)push_vec), (s32) ((TI128*)push_vec), drag_amount);
                FastVecAdd((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), (s32) ((TI128*)push_vec));
            }
        }
        grapple_moby_2 = ((Hero *)g_hero_state)->ptr[0xAD4/4];
        if (grapple_moby_2 != 0) {
            grapple_pvars_2 = M2C_FIELD(grapple_moby_2, void** , 0x68);
            velocity_clamp = ((void*)g_hero_state) + 0xF0;
            if (grapple_pvars_2 != 0) {
                speed_now = FastVecLength((s32) velocity_clamp);
                max_speed = M2C_FIELD(grapple_pvars_2, f32* , 0xC);
                clamped_speed = speed_now;
                if (max_speed < speed_now) {
                    ApproachValue((s32) &clamped_speed, max_speed, 0.004166667f);
                    vec_scale_to_length((s32) velocity_clamp, (s32) velocity_clamp, clamped_speed);
                }
            }
        }
        side_angle = FastAddRotations(((Hero *)g_hero_state)->f[0x98/4], -1.5707965f);
        position_s2b = ((void*)g_hero_state) + 0x80;
        velocity_s2b = ((void*)g_hero_state) + 0xF0;
        side_offset[0] = math_fast_sin_or_cos_a(side_angle) * 0.15f;
        side_offset_y = math_fast_sin_or_cos_b(side_angle) * 0.15f;
        (*(s32*)&side_offset[2]) = 0;
        side_offset[1] = side_offset_y;
        FastVecAdd((s32) &side_offset[0], (s32) &side_offset[0], (s32) position_s2b);
        FastVecAdd((s32) ((TI128*)push_vec), (s32) &side_offset[0], (s32) velocity_s2b);
        FastVecSub((s32) ((TI128*)anchor_offset), (s32) ((TI128*)push_vec), (s32) (((Hero *)g_hero_state)->ptr[0xAD4/4] + 0x10));
        vec_scale_to_length((s32) ((TI128*)anchor_offset), (s32) ((TI128*)anchor_offset), ((Hero *)g_hero_state)->f[0xAE4/4]);
        FastVecAdd((s32) ((TI128*)push_vec), (s32) (((Hero *)g_hero_state)->ptr[0xAD4/4] + 0x10), (s32) ((TI128*)anchor_offset));
        FastVecSub((s32) velocity_s2b, (s32) ((TI128*)push_vec), (s32) &side_offset[0]);
        prev_rope_length = ((Hero *)g_hero_state)->f[0xAE4/4];
        math_spring_float_to_goal((s32) (((void*)g_hero_state) + 0xAE4), (s32) (((void*)g_hero_state) + 0xAE8), ((Hero *)g_hero_state)->f[0xAE0/4], ((Hero *)g_hero_state)->f[0xB04/4], ((Hero *)g_hero_state)->f[0xB08/4], ((Hero *)g_hero_state)->f[0xB0C/4]);
        rope_length_change = ((Hero *)g_hero_state)->f[0xAE4/4] - prev_rope_length;
        if (((Hero *)g_hero_state)->f[0xAE4/4] < FastVecLength((s32) ((TI128*)anchor_offset))) {
            vec_scale_to_length((s32) ((TI128*)anchor_offset), (s32) ((TI128*)anchor_offset), rope_length_change);
            FastVecAdd((s32) position_s2b, (s32) position_s2b, (s32) ((TI128*)anchor_offset));
        }
        if ((((Hero *)g_hero_state)->h[0xAFE/2] != 0) && (below_anchor != 0)) {
            min_swing_speed = 0.23333335f;
            planar_speed = vec_length_xy((s32) velocity_s2b);
            swing_speed = planar_speed;
            if (planar_speed < min_swing_speed) {
                math_spring_float_to_goal((s32) &swing_speed, (s32) (((void*)g_hero_state) + 0xAF4), min_swing_speed, 0.047f, 0.3f, 0.0f);
                push_vec[0] = math_fast_sin_or_cos_a(((Hero *)g_hero_state)->f[0xAEC/4]) * ((Hero *)g_hero_state)->f[0xAF4/4];
                swing_dir_y = math_fast_sin_or_cos_b(((Hero *)g_hero_state)->f[0xAEC/4]);
                push_vec[2] = 0.0f;
                push_vec[1] = swing_dir_y * ((Hero *)g_hero_state)->f[0xAF4/4];
                FastVecAdd((s32) velocity_s2b, (s32) velocity_s2b, (s32) ((TI128*)push_vec));
            }
        }
        if ((((Hero *)g_hero_state)->h[0xADC/2] != 0) && (((Hero *)g_hero_state)->h[0x34E/2] != 0) && (((prev_vertical_speed < 0.0f) && (((Hero *)g_hero_state)->f[0xF8/4] > 0.0f)) || (((Hero *)g_hero_state)->h[0xAFC/2] != 0))) {
            ((Hero *)g_hero_state)->h[0xAFE/2] = 0;
            swing_period_frames = square_root(((Hero *)g_hero_state)->f[0xAE0/4] / ((Hero *)g_hero_state)->f[0xAF0/4]) * 3.1415927f;
            pending_swing = ((Hero *)g_hero_state)->h[0xAFC/2];
            if (pending_swing != 0) {
                swinging_forward = pending_swing == 1;
            } else {
                (*(TI128*)push_vec) = ((Hero *)g_hero_state)->q[0x110/16];
                swinging_forward = hero_get_speed_along_forward((s32) ((TI128*)push_vec)) > 0.0f;
            }
            if (swinging_forward != 0) {
                if (M2C_FIELD(hero_moby, u8* , 0x43) != 0x35) {
                    set_hero_animation(0x35, 6, 17.0f);
                    ((Hero *)g_hero_state)->h[0xAFC/2] = 1;
                } else {
                    moby_swing_fwd = ((Hero *)g_hero_state)->ptr[0x2290/4];
                    if (M2C_FIELD(moby_swing_fwd, u8* , 0x42) == M2C_FIELD(moby_swing_fwd, u8* , 0x43)) {
                        AdjustHeroAnimationSpeedForTargetFrame(42.0f, swing_period_frames, 0.5f, -1.0f);
                        ((Hero *)g_hero_state)->h[0xAFC/2] = 0;
                    }
                }
            } else if (M2C_FIELD(hero_moby, u8* , 0x43) != 0x35) {
                set_hero_animation(0x35, 0x15, 9.0f);
                ((Hero *)g_hero_state)->h[0xAFC/2] = 2;
            } else {
                moby_swing_back = ((Hero *)g_hero_state)->ptr[0x2290/4];
                if (M2C_FIELD(moby_swing_back, u8* , 0x42) == M2C_FIELD(moby_swing_back, u8* , 0x43)) {
                    AdjustHeroAnimationSpeedForTargetFrame(12.0f, swing_period_frames, 0.5f, -1.0f);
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
            target_s14 = ((Hero *)g_hero_state)->i[0xBE4/4];
            if (target_s14 != 0) {
                target_distance_2d = vec_distance_xy((s32) (((void*)g_hero_state) + 0x80), target_s14 + 0x10);
                force_lunge = 0;
                if ((((Hero *)g_hero_state)->b[0x1496] != 0) || (((Hero *)g_hero_state)->b[0x149B] != 0) || (((Hero *)g_hero_state)->b[0x1495] != 0)) {
                    force_lunge = 1;
                }
                if (((target_distance_2d > 2.0f) && (target_distance_2d < 5.0f)) || (force_lunge != 0)) {
                    ((Hero *)g_hero_state)->f[0x1B0/4] = 0.075f;
                }
                hero_approach_speed(0.0011111111f, 0.0011111111f);
                ((Hero *)g_hero_state)->f[0xF0/4] = (f32) (math_fast_sin_or_cos_a(((Hero *)g_hero_state)->f[0x98/4]) * ((Hero *)g_hero_state)->f[0x1B4/4]);
                ((Hero *)g_hero_state)->f[0xF4/4] = (f32) (math_fast_sin_or_cos_b(((Hero *)g_hero_state)->f[0x98/4]) * ((Hero *)g_hero_state)->f[0x1B4/4]);
            } else {
                hero_approach_speed(0.00055555557f, 0.00055555557f);
                velocity_s14 = ((void*)g_hero_state) + 0xF0;
                cam_set_view_space_vector_length((s32) velocity_s14, (s32) velocity_s14, ((Hero *)g_hero_state)->f[0x1B4/4]);
            }
        } else {
            force_lunge_air = 0;
            if ((((Hero *)g_hero_state)->d[0x1490/8] & (0xFFFFULL << 40)) || (((Hero *)g_hero_state)->b[0x149B] != 0) || (((Hero *)g_hero_state)->f[0x31C/4] > 4.0f)) {
                force_lunge_air = 1;
            }
            target_s14_air = ((Hero *)g_hero_state)->i[0xBE4/4];
            if (target_s14_air != 0) {
                FastVecSub((s32)((TI128*)v0), target_s14_air + 0x10, (s32) (((void*)g_hero_state) + 0x80));
                target_distance = cam_get_view_space_vector_length((s32)((TI128*)v0));
                if (((target_distance > 2.0f) && (target_distance < 5.0f)) || (force_lunge_air != 0)) {
                    ((Hero *)g_hero_state)->f[0x1B0/4] = 0.075f;
                }
                hero_approach_speed(0.0069444445f, 0.0069444445f);
                vec_scale_to_length((s32) ((TI128*)v10), (s32)g_hero_state, ((Hero *)g_hero_state)->f[0x1B4/4]);
                cam_set_view_space_vector_length((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), 0.0f);
                FastVecAdd((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), (s32) ((TI128*)v10));
            } else {
                if ((force_lunge_air != 0) && (((Hero *)g_hero_state)->i[0x1B8/4] < 0x46)) {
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
        ground_height_s14 = ((Hero *)g_hero_state)->f[0x31C/4];
        rise_speed = 0.12833333f;
        if (ground_height_s14 > 2.25f) {
            rise_speed = 0.064166665f;
        } else if (ground_height_s14 > 1.8f) {
            rise_speed = 0.08983333f;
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
        state_frames_s14 = ((Hero *)g_hero_state)->i[0x1B8/4];
        gravity_start_frame = 0xE;
        if (state_frames_s14 < 9) {
            velocity_rise = ((void*)g_hero_state) + 0xF0;
            vertical_speed_s14 = cam_get_view_space_height((s32) velocity_rise);
            ApproachValue((s32) &vertical_speed_s14, rise_speed, 0.041666668f);
            cam_set_view_space_height((s32) velocity_rise, (s32) velocity_rise, vertical_speed_s14);
        } else if (state_frames_s14 > gravity_start_frame) {
            velocity_fall = ((void*)g_hero_state) + 0xF0;
            hero_apply_mode_transform((s32) velocity_fall, (s32) velocity_fall, 0.036111113f);
            if (cam_get_view_space_height((s32) velocity_fall) < 0.0f) {
                ((Hero *)g_hero_state)->f[0xC00/4] = 1.0f;
            }
            max_fall_speed = -0.6166667f;
            if (g_hero_l20_lock_flag_a != 0) {
                max_fall_speed = -1.1666667f;
            }
            if (cam_get_view_space_height((s32) velocity_fall) < max_fall_speed) {
                cam_set_view_space_height((s32) velocity_fall, (s32) velocity_fall, max_fall_speed);
            }
        }
        break;
    case 0x15:                                      /* switch 1 */
    case 0x83:                                      /* switch 1 */
        ((Hero *)g_hero_state)->f[0x1B0/4] = 0.0f;
        if ((((Hero *)g_hero_state)->i[0xC2C/4] != 0) || (((Hero *)g_hero_state)->f[0xC38/4] < (f32) g_hero_l20_action_table[((Hero *)g_hero_state)->h[0xBFC/2]].w[0x18/4])) {
            ((Hero *)g_hero_state)->c[0x1239] = 2;
        }
        skip_aim = (((Hero *)g_hero_state)->i[0x22A0/4] == 1) && (((Hero *)g_hero_state)->i[0x22A8/4] >= 0x15);
        if (skip_aim == 0) {
            if ((((Hero *)g_hero_state)->i[0xBE8/4] != 0) || (((Hero *)g_hero_state)->i[0xBE4/4] != 0)) {
                turn_other_way = 0;
                if (((Hero *)g_hero_state)->b[0x22C3] != 0) {
                    aim_dir = ((void*)g_hero_state) + 0xBC0;
                    turn_needed = hero_get_direction_angle_delta((s32) aim_dir, 0);
                    turn_needed_other_way = hero_get_direction_angle_delta((s32) aim_dir, 1);
                } else {
                    turn_needed = fast_subtract_rotations(((Hero *)g_hero_state)->f[0xBEC/4], ((Hero *)g_hero_state)->f[0x98/4]);
                    turn_needed_other_way = math_shortest_angle_delta(1, ((Hero *)g_hero_state)->f[0xBEC/4], ((Hero *)g_hero_state)->f[0x98/4]);
                }
                if (turn_needed_other_way < 4.3633237f) {
                    turn_other_way = 1;
                }
                if (turn_needed > 0.0f) {
                    ((Hero *)g_hero_state)->f[0xC20/4] = (f32) (1.0f / (turn_needed_other_way + 1.0f));
                }
                ((Hero *)g_hero_state)->f[0x1A0/4] = (f32) ((Hero *)g_hero_state)->f[0xBEC/4];
                qcopy(&((Hero *)g_hero_state)->q[0x190/16], &((Hero *)g_hero_state)->q[0xBC0/16]);
                if (turn_other_way != 0) {
                    hero_steer_heading(1, 0.057f, 0.2f, 0.2821616f);
                } else {
                    hero_steer_heading(0, 0.057f, 0.2f, 0.2821616f);
                }
            } else {
                    should_aim = 1;
                    if ((((Hero *)g_hero_state)->u[0x2294/4] == 0x83) && (((Hero *)g_hero_state)->i[0x1B8/4] >= 0xC)) {
                        should_aim = 0;
                    } else if ((((Hero *)g_hero_state)->i[0xC2C/4] == 0) && (((Hero *)g_hero_state)->f[0xC38/4] > 6.0f)) {
                        should_aim = 0;
                    }
                    if (should_aim != 0) {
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
                backward_push = 0.041666668f;
                backward_yaw = FastAddRotations(((Hero *)g_hero_state)->f[0x98/4], 3.1415927f);
                if ((*(s32*)&g_pad_pressed_flags) & 8) {
                    backward_push = 0.050000004f;
                }
                ((Hero *)g_hero_state)->f[0xF0/4] = (f32) (((Hero *)g_hero_state)->f[0xF0/4] + (math_fast_sin_or_cos_a(backward_yaw) * backward_push));
                ((Hero *)g_hero_state)->f[0xF4/4] = (f32) (((Hero *)g_hero_state)->f[0xF4/4] + (math_fast_sin_or_cos_b(backward_yaw) * backward_push));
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
    case 0x13:                                      /* switch 1 */
        if ((((Hero *)g_hero_state)->i[0xC2C/4] != 0) || (((Hero *)g_hero_state)->f[0xC38/4] < (f32) g_hero_l20_action_table[((Hero *)g_hero_state)->h[0xBFC/2]].w[0x20/4])) {
            ((Hero *)g_hero_state)->c[0x1239] = 2;
        }
        if (((Hero *)g_hero_state)->b[0x1492] != 0) {
            hero_steer_reference_point();
            break;
        }
        attack_target = ((Hero *)g_hero_state)->i[0xBE4/4];
        ((Hero *)g_hero_state)->f[0x1B0/4] = 0.0f;
        attack_entry = (((Hero *)g_hero_state)->h[0xBFC/2] * 0x2C) + (s32)g_hero_l20_action_table;
        if ((attack_target != 0) && (((Hero *)g_hero_state)->i[0x1B8/4] < 4)) {
            position_s13 = ((void*)g_hero_state) + 0x80;
            target_gap = vec_distance_xy(attack_target + 0x10, (s32) position_s13);
            if ((*(s32*)&g_hero_l20_lock_flag_a) != 0) {
                target_gap = fast_vec_dist(((Hero *)g_hero_state)->i[0xBE4/4] + 0x10, (s32) position_s13);
            }
            target_gap = target_gap - 0.5f;
            if (target_gap < 0.0f) {
                target_gap = 0.0f;
            }
            attack_kind = M2C_FIELD(attack_entry, s32* , 4);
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
                    ((Hero *)g_hero_state)->f[0xBF4/4] = lunge_scale;
                }
            }
        }
        attack_kind_2 = M2C_FIELD(attack_entry, s32* , 4);
        switch (attack_kind_2) {
        case 0:
            if (((Hero *)g_hero_state)->f[0xC38/4] < 18.0f) {
                ((Hero *)g_hero_state)->f[0x1B0/4] = ((Hero *)g_hero_state)->f[0xBF4/4] * 0.07333334f;
            }
            break;
        case 1:
            anim_frame_s13 = ((Hero *)g_hero_state)->f[0xC38/4];
            if ((((Hero *)g_hero_state)->i[0xC2C/4] != 0) || (anim_frame_s13 < 9.0f)) {
                if (anim_frame_s13 > 8.0f) {
                    ((Hero *)g_hero_state)->f[0x1B0/4] = ((Hero *)g_hero_state)->f[0xBF4/4] * 0.050000004f;
                } else if (anim_frame_s13 > 7.0f) {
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
            turn_needed_s13 = hero_get_direction_angle_delta((s32)(g_hero_state + 0xBC0), 0);
        } else {
            turn_needed_s13 = fast_subtract_rotations(((Hero *)g_hero_state)->f[0xBEC/4], ((Hero *)g_hero_state)->f[0x98/4]);
        }
        turn_amount_s13 = math_fabs(turn_needed_s13);
        if ((M2C_FIELD(attack_entry, s32* , 4) == 1) && (turn_needed_s13 > 0.0f)) {
            ((Hero *)g_hero_state)->f[0xC20/4] = (f32) (1.0f / (turn_amount_s13 + 1.0f));
        }
        ((Hero *)g_hero_state)->f[0x1A0/4] = (f32) ((Hero *)g_hero_state)->f[0xBEC/4];
        qcopy(&((Hero *)g_hero_state)->q[0x190/16], &((Hero *)g_hero_state)->q[0xBC0/16]);
        hero_steer_heading(0, 0.05f, 0.2f, 0.2821616f);
    } else {
        should_aim_s13 = 1;
        if ((M2C_FIELD(attack_entry, s32* , 4) == 1) && (((Hero *)g_hero_state)->i[0xC2C/4] == 0) && (((Hero *)g_hero_state)->f[0xC38/4] > 7.0f)) {
            should_aim_s13 = 0;
        }
        if (should_aim_s13 != 0) {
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
            velocity_s13 = ((void*)g_hero_state) + 0xF0;
            hero_apply_mode_transform((s32) velocity_s13, (s32) velocity_s13, 0.015000001f);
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
        hit_start_frame = 0xA;
        trail_switch_frame = 0x12;
        state_frames_s1f = ((Hero *)g_hero_state)->i[0x1B8/4];
        ((Hero *)g_hero_state)->f[0x1B0/4] = 0.0f;
        if (state_frames_s1f > hit_start_frame) {
            if (state_frames_s1f < 0x12) {
                ((Hero *)g_hero_state)->f[0x1B0/4] = 0.3f;
            }
        }
        if ((((Hero *)g_hero_state)->i[0x1B8/4] == 8) && (((Hero *)g_hero_state)->f[0x184/4] < 0.33333334f)) {
            trail_history = ((void*)g_hero_state) + 0x18E0;
            level_init_pending_slot((s32) ((Hero *)g_hero_state)->ptr[0x2290/4], (s32) trail_history);
            level_append_record_to_table((s32) trail_history, 0x30, 2, 0.0f);
            level_append_record_to_table((s32) trail_history, 0x17, 4, 0.0f);
            level_append_record_to_table((s32) trail_history, 0xC, 6, 0.0f);
        }
        trail_mode = (((Hero *)g_hero_state)->i[0x1B8/4] > trail_switch_frame) ? 5 : 0;
        moby_update_transform_history_followers((s32) (((void*)g_hero_state) + 0x18E0), trail_mode);
        if (((Hero *)g_hero_state)->b[0x1492] != 0) {
            state_frames_air_s1f = ((Hero *)g_hero_state)->i[0x1B8/4];
            if ((state_frames_air_s1f > hit_start_frame) && (state_frames_air_s1f < 0x11) && (((Hero *)g_hero_state)->f[0x178/4] < 0.14166668f)) {
                ((Hero *)g_hero_state)->f[0xF0/4] = (f32) (((Hero *)g_hero_state)->f[0xF0/4] + (math_fast_sin_or_cos_a(((Hero *)g_hero_state)->f[0x98/4]) * 0.020000001f));
                ((Hero *)g_hero_state)->f[0xF4/4] = (f32) (((Hero *)g_hero_state)->f[0xF4/4] + (math_fast_sin_or_cos_b(((Hero *)g_hero_state)->f[0x98/4]) * 0.020000001f));
                qcopy(&((Hero *)g_hero_state)->q[0x140/16], &((Hero *)g_hero_state)->q[0xF0/16]);
            }
            hero_steer_reference_point();
        } else {
            if (((Hero *)g_hero_state)->i[0x1B8/4] > hit_start_frame) {
                hero_approach_speed(0.05277778f, 0.025f);
            }
            if (((Hero *)g_hero_state)->i[0xBE8/4] != 0) {
                hero_compute_push_direction(((Hero *)g_hero_state)->f[0xBEC/4]);
            } else {
                hero_compute_push_direction(99999.0f);
            }
        }
        if (((Hero *)g_hero_state)->u[0x2294/4] == 0x1F) {
            state_frames_hit_s1f = ((Hero *)g_hero_state)->i[0x1B8/4];
            if ((state_frames_hit_s1f > hit_start_frame) && (state_frames_hit_s1f < 0x16)) {
                weapon_moby = ((Hero *)g_hero_state)->ptr[0x1220/4];
                if (weapon_moby != 0) {
                    position_s1f = ((void*)g_hero_state) + 0x80;
                    v30[0] = 2.0f * math_fast_sin_or_cos_a(((Hero *)g_hero_state)->f[0x98/4]);
                    v30[1] = 2.0f * math_fast_sin_or_cos_b(((Hero *)g_hero_state)->f[0x98/4]);
                    v30[2] = 1.3f;
                    make_hit_descriptor((s32)((TI128*)v0), (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0x30000, 3.0f, (s32) ((TI128*)v30));
                    (*(u8*)((u8*)v10+9)) = 3;
                    v0[3] = 5627.925f;
                    (*(u8*)((u8*)v10+8)) = 0;
                    swing_angle = ((Hero *)g_hero_state)->f[0x98/4];
                    (*(u16*)((u8*)v10+10)) = M2C_FIELD(weapon_moby, u16* , 0xAA);
                    v40[0] = math_fast_sin_or_cos_a(swing_angle) * 0.8f;
                    swing_offset_y = math_fast_sin_or_cos_b(swing_angle) * 0.8f;
                    v40[2] = 0.55f;
                    v40[1] = swing_offset_y;
                    FastVecAdd((s32) &v40[0], (s32) &v40[0], (s32) position_s1f);
                    part_emit_effects_at_nearby_mobys((s32) weapon_moby, coll_process_hit(0.8f, (s32) &v40[0], 0, (s32) weapon_moby, (s32)((TI128*)v0)));
                    swing_angle = FastAddRotations(((Hero *)g_hero_state)->f[0x98/4], -0.8726647f);
                    v40[0] = math_fast_sin_or_cos_a(swing_angle) * 0.8f;
                    swing_offset_y_2 = math_fast_sin_or_cos_b(swing_angle) * 0.8f;
                    v40[2] = 0.55f;
                    v40[1] = swing_offset_y_2;
                    FastVecAdd((s32) &v40[0], (s32) &v40[0], (s32) position_s1f);
                    part_emit_effects_at_nearby_mobys((s32) weapon_moby, coll_process_hit(0.8f, (s32) &v40[0], 0, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], (s32)((TI128*)v0)));
                    swing_angle = FastAddRotations(((Hero *)g_hero_state)->f[0x98/4], 0.8726647f);
                    v40[0] = math_fast_sin_or_cos_a(swing_angle) * 0.8f;
                    swing_offset_y_3 = math_fast_sin_or_cos_b(swing_angle) * 0.8f;
                    v40[2] = 0.55f;
                    v40[1] = swing_offset_y_3;
                    FastVecAdd((s32) &v40[0], (s32) &v40[0], (s32) position_s1f);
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
        force_slide_fx = 0;
        if ((((Hero *)g_hero_state)->b[0x1494] != 0) && (((Hero *)g_hero_state)->f[0x24C4/4] < 0.25f)) {
            force_slide_fx = 1;
        }
        if ((((Hero *)g_hero_state)->b[0x22B9] != 0) || (force_slide_fx != 0)) {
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
            old_stick_angle = ReadPadFloatHistory(1);
            if ((FastDiffRots(old_stick_angle, ReadPadFloatHistory(7)) > 1.9198624f) && (math_fabs(((Hero *)g_hero_state)->f[0x1A8/4]) > 1.2217306f) && (((Hero *)g_hero_state)->f[0x24B8/4] == 1.0f)) {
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
            pending_impulse = ((void*)g_hero_state) + 0xA60;
            hero_build_move_impulse(0.7f, 0.0f);
            (*(TI128*)v0) = ((Hero *)g_hero_state)->q[0xA60/16];
            forward_speed = ((Hero *)g_hero_state)->f[0x1B0/4] + hero_get_speed_along_forward((s32)((TI128*)v0));
            ((Hero *)g_hero_state)->f[0x1B0/4] = forward_speed;
            if (forward_speed < 0.011666667f) {
                ((Hero *)g_hero_state)->f[0x1B0/4] = 0.011666667f;
            }
            vec_clear_128((s32) pending_impulse);
        }
        accel_factor = 1.0f;
        if (((Hero *)g_hero_state)->h[0x1454/2] != 0) {
            hero_update_turn_from_anim();
        } else {
            ((Hero *)g_hero_state)->f[0x1458/4] = (f32) ((Hero *)g_hero_state)->f[0x98/4];
            qcopy(&((Hero *)g_hero_state)->q[0x1440/16], &((Hero *)g_hero_state)->q[0x0/16]);
            if ((((Hero *)g_hero_state)->i[0x2298/4] == 1) && (((Hero *)g_hero_state)->b[0x40F] == 0) && (((Hero *)g_hero_state)->b[0x22BA] == 0)) {
                hero_steer_heading(0, 0.02f, 0.17f, 0.16580631f);
            } else {
                abs_heading_error_s2 = math_fabs(((Hero *)g_hero_state)->f[0x1A8/4]);
                if (((((Hero *)g_hero_state)->f[0x24B8/4] < 0.9f) || ((((Hero *)g_hero_state)->b[0x22BA] != 0) && (((Hero *)g_hero_state)->b[0x40F] == 0))) && (abs_heading_error_s2 > 0.78539824f)) {
                    accel_factor = 0.0f;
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
        speed_accel = accel_factor * 0.005f;
        decel_s2 = 0.0055555557f;
        if (((Hero *)g_hero_state)->b[0x40F] != 0) {
            skid_speed_scale = 2.617994f - ((Hero *)g_hero_state)->f[0x1A8/4];
            if (skid_speed_scale > 1.0f) {
                skid_speed_scale = 1.0f;
            }
            if (skid_speed_scale < 0.2f) {
                skid_speed_scale = 0.2f;
            }
            decel_s2 = 0.004722222f;
            ((Hero *)g_hero_state)->f[0x1B0/4] = (f32) (((Hero *)g_hero_state)->f[0x1B0/4] * skid_speed_scale);
        }
        abs_heading_error_2 = math_fabs(((Hero *)g_hero_state)->f[0x1A8/4]);
        if ((((Hero *)g_hero_state)->f[0x24B8/4] < 0.75f) && (abs_heading_error_2 > 0.6108653f)) {
            turn_speed_scale = 1.0f - (abs_heading_error_2 * 0.4f);
            if (turn_speed_scale < 0.0f) {
                turn_speed_scale = 0.0f;
            }
            ((Hero *)g_hero_state)->f[0x1B0/4] = (f32) (((Hero *)g_hero_state)->f[0x1B0/4] * turn_speed_scale);
        }
        hero_approach_speed(speed_accel, decel_s2);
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
    case 0x7B:                                      /* switch 1 */
        snd_update_slot_object(4, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0xD);
        hero_resolve_stick_direction(1.0f, 0);
        ((Hero *)g_hero_state)->f[0x1B0/4] = 0.19166668f;
        pad_clamp_stick_to_unit_range((s32)((TI128*)v0), (s32) (((void*)g_hero_state) + 0x9F0), 0.17f);
        turn_input = (((Hero *)g_hero_state)->f[0x24B8/4] * 0.020362178f) * v0[0];
        if ((*(s32*)&g_hero_l20_lock_flag_a) == 0) {
            if (((Hero *)g_hero_state)->i[0x1B8/4] < 0x3C) {
                turn_input *= 0.1f;
                ((Hero *)g_hero_state)->f[0x1B0/4] = 0.5f;
            }
        }
        if (((Hero *)g_hero_state)->f[0x24B8/4] > 0.2f) {
            hero_rotate_matrix(0.0f, 0.0f, turn_input);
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
            for (hit_index = 0; hit_index < hit_count; hit_index++) {
                if (moby_is_in_special_class_range(((s32 *)g_special_moby_table)[hit_index]) != 0) {
                    part_queue_impact_effect(((s32 *)g_special_moby_table)[hit_index], (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0x10000, (s32) (((void*)g_hero_state) + 0x80), (s32) ((TI128*)v20), 1.0f);
                }
            }
        }
        cam_set_limits_first(0.017f, 0.3f);
        cam_set_limits_third(0.025f, 0.3f);
        cam_set_limits_fourth(0.03f, 0.27f);
        lean_from_turn = turn_input * 27.0f;
        if (lean_from_turn > 1.7f) {
            lean_from_turn = 1.7f;
        } else if (lean_from_turn < -1.7f) {
            lean_from_turn = -1.7f;
        }
        arm_lean_s7b = lean_from_turn * 0.5f;
        ((Hero *)g_hero_l20_state_alias)->f[0x60/4] = (f32) -lean_from_turn;
        ((Hero *)g_hero_l20_state_alias)->f[0x278/4] = arm_lean_s7b;
        ((Hero *)g_hero_l20_state_alias)->f[0x1C8/4] = arm_lean_s7b;
        break;
    case 0x2E:                                      /* switch 1 */
        hero_steer_reference_point();
        cam_set_limits_first(0.04f, 0.2f);
        cam_set_limits_second(0.04f, 0.2f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        anim_s2e = M2C_FIELD(hero_moby, u8* , 0x43);
        if (anim_s2e == 0x37) {
            heading_error_limit = 1.4f;
            clamped_heading_error = ((Hero *)g_hero_state)->f[0x1A8/4];
            if ((clamped_heading_error > 1.4f) || (heading_error_limit = -1.4f, (clamped_heading_error < -1.4f))) {
                clamped_heading_error = heading_error_limit;
            }
            ((Hero *)g_hero_l20_state_alias)->f[0x60/4] = (f32) (clamped_heading_error * -0.14f);
            ((Hero *)g_hero_l20_state_alias)->f[0x118/4] = (f32) (clamped_heading_error * 0.3f);
            ((Hero *)g_hero_l20_state_alias)->f[0x1C0/4] = (f32) (clamped_heading_error * -0.22f);
            ((Hero *)g_hero_l20_state_alias)->f[0x278/4] = (f32) (clamped_heading_error * 0.4f);
            ((Hero *)g_hero_l20_state_alias)->f[0x274/4] = (f32) (math_fabs(clamped_heading_error) * -0.09f);
            ((Hero *)g_hero_l20_state_alias)->f[0x270/4] = (f32) (math_fabs(clamped_heading_error) * 0.08f);
        } else if (anim_s2e == 0x66) {
            slide_angle = FastAddRotations(fast_subtract_rotations(mat_fast_helper_a(((Hero *)g_hero_state)->f[0x110/4], ((Hero *)g_hero_state)->f[0x114/4]), ((Hero *)g_hero_state)->f[0x98/4]), 3.1415927f);
            slide_tilt = ((Hero *)g_hero_state)->f[0x174/4] * 6.9813175f;
            if (slide_tilt > 0.43633235f) {
                slide_tilt = 0.43633235f;
            }
            slide_tilt_x = math_fast_sin_or_cos_a(slide_angle) * slide_tilt;
            slide_tilt_y = -math_fast_sin_or_cos_b(slide_angle);
            ((Hero *)g_hero_l20_state_alias)->f[0x114/4] = slide_tilt_x;
            ((Hero *)g_hero_l20_state_alias)->f[0x110/4] = (f32) (slide_tilt_y * slide_tilt);
        }
        if (((Hero *)g_hero_state)->h[0x34E/2] != 0) {
            wall_rate = 0.0069444445f;
            hero_apply_mode_transform((s32)(g_hero_state + 0xF0), (s32) (((void*)g_hero_state) + 0x110), wall_rate);
        } else {
            ((Hero *)g_hero_state)->f[0xF8/4] = 0.0f;
            hero_apply_mode_transform((s32) ((void*)g_hero_state) + 0xF0, (s32) ((void*)g_hero_state) + 0xF0, 0.041666668f);
            break;
        }
        break;
    case 0x30:                                      /* switch 1 */
        map_index = (*(s32*)&g_current_map_index);
        if (map_index == 0) {
            snd_update_slot_object(2, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0x13);
            map_index_now = g_current_map_index;
        } else {
            if (map_index != 1) {
                snd_update_slot_object(2, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 6);
            }
            map_index_now = (*(s32*)&g_current_map_index);
        }
        if ((u32) map_index_now < 2U) {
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
        prev_yaw = ((Hero *)g_hero_state)->f[0x98/4];
        hero_steer_heading(0, 0.033f, 0.3f, 0.069813184f);
        yaw_change = FastDiffRots(((Hero *)g_hero_state)->f[0x98/4], prev_yaw);
        vec_clear_128((s32) (((void*)g_hero_state) + 0xF0));
        hero_shrink_vector_by_amount(0.0019444445f);
        falling_speed = ((Hero *)g_hero_state)->f[0x118/4] - 0.013888889f;
        ((Hero *)g_hero_state)->f[0xF8/4] = falling_speed;
        if (falling_speed > -0.011111111f) {
            ((Hero *)g_hero_state)->f[0xF8/4] = -0.011111111f;
        }
        if (yaw_change > 0.023271061f) {
            yaw_change = 0.023271061f;
        }
        lean_amount = yaw_change * 9.0f;
        math_approach_with_velocity((s32) (((void*)g_hero_state) + 0x90), lean_amount * 0.5f, (s32) (((void*)g_hero_state) + 0xB54), 0.007f, 0.17f, 0.020362178f, 0);
        math_approach_with_velocity((s32) (((void*)g_hero_state) + 0x94), -((Hero *)g_hero_state)->f[0xB44/4], (s32) (((void*)g_hero_state) + 0xB58), 0.035f, 0.3f, 0.031997707f, 0);
        cam_set_limits_second(0.009f, 0.22f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        ((Hero *)g_hero_l20_state_alias)->f[0x118/4] = (f32) (lean_amount * 2.1f);
        ((Hero *)g_hero_l20_state_alias)->f[0x110/4] = (f32) (lean_amount * 3.5f);
        break;
    case 0x27:                                      /* switch 1 */
    case 0x28:                                      /* switch 1 */
    case 0x29:                                      /* switch 1 */
    case 0x2A:                                      /* switch 1 */
    case 0x3E:                                      /* switch 1 */
        state_s27 = ((Hero *)g_hero_state)->u[0x2294/4];
        if (((u32) (state_s27 - 0x28) >= 2U) && (state_s27 != 0x3E)) {
            snd_update_slot_object(0, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0);
        } else {
            voice_s27 = ((Hero *)g_hero_state)->i[0x242C/4];
            if (voice_s27 != -1) {
                voice_entry_s27 = (voice_s27 * 0x70) + (s32)g_sound_state;
                if (M2C_FIELD(voice_entry_s27, s32* , 0x88) == ((Hero *)g_hero_state)->ptr[0x2290/4]) {
                    if (M2C_FIELD(voice_entry_s27, u8* , 0x74) != 0) {
                        snd_stop_voice(voice_s27);
                    }
                }
            }
            ((Hero *)g_hero_state)->i[0x242C/4] = -1;
        }
        state_s27_launch = ((Hero *)g_hero_state)->u[0x2294/4];
        if ((state_s27_launch == 0x27) || (state_s27_launch == 0x2A)) {
            qcopy(v0, &((Hero *)g_hero_state)->q[0x80/16]);
            spray_angle = FastAddRotations(((Hero *)g_hero_state)->f[0x64C/4], math_random_signed_float_range(0.0f, 0.52359885f));
            spray_speed = math_random_float_range(0.06666667f, 0.116666675f);
            v10[0] = math_fast_sin_or_cos_a(spray_angle) * spray_speed;
            spray_vel_y = math_fast_sin_or_cos_b(spray_angle) * spray_speed;
            v10[2] = 0.0f;
            v10[1] = spray_vel_y;
            v10[2] = math_random_float_range(0.050000004f, 0.083333336f);
            v10[3] = -0.008333334f;
            part_spawn_white_flash((s32)((TI128*)v0), (s32) ((TI128*)v10), 0, -1.0f);
        }
        held_item = ((Hero *)g_hero_state)->ptr[0x1248/4];
        rail_steer_enabled = 0;
        item_has_rail_boost = (((LevelInfo *)g_item_l20_record_table)[g_item_slot_to_record[(s32)held_item]].x1C != 0);
        if ((s32)held_item == 0xD) {
            item_has_rail_boost = 0;
        }
        if (item_has_rail_boost != 0) {
            rail_steer_enabled = ((Hero *)g_hero_state)->b[0x22BA] != 0;
        }
        position_rail = ((void*)g_hero_state) + 0x80;
        find_nearest_path_point(((Hero *)g_hero_state)->i[0x630/4], (s32) position_rail, (s32) (((void*)g_hero_state) + 0x5D0), (s32) (((void*)g_hero_state) + 0x634), (s32) (((void*)g_hero_state) + 0x638), ((Hero *)g_hero_state)->i[0x654/4], 999.0f, 2.0f, 2.5f);
        if (((Hero *)g_hero_state)->i[0x660/4] != 0) {
            find_nearest_path_point(((Hero *)g_hero_state)->i[0x664/4], (s32) position_rail, (s32) (((void*)g_hero_state) + 0x610), (s32) (((void*)g_hero_state) + 0x668), (s32) (((void*)g_hero_state) + 0x66C), ((Hero *)g_hero_state)->i[0x670/4], 999.0f, 2.0f, 2.5f);
        }
        force_rail_drop = 0;
        if (((Hero *)g_hero_state)->f[0x31C/4] > 1.0699999f) {
            state_rail = ((Hero *)g_hero_state)->u[0x2294/4];
            if ((state_rail != 0x28) && (state_rail != 0x3E) && (((Hero *)g_hero_state)->i[0x660/4] == 0)) {
                force_rail_drop = ((Hero *)g_hero_state)->i[0x1BC/4] >= 0x1F;
            }
        }
        if (force_rail_drop != 0) {
            ((Hero *)g_hero_state)->i[0x6C8/4] = (s32) (((Hero *)g_hero_state)->i[0x6C8/4] + 1);
        } else {
            ((Hero *)g_hero_state)->i[0x6C8/4] = 0;
        }
        rail_end_frames = ((Hero *)g_hero_state)->i[0x640/4];
        if (((rail_end_frames != 0) && ((((Hero *)g_hero_state)->i[0x640/4] = rail_end_frames + 1) != 0)) || (force_rail_drop != 0)) {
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
                lookahead_distance = ((Hero *)g_hero_state)->f[0x170/4] * 30.0f;
                qcopy(v20, &((Hero *)g_hero_state)->q[0x80/16]);
                probe_segment = ((Hero *)g_hero_state)->i[0x634/4];
                probe_segment_pos = ((Hero *)g_hero_state)->f[0x638/4];
                lookahead_result = Spline_AdvanceByDistance(((Hero *)g_hero_state)->i[0x630/4], (s32) ((TI128*)v20), (s32) &probe_segment, (s32) &probe_segment_pos, ((Hero *)g_hero_state)->i[0x654/4], lookahead_distance);
                qcopy(v30, &((Hero *)g_hero_state)->q[0x80/16]);
                probe_segment = ((Hero *)g_hero_state)->i[0x634/4];
                probe_segment_pos = ((Hero *)g_hero_state)->f[0x638/4];
                if ((((lookahead_result | Spline_AdvanceByDistance(((Hero *)g_hero_state)->i[0x630/4], (s32) ((TI128*)v30), (s32) &probe_segment, (s32) &probe_segment_pos, ((Hero *)g_hero_state)->i[0x654/4], lookahead_distance + 0.1f)) == 0) || (((Hero *)g_hero_state)->i[0x654/4] != 0)) && (((Hero *)g_hero_state)->u[0x2294/4] == 0x27)) {
                    rail_bank = fast_subtract_rotations(((Hero *)g_hero_state)->f[0x64C/4], mat_fast_helper_a(v30[0] - v20[0], v30[1] - v20[1])) * 0.47f;
                    if (rail_bank > 0.78539824f) {
                        rail_bank = 0.78539824f;
                    }
                    if (rail_bank < -0.78539824f) {
                        rail_bank = -0.78539824f;
                    }
                    cam_set_limits_first(0.03f, 0.2f);
                    if (((Hero *)g_hero_state)->i[0x65C/4] != 0) {
                        (*(f32*)&g_hero_l20_signed_scalar) = -rail_bank;
                    } else {
                        (*(f32*)&g_hero_l20_signed_scalar) = rail_bank;
                    }
                }
            }
            state_rail_blend = ((Hero *)g_hero_state)->u[0x2294/4];
            if ((state_rail_blend != 0x28) && (state_rail_blend != 0x3E) && (state_rail_blend != 0x29)) {
                (*(f32*)&g_hero_speed_blend_value) = mat_fast_helper_a(vec_length_xy((s32) (((void*)g_hero_state) + 0x110)), ((Hero *)g_hero_state)->f[0x118/4]);
            }
            if (item_has_rail_boost != 0) {
                cam_damping = 0.3f;
                cam_set_limits_fourth(0.017f, cam_damping);
                cam_set_limits_second(0.027f, cam_damping);
                cam_set_limits_third(0.027f, cam_damping);
                rail_look_target = ((Hero *)g_hero_state)->i[0x6A8/4];
                if (rail_look_target != 0) {
                    FastVecSub((s32) ((TI128*)v20), rail_look_target + 0x10, (s32) (((void*)g_hero_state) + 0x80));
                    matrix_mul_vec3((s32) ((TI128*)v20), (s32) ((TI128*)v20), (s32) (((void*)g_hero_state) + 0x40));
                    look_yaw = mat_fast_helper_a(v20[0], v20[1]);
                    if (M2C_FIELD(((Hero *)g_hero_state)->ptr[0x2290/4], u8* , 0x42) == 0x31) {
                        look_yaw = fast_subtract_rotations(look_yaw, 1.5707965f);
                        look_scale = 0.2f;
                    } else {
                        look_yaw = fast_subtract_rotations(look_yaw, -1.5707965f);
                        look_scale = 0.5f;
                    }
                    ((Hero *)g_hero_l20_state_alias)->f[0x1C8/4] = (f32) (look_yaw * look_scale);
                    ((Hero *)g_hero_l20_state_alias)->f[0x278/4] = (f32) (look_yaw * cam_damping);
                } else {
                    anim_rail = M2C_FIELD(((Hero *)g_hero_state)->ptr[0x2290/4], u8* , 0x43);
                    if (anim_rail == 0x31) {
                        rail_arm_scale = 0.58823526f;
                        rail_arm_angle = FastAddRotations(-0.8203048f, ((Hero *)g_hero_state)->f[0x6A0/4]);
                        rail_arm_base = 0.73303837f;
                        ((Hero *)g_hero_l20_state_alias)->f[0x278/4] = rail_arm_angle;
                        ((Hero *)g_hero_l20_state_alias)->f[0x118/4] = FastAddRotations(rail_arm_base, ((Hero *)g_hero_state)->f[0x6A0/4] * rail_arm_scale);
                        ((Hero *)g_hero_l20_state_alias)->f[0x1C8/4] = FastAddRotations(rail_arm_base, ((Hero *)g_hero_state)->f[0x6A0/4] * rail_arm_scale);
                    } else if (anim_rail == 0x48) {
                        rail_arm_scale = 0.5f;
                        rail_arm_angle = FastAddRotations(0.13962635f, ((Hero *)g_hero_state)->f[0x6A0/4]);
                        rail_arm_base = -0.06981318f;
                        ((Hero *)g_hero_l20_state_alias)->f[0x278/4] = rail_arm_angle;
                        ((Hero *)g_hero_l20_state_alias)->f[0x118/4] = FastAddRotations(rail_arm_base, ((Hero *)g_hero_state)->f[0x6A0/4] * rail_arm_scale);
                        ((Hero *)g_hero_l20_state_alias)->f[0x1C8/4] = FastAddRotations(rail_arm_base, ((Hero *)g_hero_state)->f[0x6A0/4] * rail_arm_scale);
                    } else if (anim_rail == 0x47) {
                        rail_arm_scale = 0.58823526f;
                        rail_arm_angle = FastAddRotations(-0.8203048f, ((Hero *)g_hero_state)->f[0x6A0/4]);
                        rail_arm_base = 0.73303837f;
                        ((Hero *)g_hero_l20_state_alias)->f[0x278/4] = rail_arm_angle;
                        ((Hero *)g_hero_l20_state_alias)->f[0x118/4] = FastAddRotations(rail_arm_base, ((Hero *)g_hero_state)->f[0x6A0/4] * rail_arm_scale);
                        ((Hero *)g_hero_l20_state_alias)->f[0x1C8/4] = FastAddRotations(rail_arm_base, ((Hero *)g_hero_state)->f[0x6A0/4] * rail_arm_scale);
                    }
                }
            }
            next_rail_point = path_advance_index(((Hero *)g_hero_state)->i[0x630/4], ((Hero *)g_hero_state)->i[0x634/4], ((Hero *)g_hero_state)->i[0x648/4], ((Hero *)g_hero_state)->i[0x654/4]);
            FastVecSub((s32) ((TI128*)v20), (s32) &((TI128 *)((Hero *)g_hero_state)->ptr[0x630/4])[next_rail_point + 1], (s32)((TI128*)v0));
            if (FastVecLength((s32) ((TI128*)v20)) < 0.001f) {
                if (((Hero *)g_hero_state)->i[0x634/4] == next_rail_point) {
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
                state_rail_steer = ((Hero *)g_hero_state)->u[0x2294/4];
                if ((((u32) (state_rail_steer - 0x28) < 2U) && (((Hero *)g_hero_state)->b[0x49C] == 0)) || (state_rail_steer == 0x3E)) {
                    if (((Hero *)g_hero_state)->i[0x694/4] != 0) {
                        yaw_to_jump = mat_fast_helper_a(((Hero *)g_hero_state)->f[0x620/4] - ((Hero *)g_hero_state)->f[0x80/4], ((Hero *)g_hero_state)->f[0x624/4] - ((Hero *)g_hero_state)->f[0x84/4]);
                        if (FastDiffRots(((Hero *)g_hero_state)->f[0x98/4], yaw_to_jump) < 1.5707965f) {
                            ((Hero *)g_hero_state)->f[0x1A0/4] = yaw_to_jump;
                            hero_steer_heading(0, 0.04f, 0.2f, 0.10471977f);
                        }
                    }
                    if ((((Hero *)g_hero_state)->i[0x660/4] != 0) && (((Hero *)g_hero_state)->i[0x678/4] < 0x31)) {
                        FastVecSub((s32) ((TI128*)v20), (s32)((TI128*)v0), (s32) ((TI128*)v10));
                        hop_frames = ((Hero *)g_hero_state)->i[0x678/4] + 1;
                        ((Hero *)g_hero_state)->i[0x678/4] = hop_frames;
                        FastVecScale((s32) ((TI128*)v20), (s32) ((TI128*)v20), (f32) hop_frames * 0.020833334f);
                        prev_hop_fraction = (f32) (((Hero *)g_hero_state)->i[0x678/4] - 1) * 0.020833334f;
                        FastVecSub((s32) ((TI128*)v30), (s32)((TI128*)v0), (s32) ((TI128*)v10));
                        FastVecScale((s32) ((TI128*)v30), (s32) ((TI128*)v30), prev_hop_fraction);
                        ((Hero *)g_hero_state)->f[0x88/4] = (f32) (((Hero *)g_hero_state)->f[0x88/4] + (M2C_BITWISE(f32, v20[2]) - v30[2]));
                        FastVecAdd((s32) ((TI128*)v30), (s32) ((TI128*)v10), (s32) ((TI128*)v20));
                        FastVecSub((s32) ((TI128*)v20), (s32) ((TI128*)v30), (s32) (((void*)g_hero_state) + 0x80));
                        ((Hero *)g_hero_state)->f[0xF0/4] = v20[0];
                        ((Hero *)g_hero_state)->f[0xF4/4] = v20[1];
                        FastVecSub((s32) ((TI128*)v20), (s32)((TI128*)v0), (s32) (((void*)g_hero_state) + 0x5D0));
                        rail_height = ((Hero *)g_hero_state)->f[0x5D8/4];
                        hop_z = ((Hero *)g_hero_state)->f[0x88/4] + M2C_BITWISE(f32, v20[2]);
                        ((Hero *)g_hero_state)->f[0x88/4] = hop_z;
                        if (hop_z < rail_height) {
                            if (((Hero *)g_hero_state)->i[0x678/4] < 0x31) {
                                if (hop_z < rail_height) {
                                    ((Hero *)g_hero_state)->f[0x88/4] = rail_height;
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
                    steer_offset = 0.0f;
                    if ((((Hero *)g_hero_state)->f[0x24B8/4] > 0.2f) && (rail_steer_enabled != 0)) {
                        hero_resolve_stick_direction(1.0f, 0);
                        steer_offset = fast_subtract_rotations(((Hero *)g_hero_state)->f[0x1A0/4], ((Hero *)g_hero_state)->f[0x64C/4]);
                        if (steer_offset > 0.78539824f) {
                            steer_offset = 0.78539824f;
                        } else if (steer_offset < -0.78539824f) {
                            steer_offset = -0.78539824f;
                        }
                    }
                    math_approach_with_velocity((s32)(g_hero_state + 0x6A0), steer_offset, (s32)(g_hero_state + 0x6A4), 0.015f, 0.3f, 0.0f, 0);
                    ApproachValue((s32)(g_hero_state + 0x680), 0.20000002f, 0.004166667f);
                    ahead_segment = ((Hero *)g_hero_state)->i[0x634/4];
                    ahead_segment_pos = ((Hero *)g_hero_state)->f[0x638/4];
                    qcopy(v20, &((Hero *)g_hero_state)->q[0x80/16]);
                    Spline_AdvanceByDistance(((Hero *)g_hero_state)->i[0x630/4], (s32) ((TI128*)v20), (s32) &ahead_segment, (s32) &ahead_segment_pos, ((Hero *)g_hero_state)->i[0x654/4], 0.3f);
                    slope_angle = mat_fast_helper_a(vec_distance_xy((s32)(g_hero_state + 0x5D0), (s32) ((TI128*)v20)), M2C_BITWISE(f32, v20[2]) - ((Hero *)g_hero_state)->f[0x5D8/4]);
                    if (slope_angle > 0.0f) {
                        slope_speed_target = slope_angle * -0.07957746f;
                        if (slope_angle > 0.26179942f) {
                            ((Hero *)g_hero_state)->i[0x67C/4] = 0;
                        } else if ((slope_angle < 0.13962635f) && (((Hero *)g_hero_state)->i[0x67C/4] == 0)) {
                            ((Hero *)g_hero_state)->i[0x67C/4] = -1;
                        }
                    } else {
                        slope_speed_target = -slope_angle * 0.38197184f;
                        if (slope_angle < -0.19198623f) {
                            ((Hero *)g_hero_state)->i[0x67C/4] = 1;
                        } else if ((slope_angle > -0.122173056f) && (((Hero *)g_hero_state)->i[0x67C/4] == 1)) {
                            ((Hero *)g_hero_state)->i[0x67C/4] = -1;
                        }
                    }
                    if (((Hero *)g_hero_state)->f[0x674/4] < slope_speed_target) {
                        ApproachValue((s32) (((void*)g_hero_state) + 0x674), slope_speed_target, 0.0022222223f);
                    } else {
                        ApproachValue((s32) (((void*)g_hero_state) + 0x674), slope_speed_target, 0.00055555557f);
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
                    position_rail_snap = ((void*)g_hero_state) + 0x80;
                    FastVecSub((s32) ((TI128*)v20), (s32) rail_point, (s32) position_rail_snap);
                    tether_distance = -FastVecLength((s32) ((TI128*)v20));
                    math_spring_float_to_goal((s32) &tether_distance, (s32) (((void*)g_hero_state) + 0x6AC), 0.0f, 0.03f, 0.3f, 0.116666675f);
                    rail_gap = FastVecLength((s32) ((TI128*)v20));
                    if (rail_gap < ((Hero *)g_hero_state)->f[0x6AC/4]) {
                        ((Hero *)g_hero_state)->f[0x6AC/4] = rail_gap;
                    }
                    tether_limit = ((Hero *)g_hero_state)->f[0x6AC/4];
                    if (tether_limit < rail_gap) {
                        vec_scale_to_length((s32) ((TI128*)v20), (s32) ((TI128*)v20), tether_limit);
                    }
                    FastVecAdd((s32) position_rail_snap, (s32) position_rail_snap, (s32) ((TI128*)v20));
                    z_snap = ((Hero *)g_hero_state)->f[0x88/4];
                    rail_z_snap = ((Hero *)g_hero_state)->f[0x5D8/4];
                    if (z_snap < rail_z_snap) {
                        if (((Hero *)g_hero_state)->f[0x31C/4] < 1.0f) {
                            if (z_snap < rail_z_snap) {
                                ((Hero *)g_hero_state)->f[0x88/4] = rail_z_snap;
                            }
                        }
                    }
                }
                if (((Hero *)g_hero_state)->u[0x2294/4] == 0x2A) {
                    if (((Hero *)g_hero_state)->i[0x1B8/4] < 0x14) {
                        hit_angle = FastAddRotations(((Hero *)g_hero_state)->f[0x64C/4], math_random_signed_float_range(0.3490659f, 0.6108653f));
                        v50[0] = math_fast_sin_or_cos_a(hit_angle);
                        v50[1] = math_fast_sin_or_cos_b(hit_angle);
                        v50[2] = 0.0f;
                        make_hit_descriptor((s32) ((TI128*)v20), (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0x10000, 1.0f, (s32) &v50[0]);
                        qcopy(v60, &((Hero *)g_hero_state)->q[0x80/16]);
                        v60[2] += 0.6f;
                        coll_process_hit(1.0f, (s32) ((TI128*)v60), 0x10, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], (s32) ((TI128*)v20));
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
        FastVecSub((s32) ((TI128*)v60), (s32)(g_hero_state + 0x560), (s32)(g_hero_state + 0x550));
        vec_clear_128((s32)(g_hero_state + 0xF0));
        if (((Hero *)g_hero_state)->u[0x2294/4] == 0x19) {
            FastVecCross((s32) &v40[0], (s32)(g_hero_state + 0x2C0), (s32) ((TI128*)v60));
        } else {
            FastVecCross((s32) &v40[0], (s32) ((TI128*)v60), (s32)(g_hero_state + 0x2C0));
        }
        vec_scale_to_length((s32) &v40[0], (s32) &v40[0], 0.2f);
        FastVecAdd((s32) &v50[0], (s32)(g_hero_state + 0x80), (s32) &v40[0]);
        if ((hero_find_ledge_grab((s32)(g_hero_state + 0x80), (s32)(g_hero_state + 0x90), 0) != 0) && (hero_find_ledge_grab((s32) &v50[0], (s32)(g_hero_state + 0x90), (s32)((TI128*)v0)) != 0)) {
            FastVecSub((s32)(g_hero_state + 0xF0), (s32)((TI128*)v0), (s32)(g_hero_state + 0x80));
            table_offset = FloatToInt(((Hero *)g_hero_state)->f[0xC38/4]) * 4;
            speed_table = (s32)g_hero_state_machine_bytes;
            vec_scale_to_length((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), *(f32*)(table_offset + speed_table) * 0.5f);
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
            glide_pitch = 0.0f;
            if (((Hero *)g_hero_state)->f[0x31C/4] > 4.0f) {
                glide_pitch = 0.43633235f;
            }
            qcopy(v0, &((Hero *)g_hero_state)->q[0x90/16]);
            math_approach_with_velocity((s32) &v0[1], glide_pitch, (s32) (((void*)g_hero_state) + 0xA4), 0.02f, 0.3f, 0.043633237f, 0);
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
        velocity_s2c = ((void*)g_hero_state) + 0xF0;
        hero_apply_mode_pose_offsets();
        hero_build_move_impulse(0.7f, 0.0f);
        hero_apply_mode_transform((s32) velocity_s2c, (s32) velocity_s2c, ((Hero *)g_hero_state)->f[0xA80/4]);
        if (cam_get_view_space_height((s32) velocity_s2c) < -0.8333334f) {
            cam_set_view_space_height((s32) velocity_s2c, (s32) velocity_s2c, -0.8333334f);
        }
        break;
    case 0x74:                                      /* switch 1 */
        ((Hero *)g_hero_state)->c[0x22BC] = 1;
        velocity_s74 = ((void*)g_hero_state) + 0xF0;
        ApproachValue((s32) (((void*)g_hero_state) + 0xA88), ((Hero *)g_hero_state)->f[0xA90/4], 0.0024240687f);
        ApproachValue((s32) (((void*)g_hero_state) + 0xA8C), ((Hero *)g_hero_state)->f[0xA94/4], 0.0024240687f);
        hero_start_pose_offset(((Hero *)g_hero_state)->f[0xA88/4], ((Hero *)g_hero_state)->f[0xA8C/4], 0.0f);
        func_L00_002EE4D8((s32) velocity_s74, (s32) velocity_s74, vec_length_xy((s32) velocity_s74) * 0.9f);
        hero_apply_mode_transform((s32) velocity_s74, (s32) velocity_s74, ((Hero *)g_hero_state)->f[0xA80/4]);
        if (cam_get_view_space_height((s32) velocity_s74) < -0.8333334f) {
            cam_set_view_space_height((s32) velocity_s74, (s32) velocity_s74, -0.8333334f);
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
            velocity_s82 = ((void*)g_hero_state) + 0xF0;
            cam_offset_point_in_view_space((s32) velocity_s82, (s32) velocity_s82, 0.025f);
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
        vertical_velocity_s82 = cam_get_view_space_height((s32)(g_hero_state + 0xF0));
        if ((((Hero *)g_hero_state)->f[0x5B0/4] > 25.0f) && (((Hero *)g_hero_state)->h[0x5BE/2] < 0x5A) && (vertical_velocity_s82 < 0.0f) && (ground_height_s82 = ((Hero *)g_hero_state)->f[0x31C/4], (ground_height_s82 < 1.2f))) {
            vertical_scale_s82 = (ground_height_s82 - 0.25f) * 1.0526315f;
            ((Hero *)g_hero_state)->h[0x5BE/2] = (s16) ((u16) ((Hero *)g_hero_state)->h[0x5BE/2] + 1);
            if (vertical_scale_s82 < 0.0f) {
                vertical_scale_s82 = 0.0f;
            }
            cam_set_view_space_height((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), vertical_velocity_s82 * vertical_scale_s82);
            if (((Hero *)g_hero_state)->f[0x31C/4] < 0.25f) {
                math_spring_float_to_goal((s32)(g_hero_state + 0x88), (s32)(g_hero_state + 0x5B4), ((Hero *)g_hero_state)->f[0x318/4] + 0.25f, 0.027f, 0.3f, 0.083333336f);
            }
        } else if (vertical_velocity_s82 > 0.0f) {
            ((Hero *)g_hero_state)->h[0x5BE/2] = 0;
        }
        (*(f32*)&g_camera_l20_view_height) = cam_get_view_space_height((s32)(g_hero_state + 0xF0));
        hero_apply_mode_pose_offsets();
        hero_resolve_stick_direction(((Hero *)g_hero_state)->f[0x24B8/4] * 0.20000002f, 0);
        if (((Hero *)g_hero_state)->f[0x24B8/4] < 0.2f) {
            ((Hero *)g_hero_state)->f[0x1A0/4] = (f32) ((Hero *)g_hero_state)->f[0x98/4];
        }
        hero_steer_heading(0, 0.027f, 0.3f, ((Hero *)g_hero_state)->f[0x24B8/4] * 0.087266475f);
        approach_rate = 0.0013888889f;
        if (((Hero *)g_hero_state)->f[0x24B8/4] < 0.2f) {
            approach_rate = 0.00055555557f;
        }
        ApproachHeroVelocity(approach_rate);
        break;
    case 0x8:                                       /* switch 1 */
        if (hero_slot_item_id(3) == 2) {
            voice_s8 = ((Hero *)g_hero_state)->i[0x243C/4];
            if (voice_s8 != -1) {
                voice_entry_s8 = (voice_s8 * 0x70) + (s32)g_sound_state;
                if ((M2C_FIELD(voice_entry_s8, s32* , 0x88) == ((Hero *)g_hero_state)->ptr[0x2290/4]) && (M2C_FIELD(voice_entry_s8, u8* , 0x74) != 0)) {
                    snd_stop_voice(voice_s8);
                }
            }
            ((Hero *)g_hero_state)->i[0x243C/4] = -1;
            snd_update_slot_object(3, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 2);
        } else {
            voice_s8_alt = ((Hero *)g_hero_state)->i[0x2438/4];
            if (voice_s8_alt != -1) {
                voice_entry_s8_alt = (voice_s8_alt * 0x70) + (s32)g_sound_state;
                if ((M2C_FIELD(voice_entry_s8_alt, s32* , 0x88) == ((Hero *)g_hero_state)->ptr[0x2290/4]) && (M2C_FIELD(voice_entry_s8_alt, u8* , 0x74) != 0)) {
                    snd_stop_voice(voice_s8_alt);
                }
            }
            ((Hero *)g_hero_state)->i[0x2438/4] = -1;
            snd_update_slot_object(4, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0xD);
        }
        stick_turn_scale = 0.050000004f;
        if (((Hero *)g_hero_state)->i[0x1338/4] == 3) {
            stick_turn_scale = 0.083333336f;
        }
        sink_scale = 0.72f;
        sink_scale_override = ((Hero *)g_hero_state)->f[0x24C8/4];
        if (((Hero *)g_hero_state)->b[0x24EF] != 0) {
            stick_turn_scale = 0.12833333f;
            sink_scale = 0.98640007f;
        }
        if (sink_scale_override != 0.0f) {
            sink_scale = sink_scale_override;
        }
        velocity_s8 = ((void*)g_hero_state) + 0xF0;
        vertical_speed_s8 = cam_get_view_space_height((s32) velocity_s8);
        hero_resolve_stick_direction(stick_turn_scale, 0);
        hero_steer_heading(0, 0.025f, 0.3f, 0.20943955f);
        hero_approach_speed(0.004166667f, 0.0019444445f);
        hero_compute_push_direction(99999.0f);
        hero_apply_mode_pose_offsets();
        cam_project_vector_onto_view_plane((s32) velocity_s8, (s32) velocity_s8);
        math_spring_float_to_goal((s32) &vertical_speed_s8, (s32) (((void*)g_hero_state) + 0xA98), -stick_turn_scale * sink_scale, 0.025f, 0.3f, 0.28333336f);
        hero_apply_mode_transform((s32) velocity_s8, (s32) velocity_s8, -vertical_speed_s8);
        hero_z_s8 = ((Hero *)g_hero_state)->f[0x88/4];
        if (hero_z_s8 < ((Hero *)g_hero_state)->f[0x490/4]) {
            ApproachValue((s32) (((void*)g_hero_state) + 0x490), hero_z_s8, 0.06666667f);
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
            anim_frame_s12 = ((Hero *)g_hero_state)->f[0xC38/4];
            if ((anim_frame_s12 >= 4.0f) && (anim_frame_s12 <= 7.0f)) {
                EmitHeroRandomizedMotionEffects(7, 0, 0);
            }
        }
        jump_start_frame = ((Hero *)g_hero_state)->h[0x4AC/2];
        jump_state_frames = ((Hero *)g_hero_state)->i[0x1B8/4];
        if (jump_state_frames == jump_start_frame) {
            qcopy(&((Hero *)g_hero_state)->q[0x460/16], &((Hero *)g_hero_state)->q[0x80/16]);
        }
        if ((((Hero *)g_hero_state)->b[0x49C] != 0) || ((jump_state_frames < jump_start_frame) && (state_jump = ((Hero *)g_hero_state)->u[0x2294/4], (state_jump != 0xB)) && (state_jump != 0x10) && (state_jump != 0xC) && (state_jump != 0x11) && (state_jump != 0x1B) && (state_jump != 0x89) && (state_jump != 0x48))) {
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
                    state_frames_s09 = ((Hero *)g_hero_state)->i[0x1B8/4];
                    if (state_frames_s09 < (((Hero *)g_hero_state)->h[0x4AC/2] + 4)) {
                        cam_offset_point_by_side_direction((s32) (((void*)g_hero_state) + 0xF0), (s32) (((void*)g_hero_state) + 0xF0), (f32) state_frames_s09 * 0.0044444446f);
                    }
                }
                if (((Hero *)g_hero_state)->u[0x2294/4] == 0xA) {
                    state_frames_s10 = ((Hero *)g_hero_state)->i[0x1B8/4];
                    if (state_frames_s10 < 0x22) {
                        cam_offset_point_by_side_direction((s32) (((void*)g_hero_state) + 0xF0), (s32) (((void*)g_hero_state) + 0xF0), (f32) state_frames_s10 * 0.014722222f);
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
                velocity_s12 = ((void*)g_hero_state) + 0xF0;
                capped_speed = vec_length_xy((s32) velocity_s12);
                if (capped_speed > 0.06166667f) {
                    capped_speed = 0.06166667f;
                }
                vec_fast_normalize_helper((s32) velocity_s12, (s32) velocity_s12, capped_speed);
            }
        }
        ground_z = ((Hero *)g_hero_state)->f[0x318/4];
        tracked_z = ((Hero *)g_hero_state)->f[0x490/4];
        if (tracked_z < ground_z) {
            raised_tracked_z = tracked_z + 0.10000001f;
            ((Hero *)g_hero_state)->f[0x490/4] = raised_tracked_z;
            if (ground_z < raised_tracked_z) {
                ((Hero *)g_hero_state)->f[0x490/4] = ground_z;
            }
        }
        hero_z = ((Hero *)g_hero_state)->f[0x88/4];
        if (hero_z < ((Hero *)g_hero_state)->f[0x490/4]) {
            ((Hero *)g_hero_state)->f[0x490/4] = hero_z;
        }
        if ((((Hero *)g_hero_state)->h[0x4AC/2] < ((Hero *)g_hero_state)->i[0x1B8/4]) && (cam_get_view_space_height((s32) (((void*)g_hero_state) + 0xF0)) < 0.001f) && ((((Hero *)g_hero_state)->b[0x49D] == 0) || (((Hero *)g_hero_state)->i[0x1B8/4] > ((Hero *)g_hero_state)->i[0x434/4])) && ((((Hero *)g_hero_state)->u[0x2294/4] != 0xE) || (((Hero *)g_hero_state)->i[0x1B8/4] >= 0x12))) {
            landing_param = ((Hero *)g_hero_state)->f[0x458/4];
            ((Hero *)g_hero_state)->b[0x49E] = 1U;
            if (landing_param != 0.0f) {
                ((Hero *)g_hero_state)->f[0x520/4] = landing_param;
            }
        }
        if (((Hero *)g_hero_state)->b[0x22B4] == 0) {
            hero_apply_mode_pose_offsets();
        }
        if (((Hero *)g_hero_state)->b[0x22B4] == 1) {
            UpdateHeroMotionResponseParameters();
        }
        state_air = ((Hero *)g_hero_state)->u[0x2294/4];
        if ((state_air == 0x10) || (state_air == 0xD)) {
            moby_update_transform_history_followers((s32) (((void*)g_hero_state) + 0x18E0), (((Hero *)g_hero_state)->i[0x1B8/4] < 0xD) ? 0 : 2);
        }
        if (((Hero *)g_hero_state)->u[0x2294/4] == 0x81) {
            moby_update_transform_history_followers((s32) (((void*)g_hero_state) + 0x18E0), (((Hero *)g_hero_state)->i[0x1B8/4] < 0xE) ? 0 : 2);
        }
        if (((Hero *)g_hero_state)->u[0x2294/4] == 0x10) {
            if (((Hero *)g_hero_state)->i[0x1B8/4] >= 9) {
                if (((Hero *)g_hero_state)->f[0xC38/4] < 28.0f) {
                    hero_build_relative_point((s32)((TI128*)v0), 1, 0.8f, 0.0f, 0.3f);
                    swing_hit_count = coll_process_hit(0.9f, (s32)((TI128*)v0), 0, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0);
                    if (swing_hit_count != 0) {
                        FastVecScale((s32) ((TI128*)v10), (s32) (((void*)g_hero_state) + 0x110), 7.0f);
                        for (swing_hit_index = 0; swing_hit_index < swing_hit_count; swing_hit_index++) {
                            if (moby_is_in_special_class_range(((s32 *)g_special_moby_table)[swing_hit_index]) != 0) {
                                part_queue_impact_effect(((s32 *)g_special_moby_table)[swing_hit_index], (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0x10000, (s32) (((void*)g_hero_state) + 0x80), (s32) ((TI128*)v10), 1.0f);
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
        forward_speed_s16 = cam_get_view_space_vector_length((s32)(g_hero_state + 0xF0));
        forward_decel = 0.0011111111f;
        if ((((Hero *)g_hero_state)->h[0x34E/2] == 0) && (((Hero *)g_hero_state)->i[0x1B8/4] >= 0xB)) {
            forward_decel = 0.0027777778f;
        }
        forward_speed_s16 = forward_speed_s16 - forward_decel;
        if (forward_speed_s16 < 0.0f) {
            forward_speed_s16 = 0.0f;
        }
        if (((Hero *)g_hero_state)->b[0x1497] != 0) {
            hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        }
        velocity_s16 = ((void*)g_hero_state) + 0xF0;
        cam_set_view_space_vector_length((s32) velocity_s16, (s32) velocity_s16, forward_speed_s16);
        hero_apply_mode_transform((s32) velocity_s16, (s32) velocity_s16, 0.004f);
        break;
    case 0x8C:                                      /* switch 1 */
        qzero(g_drive_velocity_view);
        ((Hero *)g_hero_state)->f[0xF8/4] = -0.38333336f;
        break;
    case 0x62:                                      /* switch 1 */
        FastVecSub((s32)((TI128*)v0), (s32)(g_hero_state + 0x18A0), (s32)(g_hero_state + 0x80));
        ((Hero *)g_hero_state)->f[0x1A0/4] = mat_fast_helper_a(v0[0], v0[1]);
        distance_to_goal = vec_length_xy((s32)((TI128*)v0));
        if (distance_to_goal > 0.2f) {
            hero_ptr = (Hero *)g_hero_state;
            hero_ptr->f[0x24B8/4] = 1.0f;
            ((Hero *)g_hero_state)->f[0x1A0/4] = mat_fast_helper_a(v0[0], v0[1]);
            ((Hero *)g_hero_state)->f[0x1B0/4] = distance_to_goal;
            if (distance_to_goal < g_hero_l20_speed_params[0][2]) {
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
        accel_scale = 1.0f;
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
        hero_approach_speed(accel_scale * 0.005f, 0.0055555557f);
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
        attack_entry_s4d = (s32) &g_hero_l20_action_table[((Hero *)g_hero_state)->h[0xBFC/2]];
        attack_kind_s4d = M2C_FIELD(attack_entry_s4d, s32* , 4);
        switch (attack_kind_s4d) {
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
            anim_frame_s4d = ((Hero *)g_hero_state)->f[0xC38/4];
            if ((f32) M2C_FIELD(attack_entry_s4d, s32* , 0x1C) <= anim_frame_s4d) {
                if (anim_frame_s4d <= (f32) M2C_FIELD(attack_entry_s4d, s32* , 0x20)) {
                    hit_joint = ((M2C_FIELD(attack_entry_s4d, s32* , 4) ^ 1) == 0) ? 0 : 2;
                    moby_transform_joint_to_world((s32) ((Hero *)g_hero_state)->ptr[0x2290/4], hit_joint, (s32) ((TI128*)v10));
                    moby_transform_joint_to_world((s32) ((Hero *)g_hero_state)->ptr[0x2290/4], hit_joint | 1, (s32) ((TI128*)v20));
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
        rate_s4e = 0.005f;
        wall_normal_s4e = ((void*)g_hero_state) + 0x130;
        hero_apply_mode_transform((s32)(g_hero_state + 0xF0), (s32) wall_normal_s4e, rate_s4e);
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
        max_turn_rate_s40 = 0.16580631f;
        turn_accel_s40 = 0.033f;
        if (((Hero *)g_hero_state)->b[0x40F] != 0) {
            max_turn_rate_s40 = 0.19489513f;
            turn_accel_s40 = 0.037f;
        }
        hero_steer_heading(0, turn_accel_s40, 0.15f, max_turn_rate_s40);
        hero_approach_speed(0.005f, 0.0055555557f);
        if (((Hero *)g_hero_state)->f[0x174/4] < 0.011666667f) {
            ((Hero *)g_hero_state)->b[0x40C] = 1U;
            if ((math_fabs(((Hero *)g_hero_state)->f[0x1A8/4]) > 1.7453294f) && (((Hero *)g_hero_state)->f[0x24B8/4] > 0.8f)) {
                ((Hero *)g_hero_state)->b[0x40F] = 1U;
            }
        }
        old_stick_angle_s40 = ReadPadFloatHistory(0);
        if ((FastDiffRots(old_stick_angle_s40, ReadPadFloatHistory(2)) > 2.617994f) && (math_fabs(((Hero *)g_hero_state)->f[0x1A8/4]) > 1.2217306f) && (((Hero *)g_hero_state)->f[0x24B8/4] > 0.8f)) {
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
                skid_speed_cap_s40 = 0.050000004f - (math_fabs(((Hero *)g_hero_state)->f[0x1A8/4]) * 0.02122066f);
                if (skid_speed_cap_s40 < 0.0f) {
                    skid_speed_cap_s40 = 0.0f;
                }
                if (skid_speed_cap_s40 < ((Hero *)g_hero_state)->f[0x1B0/4]) {
                    ((Hero *)g_hero_state)->f[0x1B0/4] = skid_speed_cap_s40;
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
        ground_speed_s42 = vec_length_xy((s32)(g_hero_state + 0xF0));
        if (*(s16 *)(g_hero_state + 0x34E) != 0) {
            ground_speed_s42 = ground_speed_s42 * 0.99f;
        } else {
            ground_speed_s42 = ground_speed_s42 * 0.92f;
        }
        func_L00_002EE4D8((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), ground_speed_s42);
        hero_s42 = ((void*)(g_hero_state + 0xF0)) - 0xF0;
        M2C_FIELD(hero_s42, s32* , 0xF8) = 0;
        if (M2C_FIELD(hero_s42, s16* , 0x34E) != 0) {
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
        FastVecSub((s32) ((TI128*)v60), (s32)(g_hero_state + 0x560), (s32)(g_hero_state + 0x550));
        vec_clear_128((s32) (((void*)g_hero_state) + 0xF0));
        if (((Hero *)g_hero_state)->u[0x2294/4] == 0x49) {
            FastVecCross((s32) &v40[0], (s32) (((void*)g_hero_state) + 0x2C0), (s32) ((TI128*)v60));
        } else {
            FastVecCross((s32) &v40[0], (s32) ((TI128*)v60), (s32) (((void*)g_hero_state) + 0x2C0));
        }
        vec_scale_to_length((s32) &v40[0], (s32) &v40[0], 0.2f);
        FastVecAdd((s32) &v50[0], (s32)(g_hero_state + 0x80), (s32) &v40[0]);
        if ((hero_find_ledge_grab((s32)(g_hero_state + 0x80), (s32)(g_hero_state + 0x90), 0) != 0) && (hero_find_ledge_grab((s32) &v50[0], (s32)(g_hero_state + 0x90), (s32)((TI128*)v0)) != 0)) {
            FastVecSub((s32)(g_hero_state + 0xF0), (s32)((TI128*)v0), (s32)(g_hero_state + 0x80));
            vec_scale_to_length((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), g_hero_l20_speed_scale_table[FloatToInt(((Hero *)g_hero_state)->f[0xC38/4])] * 0.5f);
            break;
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
    /* A new sub-state or animation restarts its frame counter. */
    if (prev_substate != ((Hero *)g_hero_state)->i[0x2298/4]) {
        ((Hero *)g_hero_state)->i[0x1C0/4] = 0;
    }
    if (prev_anim != M2C_FIELD(hero_moby, u8* , 0x43)) {
        ((Hero *)g_hero_state)->i[0x1C4/4] = 0;
    }
}

