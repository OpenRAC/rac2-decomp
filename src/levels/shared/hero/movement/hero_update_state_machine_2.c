/* func_L13_002C5760: the hero's per-frame state handler, the twin of func_L20_002CD928 (see
   src/levels/20_yeedil/hero_update_state_machine.c for what each flag in this unit's config/cflags.txt line is for).
   One function: one prologue, one return, a switch on the state at 0x2294. */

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
    VoicePoolRow *voice_entry_s27;
    void* velocity_s82;
    VoicePoolRow *voice_entry_s8;
    VoicePoolRow *voice_entry_s8_alt;
    Moby *moby_walk;
    VoicePoolRow *voice_entry_s34;
    void* hero_moby_s7c;
    void* vehicle_moby;
    void* held_item;
    Moby *hero_moby;
    Hero *hero_s7c;
    f32 pitch_to_target;
    f32 gauge_angle;
    f32 min_swing_speed;
    Hero *hero_bubble;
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
    Moby *moby_swing_back;
    void* target_s24;
    void* grapple_pvars;
    void* grapple_moby_2;
    Moby *moby_swing_fwd;
    Moby *moby_s2f;
    Moby *grapple_moby;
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
    prev_substate = g_hero.state.step;
    hero_moby = g_hero.moby;
    prev_anim = (s32) (hero_moby->next_seq);
    /* 0x2294 is the current hero state, 0x2298 its sub-state and 0x1B8 probably the number of
       frames spent in it. */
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
        state_s0 = g_hero.state.current;
        if ((state_s0 == HERO_STATE_LOOK) || (state_s0 == HERO_STATE_LOOK_WITH_WEAPON)) {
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
            if ((g_hero.stick_magnitude > 0.2f) || (anim_s4 = (*(u8*)((s8 *)((char *)g_hero.moby) + 0x43)), (anim_s4 == 0xE)) || (anim_s4 == 0xF)) {
                if (g_hero.state.current == HERO_STATE_CROUCH) {
                    hero_steer_heading(0, 0.002f, 0.07f, 0.1163553f);
                }
                if (math_fabs(g_hero.motion.yaw_rate) > 0.0058177654f) {
                    turn_anim = g_hero.motion.yaw_rate < 0.0f;
                    turn_anim += 0xE;
                    if ((*(u8*)((s8 *)((char *)g_hero.moby) + 0x43)) != turn_anim) {
                        set_hero_animation(turn_anim, 0, 5.0f);
                    }
                    anim_rate = math_fabs(g_hero.motion.yaw_rate) * 18.093401f;
                    g_hero.anim_speed = anim_rate;
                    if (anim_rate < 0.55f) {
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
            state_walk = g_hero.state.current;
            g_hero.target_speed = 0.0f;
            if (state_walk == HERO_STATE_STOP) {
                ramp_scale = g_hero.motion.move_slope + 1.0f;
                if (ramp_scale > 1.0f) {
                    ramp_scale = 1.0f;
                }
                moby_walk = g_hero.moby;
                decel = ramp_scale * 0.0075000003f;
                g_hero.stop_decel = decel;
                if ((moby_walk->seq) == (moby_walk->next_seq)) {
                    frames_to_stop = g_hero.motion.flat_speed / decel;
                    if ((frames_to_stop > 5.0f) && ((f32) (moby_walk->next_frame) < 5.5f)) {
                        AdjustHeroAnimationSpeedForTargetFrame(13.0f, frames_to_stop, 0.5f, -1.0f);
                        if (g_hero.anim_speed > 1.1f) {
                            g_hero.anim_speed = 1.1f;
                        }
                    } else if ((f32) (*(u8*)((s8 *)((char *)g_hero.moby) + 0x41)) > 6.5f) {
                        g_hero.anim_speed = 1.0f;
                    }
                }
            } else if (state_walk == HERO_STATE_CROUCH) {
                decel = 0.0075000003f;
                if (g_hero.on_ice_ground != 0) {
                    decel = 0.00047222225f;
                }
            } else {
                decel = 0.004916667f;
            }
            hero_approach_speed(0.0f, decel);
            vec_clear_128((s32)g_hero.motion.velocity);
            hero_shrink_vector_by_amount(decel);
            if ((g_hero.on_magnet_ground != 0) && (g_status_flag_b[3] != 0)) {
                velocity_s3 = (s32)g_hero.motion.velocity;
                if (g_hero.ground_distance > 0.2f) {
                    hero_apply_mode_transform(velocity_s3, velocity_s3 + 0x30, 0.0061111115f);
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
    /* Creates a moby of class 0x52A over the hero and fades it in, probably an overlay effect. */
    case HERO_STATE_FREEZE_IN_WATER:                                      /* switch 1 */
        hero_s7c = &g_hero;
        if (*(s32 *)((char *)(u8 *)hero_s7c + 0x7A4) == 0) {
            spawned_moby = CreateMoby(0x52A);
            *(s32 *)((char *)(u8 *)hero_s7c + 0x7A4) = spawned_moby;
            if (*(s32 *)((char *)(u8 *)hero_s7c + 0x7A4) != 0) {
            qcopy((u8 *)spawned_moby + 0x10, hero_s7c->motion.pos);
            qcopy((u8 *)spawned_moby + 0xF0, hero_s7c->motion.rot);
            (*(s16*)((s8 *)(spawned_moby) + 0x32)) = 0x40;
            (*(s8*)((s8 *)(*(s32 *)((char *)(u8 *)hero_s7c + 0x7A4)) + 0x31)) = 1;
            (*(s8*)((s8 *)(*(s32 *)((char *)(u8 *)hero_s7c + 0x7A4)) + 0x30)) = 0;
            (*(u8*)((s8 *)(*(s32 *)((char *)(u8 *)hero_s7c + 0x7A4)) + 0x23)) = 0U;
            spawned_moby_flags = *(s32 *)((char *)(u8 *)hero_s7c + 0x7A4);
            (*(u16*)((s8 *)(spawned_moby_flags) + 0x34)) = (u16) ((*(u16*)((s8 *)(spawned_moby_flags) + 0x34)) | 0x800);
            func_002A0F48(*(s32 *)((char *)(u8 *)hero_s7c + 0x7A4));
            PlayMobySound(0, 0, *(s32 *)((char *)(u8 *)hero_s7c + 0x7A4));
            }
        }
        if (*(s32 *)((char *)(u8 *)hero_s7c + 0x7A4) != 0) {
        (*(u8*)((s8 *)(*(s32 *)((char *)(u8 *)hero_s7c + 0x7A4)) + 0x23)) += FloatToInt(5.0f);
        spawned_moby_alpha = *(s32 *)((char *)(u8 *)hero_s7c + 0x7A4);
        if ((u8) (*(u8*)((s8 *)(spawned_moby_alpha) + 0x23)) >= 0x81U) {
            (*(u8*)((s8 *)(spawned_moby_alpha) + 0x23)) = 0x80U;
        }
        spawned_moby_pos = *(s32 *)((char *)(u8 *)hero_s7c + 0x7A4);
        hero_moby_s7c = hero_s7c->moby;
        qcopy((u8 *)spawned_moby_pos + 0x10, (u8 *)hero_moby_s7c + 0x10);
        qcopy((u8 *)spawned_moby_pos + 0xF0, (u8 *)hero_moby_s7c + 0xF0);
        func_002A0F48(spawned_moby_pos);
        }
        g_hero.motion.velocity[2] = 0.0f;
        func_L00_002EE4D8((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, vec_length_xy((s32)g_hero.motion.velocity) * 0.92f);
        hero_update_height_offset();
        break;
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
            voice_s34 = g_hero.sound_slots[5];
            if (voice_s34 != -1) {
                voice_entry_s34 = VOICE_ROW(voice_s34);
                if (((s32)voice_entry_s34->voice.moby) == g_hero.moby) {
                    if ((voice_entry_s34->voice.state) != VOICE_FREE) {
                        snd_stop_voice(voice_s34);
                    }
                }
            }
            g_hero.sound_slots[5] = -1;
        }
        if (g_hero.splash_effect_timer != 0) {
            FastDecTimer((s32) &g_hero.splash_effect_timer);
            effect_level_s32 = (s32) ((u16) g_hero.splash_effect_timer << 0x10) >> 0x12;
            EmitHeroRandomizedMotionEffects((effect_level_s32 >= 9) ? 8 : effect_level_s32, 0, 0);
        }
        if ((g_hero.state.current == HERO_STATE_SWIM) && (g_hero.anim_changing == 0)) {
            anim_frame_s32 = g_hero.anim_frame;
            if (anim_frame_s32 > 0.0f) {
                if (anim_frame_s32 < 10.0f) {
                    EmitHeroRandomizedMotionEffects(4, 1, 0);
                }
            }
        }
        if (g_hero.state.current == HERO_STATE_SWIM_IDLE) {
            if (g_hero.state.prev == HERO_STATE_HYDRO_PACK_DASH) {
                state_frames_s33 = g_hero.state_timer;
                if (state_frames_s33 < 0xF) {
                    EmitHeroRandomizedMotionEffects(((s32) (0x14 - state_frames_s33) / 3) + 1, 1, 0);
                }
            }
        }
        substate_s32 = g_hero.state.step;
        if (substate_s32 == 1) {
            if (g_hero.state_timer == substate_s32) {
                part_emit_hero_dust_and_debris(3, 0x10, 0);
                if (g_ripple_surface != 0) {
                    RippleDisturb(g_ripple_surface, g_ripple_surface_data, 0, g_hero.motion.pos[0], g_hero.motion.pos[1], 0.4f, -0.3f);
                }
                g_hero.splash_effect_timer = 0x46;
            }
            water_frames = g_hero.swim_enter_frames + 1;
            g_hero.swim_enter_frames = water_frames;
            if (water_frames >= 0x29) {
                g_hero.state.step = 0;
            }
        }
        turn_rate = 0.011635531f;
        turn_rate += (g_pad_state.analog[11] > g_pad_state.analog[10] ? g_pad_state.analog[11] : g_pad_state.analog[10]) * 0.008726647f;
        target_pitch_rate = 0.0f;
        min_turn_scale = 0.2f;
        if ((((((PadDwords *)&g_pad_state)->held_pressed.l & (PAD_CROSS | PAD_SQUARE)) == 0x80)) || (g_hero.state.step == 1)) {
            right_turn_scale = g_pad_state.analog[11] * 1.5f;
            if (right_turn_scale > 1.0f) {
                right_turn_scale = 1.0f;
            }
            if (right_turn_scale < min_turn_scale) {
                right_turn_scale = min_turn_scale;
            }
            if (g_pad_state.model != 0x79) {
                right_turn_frames = g_hero.swim_square_hold_frames + 1;
                g_hero.swim_cross_hold_frames = 0U;
                right_turn_scale = ((f32) (s16) right_turn_frames * 0.025f) + 0.5f;
                g_hero.swim_square_hold_frames = (u16) right_turn_frames;
                if (right_turn_scale > 1.0f) {
                    right_turn_scale = 1.0f;
                }
            }
            if ((g_hero.state.step == 1) && (right_turn_scale < 0.35f)) {
                right_turn_scale = 0.35f;
            }
            target_pitch_rate = right_turn_scale * 1.361357f;
        } else if ((s32) ((PadDwords *)&g_pad_state)->held_pressed.l & PAD_CROSS) {
            left_turn_scale = g_pad_state.analog[10] * 1.5f;
            if (left_turn_scale > 1.0f) {
                left_turn_scale = 1.0f;
            }
            if (left_turn_scale < min_turn_scale) {
                left_turn_scale = min_turn_scale;
            }
            if (g_pad_state.model != 0x79) {
                turn_hold_frames = g_hero.swim_cross_hold_frames + 1;
                g_hero.swim_square_hold_frames = 0U;
                g_hero.swim_cross_hold_frames = turn_hold_frames;
                left_turn_scale = ((f32) (s16) turn_hold_frames * 0.025f) + 0.5f;
                if (left_turn_scale > 1.0f) {
                    left_turn_scale = 1.0f;
                }
            }
            if ((f32) g_hero.underwater_air < 1500.0f) {
                left_turn_scale = 1.0f;
            }
            target_pitch_rate = left_turn_scale * -1.361357f;
        } else {
            g_hero.swim_cross_hold_frames = 0U;
            g_hero.swim_square_hold_frames = 0U;
        }
        if ((s32) ((PadDwords *)&g_pad_state)->held_pressed.l & PAD_CROSS) {
            g_hero.jump_button_frames = (u16) (g_hero.jump_button_frames + 1);
            if (g_pad_state.analog[10] > 0.75f) {
                full_turn_frames = g_hero.swim_hard_press_frames + 1;
                g_hero.swim_hard_press_frames = full_turn_frames;
                if ((s16) full_turn_frames >= 0x5B) {
                    full_turn_stat = ((HeroView *)g_progress_statistics)->uh[0x84/2];
                    if (full_turn_stat <= 0xFFFEU) {
                        ((HeroView *)g_progress_statistics)->uh[0x84/2] = (u16) (full_turn_stat + 1);
                    }
                }
                frame_now = (*(s32*)&g_frame_counter);
                if ((u32) ((HeroView *)g_progress_statistics)->u[0x88/4] < (u32) frame_now) {
                    ((HeroView *)g_progress_statistics)->u[0x88/4] = (u32) frame_now;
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
            hero_ptr = &g_hero;
            if ((g_frame_l20_counter - *(s32 *)((char *)(u8 *)hero_ptr + 0xA54)) < 0x46) {
                (hero_ptr->swim_cross_tap_count)++;
            }
            *(s32 *)((char *)(u8 *)hero_ptr + 0xA54) = g_frame_l20_counter;
        }
        if ((s16) g_hero.jump_button_frames >= 0x47) {
            g_hero.swim_cross_tap_count = 0;
        }
        if ((s32) ((PadDwords *)&g_pad_state)->held_pressed.l & PAD_SQUARE) {
            g_hero.swim_cross_tap_count = 0;
        }
        if (g_hero.state.current == HERO_STATE_SWIM_IDLE) {
            target_pitch_rate = 0.0f;
        }
        prev_pitch = g_hero.motion.rot[1];
        math_approach_with_velocity((s32) &g_hero.motion.rot[1], target_pitch_rate, (s32) ((char *)&g_hero + 0xA28), 0.015f, 0.2f, turn_rate, 0);
        pitch_delta = fast_subtract_rotations(g_hero.motion.rot[1], prev_pitch);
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
        stick_speed_scale = g_hero.stick_magnitude;
        if (((s32) ((PadDwords *)&g_pad_state)->held_pressed.l & (PAD_CROSS | PAD_SQUARE)) || (g_hero.state.step == 1)) {
            if (stick_speed_scale < 1.0f) {
                stick_speed_scale = 1.0f;
            }
        }
        if (g_hero.stick_magnitude > 0.15f) {
            min_speed_scale = 0.35f;
            if (g_hero.state.current == HERO_STATE_HYDRO_PACK_DASH) {
                min_speed_scale = 0.4f;
            }
            if (stick_speed_scale < min_speed_scale) {
                stick_speed_scale = min_speed_scale;
            }
        }
        if ((g_hero.state.current != HERO_STATE_HYDRO_PACK_DASH) || !((s32) ((PadDwords *)&g_pad_state)->held_pressed.l & (PAD_R2 | PAD_R1))) {
            g_hero.target_speed = (f32) (g_hero.target_speed * stick_speed_scale);
        }
        if (fast_dec_word_timer((s32)&g_hero.puff_timer) != 0) {
            hero_bubble = &g_hero;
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
            hero_bubble->puff_timer = math_random_int_range(bubble_delay_min, bubble_delay_max);
        }
        if (g_hero.state.current == HERO_STATE_HYDRO_PACK_DASH) {
            if (FastDecTimer((s32) &g_hero.pack_particle_timer) != 0) {
                water_moby = g_hero.items[3].moby;
                if (water_moby != 0) {
                    if ((*(s16*)((s8 *)(water_moby) + 0xAA)) == 0x261) {
                        for (bubble_index = 0; bubble_index < 4; bubble_index++) {
                            moby_transform_joint_to_world((s32) water_moby, bubble_index % 2, (s32)((VecQuad*)v0));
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
        swing_heading = FastAddRotations(-g_hero.motion.rot[1], 0.0f);
        state_s32 = g_hero.state.current;
        if (state_s32 == HERO_STATE_HYDRO_PACK_DASH) {
            vec_build_spherical_offset((s32) g_hero.motion.velocity, g_hero.ground_speed, g_hero.motion.rot[2], swing_heading);
        } else if (state_s32 == HERO_STATE_SWIM) {
            swing_speed_s32 = g_hero.ground_speed * math_blend_table_entries_by_clock((s32)g_hero_l20_blend_table, 0x1E) * 5.0f;
            if ((g_hero.state.prev == HERO_STATE_HYDRO_PACK_DASH) && (g_hero.state_timer < 0xF) && (swing_speed_s32 < 0.075f)) {
                swing_speed_s32 = 0.075f;
            }
            vec_build_spherical_offset((s32)g_hero.motion.velocity, swing_speed_s32, g_hero.motion.rot[2], swing_heading);
        } else if (state_s32 == HERO_STATE_SWIM_IDLE) {
            speed_s33 = FastVecLength((s32) g_hero.motion.momentum);
            if (g_hero.state.prev == HERO_STATE_HYDRO_PACK_DASH) {
                ApproachValue((s32) &speed_s33, 0.0f, 0.0022222223f);
            } else {
                ApproachValue((s32) &speed_s33, 0.0f, 0.0011111111f);
            }
            vec_scale_to_length((s32)g_hero.motion.momentum, (s32)g_hero.motion.momentum, speed_s33);
            qcopy(g_hero.motion.velocity, g_hero.motion.momentum);
        }
        hero_slide_along_wall(0);
        target_roll = g_hero.swim_yaw_rate * FastCos(swing_heading) * -7.0f;
        math_approach_with_velocity((s32) g_hero.motion.rot, target_roll, (s32) ((char *)&g_hero + 0xA24), 0.007f, 0.17f, 0.020362178f, 0);
        cam_set_limits_second(0.009f, 0.22f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        lean_angle = pitch_delta * 47.0f;
        ((HeroView *)g_hero_l20_state_alias)->f[0x114/4] = lean_angle;
        ((HeroView *)g_hero_l20_state_alias)->f[0x118/4] = (f32) (target_roll * 1.5f);
        ((HeroView *)g_hero_l20_state_alias)->f[0x110/4] = (f32) (target_roll * 1.4f);
        if (lean_angle > 0.8726647f) {
            ((HeroView *)g_hero_l20_state_alias)->f[0x114/4] = 0.8726647f;
        } else if (lean_angle < -0.8726647f) {
            ((HeroView *)g_hero_l20_state_alias)->f[0x114/4] = -0.8726647f;
        }
        arm_lean = pitch_delta * 40.0f;
        arm_roll = target_roll * 1.1f;
        ((HeroView *)g_hero_l20_state_alias)->f[0x364/4] = 0.03f;
        ((HeroView *)g_hero_l20_state_alias)->f[0x368/4] = 0.22f;
        ((HeroView *)g_hero_l20_state_alias)->f[0x324/4] = arm_lean;
        ((HeroView *)g_hero_l20_state_alias)->f[0x328/4] = arm_roll;
        ((HeroView *)g_hero_l20_state_alias)->f[0x414/4] = 0.03f;
        ((HeroView *)g_hero_l20_state_alias)->f[0x418/4] = 0.22f;
        ((HeroView *)g_hero_l20_state_alias)->f[0x3D4/4] = arm_lean;
        ((HeroView *)g_hero_l20_state_alias)->f[0x3D8/4] = arm_roll;
        break;
    case HERO_STATE_SWIM_HURT:                                      /* switch 1 */
        effect_level_s73 = 0xA - ((s32) g_hero.state_timer / 3);
        velocity_s73 = g_hero.motion.velocity;
        EmitHeroRandomizedMotionEffects((effect_level_s73 >= 9) ? 8 : effect_level_s73, 0, 0);
        g_hero.motion.velocity[2] = 0.0f;
        func_L00_002EE4D8((s32) velocity_s73, (s32) velocity_s73, vec_length_xy((s32) velocity_s73) * 0.92f);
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
        speed_s67 = FastVecLength((s32)g_hero.motion.momentum);
        ApproachValue((s32) &speed_s67, 0.0f, 0.0011111111f);
        vec_scale_to_length((s32)g_hero.motion.momentum, (s32)g_hero.motion.momentum, speed_s67);
        qcopy(g_hero.motion.velocity, g_hero.motion.momentum);
        if (fast_dec_word_timer((s32) (((void*)((char *)&g_hero + 0x160)) + 0x8D0)) == 2) {
            hero_s67 = ((void*)((char *)&g_hero + 0x160)) - 0x160;
            moby_transform_joint_to_world((*(s32*)((s8 *)(hero_s67) + 0x2290)), 4, (s32)((VecQuad*)v0));
            (*(VecQuad*)v20) = 0;
            v20[0] = 0.4f;
            matrix_mul_vec3((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), (*(s32*)((s8 *)(hero_s67) + 0x2290)) + 0xC0);
            FastVecAdd((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), (s32) ((VecQuad*)v20));
            qcopy(v10, g_hero.motion.displacement);
            vec_scale_to_length((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), 0.025000002f);
            FastVecAdd((s32) ((VecQuad*)v10), (s32) ((VecQuad*)v10), (s32) ((VecQuad*)v20));
            v10[2] += 0.033333335f;
            part_spawn_bubble((s32)((VecQuad*)v0), (s32) ((VecQuad*)v10), 25200.0f, -1.0f);
            state_frames_s67 = (*(s32*)((s8 *)(hero_s67) + 0x1B8));
            if (state_frames_s67 < 0x28) {
                bubble_divisor = 5;
                bubble_delay = math_random_int_range(2, bubble_divisor) + ((s32) (*(s32*)((s8 *)(hero_s67) + 0x1B8)) / bubble_divisor);
                goto block_224;
            }
            if (state_frames_s67 >= 0x47) {
                bubble_delay = math_random_int_range(0xA, 0x14);
block_224:
                (*(s32*)((s8 *)(hero_s67) + 0xA30)) = bubble_delay;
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
            effect_level_s35 = g_hero.splash_effect_timer >> 3;
            EmitHeroRandomizedMotionEffects((effect_level_s35 >= 7) ? 6 : effect_level_s35, 0, 0);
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
            swing_speed_s35 = g_hero.ground_speed * math_blend_table_entries_by_clock((s32)g_hero_l20_blend_table, 0x1E) * 5.5f;
            g_hero.motion.velocity[0] = (f32) (FastCos(g_hero.motion.rot[2]) * swing_speed_s35);
            velocity_y_s35 = FastSin(g_hero.motion.rot[2]) * swing_speed_s35;
            g_hero.motion.velocity[2] = 0.0f;
            g_hero.motion.velocity[1] = velocity_y_s35;
        } else {
            g_hero.ground_speed = 0.0f;
            vec_clear_128((s32)g_hero.motion.velocity);
        }
        if ((g_hero.state.current == HERO_STATE_WATER_SURFACE_MOVE) && (g_hero.anim_changing == 0)) {
            anim_frame_s35 = g_hero.anim_frame;
            if ((anim_frame_s35 > 0.0f) && (anim_frame_s35 < 10.0f)) {
                EmitHeroRandomizedMotionEffects(4, 1, 0);
            }
        }
        hero_shrink_vector_by_amount(0.0011666666f);
        hero_slide_along_wall(0);
        hero_update_height_offset();
        break;
    /* The hero just takes the position and rotation of the moby stored at 0x1830. */
    case HERO_STATE_BIKE_85:                                      /* switch 1 */
        vehicle_moby = g_hero.ship_moby;
        qcopy(g_hero.motion.pos, (u8 *)vehicle_moby + 0x10);
        qcopy(g_hero.motion.rot, (u8 *)vehicle_moby + 0xF0);
        break;
    case HERO_STATE_BIKE_RACE:                                      /* switch 1 */
        FastVecScale((s32)((VecQuad*)v0), (s32)g_hero.gravity_dir, -1.0f);
        target_lean = 0.0f;
        if (g_hero.stick_magnitude > 0.2f) {
            target_lean = -g_hero.stick_y * 0.75f;
        }
        math_spring_float_to_goal((s32)&g_hero.slip_lean, (s32)&g_hero.slip_lean_vel, target_lean, 0.007f, 0.3f, 0.03f);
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
        anchor_distance = fast_vec_dist((s32) g_hero.motion.pos, (s32)((VecQuad*)v0));
        g_hero.grapple_distance = anchor_distance;
        g_hero.target_arrival_frames = 60.0f;
        if (g_hero.grapple_pull_speed > 0.0f) {
            g_hero.target_arrival_frames = (f32) (anchor_distance / g_hero.motion.full_speed);
        }
        substate_s24 = g_hero.state.step;
        if (substate_s24 == 0) {
            ApproachValue((s32) &g_hero.grapple_pull_speed, 0.45000002f, 0.022222223f);
            target_s24 = g_hero.grapple_target;
            yaw_to_target = fast_arc_tan((*(f32*)((s8 *)(target_s24) + 0x10)) - (hero_moby->position[0]), (*(f32*)((s8 *)(target_s24) + 0x14)) - (hero_moby->position[1]));
            if (g_hero.platform_moby != 0) {
                if (FastDiffRots(g_hero.motion.rot[2], yaw_to_target) > 1.5707964f) {
                    yaw_to_target = FastAddRotations(yaw_to_target, 3.1415927f);
                }
            }
            g_hero.motion.move_yaw = yaw_to_target;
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
        hand_offset_y = FastSin(FastAddRotations(g_hero.motion.rot[2], -1.5707965f)) * -0.57f;
        v20[2] = 0;
        v20[1] = hand_offset_y;
        FastVecAdd((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), (s32) g_hero.motion.pos);
        FastVecSub((s32) ((VecQuad*)v10), (s32) g_hero.grapple_target->position, (s32) ((VecQuad*)v20));
        vec_scale_to_length((s32) g_hero.motion.velocity, (s32) ((VecQuad*)v10), g_hero.grapple_pull_speed);
        frames_to_anchor = g_hero.target_arrival_frames;
        if (frames_to_anchor < 30.0f) {
            g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - ((30.0f - frames_to_anchor) * 0.008055556f));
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
        grapple_moby = g_hero.swing_target_moby;
        prev_vertical_speed = g_hero.motion.velocity[2];
        if (grapple_moby != 0) {
            grapple_pvars = (grapple_moby->pvars);
            if ((grapple_pvars != 0) && ((*(s32*)((s8 *)(grapple_pvars) + 0x34)) != 0)) {
                grapple_yaw = (grapple_moby->rot[2]);
                if (FastDiffRots(grapple_yaw, g_hero.motion.rot[2]) > 90.0f) {
                    grapple_yaw = FastAddRotations(grapple_yaw, 3.1415927f);
                }
                math_approach_with_velocity((s32) &g_hero.swing_yaw, grapple_yaw, (s32) &g_hero.swing_yaw_vel, 0.02f, 0.3f, 0.0f, 0);
            }
        }
        g_hero.motion.move_yaw = (f32) g_hero.swing_yaw;
        hero_steer_heading(0, 0.02f, 0.3f, 0.078539826f);
        FastVecSub((s32)((VecQuad*)v0), (s32) g_hero.swing_target_moby->position, (s32) g_hero.motion.pos);
        vec_scale_to_length((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), 1.0f);
        if (v0[2] < 0.23f) {
            v0[2] = 0.23f;
        }
        vec_clear_128((s32) ((VecQuad*)v60));
        v60[2] = g_hero.motion.rot[2];
        euler_to_matrix((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v60));
        matrix_from_basis_rows((s32) ((VecQuad*)local_frame), (s32) ((VecQuad*)v20));
        transform_vector((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), (s32) ((VecQuad*)local_frame));
        v10[0] = -fast_arc_tan(square_root((v0[0] * v0[0]) + (v0[2] * v0[2])), v0[1]);
        swing_yaw = fast_arc_tan(v0[2], v0[0]);
        v10[1] = swing_yaw;
        math_approach_with_velocity((s32) &g_hero.motion.rot[1], swing_yaw, (s32) &g_hero.motion.rot_spring_vel[1], 0.04f, 0.2f, 0.15998854f, 0);
        math_approach_with_velocity((s32) g_hero.motion.rot, v10[0], (s32) g_hero.motion.rot_spring_vel, 0.04f, 0.2f, 0.15998854f, 0);
        below_anchor = g_hero.motion.pos[2] < (*(f32*)((s8 *)((char *)g_hero.swing_target_moby) + 0x18));
        if (g_hero.swing_hooked != 0) {
            if ((below_anchor != 0) && (g_hero.state_timer >= 0x29) && (g_hero.stick_magnitude > 0.25f)) {
                hero_resolve_stick_direction(1.0f, 0);
                push_strength = g_hero.stick_magnitude * 0.0035f;
                if (push_strength > 0.083333336f) {
                    push_strength = 0.083333336f;
                }
                push_vec[0] = FastCos(g_hero.motion.move_yaw) * push_strength;
                push_y = FastSin(g_hero.motion.move_yaw) * push_strength;
                velocity_push = g_hero.motion.velocity;
                (*(s32*)&push_vec[2]) = 0;
                push_vec[1] = push_y;
                FastVecAdd((s32) velocity_push, (s32) velocity_push, (s32) ((VecQuad*)push_vec));
            }
            if (g_hero.swing_hooked != 0) {
                position_swing = &g_hero.motion;
                if ((vec_distance_xy((s32) position_swing, (s32) g_hero.swing_target_moby->position) < (g_hero.swing_rest_length * 1.57f)) || (g_hero.ground_distance > 1.5f)) {
                    velocity_swing = g_hero.motion.velocity;
                    hero_apply_mode_transform((s32) velocity_swing, (s32) g_hero.motion.displacement, 0.011111111f);
                    if ((g_hero.swing_entry_push != 0) && (cam_get_view_space_height((s32) velocity_swing) > 0.0f)) {
                        FastVecSub((s32) ((VecQuad*)push_vec), (s32) position_swing, (s32) g_hero.swing_target_moby->position);
                        hero_apply_mode_transform((s32) velocity_swing, (s32) velocity_swing, 0.015833333f);
                    }
                }
                drag_amount = FastVecLength((s32)g_hero.motion.velocity) * 0.00025f;
                FastVecScale((s32) ((VecQuad*)push_vec), (s32)g_hero.motion.velocity, -1.0f);
                vec_scale_to_length((s32) ((VecQuad*)push_vec), (s32) ((VecQuad*)push_vec), drag_amount);
                FastVecAdd((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, (s32) ((VecQuad*)push_vec));
            }
        }
        grapple_moby_2 = g_hero.swing_target_moby;
        if (grapple_moby_2 != 0) {
            grapple_pvars_2 = (*(void**)((s8 *)(grapple_moby_2) + 0x68));
            velocity_clamp = g_hero.motion.velocity;
            if (grapple_pvars_2 != 0) {
                speed_now = FastVecLength((s32) velocity_clamp);
                max_speed = (*(f32*)((s8 *)(grapple_pvars_2) + 0xC));
                clamped_speed = speed_now;
                if (max_speed < speed_now) {
                    ApproachValue((s32) &clamped_speed, max_speed, 0.004166667f);
                    vec_scale_to_length((s32) velocity_clamp, (s32) velocity_clamp, clamped_speed);
                }
            }
        }
        side_angle = FastAddRotations(g_hero.motion.rot[2], -1.5707965f);
        position_s2b = &g_hero.motion;
        velocity_s2b = g_hero.motion.velocity;
        side_offset[0] = FastCos(side_angle) * 0.15f;
        side_offset_y = FastSin(side_angle) * 0.15f;
        (*(s32*)&side_offset[2]) = 0;
        side_offset[1] = side_offset_y;
        FastVecAdd((s32) side_offset, (s32) side_offset, (s32) position_s2b);
        FastVecAdd((s32) ((VecQuad*)push_vec), (s32) side_offset, (s32) velocity_s2b);
        FastVecSub((s32) ((VecQuad*)anchor_offset), (s32) ((VecQuad*)push_vec), (s32) g_hero.swing_target_moby->position);
        vec_scale_to_length((s32) ((VecQuad*)anchor_offset), (s32) ((VecQuad*)anchor_offset), g_hero.swing_length);
        FastVecAdd((s32) ((VecQuad*)push_vec), (s32) g_hero.swing_target_moby->position, (s32) ((VecQuad*)anchor_offset));
        FastVecSub((s32) velocity_s2b, (s32) ((VecQuad*)push_vec), (s32) side_offset);
        prev_rope_length = g_hero.swing_length;
        math_spring_float_to_goal((s32) &g_hero.swing_length, (s32) &g_hero.swing_length_vel, g_hero.swing_rest_length, g_hero.swing_rope_spring_k, g_hero.swing_rope_damping, g_hero.swing_rope_max_speed);
        rope_length_change = g_hero.swing_length - prev_rope_length;
        if (g_hero.swing_length < FastVecLength((s32) ((VecQuad*)anchor_offset))) {
            vec_scale_to_length((s32) ((VecQuad*)anchor_offset), (s32) ((VecQuad*)anchor_offset), rope_length_change);
            FastVecAdd((s32) position_s2b, (s32) position_s2b, (s32) ((VecQuad*)anchor_offset));
        }
        if ((g_hero.swing_entry_push != 0) && (below_anchor != 0)) {
            min_swing_speed = 0.23333335f;
            planar_speed = vec_length_xy((s32) velocity_s2b);
            swing_speed = planar_speed;
            if (planar_speed < min_swing_speed) {
                math_spring_float_to_goal((s32) &swing_speed, (s32) &g_hero.swing_push_speed, min_swing_speed, 0.047f, 0.3f, 0.0f);
                push_vec[0] = FastCos(g_hero.swing_yaw) * g_hero.swing_push_speed;
                swing_dir_y = FastSin(g_hero.swing_yaw);
                push_vec[2] = 0.0f;
                push_vec[1] = swing_dir_y * g_hero.swing_push_speed;
                FastVecAdd((s32) velocity_s2b, (s32) velocity_s2b, (s32) ((VecQuad*)push_vec));
            }
        }
        if ((g_hero.swing_hooked != 0) && (g_hero.air_frames != 0) && (((prev_vertical_speed < 0.0f) && (g_hero.motion.velocity[2] > 0.0f)) || (g_hero.swing_anim_dir != 0))) {
            g_hero.swing_entry_push = 0;
            swing_period_frames = square_root(g_hero.swing_rest_length / g_hero.swing_gravity) * 3.1415927f;
            pending_swing = g_hero.swing_anim_dir;
            if (pending_swing != 0) {
                swinging_forward = pending_swing == 1;
            } else {
                (*(VecQuad*)push_vec) = *(VecQuad *)g_hero.motion.displacement;
                swinging_forward = hero_get_speed_along_forward((s32) ((VecQuad*)push_vec)) > 0.0f;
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
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_l20_action_table[g_hero.attack_record].w[0x18/4])) {
            *(s8 *)((char *)&g_hero + 0x1239) = 2;
        }
        g_hero.target_speed = 0.0f;
        if (g_hero.on_ice_ground != 0) {
            target_s14 = (s32)g_hero.melee_target;
            if (target_s14 != 0) {
                target_distance_2d = vec_distance_xy((s32) g_hero.motion.pos, target_s14 + 0x10);
                force_lunge = 0;
                if ((g_hero.on_quicksand != 0) || (g_hero.on_deadly_ground != 0) || (g_hero.on_burning_ground != 0)) {
                    force_lunge = 1;
                }
                if (((target_distance_2d > 2.0f) && (target_distance_2d < 5.0f)) || (force_lunge != 0)) {
                    g_hero.target_speed = 0.075f;
                }
                hero_approach_speed(0.0011111111f, 0.0011111111f);
                g_hero.motion.velocity[0] = (f32) (FastCos(g_hero.motion.rot[2]) * g_hero.ground_speed);
                g_hero.motion.velocity[1] = (f32) (FastSin(g_hero.motion.rot[2]) * g_hero.ground_speed);
            } else {
                hero_approach_speed(0.00055555557f, 0.00055555557f);
                velocity_s14 = g_hero.motion.velocity;
                cam_set_view_space_vector_length((s32) velocity_s14, (s32) velocity_s14, g_hero.ground_speed);
            }
        } else {
            force_lunge_air = 0;
            if ((*(s64 *)&g_hero.ground_type & (0xFFFFULL << 40)) || (g_hero.on_deadly_ground != 0) || (g_hero.ground_distance > 4.0f)) {
                force_lunge_air = 1;
            }
            target_s14_air = (s32)g_hero.melee_target;
            if (target_s14_air != 0) {
                FastVecSub((s32)((VecQuad*)v0), target_s14_air + 0x10, (s32) g_hero.motion.pos);
                target_distance = cam_get_view_space_vector_length((s32)((VecQuad*)v0));
                if (((target_distance > 2.0f) && (target_distance < 5.0f)) || (force_lunge_air != 0)) {
                    g_hero.target_speed = 0.075f;
                }
                hero_approach_speed(0.0069444445f, 0.0069444445f);
                vec_scale_to_length((s32) ((VecQuad*)v10), (s32)((u8 *)&g_hero), g_hero.ground_speed);
                cam_set_view_space_vector_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0f);
                FastVecAdd((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, (s32) ((VecQuad*)v10));
            } else {
                if ((force_lunge_air != 0) && (g_hero.state_timer < 0x46)) {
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
                ((HeroView *)g_hero_l20_extra_state)->f[0x180/4] = 0.1f;
                ((HeroView *)g_hero_l20_extra_state)->i[0x188/4] = 0x1E;
                g_hero.charge_hit_timer = 0x23;
                ((HeroView *)g_hero_l20_extra_state)->i[0x16C/4] = 0;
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
            if (g_hero_l20_lock_flag_a != 0) {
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
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_l20_action_table[g_hero.attack_record].w[0x18/4])) {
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
                backward_push = 0.041666668f;
                backward_yaw = FastAddRotations(g_hero.motion.rot[2], 3.1415927f);
                if ((*(s32*)&g_pad_pressed_flags) & 8) {
                    backward_push = 0.050000004f;
                }
                g_hero.motion.velocity[0] = (f32) (g_hero.motion.velocity[0] + (FastCos(backward_yaw) * backward_push));
                g_hero.motion.velocity[1] = (f32) (g_hero.motion.velocity[1] + (FastSin(backward_yaw) * backward_push));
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
    case HERO_STATE_WRENCH_COMBO:                                      /* switch 1 */
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_l20_action_table[g_hero.attack_record].w[0x20/4])) {
            *(s8 *)((char *)&g_hero + 0x1239) = 2;
        }
        if (g_hero.on_ice_ground != 0) {
            hero_steer_reference_point();
            break;
        }
        attack_target = (s32)g_hero.melee_target;
        g_hero.target_speed = 0.0f;
        attack_entry = (g_hero.attack_record * 0x2C) + (s32)g_hero_l20_action_table;
        if ((attack_target != 0) && (g_hero.state_timer < 4)) {
            position_s13 = &g_hero.motion;
            target_gap = vec_distance_xy(attack_target + 0x10, (s32) position_s13);
            if ((*(s32*)&g_hero_l20_lock_flag_a) != 0) {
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
            trail_history = (char *)&g_hero + 0x18E0;
            level_init_pending_slot((s32) g_hero.moby, (s32) trail_history);
            level_append_record_to_table((s32) trail_history, 0x30, 2, 0.0f);
            level_append_record_to_table((s32) trail_history, 0x17, 4, 0.0f);
            level_append_record_to_table((s32) trail_history, 0xC, 6, 0.0f);
        }
        trail_mode = (g_hero.state_timer > trail_switch_frame) ? 5 : 0;
        moby_update_transform_history_followers((s32) ((char *)&g_hero + 0x18E0), trail_mode);
        if (g_hero.on_ice_ground != 0) {
            state_frames_air_s1f = g_hero.state_timer;
            if ((state_frames_air_s1f > hit_start_frame) && (state_frames_air_s1f < 0x11) && (g_hero.motion.forward_speed < 0.14166668f)) {
                g_hero.motion.velocity[0] = (f32) (g_hero.motion.velocity[0] + (FastCos(g_hero.motion.rot[2]) * 0.020000001f));
                g_hero.motion.velocity[1] = (f32) (g_hero.motion.velocity[1] + (FastSin(g_hero.motion.rot[2]) * 0.020000001f));
                qcopy(g_hero.motion.resolved_velocity_xy, g_hero.motion.velocity);
            }
            hero_steer_reference_point();
        } else {
            if (g_hero.state_timer > hit_start_frame) {
                hero_approach_speed(0.05277778f, 0.025f);
            }
            if (g_hero.heading_locked != 0) {
                hero_compute_push_direction(g_hero.attack_target_yaw);
            } else {
                hero_compute_push_direction(99999.0f);
            }
        }
        if (g_hero.state.current == HERO_STATE_WALLOPER_ATTACK) {
            state_frames_hit_s1f = g_hero.state_timer;
            if ((state_frames_hit_s1f > hit_start_frame) && (state_frames_hit_s1f < 0x16)) {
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
                    swing_angle = g_hero.motion.rot[2];
                    (*(u16*)((u8*)v10+10)) = (*(u16*)((s8 *)(weapon_moby) + 0xAA));
                    v40[0] = FastCos(swing_angle) * 0.8f;
                    swing_offset_y = FastSin(swing_angle) * 0.8f;
                    v40[2] = 0.55f;
                    v40[1] = swing_offset_y;
                    FastVecAdd((s32) v40, (s32) v40, (s32) position_s1f);
                    part_emit_effects_at_nearby_mobys((s32) weapon_moby, coll_process_hit(0.8f, (s32) v40, 0, (s32) weapon_moby, (s32)((VecQuad*)v0)));
                    swing_angle = FastAddRotations(g_hero.motion.rot[2], -0.8726647f);
                    v40[0] = FastCos(swing_angle) * 0.8f;
                    swing_offset_y_2 = FastSin(swing_angle) * 0.8f;
                    v40[2] = 0.55f;
                    v40[1] = swing_offset_y_2;
                    FastVecAdd((s32) v40, (s32) v40, (s32) position_s1f);
                    part_emit_effects_at_nearby_mobys((s32) weapon_moby, coll_process_hit(0.8f, (s32) v40, 0, (s32) g_hero.moby, (s32)((VecQuad*)v0)));
                    swing_angle = FastAddRotations(g_hero.motion.rot[2], 0.8726647f);
                    v40[0] = FastCos(swing_angle) * 0.8f;
                    swing_offset_y_3 = FastSin(swing_angle) * 0.8f;
                    v40[2] = 0.55f;
                    v40[1] = swing_offset_y_3;
                    FastVecAdd((s32) v40, (s32) v40, (s32) position_s1f);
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
        force_slide_fx = 0;
        if ((g_hero.in_water != 0) && (g_hero.water_depth < 0.25f)) {
            force_slide_fx = 1;
        }
        if ((g_hero.wading != 0) || (force_slide_fx != 0)) {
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
            old_stick_angle = ReadPadFloatHistory(1);
            if ((FastDiffRots(old_stick_angle, ReadPadFloatHistory(7)) > 1.9198624f) && (math_fabs(g_hero.motion.yaw_error) > 1.2217306f) && (g_hero.stick_magnitude == 1.0f)) {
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
            pending_impulse = g_hero.move_impulse;
            hero_build_move_impulse(0.7f, 0.0f);
            (*(VecQuad*)v0) = *(VecQuad *)g_hero.move_impulse;
            forward_speed = g_hero.target_speed + hero_get_speed_along_forward((s32)((VecQuad*)v0));
            g_hero.target_speed = forward_speed;
            if (forward_speed < 0.011666667f) {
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
                abs_heading_error_s2 = math_fabs(g_hero.motion.yaw_error);
                if (((g_hero.stick_magnitude < 0.9f) || ((g_hero.item_anim_held != 0) && (g_hero.run_quick_turn == 0))) && (abs_heading_error_s2 > 0.78539824f)) {
                    accel_factor = 0.0f;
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
        speed_accel = accel_factor * 0.005f;
        decel_s2 = 0.0055555557f;
        if (g_hero.run_quick_turn != 0) {
            skid_speed_scale = 2.617994f - g_hero.motion.yaw_error;
            if (skid_speed_scale > 1.0f) {
                skid_speed_scale = 1.0f;
            }
            if (skid_speed_scale < 0.2f) {
                skid_speed_scale = 0.2f;
            }
            decel_s2 = 0.004722222f;
            g_hero.target_speed = (f32) (g_hero.target_speed * skid_speed_scale);
        }
        abs_heading_error_2 = math_fabs(g_hero.motion.yaw_error);
        if ((g_hero.stick_magnitude < 0.75f) && (abs_heading_error_2 > 0.6108653f)) {
            turn_speed_scale = 1.0f - (abs_heading_error_2 * 0.4f);
            if (turn_speed_scale < 0.0f) {
                turn_speed_scale = 0.0f;
            }
            g_hero.target_speed = (f32) (g_hero.target_speed * turn_speed_scale);
        }
        hero_approach_speed(speed_accel, decel_s2);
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
    case HERO_STATE_CHARGE_BOOTS:                                      /* switch 1 */
        snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        hero_resolve_stick_direction(1.0f, 0);
        g_hero.target_speed = 0.19166668f;
        pad_clamp_stick_to_unit_range((s32)((VecQuad*)v0), (s32) ((char *)&g_hero + 0x9F0), 0.17f);
        turn_input = (g_hero.stick_magnitude * 0.020362178f) * v0[0];
        if ((*(s32*)&g_hero_l20_lock_flag_a) == 0) {
            if (g_hero.state_timer < 0x3C) {
                turn_input *= 0.1f;
                g_hero.target_speed = 0.5f;
            }
        }
        if (g_hero.stick_magnitude > 0.2f) {
            hero_rotate_matrix(0.0f, 0.0f, turn_input);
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
            for (hit_index = 0; hit_index < hit_count; hit_index++) {
                if (moby_is_in_special_class_range(((s32 *)g_special_moby_table)[hit_index]) != 0) {
                    moby_queue_hit(((s32 *)g_special_moby_table)[hit_index], (s32) g_hero.moby, 0x10000, (s32) &g_hero.motion, (s32) ((VecQuad*)v20), 1.0f);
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
        ((HeroView *)g_hero_l20_state_alias)->f[0x60/4] = (f32) -lean_from_turn;
        ((HeroView *)g_hero_l20_state_alias)->f[0x278/4] = arm_lean_s7b;
        ((HeroView *)g_hero_l20_state_alias)->f[0x1C8/4] = arm_lean_s7b;
        break;
    case HERO_STATE_ICE_RUN:                                      /* switch 1 */
        hero_steer_reference_point();
        cam_set_limits_first(0.04f, 0.2f);
        cam_set_limits_second(0.04f, 0.2f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        anim_s2e = (hero_moby->next_seq);
        if (anim_s2e == 0x37) {
            heading_error_limit = 1.4f;
            clamped_heading_error = g_hero.motion.yaw_error;
            if ((clamped_heading_error > 1.4f) || (heading_error_limit = -1.4f, (clamped_heading_error < -1.4f))) {
                clamped_heading_error = heading_error_limit;
            }
            ((HeroView *)g_hero_l20_state_alias)->f[0x60/4] = (f32) (clamped_heading_error * -0.14f);
            ((HeroView *)g_hero_l20_state_alias)->f[0x118/4] = (f32) (clamped_heading_error * 0.3f);
            ((HeroView *)g_hero_l20_state_alias)->f[0x1C0/4] = (f32) (clamped_heading_error * -0.22f);
            ((HeroView *)g_hero_l20_state_alias)->f[0x278/4] = (f32) (clamped_heading_error * 0.4f);
            ((HeroView *)g_hero_l20_state_alias)->f[0x274/4] = (f32) (math_fabs(clamped_heading_error) * -0.09f);
            ((HeroView *)g_hero_l20_state_alias)->f[0x270/4] = (f32) (math_fabs(clamped_heading_error) * 0.08f);
        } else if (anim_s2e == 0x66) {
            slide_angle = FastAddRotations(fast_subtract_rotations(fast_arc_tan(g_hero.motion.displacement[0], g_hero.motion.displacement[1]), g_hero.motion.rot[2]), 3.1415927f);
            slide_tilt = g_hero.motion.flat_speed * 6.9813175f;
            if (slide_tilt > 0.43633235f) {
                slide_tilt = 0.43633235f;
            }
            slide_tilt_x = FastCos(slide_angle) * slide_tilt;
            slide_tilt_y = -FastSin(slide_angle);
            ((HeroView *)g_hero_l20_state_alias)->f[0x114/4] = slide_tilt_x;
            ((HeroView *)g_hero_l20_state_alias)->f[0x110/4] = (f32) (slide_tilt_y * slide_tilt);
        }
        if (g_hero.air_frames != 0) {
            wall_rate = 0.0069444445f;
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32) g_hero.motion.displacement, wall_rate);
        } else {
            g_hero.motion.velocity[2] = 0.0f;
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.041666668f);
            break;
        }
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
        falling_speed = g_hero.motion.displacement[2] - 0.013888889f;
        g_hero.motion.velocity[2] = falling_speed;
        if (falling_speed > -0.011111111f) {
            g_hero.motion.velocity[2] = -0.011111111f;
        }
        if (yaw_change > 0.023271061f) {
            yaw_change = 0.023271061f;
        }
        lean_amount = yaw_change * 9.0f;
        math_approach_with_velocity((s32) g_hero.motion.rot, lean_amount * 0.5f, (s32) &g_hero.roll_spring_velocity, 0.007f, 0.17f, 0.020362178f, 0);
        math_approach_with_velocity((s32) &g_hero.motion.rot[1], -g_hero.slide_pitch, (s32) &g_hero.slide_pitch_vel, 0.035f, 0.3f, 0.031997707f, 0);
        cam_set_limits_second(0.009f, 0.22f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        ((HeroView *)g_hero_l20_state_alias)->f[0x118/4] = (f32) (lean_amount * 2.1f);
        ((HeroView *)g_hero_l20_state_alias)->f[0x110/4] = (f32) (lean_amount * 3.5f);
        break;
    case HERO_STATE_GRIND:                                      /* switch 1 */
    case HERO_STATE_GRIND_JUMP:                                      /* switch 1 */
    case HERO_STATE_GRIND_RAIL_TRANSFER:                                      /* switch 1 */
    case HERO_STATE_GRIND_ATTACK:                                      /* switch 1 */
    case HERO_STATE_GRIND_HURT:                                      /* switch 1 */
        state_s27 = g_hero.state.current;
        if (((u32) (state_s27 - 0x28) >= 2U) && (state_s27 != HERO_STATE_GRIND_HURT)) {
            snd_update_slot_object(0, (s32) g_hero.moby, 0);
        } else {
            voice_s27 = g_hero.sound_slots[0];
            if (voice_s27 != -1) {
                voice_entry_s27 = VOICE_ROW(voice_s27);
                if (((s32)voice_entry_s27->voice.moby) == g_hero.moby) {
                    if ((voice_entry_s27->voice.state) != VOICE_FREE) {
                        snd_stop_voice(voice_s27);
                    }
                }
            }
            g_hero.sound_slots[0] = -1;
        }
        state_s27_launch = g_hero.state.current;
        if ((state_s27_launch == HERO_STATE_GRIND) || (state_s27_launch == HERO_STATE_GRIND_ATTACK)) {
            qcopy(v0, g_hero.motion.pos);
            spray_angle = FastAddRotations(g_hero.rail_dir_yaw, math_random_signed_float_range(0.0f, 0.52359885f));
            spray_speed = math_random_float_range(0.06666667f, 0.116666675f);
            v10[0] = FastCos(spray_angle) * spray_speed;
            spray_vel_y = FastSin(spray_angle) * spray_speed;
            v10[2] = 0.0f;
            v10[1] = spray_vel_y;
            v10[2] = math_random_float_range(0.050000004f, 0.083333336f);
            v10[3] = -0.008333334f;
            part_spawn_white_flash((s32)((VecQuad*)v0), (s32) ((VecQuad*)v10), 0, -1.0f);
        }
        held_item = (void *)g_hero.items[0].item_id;
        rail_steer_enabled = 0;
        item_has_rail_boost = ((&g_item_l20_record_table[g_item_slot_to_record[(s32)held_item]])->hold_type != 0);
        if ((s32)held_item == 0xD) {
            item_has_rail_boost = 0;
        }
        if (item_has_rail_boost != 0) {
            rail_steer_enabled = g_hero.item_anim_held != 0;
        }
        position_rail = &g_hero.motion;
        find_nearest_path_point((s32)g_hero.rail_spline, (s32) position_rail, (s32) g_hero.rail_point, (s32) &g_hero.rail_segment, (s32) &g_hero.rail_seg_frac, g_hero.rail_spline_loops, 999.0f, 2.0f, 2.5f);
        if (g_hero.rail_switching != 0) {
            find_nearest_path_point((s32)g_hero.transfer_from_spline, (s32) position_rail, (s32) g_hero.prev_rail_point, (s32) &g_hero.prev_rail_segment, (s32) &g_hero.prev_rail_seg_frac, g_hero.transfer_from_loops, 999.0f, 2.0f, 2.5f);
        }
        force_rail_drop = 0;
        if (g_hero.ground_distance > 1.0699999f) {
            state_rail = g_hero.state.current;
            if ((state_rail != HERO_STATE_GRIND_JUMP) && (state_rail != HERO_STATE_GRIND_HURT) && (g_hero.rail_switching == 0)) {
                force_rail_drop = g_hero.control_mode_timer >= 0x1F;
            }
        }
        if (force_rail_drop != 0) {
            g_hero.unk_6C8 = (s32) (g_hero.unk_6C8 + 1);
        } else {
            g_hero.unk_6C8 = 0;
        }
        rail_end_frames = g_hero.rail_off_frames;
        if (((rail_end_frames != 0) && ((g_hero.rail_off_frames = rail_end_frames + 1) != 0)) || (force_rail_drop != 0)) {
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
                lookahead_distance = g_hero.motion.full_speed * 30.0f;
                qcopy(v20, g_hero.motion.pos);
                probe_segment = g_hero.rail_segment;
                probe_segment_pos = g_hero.rail_seg_frac;
                lookahead_result = Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32) ((VecQuad*)v20), (s32) &probe_segment, (s32) &probe_segment_pos, g_hero.rail_spline_loops, lookahead_distance);
                qcopy(v30, g_hero.motion.pos);
                probe_segment = g_hero.rail_segment;
                probe_segment_pos = g_hero.rail_seg_frac;
                if ((((lookahead_result | Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32) ((VecQuad*)v30), (s32) &probe_segment, (s32) &probe_segment_pos, g_hero.rail_spline_loops, lookahead_distance + 0.1f)) == 0) || (g_hero.rail_spline_loops != 0)) && (g_hero.state.current == HERO_STATE_GRIND)) {
                    rail_bank = fast_subtract_rotations(g_hero.rail_dir_yaw, fast_arc_tan(v30[0] - v20[0], v30[1] - v20[1])) * 0.47f;
                    if (rail_bank > 0.78539824f) {
                        rail_bank = 0.78539824f;
                    }
                    if (rail_bank < -0.78539824f) {
                        rail_bank = -0.78539824f;
                    }
                    cam_set_limits_first(0.03f, 0.2f);
                    if (g_hero.grind_anim_variant != 0) {
                        (*(f32*)&g_hero_l20_signed_scalar) = -rail_bank;
                    } else {
                        (*(f32*)&g_hero_l20_signed_scalar) = rail_bank;
                    }
                }
            }
            state_rail_blend = g_hero.state.current;
            if ((state_rail_blend != HERO_STATE_GRIND_JUMP) && (state_rail_blend != HERO_STATE_GRIND_HURT) && (state_rail_blend != HERO_STATE_GRIND_RAIL_TRANSFER)) {
                (*(f32*)&g_hero_speed_blend_value) = fast_arc_tan(vec_length_xy((s32) g_hero.motion.displacement), g_hero.motion.displacement[2]);
            }
            if (item_has_rail_boost != 0) {
                cam_damping = 0.3f;
                cam_set_limits_fourth(0.017f, cam_damping);
                cam_set_limits_second(0.027f, cam_damping);
                cam_set_limits_third(0.027f, cam_damping);
                rail_look_target = (s32)g_hero.grind_look_moby;
                if (rail_look_target != 0) {
                    FastVecSub((s32) ((VecQuad*)v20), rail_look_target + 0x10, (s32) g_hero.motion.pos);
                    matrix_mul_vec3((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), (s32) g_hero.inv_rot_matrix);
                    look_yaw = fast_arc_tan(v20[0], v20[1]);
                    if ((*(u8*)((s8 *)((char *)g_hero.moby) + 0x42)) == 0x31) {
                        look_yaw = fast_subtract_rotations(look_yaw, 1.5707965f);
                        look_scale = 0.2f;
                    } else {
                        look_yaw = fast_subtract_rotations(look_yaw, -1.5707965f);
                        look_scale = 0.5f;
                    }
                    ((HeroView *)g_hero_l20_state_alias)->f[0x1C8/4] = (f32) (look_yaw * look_scale);
                    ((HeroView *)g_hero_l20_state_alias)->f[0x278/4] = (f32) (look_yaw * cam_damping);
                } else {
                    anim_rail = (*(u8*)((s8 *)((char *)g_hero.moby) + 0x43));
                    if (anim_rail == 0x31) {
                        rail_arm_scale = 0.58823526f;
                        rail_arm_angle = FastAddRotations(-0.8203048f, g_hero.rail_lean);
                        rail_arm_base = 0.73303837f;
                        ((HeroView *)g_hero_l20_state_alias)->f[0x278/4] = rail_arm_angle;
                        ((HeroView *)g_hero_l20_state_alias)->f[0x118/4] = FastAddRotations(rail_arm_base, g_hero.rail_lean * rail_arm_scale);
                        ((HeroView *)g_hero_l20_state_alias)->f[0x1C8/4] = FastAddRotations(rail_arm_base, g_hero.rail_lean * rail_arm_scale);
                    } else if (anim_rail == 0x48) {
                        rail_arm_scale = 0.5f;
                        rail_arm_angle = FastAddRotations(0.13962635f, g_hero.rail_lean);
                        rail_arm_base = -0.06981318f;
                        ((HeroView *)g_hero_l20_state_alias)->f[0x278/4] = rail_arm_angle;
                        ((HeroView *)g_hero_l20_state_alias)->f[0x118/4] = FastAddRotations(rail_arm_base, g_hero.rail_lean * rail_arm_scale);
                        ((HeroView *)g_hero_l20_state_alias)->f[0x1C8/4] = FastAddRotations(rail_arm_base, g_hero.rail_lean * rail_arm_scale);
                    } else if (anim_rail == 0x47) {
                        rail_arm_scale = 0.58823526f;
                        rail_arm_angle = FastAddRotations(-0.8203048f, g_hero.rail_lean);
                        rail_arm_base = 0.73303837f;
                        ((HeroView *)g_hero_l20_state_alias)->f[0x278/4] = rail_arm_angle;
                        ((HeroView *)g_hero_l20_state_alias)->f[0x118/4] = FastAddRotations(rail_arm_base, g_hero.rail_lean * rail_arm_scale);
                        ((HeroView *)g_hero_l20_state_alias)->f[0x1C8/4] = FastAddRotations(rail_arm_base, g_hero.rail_lean * rail_arm_scale);
                    }
                }
            }
            next_rail_point = path_advance_index((s32)g_hero.rail_spline, g_hero.rail_segment, g_hero.grind_direction, g_hero.rail_spline_loops);
            FastVecSub((s32) ((VecQuad*)v20), (s32) &((VecQuad *)g_hero.rail_spline)[next_rail_point + 1], (s32)((VecQuad*)v0));
            if (FastVecLength((s32) ((VecQuad*)v20)) < 0.001f) {
                if (g_hero.rail_segment == next_rail_point) {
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
                state_rail_steer = g_hero.state.current;
                if ((((u32) (state_rail_steer - 0x28) < 2U) && (g_hero.frames_since_landing == 0)) || (state_rail_steer == HERO_STATE_GRIND_HURT)) {
                    if (g_hero.rail_gap_jump != 0) {
                        yaw_to_jump = fast_arc_tan(g_hero.jump_target_pos[0] - g_hero.motion.pos[0], g_hero.jump_target_pos[1] - g_hero.motion.pos[1]);
                        if (FastDiffRots(g_hero.motion.rot[2], yaw_to_jump) < 1.5707965f) {
                            g_hero.motion.move_yaw = yaw_to_jump;
                            hero_steer_heading(0, 0.04f, 0.2f, 0.10471977f);
                        }
                    }
                    if ((g_hero.rail_switching != 0) && (g_hero.rail_transfer_frames < 0x31)) {
                        FastVecSub((s32) ((VecQuad*)v20), (s32)((VecQuad*)v0), (s32) ((VecQuad*)v10));
                        hop_frames = g_hero.rail_transfer_frames + 1;
                        g_hero.rail_transfer_frames = hop_frames;
                        FastVecScale((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), (f32) hop_frames * 0.020833334f);
                        prev_hop_fraction = (f32) (g_hero.rail_transfer_frames - 1) * 0.020833334f;
                        FastVecSub((s32) ((VecQuad*)v30), (s32)((VecQuad*)v0), (s32) ((VecQuad*)v10));
                        FastVecScale((s32) ((VecQuad*)v30), (s32) ((VecQuad*)v30), prev_hop_fraction);
                        g_hero.motion.pos[2] = (f32) (g_hero.motion.pos[2] + (M2C_BITWISE(f32, v20[2]) - v30[2]));
                        FastVecAdd((s32) ((VecQuad*)v30), (s32) ((VecQuad*)v10), (s32) ((VecQuad*)v20));
                        FastVecSub((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v30), (s32) g_hero.motion.pos);
                        g_hero.motion.velocity[0] = v20[0];
                        g_hero.motion.velocity[1] = v20[1];
                        FastVecSub((s32) ((VecQuad*)v20), (s32)((VecQuad*)v0), (s32) g_hero.rail_point);
                        rail_height = g_hero.rail_point[2];
                        hop_z = g_hero.motion.pos[2] + M2C_BITWISE(f32, v20[2]);
                        g_hero.motion.pos[2] = hop_z;
                        if (hop_z < rail_height) {
                            if (g_hero.rail_transfer_frames < 0x31) {
                                if (hop_z < rail_height) {
                                    g_hero.motion.pos[2] = rail_height;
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
                    steer_offset = 0.0f;
                    if ((g_hero.stick_magnitude > 0.2f) && (rail_steer_enabled != 0)) {
                        hero_resolve_stick_direction(1.0f, 0);
                        steer_offset = fast_subtract_rotations(g_hero.motion.move_yaw, g_hero.rail_dir_yaw);
                        if (steer_offset > 0.78539824f) {
                            steer_offset = 0.78539824f;
                        } else if (steer_offset < -0.78539824f) {
                            steer_offset = -0.78539824f;
                        }
                    }
                    math_approach_with_velocity((s32)&g_hero.rail_lean, steer_offset, (s32)&g_hero.grind_lean_vel, 0.015f, 0.3f, 0.0f, 0);
                    ApproachValue((s32)&g_hero.grind_base_speed, 0.20000002f, 0.004166667f);
                    ahead_segment = g_hero.rail_segment;
                    ahead_segment_pos = g_hero.rail_seg_frac;
                    qcopy(v20, g_hero.motion.pos);
                    Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32) ((VecQuad*)v20), (s32) &ahead_segment, (s32) &ahead_segment_pos, g_hero.rail_spline_loops, 0.3f);
                    slope_angle = fast_arc_tan(vec_distance_xy((s32)g_hero.rail_point, (s32) ((VecQuad*)v20)), M2C_BITWISE(f32, v20[2]) - g_hero.rail_point[2]);
                    if (slope_angle > 0.0f) {
                        slope_speed_target = slope_angle * -0.07957746f;
                        if (slope_angle > 0.26179942f) {
                            g_hero.grind_pose = 0;
                        } else if ((slope_angle < 0.13962635f) && (g_hero.grind_pose == 0)) {
                            g_hero.grind_pose = -1;
                        }
                    } else {
                        slope_speed_target = -slope_angle * 0.38197184f;
                        if (slope_angle < -0.19198623f) {
                            g_hero.grind_pose = 1;
                        } else if ((slope_angle > -0.122173056f) && (g_hero.grind_pose == 1)) {
                            g_hero.grind_pose = -1;
                        }
                    }
                    if (g_hero.grind_slope_speed < slope_speed_target) {
                        ApproachValue((s32) &g_hero.grind_slope_speed, slope_speed_target, 0.0022222223f);
                    } else {
                        ApproachValue((s32) &g_hero.grind_slope_speed, slope_speed_target, 0.00055555557f);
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
                    position_rail_snap = &g_hero.motion;
                    FastVecSub((s32) ((VecQuad*)v20), (s32) rail_point, (s32) position_rail_snap);
                    tether_distance = -FastVecLength((s32) ((VecQuad*)v20));
                    math_spring_float_to_goal((s32) &tether_distance, (s32) &g_hero.rail_pull_speed, 0.0f, 0.03f, 0.3f, 0.116666675f);
                    rail_gap = FastVecLength((s32) ((VecQuad*)v20));
                    if (rail_gap < g_hero.rail_pull_speed) {
                        g_hero.rail_pull_speed = rail_gap;
                    }
                    tether_limit = g_hero.rail_pull_speed;
                    if (tether_limit < rail_gap) {
                        vec_scale_to_length((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), tether_limit);
                    }
                    FastVecAdd((s32) position_rail_snap, (s32) position_rail_snap, (s32) ((VecQuad*)v20));
                    z_snap = g_hero.motion.pos[2];
                    rail_z_snap = g_hero.rail_point[2];
                    if (z_snap < rail_z_snap) {
                        if (g_hero.ground_distance < 1.0f) {
                            if (z_snap < rail_z_snap) {
                                g_hero.motion.pos[2] = rail_z_snap;
                            }
                        }
                    }
                }
                if (g_hero.state.current == HERO_STATE_GRIND_ATTACK) {
                    if (g_hero.state_timer < 0x14) {
                        hit_angle = FastAddRotations(g_hero.rail_dir_yaw, math_random_signed_float_range(0.3490659f, 0.6108653f));
                        v50[0] = FastCos(hit_angle);
                        v50[1] = FastSin(hit_angle);
                        v50[2] = 0.0f;
                        make_hit_descriptor((s32) ((VecQuad*)v20), (s32) g_hero.moby, 0x10000, 1.0f, (s32) v50);
                        qcopy(v60, g_hero.motion.pos);
                        v60[2] += 0.6f;
                        coll_process_hit(1.0f, (s32) ((VecQuad*)v60), 0x10, (s32) g_hero.moby, (s32) ((VecQuad*)v20));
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
        FastVecSub((s32) ((VecQuad*)v60), (s32)g_hero.ledge_hang_pos, (s32)g_hero.unk_550);
        vec_clear_128((s32)g_hero.motion.velocity);
        if (g_hero.state.current == HERO_STATE_LEDGE_SHIMMY_POSITIVE_YAW) {
            FastVecCross((s32) v40, (s32)g_hero.gravity_dir, (s32) ((VecQuad*)v60));
        } else {
            FastVecCross((s32) v40, (s32) ((VecQuad*)v60), (s32)g_hero.gravity_dir);
        }
        vec_scale_to_length((s32) v40, (s32) v40, 0.2f);
        FastVecAdd((s32) v50, (s32)g_hero.motion.pos, (s32) v40);
        if ((hero_find_ledge_grab((s32)&g_hero.motion, (s32)g_hero.motion.rot, 0) != 0) && (hero_find_ledge_grab((s32) v50, (s32)g_hero.motion.rot, (s32)((VecQuad*)v0)) != 0)) {
            FastVecSub((s32)g_hero.motion.velocity, (s32)((VecQuad*)v0), (s32)g_hero.motion.pos);
            table_offset = FloatToInt(g_hero.anim_frame) * 4;
            speed_table = (s32)g_hero_state_machine_bytes;
            vec_scale_to_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, *(f32*)(table_offset + speed_table) * 0.5f);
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
            glide_pitch = 0.0f;
            if (g_hero.ground_distance > 4.0f) {
                glide_pitch = 0.43633235f;
            }
            qcopy(v0, g_hero.motion.rot);
            math_approach_with_velocity((s32) &v0[1], glide_pitch, (s32) &g_hero.motion.rot_spring_vel[1], 0.02f, 0.3f, 0.043633237f, 0);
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
        velocity_s2c = g_hero.motion.velocity;
        hero_apply_mode_pose_offsets();
        hero_build_move_impulse(0.7f, 0.0f);
        hero_apply_mode_transform((s32) velocity_s2c, (s32) velocity_s2c, g_hero.fall_state_gravity);
        if (cam_get_view_space_height((s32) velocity_s2c) < -0.8333334f) {
            cam_set_view_space_height((s32) velocity_s2c, (s32) velocity_s2c, -0.8333334f);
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
        button_held = (s32) ((PadDwords *)&g_pad_state)->held_pressed.l & PAD_CROSS;
        if (g_hero.levitator_power == 0.0f) {
            button_held = 0;
        }
        if (button_held != 0) {
            ApproachValue((s32) &g_hero.levitator_power, 0.0f, 0.1f);
            velocity_s82 = g_hero.motion.velocity;
            cam_offset_point_in_view_space((s32) velocity_s82, (s32) velocity_s82, 0.025f);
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
        vertical_velocity_s82 = cam_get_view_space_height((s32)g_hero.motion.velocity);
        if ((g_hero.levitator_power > 25.0f) && (g_hero.levitator_low_frames < 0x5A) && (vertical_velocity_s82 < 0.0f) && (ground_height_s82 = g_hero.ground_distance, (ground_height_s82 < 1.2f))) {
            vertical_scale_s82 = (ground_height_s82 - 0.25f) * 1.0526315f;
            g_hero.levitator_low_frames = (s16) ((u16) g_hero.levitator_low_frames + 1);
            if (vertical_scale_s82 < 0.0f) {
                vertical_scale_s82 = 0.0f;
            }
            cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, vertical_velocity_s82 * vertical_scale_s82);
            if (g_hero.ground_distance < 0.25f) {
                math_spring_float_to_goal((s32)&g_hero.motion.pos[2], (s32)&g_hero.levitator_power_vel, g_hero.ground_z + 0.25f, 0.027f, 0.3f, 0.083333336f);
            }
        } else if (vertical_velocity_s82 > 0.0f) {
            g_hero.levitator_low_frames = 0;
        }
        (*(f32*)&g_camera_l20_view_height) = cam_get_view_space_height((s32)g_hero.motion.velocity);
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
        ApproachHeroVelocity(approach_rate);
        break;
    case HERO_STATE_PACK_GLIDE:                                       /* switch 1 */
        if (hero_slot_item_id(3) == ITEM_HELI_PACK) {
            voice_s8 = g_hero.sound_slots[4];
            if (voice_s8 != -1) {
                voice_entry_s8 = VOICE_ROW(voice_s8);
                if ((((s32)voice_entry_s8->voice.moby) == g_hero.moby) && ((voice_entry_s8->voice.state) != VOICE_FREE)) {
                    snd_stop_voice(voice_s8);
                }
            }
            g_hero.sound_slots[4] = -1;
            snd_update_slot_object(3, (s32) g_hero.moby, 2);
        } else {
            voice_s8_alt = g_hero.sound_slots[3];
            if (voice_s8_alt != -1) {
                voice_entry_s8_alt = VOICE_ROW(voice_s8_alt);
                if ((((s32)voice_entry_s8_alt->voice.moby) == g_hero.moby) && ((voice_entry_s8_alt->voice.state) != VOICE_FREE)) {
                    snd_stop_voice(voice_s8_alt);
                }
            }
            g_hero.sound_slots[3] = -1;
            snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        }
        stick_turn_scale = 0.050000004f;
        if (g_hero.items[3].item_id == ITEM_THRUSTER_PACK) {
            stick_turn_scale = 0.083333336f;
        }
        sink_scale = 0.72f;
        sink_scale_override = g_hero.glide_boost;
        if (g_hero.hover_active != 0) {
            stick_turn_scale = 0.12833333f;
            sink_scale = 0.98640007f;
        }
        if (sink_scale_override != 0.0f) {
            sink_scale = sink_scale_override;
        }
        velocity_s8 = g_hero.motion.velocity;
        vertical_speed_s8 = cam_get_view_space_height((s32) velocity_s8);
        hero_resolve_stick_direction(stick_turn_scale, 0);
        hero_steer_heading(0, 0.025f, 0.3f, 0.20943955f);
        hero_approach_speed(0.004166667f, 0.0019444445f);
        hero_compute_push_direction(99999.0f);
        hero_apply_mode_pose_offsets();
        cam_project_vector_onto_view_plane((s32) velocity_s8, (s32) velocity_s8);
        math_spring_float_to_goal((s32) &vertical_speed_s8, (s32) ((char *)&g_hero + 0xA98), -stick_turn_scale * sink_scale, 0.025f, 0.3f, 0.28333336f);
        hero_apply_mode_transform((s32) velocity_s8, (s32) velocity_s8, -vertical_speed_s8);
        hero_z_s8 = g_hero.motion.pos[2];
        if (hero_z_s8 < g_hero.smoothed_ground_z) {
            ApproachValue((s32) &g_hero.smoothed_ground_z, hero_z_s8, 0.06666667f);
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
            anim_frame_s12 = g_hero.anim_frame;
            if ((anim_frame_s12 >= 4.0f) && (anim_frame_s12 <= 7.0f)) {
                EmitHeroRandomizedMotionEffects(7, 0, 0);
            }
        }
        jump_start_frame = g_hero.takeoff_frame;
        jump_state_frames = g_hero.state_timer;
        if (jump_state_frames == jump_start_frame) {
            qcopy(g_hero.fall_look_point, g_hero.motion.pos);
        }
        if ((g_hero.frames_since_landing != 0) || ((jump_state_frames < jump_start_frame) && (state_jump = g_hero.state.current, (state_jump != HERO_STATE_HIGH_JUMP)) && (state_jump != HERO_STATE_PACK_LONG_JUMP) && (state_jump != HERO_STATE_JUMP_12) && (state_jump != HERO_STATE_WALL_JUMP) && (state_jump != HERO_STATE_LEDGE_JUMP) && (state_jump != HERO_STATE_JUMP_137) && (state_jump != HERO_STATE_CLANK_LEDGE_JUMP))) {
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
                    state_frames_s09 = g_hero.state_timer;
                    if (state_frames_s09 < (g_hero.takeoff_frame + 4)) {
                        cam_offset_point_by_side_direction((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, (f32) state_frames_s09 * 0.0044444446f);
                    }
                }
                if (g_hero.state.current == HERO_STATE_PACK_JUMP) {
                    state_frames_s10 = g_hero.state_timer;
                    if (state_frames_s10 < 0x22) {
                        cam_offset_point_by_side_direction((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, (f32) state_frames_s10 * 0.014722222f);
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
                velocity_s12 = g_hero.motion.velocity;
                capped_speed = vec_length_xy((s32) velocity_s12);
                if (capped_speed > 0.06166667f) {
                    capped_speed = 0.06166667f;
                }
                vec_set_length_xy((s32) velocity_s12, (s32) velocity_s12, capped_speed);
            }
        }
        ground_z = g_hero.ground_z;
        tracked_z = g_hero.smoothed_ground_z;
        if (tracked_z < ground_z) {
            raised_tracked_z = tracked_z + 0.10000001f;
            g_hero.smoothed_ground_z = raised_tracked_z;
            if (ground_z < raised_tracked_z) {
                g_hero.smoothed_ground_z = ground_z;
            }
        }
        hero_z = g_hero.motion.pos[2];
        if (hero_z < g_hero.smoothed_ground_z) {
            g_hero.smoothed_ground_z = hero_z;
        }
        if ((g_hero.takeoff_frame < g_hero.state_timer) && (cam_get_view_space_height((s32) g_hero.motion.velocity) < 0.001f) && ((g_hero.velocity_keys_active == 0) || (g_hero.state_timer > g_hero.velocity_keys_end_frame)) && ((g_hero.state.current != HERO_STATE_DOUBLE_JUMP) || (g_hero.state_timer >= 0x12))) {
            landing_param = g_hero.fall_gravity;
            g_hero.past_jump_apex = 1U;
            if (landing_param != 0.0f) {
                g_hero.jump_gravity = landing_param;
            }
        }
        if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            hero_apply_mode_pose_offsets();
        }
        if (g_hero.vehicle_mode == HERO_AS_CLANK) {
            UpdateHeroMotionResponseParameters();
        }
        state_air = g_hero.state.current;
        if ((state_air == HERO_STATE_PACK_LONG_JUMP) || (state_air == HERO_STATE_THRUSTER_JUMP)) {
            moby_update_transform_history_followers((s32) ((char *)&g_hero + 0x18E0), (g_hero.state_timer < 0xD) ? 0 : 2);
        }
        if (g_hero.state.current == HERO_STATE_BOUNCE_JUMP) {
            moby_update_transform_history_followers((s32) ((char *)&g_hero + 0x18E0), (g_hero.state_timer < 0xE) ? 0 : 2);
        }
        if (g_hero.state.current == HERO_STATE_PACK_LONG_JUMP) {
            if (g_hero.state_timer >= 9) {
                if (g_hero.anim_frame < 28.0f) {
                    hero_build_relative_point((s32)((VecQuad*)v0), 1, 0.8f, 0.0f, 0.3f);
                    swing_hit_count = coll_process_hit(0.9f, (s32)((VecQuad*)v0), 0, (s32) g_hero.moby, 0);
                    if (swing_hit_count != 0) {
                        FastVecScale((s32) ((VecQuad*)v10), (s32) g_hero.motion.displacement, 7.0f);
                        for (swing_hit_index = 0; swing_hit_index < swing_hit_count; swing_hit_index++) {
                            if (moby_is_in_special_class_range(((s32 *)g_special_moby_table)[swing_hit_index]) != 0) {
                                moby_queue_hit(((s32 *)g_special_moby_table)[swing_hit_index], (s32) g_hero.moby, 0x10000, (s32) &g_hero.motion, (s32) ((VecQuad*)v10), 1.0f);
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
        forward_speed_s16 = cam_get_view_space_vector_length((s32)g_hero.motion.velocity);
        forward_decel = 0.0011111111f;
        if ((g_hero.air_frames == 0) && (g_hero.state_timer >= 0xB)) {
            forward_decel = 0.0027777778f;
        }
        forward_speed_s16 = forward_speed_s16 - forward_decel;
        if (forward_speed_s16 < 0.0f) {
            forward_speed_s16 = 0.0f;
        }
        if (g_hero.on_magnet_ground != 0) {
            hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        }
        velocity_s16 = g_hero.motion.velocity;
        cam_set_view_space_vector_length((s32) velocity_s16, (s32) velocity_s16, forward_speed_s16);
        hero_apply_mode_transform((s32) velocity_s16, (s32) velocity_s16, 0.004f);
        break;
    case HERO_STATE_SURFACE_HURT:                                      /* switch 1 */
        qzero(g_drive_velocity_view);
        g_hero.motion.velocity[2] = -0.38333336f;
        break;
    case HERO_STATE_APPROACH_TARGET_POSE:                                      /* switch 1 */
        FastVecSub((s32)((VecQuad*)v0), (s32)g_hero.target_pose, (s32)g_hero.motion.pos);
        g_hero.motion.move_yaw = fast_arc_tan(v0[0], v0[1]);
        distance_to_goal = vec_length_xy((s32)((VecQuad*)v0));
        if (distance_to_goal > 0.2f) {
            hero_ptr = &g_hero;
            hero_ptr->stick_magnitude = 1.0f;
            g_hero.motion.move_yaw = fast_arc_tan(v0[0], v0[1]);
            g_hero.target_speed = distance_to_goal;
            if (distance_to_goal < g_hero_l20_speed_params[0][2]) {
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
        attack_entry_s4d = (s32) &g_hero_l20_action_table[g_hero.attack_record];
        attack_kind_s4d = (*(s32*)((s8 *)(attack_entry_s4d) + 4));
        switch (attack_kind_s4d) {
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
            anim_frame_s4d = g_hero.anim_frame;
            if ((f32) (*(s32*)((s8 *)(attack_entry_s4d) + 0x1C)) <= anim_frame_s4d) {
                if (anim_frame_s4d <= (f32) (*(s32*)((s8 *)(attack_entry_s4d) + 0x20))) {
                    hit_joint = (((*(s32*)((s8 *)(attack_entry_s4d) + 4)) ^ 1) == 0) ? 0 : 2;
                    moby_transform_joint_to_world((s32) g_hero.moby, hit_joint, (s32) ((VecQuad*)v10));
                    moby_transform_joint_to_world((s32) g_hero.moby, hit_joint | 1, (s32) ((VecQuad*)v20));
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
        rate_s4e = 0.005f;
        wall_normal_s4e = g_hero.motion.resolved_velocity_z;
        hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32) wall_normal_s4e, rate_s4e);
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
        max_turn_rate_s40 = 0.16580631f;
        turn_accel_s40 = 0.033f;
        if (g_hero.run_quick_turn != 0) {
            max_turn_rate_s40 = 0.19489513f;
            turn_accel_s40 = 0.037f;
        }
        hero_steer_heading(0, turn_accel_s40, 0.15f, max_turn_rate_s40);
        hero_approach_speed(0.005f, 0.0055555557f);
        if (g_hero.motion.flat_speed < 0.011666667f) {
            g_hero.run_turning = 1U;
            if ((math_fabs(g_hero.motion.yaw_error) > 1.7453294f) && (g_hero.stick_magnitude > 0.8f)) {
                g_hero.run_quick_turn = 1U;
            }
        }
        old_stick_angle_s40 = ReadPadFloatHistory(0);
        if ((FastDiffRots(old_stick_angle_s40, ReadPadFloatHistory(2)) > 2.617994f) && (math_fabs(g_hero.motion.yaw_error) > 1.2217306f) && (g_hero.stick_magnitude > 0.8f)) {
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
                skid_speed_cap_s40 = 0.050000004f - (math_fabs(g_hero.motion.yaw_error) * 0.02122066f);
                if (skid_speed_cap_s40 < 0.0f) {
                    skid_speed_cap_s40 = 0.0f;
                }
                if (skid_speed_cap_s40 < g_hero.target_speed) {
                    g_hero.target_speed = skid_speed_cap_s40;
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
        ground_speed_s42 = vec_length_xy((s32)g_hero.motion.velocity);
        if (g_hero.air_frames != 0) {
            ground_speed_s42 = ground_speed_s42 * 0.99f;
        } else {
            ground_speed_s42 = ground_speed_s42 * 0.92f;
        }
        func_L00_002EE4D8((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, ground_speed_s42);
        hero_s42 = ((void*)((char *)&g_hero + 0xF0)) - 0xF0;
        (*(s32*)((s8 *)(hero_s42) + 0xF8)) = 0;
        if ((*(s16*)((s8 *)(hero_s42) + 0x34E)) != 0) {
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
        FastVecSub((s32) ((VecQuad*)v60), (s32)g_hero.ledge_hang_pos, (s32)g_hero.unk_550);
        vec_clear_128((s32) g_hero.motion.velocity);
        if (g_hero.state.current == HERO_STATE_CLANK_LEDGE_SHIMMY_YAW_PLUS_90) {
            FastVecCross((s32) v40, (s32) g_hero.gravity_dir, (s32) ((VecQuad*)v60));
        } else {
            FastVecCross((s32) v40, (s32) ((VecQuad*)v60), (s32) g_hero.gravity_dir);
        }
        vec_scale_to_length((s32) v40, (s32) v40, 0.2f);
        FastVecAdd((s32) v50, (s32)g_hero.motion.pos, (s32) v40);
        if ((hero_find_ledge_grab((s32)&g_hero.motion, (s32)g_hero.motion.rot, 0) != 0) && (hero_find_ledge_grab((s32) v50, (s32)g_hero.motion.rot, (s32)((VecQuad*)v0)) != 0)) {
            FastVecSub((s32)g_hero.motion.velocity, (s32)((VecQuad*)v0), (s32)g_hero.motion.pos);
            vec_scale_to_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, g_hero_l20_speed_scale_table[FloatToInt(g_hero.anim_frame)] * 0.5f);
            break;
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
    /* A new sub-state or animation restarts its frame counter. */
    if (prev_substate != g_hero.state.step) {
        g_hero.step_frames = 0;
    }
    if (prev_anim != (hero_moby->next_seq)) {
        g_hero.anim_seq_frames = 0;
    }
}

