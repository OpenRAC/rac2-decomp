#include "names.h"
/* func_L03_002BF8F0 (Endako): the hero's per-frame state handler, a 147-way switch on the
   state at 0x2294 over 45 bodies (24860 bytes, level 3 only).  One function: one prologue,
   one return.  It is func_L20_002CD928's sibling: the same code with the states 0x2E, 0x30,
   0x32-0x37, 0x65, 0x67, 0x72, 0x73, 0x78, 0x7C, 0x7F, 0x86 and 0x8D-0x94 left out (they go to
   the common tail), and without the 0x1492 and 0x22B9 branches Yeedil has in the shared
   states.  Ported from that match by renaming the per-level symbols and pruning.

   The unit's flags (config/cflags.txt) are the ones L20_002CD928 needs, minus the two for its
   state 0x7C (see its header and docs/build/compiler-notes.md): -g, -ffast-math, -frac2-zero-ti-por,
   -frac2-hazard-labels.  Dropping any of them breaks the match. */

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
extern f32 g_hero_scale_table[];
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
extern f32 g_hero_l03_speed_params[][4] MACRO_ADDR;
extern s32 g_hero_l03_block_flag MACRO_ADDR;
extern u8 g_hero_state_buffer[];
extern s32 g_bot_child_value MACRO_ADDR;
extern s32 g_level_flag_word_a MACRO_ADDR;
extern s32 g_level_flag_word_b MACRO_ADDR;
extern s32 g_level_flag_word_c MACRO_ADDR;
extern u8 g_hero_l03_state_alias[];
extern u8 g_hero_l03_aux_state[];
extern u8 g_hero_l03_view_space_height[];
extern u8 g_nearby_l03_moby_list[];
extern u8 g_hero_l03_motion_params[];
extern u8 g_hero_l03_speed_value[];
extern u8 g_hero_l03_signed_scalar[];
extern Rec2C g_hero_state_params[];
extern u8 g_level_data_buffer[];
extern WeaponRow g_item_l03_record_table[];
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
extern void HeroUpdateHopVelocity(void);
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
extern s32 hero_get_gadget_value(s32);
extern void hero_exit_vehicle_mode(s32);
extern void DeflectHeroOffSteepSurface(s32);
extern s32 hero_l20_set_move_state(s32, s32);
/* Runs one frame of the hero's current state (0x2294): steers the heading, sets speed and
   velocity and drives the animation and effects that state needs. Clears the timers at 0x1C0 and
   0x1C4 if the substate or the animation changed during the frame. */
void hero_l03_update_state_machine(void) {
    f32 speed_scale;
    s32 lim67;
    s32 *cnt32;
    Hero *hero;
    f32 vec0[4] __attribute__((aligned(16)));
    f32 vec10[4] __attribute__((aligned(16)));
    f32 vec20[4] __attribute__((aligned(16)));
    f32 vec30[4] __attribute__((aligned(16)));
    f32 vec40[4] __attribute__((aligned(16)));
    f32 vec50[4] __attribute__((aligned(16)));
    f32 vec60[8] __attribute__((aligned(16)));
    f32 matrix70[16] __attribute__((aligned(16)));
    f32 vec_c0[4] __attribute__((aligned(16)));
    f32 vec_d0[4] __attribute__((aligned(16)));
    f32 stick_turn;
    f32 aim_blend;
    s32 forced_anim;
    s32 forced_blend;
    f32 run_accel;
    void *impulse;
    void* face_moby_23;
    void* velocity_state_74;
    f32 launch_accel;
    void* launch_velocity;
    s32 value1;
    void* ptr4;
    s32 value2;
    s32 value3;
    void* ptr5;
    s32 value4;
    void* ptr6;
    s32 move_start_frame;
    s32 move_end_frame;
    s32 rise_end_frame;
    s32 history_mode;
    f32 k02;
    s32 cntA40;

    f32 spill_float1;
    f32 spill_float2;
    f32 arrival_frames;
    f32 arrival_frames_other;
    f32 limited_speed;
    f32 sprung_speed;
    f32 vertical_speed;
    s32 probe_segment;
    f32 probe_fraction;
    s32 ahead_segment;
    f32 ahead_fraction;
    f32 sprung_offset;
    f32 glide_vertical_speed;
    s32 entry_substate;
    s32 entry_anim_id;
    s32 can_lean;
    f32 turn_anim_speed;
    f32 side_angle;
    f32 side_offset_dy;
    f32 horizontal_speed;
    f32 push_cos;
    f32 jump_target_range;
    f32 probe_y_center;
    f32 scalar9;
    f32 probe_y_right;
    f32 scalar11;
    f32 probe_y_left;
    f32 half_steer_lean;
    f32 scalar14;
    f32 scalar15;
    f32 spark_velocity_y;
    f32 slope_angle;
    f32 rail_speed;
    f32 offset_length;
    f32 yaw_to_other_rail;
    f32 hit_angle;
    f32 raised_z;
    f32 scalar23;
    f32 goal_distance;
    f32 scalar25;
    f32 target_distance;
    f32 side_offset_y;
    f32 frames_to_arrive;
    f32 heading_yaw;
    f32 stick_push_y;
    f32 speed;
    f32 max_speed;
    f32 aim_angle;
    f32 max_offset;
    f32 hover_vertical_speed;
    f32 glide_z;
    f32 damped_speed;
    f32 scalar38;
    f32 scalar39;
    f32 rail_direction;
    f32 new_z;
    f32 sink_ratio_override;
    f32 scalar43;
    f32 ground_z;
    f32 position_z;
    f32 override_value;
    f32 attack_frame_4d;
    f32 scalar48;
    f32 scalar49;
    f32 scalar50;
    f32 scalar51;
    f32 ground_clearance;
    f32 attack_frame;
    f32 lunge_turn_magnitude;
    f32 impulse_speed;
    f32 scalar56;
    f32 scalar57;
    f32 scalar58;
    f32 scalar59;
    f32 spark_angle;
    f32 lookahead_distance;
    f32 prev_switch_blend;
    f32 saved_speed;
    f32 scalar64;
    f32 prior_stick_angle;
    f32 scalar66;
    f32 scalar67;
    f32 drag;
    f32 prev_rope_length;
    f32 rope_length_change;
    f32 swing_half_period;
    f32 scalar72;
    f32 distance_error;
    f32 old_stick_angle;
    f32 scalar75;
    f32 scalar76;
    f32 spark_speed;
    f32 scalar78;
    f32 probe_angle;
    f32 scalar80;
    f32 prev_vertical_velocity;
    f32 scalar82;
    f32 turn_error;
    f32 sharp_turn_error;
    f32 rail_point_z;
    f32 rail_floor_z;
    f32 hover_clearance;
    f32 tracked_z;
    f32 rail_position_z;
    f32 scalar90;
    f32 hover_damping;
    f32 scalar92;
    f32 friction;
    f32 scalar94;
    f32 scalar95;
    f32 scalar96;
    f32 scalar97;
    f32 turn_angle_magnitude;
    f32 stop_distance;
    f32 lunge_turn_angle;
    f32 scalar101;
    f32 scalar102;
    f32 aim_joint_angle;
    f32 lean_target;
    f32 ramp;
    f32 scalar106;
    f32 scalar107;
    f32 target_gap;
    f32 scalar109;
    f32 lunge_scale;
    f32 scalar111;
    f32 slope_boost;
    f32 lean_angle;
    f32 hover_accel;
    f32 scalar115;
    f32 turn_accel;
    f32 scalar117;
    f32 scalar118;
    f32 scalar119;
    f32 scalar120;
    f32 scalar121;
    f32 scalar122;
    f32 scalar123;
    f32 turn_max_rate;
    f32 scalar125;
    f32 anim_time_ratio;
    f32 skid_scale;
    f32 sharp_turn_scale;
    f32 aim_weight;
    f32 scalar130;
    f32 decel;
    f32 advance_distance;
    f32 curve_lean;
    f32 aim_base_angle;
    f32 slide_speed;
    f32 target_yaw;
    f32 swing_moby_yaw;
    f32 stick_push;
    f32 min_vertical_speed;
    f32 turn_angle;
    f32 accel_scale;
    f32 run_decel;
    f32 scalar143;
    f32 rise_speed;
    f32 scalar145;
    f32 lunge_window;
    f32 steer_turn;
    f32 scalar148;
    f32 scalar149;
    f32 aim_scale;
    f32 max_lunge_scale;
    f32 glide_speed;
    f32 glide_sink_ratio;
    f32 scalar154;
    f32 skid_speed_cap;
    f32 steer_lean;
    f32 air_skid_cap;
    f32 scalar158;
    s16 takeoff_frame;
    s32 value6;
    s16 swing_phase;
    s32 value8;
    s32 value9;
    s32 attack_kind_4d;
    s32 turn_anim;
    s32 value12;
    s32 value13;
    s32 value14;
    s32 value15;
    s32 value16;
    s32 jump_target_moby;
    s32 lunge_target_moby;
    s32 aim_target_moby;
    s32 air_frames;
    s32 value21;
    s32 voice_slot;
    s32 voice_slot_a;
    s32 voice_slot_b;
    s32 probe_hit_end;
    s32 joint_index;
    s32 aims_item;
    s32 value28;
    s32 hit_count;
    s32 rail_end_frames;
    s32 value31;
    s32 next_path_node;
    s32 switch_frames;
    s32 slam_hit_count;
    s32 value35;
    s32 value36;
    s32 value37;
    s32 pull_substate;
    s32 jump_frames;
    s32 attack_kind;
    s32 attack_kind_switch;
    s32 combo_frames;
    s32 value43;
    s32 strike_frames;
    s32 value45;
    s32 frames_state_9;
    s32 frames_state_a;
    s32 value48;
    s32 value49;
    s32 value50;
    s32 value51;
    s32 value52;
    s32 value53;
    s32 value54;
    s32 value55;
    s32 boost_held;
    s32 velocity_addr;
    s32 value58;
    s32 value59;
    s32 keep_heading;
    s32 auto_aim;
    s32 value62;
    s32 left_rail_high;
    s32 hit_index;
    s32 slam_hit_index;
    s32 value66;
    s32 force_forward_speed;
    s32 use_turn_mode_1;
    s32 below_target;
    s32 value70;
    s32 value71;
    s32 swinging_forward;
    s32 value73;
    s32 value74;
    s32 value75;
    s32 scale_offset;
    s32 value77;
    s32 value78;
    s32 lunge_auto_aim;
    s32 scale_table;
    s32* ptr7;
    s32* ptr8;
    u16 value81;
    u16 value82;
    u16 value83;
    u32 value84;
    u32 state_now;
    u32 value86;
    u32 rail_state;
    u32 spark_state;
    u32 height_check_state;
    u32 slope_state;
    u32 follow_state;
    u32 air_state;
    u32 history_state;
    u32 stop_state;
    u32 value95;
    u8 aim_anim_id;
    u8 anim_id;
    u8 value98;
    u8 value99;
    void* velocity_stick;
    void* ptr10;
    void* velocity_attack;
    VoicePoolRow *voice;
    void* velocity_boost;
    VoicePoolRow *voice_a;
    VoicePoolRow *voice_b;
    Moby *anim_moby;
    void* ptr17;
    void* ptr18;
    void* ride_moby;
    void* held_item_id;
    Moby *hero_moby;
    void* hero7C;
    f32 target_pitch;
    f32 pulse_step;
    f32 min_speed;
    void* heroA30;
    void* speed_limit_pvars;
    void* velocity_rising;
    void* input_direction;
    void* history_data;
    void* rail_point;
    void* velocity_glide;
    void* ptr28;
    void* ptr29;
    void* velocity_swing;
    void* velocity_limited;
    void* velocity_falling;
    void* position_lunge;
    void* position_strike;
    void* position_rail;
    void* ptr36;
    void* ptr37;
    void* position_swing;
    void* attack_params;
    void* held_moby;
    void* position_on_rail;
    void* ptr42;
    void* velocity_rope;
    void* position_rope;
    Moby *anim_moby_back;
    void* pull_target;
    void* swing_moby_pvars;
    void* speed_limit_moby;
    Moby *anim_moby_forward;
    Moby *anim_moby_2f;
    Moby *swing_moby;
    void* rail_hero;
    void* attack_params_4d;
    void* hero_base;
    void* ptr55;
    void* ptr56;
    void* ptr57;
    void* ptr58;
    void* velocity_slide;
    void* velocity_hop;
    void* face_moby_8a;

    /* Remember the substate and animation so their timers can be cleared at the end if either
       changes. */
    entry_substate = g_hero.state.step;
    hero_moby = g_hero.moby;
    entry_anim_id = (s32) (hero_moby->next_seq);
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
        state_now = g_hero.state.current;
        if ((state_now == HERO_STATE_LOOK) || (state_now == HERO_STATE_LOOK_WITH_WEAPON)) {
            if (g_hero.hide_hero != 0) {
                (*(VecQuad*)vec0) = 0;
                vec0[0] = 1.0f;
                matrix_mul_vec3((s32) g_hero.motion.move_dir, (s32)((VecQuad*)vec0), (s32)&g_hero_l03_aux_state[0x218]);
                g_hero.motion.move_yaw = ((HeroView *)g_hero_l03_aux_state)->f[0];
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
            stop_state = g_hero.state.current;
            g_hero.target_speed = 0.0f;
            if (stop_state == HERO_STATE_STOP) {
                ramp = g_hero.motion.move_slope + 1.0f;
                if (ramp > 1.0f) {
                    ramp = 1.0f;
                }
                anim_moby = g_hero.moby;
                decel = ramp * 0.0075000003f;
                g_hero.stop_decel = decel;
                if ((anim_moby->seq) == (anim_moby->next_seq)) {
                    anim_time_ratio = g_hero.motion.flat_speed / decel;
                    if ((anim_time_ratio > 5.0f) && ((f32) (anim_moby->next_frame) < 5.5f)) {
                        AdjustHeroAnimationSpeedForTargetFrame(13.0f, anim_time_ratio, 0.5f, -1.0f);
                        if (g_hero.anim_speed > 1.1f) {
                            g_hero.anim_speed = 1.1f;
                        }
                    } else if ((f32) (*(u8*)((s8 *)((char *)g_hero.moby) + 0x41)) > 6.5f) {
                        g_hero.anim_speed = 1.0f;
                    }
                }
            } else if (stop_state == HERO_STATE_CROUCH) {
                decel = 0.0075000003f;
            } else {
                decel = 0.004916667f;
            }
            hero_approach_speed(0.0f, decel);
            vec_clear_128((s32)g_hero.motion.velocity);
            hero_shrink_vector_by_amount(decel);
            if ((g_hero.on_magnet_ground != 0) && (g_status_flag_b[3] != 0)) {
                velocity_addr = (s32)g_hero.motion.velocity;
                if (g_hero.ground_distance > 0.2f) {
                    hero_apply_mode_transform(velocity_addr, velocity_addr + 0x30, 0.0061111115f);
                } else {
                    hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.015000001f);
                    if (g_hero.ground_moby != 0) {
                        qcopy(g_hero.motion.pos, g_hero.ground_point);
                        g_hero.ground_distance = 0.0f;
                        g_hero.air_frames = 0;
                    }
                }
            } else {
                DeflectHeroOffSteepSurface(0);
                if (g_hero.air_frames == 0) {
                    hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.015000001f);
                } else {
                    hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.0069444445f);
                    hero_cancel_velocity_into_wall();
                }
            }
        break;
    case HERO_STATE_BIKE_85:                                      /* switch 1 */
        ride_moby = g_hero.ship_moby;
        qcopy(g_hero.motion.pos, (u8 *)ride_moby + 0x10);
        qcopy(g_hero.motion.rot, (u8 *)ride_moby + 0xF0);
        break;
    case HERO_STATE_WAIT_FOR_ITEM_RELEASE_THEN_IDLE:                                      /* switch 1 */
        forced_anim = -1;
        forced_blend = 0;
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
        if ((forced_anim != -1) && ((*(u8*)((s8 *)((char *)g_hero.moby) + 0x42)) != 0x36)) {
            set_hero_animation(forced_anim, 0, (f32) forced_blend);
        } else {
            anim_moby_2f = g_hero.moby;
            if (((anim_moby_2f->anim_flags) & 2) && ((anim_moby_2f->seq) == 0x36)) {
                set_hero_animation(hero_get_gadget_value(0), 0, 5.0f);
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
        face_moby_8a = g_hero.pull_target;
        if (face_moby_8a != 0) {
            g_hero.motion.move_yaw = fast_arc_tan((*(f32*)((s8 *)(face_moby_8a) + 0x10)) - (hero_moby->position[0]), (*(f32*)((s8 *)(face_moby_8a) + 0x14)) - (hero_moby->position[1]));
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
        face_moby_23 = g_hero.grapple_target;
        if (face_moby_23 != 0) {
            g_hero.motion.move_yaw = fast_arc_tan((*(f32*)((s8 *)(face_moby_23) + 0x10)) - (hero_moby->position[0]), (*(f32*)((s8 *)(face_moby_23) + 0x14)) - (hero_moby->position[1]));
            hero_steer_heading(0, 0.02f, 0.15f, 0.10471977f);
        }
        break;
    /* Pulls toward the target moby; once the quadratic has a positive root, stores it as the
       frames left and enters the second phase. */
    case HERO_STATE_GRAPPLE_PULL:                                      /* switch 1 */
        qcopy(vec0, g_hero.grapple_target->position);
        target_distance = fast_vec_dist((s32) g_hero.motion.pos, (s32)((VecQuad*)vec0));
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
        if ((math_solve_quadratic((s32) &arrival_frames, (s32) &arrival_frames_other, -0.0058333334f, g_hero.grapple_pull_speed, 1.9f - g_hero.grapple_distance) > 0) && (arrival_frames > 0.0f)) {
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
            target_pitch = FastAddRotations(-fast_arc_tan(vec_distance_xy((s32) g_hero.motion.pos, (s32)((VecQuad*)vec0)), vec0[2] - g_hero.motion.pos[2]), 1.5707965f);
            StepAngleTowardTarget((s32) &g_hero.motion.rot[1], 0, target_pitch, 0.10762865f);
        }
        vec20[0] = FastCos(FastAddRotations(g_hero.motion.rot[2], -1.5707965f)) * -0.57f;
        side_offset_y = FastSin(FastAddRotations(g_hero.motion.rot[2], -1.5707965f)) * -0.57f;
        vec20[2] = 0;
        vec20[1] = side_offset_y;
        FastVecAdd((s32) ((VecQuad*)vec20), (s32) ((VecQuad*)vec20), (s32) g_hero.motion.pos);
        FastVecSub((s32) ((VecQuad*)vec10), (s32) g_hero.grapple_target->position, (s32) ((VecQuad*)vec20));
        vec_scale_to_length((s32) g_hero.motion.velocity, (s32) ((VecQuad*)vec10), g_hero.grapple_pull_speed);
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
        qcopy(vec0, g_hero.grapple_target->position);
        g_hero.grapple_distance = fast_vec_dist((s32)g_hero.motion.pos, (s32)((VecQuad*)vec0));
        FastVecAdd((s32) ((VecQuad*)vec10), (s32)g_hero.motion.pos, (s32)g_hero.motion.velocity);
        FastVecSub((s32) ((VecQuad*)vec30), (s32) ((VecQuad*)vec10), (s32)((VecQuad*)vec0));
        vec_scale_to_length((s32) ((VecQuad*)vec30), (s32) ((VecQuad*)vec30), g_hero.tether_radius);
        FastVecAdd((s32) ((VecQuad*)vec20), (s32)((VecQuad*)vec0), (s32) ((VecQuad*)vec30));
        FastVecSub((s32)g_hero.motion.velocity, (s32) ((VecQuad*)vec20), (s32)g_hero.motion.pos);
        break;
    /* Hanging from a moby and swinging, probably the swingshot. */
    case HERO_STATE_GRAPPLE_SWING:                                      /* switch 1 */
        if ((g_hero.anim_flags & 2) && ((hero_moby->next_seq) == 0x34)) {
            set_hero_animation(0x35, 0xA, 12.0f);
            g_hero.anim_speed = 0.3f;
        }
        swing_moby = g_hero.swing_target_moby;
        prev_vertical_velocity = g_hero.motion.velocity[2];
        if (swing_moby != 0) {
            swing_moby_pvars = (swing_moby->pvars);
            if ((swing_moby_pvars != 0) && ((*(s32*)((s8 *)(swing_moby_pvars) + 0x34)) != 0)) {
                swing_moby_yaw = (swing_moby->rot[2]);
                if (FastDiffRots(swing_moby_yaw, g_hero.motion.rot[2]) > 90.0f) {
                    swing_moby_yaw = FastAddRotations(swing_moby_yaw, 3.1415927f);
                }
                math_approach_with_velocity((s32) &g_hero.swing_yaw, swing_moby_yaw, (s32) &g_hero.swing_yaw_vel, 0.02f, 0.3f, 0.0f, 0);
            }
        }
        g_hero.motion.move_yaw = (f32) g_hero.swing_yaw;
        hero_steer_heading(0, 0.02f, 0.3f, 0.078539826f);
        FastVecSub((s32)((VecQuad*)vec0), (s32) g_hero.swing_target_moby->position, (s32) g_hero.motion.pos);
        vec_scale_to_length((s32)((VecQuad*)vec0), (s32)((VecQuad*)vec0), 1.0f);
        if (vec0[2] < 0.23f) {
            vec0[2] = 0.23f;
        }
        vec_clear_128((s32) ((VecQuad*)vec20));
        vec20[2] = g_hero.motion.rot[2];
        euler_to_matrix((s32) ((VecQuad*)vec40), (s32) ((VecQuad*)vec20));
        matrix_from_basis_rows((s32) ((VecQuad*)matrix70), (s32) ((VecQuad*)vec40));
        transform_vector((s32)((VecQuad*)vec0), (s32)((VecQuad*)vec0), (s32) ((VecQuad*)matrix70));
        vec10[0] = -fast_arc_tan(square_root((vec0[0] * vec0[0]) + (vec0[2] * vec0[2])), vec0[1]);
        heading_yaw = fast_arc_tan(vec0[2], vec0[0]);
        vec10[1] = heading_yaw;
        math_approach_with_velocity((s32) &g_hero.motion.rot[1], heading_yaw, (s32) &g_hero.motion.rot_spring_vel[1], 0.04f, 0.2f, 0.15998854f, 0);
        math_approach_with_velocity((s32) g_hero.motion.rot, vec10[0], (s32) g_hero.motion.rot_spring_vel, 0.04f, 0.2f, 0.15998854f, 0);
        below_target = g_hero.motion.pos[2] < (*(f32*)((s8 *)((char *)g_hero.swing_target_moby) + 0x18));
        if (g_hero.swing_hooked != 0) {
            if ((below_target != 0) && (g_hero.state_timer >= 0x29) && (g_hero.stick_magnitude > 0.25f)) {
                hero_resolve_stick_direction(1.0f, 0);
                stick_push = g_hero.stick_magnitude * 0.0035f;
                if (stick_push > 0.083333336f) {
                    stick_push = 0.083333336f;
                }
                vec30[0] = FastCos(g_hero.motion.move_yaw) * stick_push;
                stick_push_y = FastSin(g_hero.motion.move_yaw) * stick_push;
                velocity_stick = g_hero.motion.velocity;
                (*(s32*)&vec30[2]) = 0;
                vec30[1] = stick_push_y;
                FastVecAdd((s32) velocity_stick, (s32) velocity_stick, (s32) ((VecQuad*)vec30));
            }
            if (g_hero.swing_hooked != 0) {
                position_swing = &g_hero.motion;
                if ((vec_distance_xy((s32) position_swing, (s32) g_hero.swing_target_moby->position) < (g_hero.swing_rest_length * 1.57f)) || (g_hero.ground_distance > 1.5f)) {
                    velocity_swing = g_hero.motion.velocity;
                    hero_apply_mode_transform((s32) velocity_swing, (s32) g_hero.motion.displacement, 0.011111111f);
                    if ((g_hero.swing_entry_push != 0) && (cam_get_view_space_height((s32) velocity_swing) > 0.0f)) {
                        FastVecSub((s32) ((VecQuad*)vec30), (s32) position_swing, (s32) g_hero.swing_target_moby->position);
                        hero_apply_mode_transform((s32) velocity_swing, (s32) velocity_swing, 0.015833333f);
                    }
                }
                drag = FastVecLength((s32)g_hero.motion.velocity) * 0.00025f;
                FastVecScale((s32) ((VecQuad*)vec30), (s32)g_hero.motion.velocity, -1.0f);
                vec_scale_to_length((s32) ((VecQuad*)vec30), (s32) ((VecQuad*)vec30), drag);
                FastVecAdd((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, (s32) ((VecQuad*)vec30));
            }
        }
        speed_limit_moby = g_hero.swing_target_moby;
        if (speed_limit_moby != 0) {
            speed_limit_pvars = (*(void**)((s8 *)(speed_limit_moby) + 0x68));
            velocity_limited = g_hero.motion.velocity;
            if (speed_limit_pvars != 0) {
                speed = FastVecLength((s32) velocity_limited);
                max_speed = (*(f32*)((s8 *)(speed_limit_pvars) + 0xC));
                limited_speed = speed;
                if (max_speed < speed) {
                    ApproachValue((s32) &limited_speed, max_speed, 0.004166667f);
                    vec_scale_to_length((s32) velocity_limited, (s32) velocity_limited, limited_speed);
                }
            }
        }
        side_angle = FastAddRotations(g_hero.motion.rot[2], -1.5707965f);
        position_rope = &g_hero.motion;
        velocity_rope = g_hero.motion.velocity;
        vec_d0[0] = FastCos(side_angle) * 0.15f;
        side_offset_dy = FastSin(side_angle) * 0.15f;
        (*(s32*)&vec_d0[2]) = 0;
        vec_d0[1] = side_offset_dy;
        FastVecAdd((s32) vec_d0, (s32) vec_d0, (s32) position_rope);
        FastVecAdd((s32) ((VecQuad*)vec30), (s32) vec_d0, (s32) velocity_rope);
        FastVecSub((s32) ((VecQuad*)vec_c0), (s32) ((VecQuad*)vec30), (s32) g_hero.swing_target_moby->position);
        vec_scale_to_length((s32) ((VecQuad*)vec_c0), (s32) ((VecQuad*)vec_c0), g_hero.swing_length);
        FastVecAdd((s32) ((VecQuad*)vec30), (s32) g_hero.swing_target_moby->position, (s32) ((VecQuad*)vec_c0));
        FastVecSub((s32) velocity_rope, (s32) ((VecQuad*)vec30), (s32) vec_d0);
        prev_rope_length = g_hero.swing_length;
        math_spring_float_to_goal((s32) &g_hero.swing_length, (s32) &g_hero.swing_length_vel, g_hero.swing_rest_length, g_hero.swing_rope_spring_k, g_hero.swing_rope_damping, g_hero.swing_rope_max_speed);
        rope_length_change = g_hero.swing_length - prev_rope_length;
        if (g_hero.swing_length < FastVecLength((s32) ((VecQuad*)vec_c0))) {
            vec_scale_to_length((s32) ((VecQuad*)vec_c0), (s32) ((VecQuad*)vec_c0), rope_length_change);
            FastVecAdd((s32) position_rope, (s32) position_rope, (s32) ((VecQuad*)vec_c0));
        }
        if ((g_hero.swing_entry_push != 0) && (below_target != 0)) {
            min_speed = 0.23333335f;
            horizontal_speed = vec_length_xy((s32) velocity_rope);
            sprung_speed = horizontal_speed;
            if (horizontal_speed < min_speed) {
                math_spring_float_to_goal((s32) &sprung_speed, (s32) &g_hero.swing_push_speed, min_speed, 0.047f, 0.3f, 0.0f);
                vec30[0] = FastCos(g_hero.swing_yaw) * g_hero.swing_push_speed;
                push_cos = FastSin(g_hero.swing_yaw);
                vec30[2] = 0.0f;
                vec30[1] = push_cos * g_hero.swing_push_speed;
                FastVecAdd((s32) velocity_rope, (s32) velocity_rope, (s32) ((VecQuad*)vec30));
            }
        }
        if ((g_hero.swing_hooked != 0) && (g_hero.air_frames != 0) && (((prev_vertical_velocity < 0.0f) && (g_hero.motion.velocity[2] > 0.0f)) || (g_hero.swing_anim_dir != 0))) {
            g_hero.swing_entry_push = 0;
            swing_half_period = square_root(g_hero.swing_rest_length / g_hero.swing_gravity) * 3.1415927f;
            swing_phase = g_hero.swing_anim_dir;
            if (swing_phase != 0) {
                swinging_forward = swing_phase == 1;
            } else {
                (*(VecQuad*)vec30) = *(VecQuad *)g_hero.motion.displacement;
                swinging_forward = hero_get_speed_along_forward((s32) ((VecQuad*)vec30)) > 0.0f;
            }
            if (swinging_forward != 0) {
                if ((hero_moby->next_seq) != 0x35) {
                    set_hero_animation(0x35, 6, 17.0f);
                    g_hero.swing_anim_dir = 1;
                } else {
                    anim_moby_forward = g_hero.moby;
                    if ((anim_moby_forward->seq) == (anim_moby_forward->next_seq)) {
                        AdjustHeroAnimationSpeedForTargetFrame(42.0f, swing_half_period, 0.5f, -1.0f);
                        g_hero.swing_anim_dir = 0;
                    }
                }
            } else if ((hero_moby->next_seq) != 0x35) {
                set_hero_animation(0x35, 0x15, 9.0f);
                g_hero.swing_anim_dir = 2;
            } else {
                anim_moby_back = g_hero.moby;
                if ((anim_moby_back->seq) == (anim_moby_back->next_seq)) {
                    AdjustHeroAnimationSpeedForTargetFrame(12.0f, swing_half_period, 0.5f, -1.0f);
                    g_hero.swing_anim_dir = 0;
                }
            }
        }
        break;
    case HERO_STATE_WRENCH_SLAM:                                      /* switch 1 */
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_state_params[g_hero.attack_record].w[0x18/4])) {
            *(s8 *)((char *)&g_hero + 0x1239) = 2;
        }
        g_hero.target_speed = 0.0f;
        force_forward_speed = 0;
        if ((*(s64 *)&g_hero.ground_type & (0xFFFFULL << 40)) || (g_hero.on_deadly_ground != 0) || (g_hero.ground_distance > 4.0f)) {
            force_forward_speed = 1;
        }
        jump_target_moby = (s32)g_hero.melee_target;
        if (jump_target_moby != 0) {
            FastVecSub((s32)((VecQuad*)vec0), jump_target_moby + 0x10, (s32) g_hero.motion.pos);
            jump_target_range = cam_get_view_space_vector_length((s32)((VecQuad*)vec0));
            if (((jump_target_range > 2.0f) && (jump_target_range < 5.0f)) || (force_forward_speed != 0)) {
                g_hero.target_speed = 0.075f;
            }
            hero_approach_speed(0.0069444445f, 0.0069444445f);
            vec_scale_to_length((s32) ((VecQuad*)vec10), (s32)((u8 *)&g_hero), g_hero.ground_speed);
            cam_set_view_space_vector_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0f);
            FastVecAdd((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, (s32) ((VecQuad*)vec10));
        } else {
            if ((force_forward_speed != 0) && (g_hero.state_timer < 0x46)) {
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
        rise_speed = 0.12833333f;
        if (ground_clearance > 2.25f) {
            rise_speed = 0.064166665f;
        } else if (ground_clearance > 1.8f) {
            rise_speed = 0.08983333f;
        }
        if ((g_hero.anim_changing == 0) && (g_hero.anim_frame > 23.5f) && (g_hero.motion.displacement[2] < 0.0f) && (g_hero.air_frames != 0)) {
            qcopy(vec0, g_hero.motion.pos);
            hero_apply_mode_transform_reversed((s32)((VecQuad*)vec0), (s32)((VecQuad*)vec0), -0.5f);
            vec_scale_to_length((s32) vec40, (s32)((u8 *)&g_hero), 2.0f);
            make_hit_descriptor((s32) ((VecQuad*)vec10), (s32) g_hero.moby, 0x10000, 2.0f, (s32) vec40);
            vec10[3] = HIT_PUSH_MARK;
            (*(u8*)((u8*)vec20+9)) = 1;
            (*(u16*)((u8*)vec20+10)) = 0x47;
            (*(u8*)((u8*)vec20+8)) = 0;
            coll_process_hit(0.4f, (s32)((VecQuad*)vec0), 0x10, (s32) g_hero.moby, (s32) ((VecQuad*)vec10));
        }
        if (math_is_below_plane_within_depth(25.7f) != 0) {
            actuator_play_pattern(0x19);
            g_hero.item_hold_up_timer = 0x32;
            if (g_hero_override_flag != 0) {
                ((HeroView *)g_hero_l03_state_alias)->f[0x180/4] = 0.1f;
                ((HeroView *)g_hero_l03_state_alias)->i[0x188/4] = 0x1E;
                g_hero.charge_hit_timer = 0x23;
                ((HeroView *)g_hero_l03_state_alias)->i[0x16C/4] = 0;
            }
        }
        jump_frames = g_hero.state_timer;
        rise_end_frame = 0xE;
        if (jump_frames < 9) {
            velocity_rising = g_hero.motion.velocity;
            vertical_speed = cam_get_view_space_height((s32) velocity_rising);
            ApproachValue((s32) &vertical_speed, rise_speed, 0.041666668f);
            cam_set_view_space_height((s32) velocity_rising, (s32) velocity_rising, vertical_speed);
        } else if (jump_frames > rise_end_frame) {
            velocity_falling = g_hero.motion.velocity;
            hero_apply_mode_transform((s32) velocity_falling, (s32) velocity_falling, 0.036111113f);
            if (cam_get_view_space_height((s32) velocity_falling) < 0.0f) {
                g_hero.slam_descending = 1.0f;
            }
            min_vertical_speed = -0.6166667f;
            if (g_hero_l03_block_flag != 0) {
                min_vertical_speed = -1.1666667f;
            }
            if (cam_get_view_space_height((s32) velocity_falling) < min_vertical_speed) {
                cam_set_view_space_height((s32) velocity_falling, (s32) velocity_falling, min_vertical_speed);
            }
        }
        break;
    case HERO_STATE_WRENCH_THROW:                                      /* switch 1 */
    case HERO_STATE_AIMED_ATTACK:                                      /* switch 1 */
        g_hero.target_speed = 0.0f;
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_state_params[g_hero.attack_record].w[0x18/4])) {
            *(s8 *)((char *)&g_hero + 0x1239) = 2;
        }
        keep_heading = (g_hero.state.prev == HERO_STATE_LOOK) && (g_hero.state.prev_timer >= 0x15);
        if (keep_heading == 0) {
            if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
                use_turn_mode_1 = 0;
                if (g_hero.gravity_mode != HERO_GRAVITY_WORLD_DOWN) {
                    input_direction = g_hero.melee_target_dir;
                    turn_angle = hero_get_direction_angle_delta((s32) input_direction, 0);
                    turn_angle_magnitude = hero_get_direction_angle_delta((s32) input_direction, 1);
                } else {
                    turn_angle = fast_subtract_rotations(g_hero.attack_target_yaw, g_hero.motion.rot[2]);
                    turn_angle_magnitude = math_shortest_angle_delta(1, g_hero.attack_target_yaw, g_hero.motion.rot[2]);
                }
                if (turn_angle_magnitude < 4.3633237f) {
                    use_turn_mode_1 = 1;
                }
                if (turn_angle > 0.0f) {
                    g_hero.anim_speed = (f32) (1.0f / (turn_angle_magnitude + 1.0f));
                }
                g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
                qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
                if (use_turn_mode_1 != 0) {
                    hero_steer_heading(1, 0.057f, 0.2f, 0.2821616f);
                } else {
                    hero_steer_heading(0, 0.057f, 0.2f, 0.2821616f);
                }
            } else {
                    auto_aim = 1;
                    if ((g_hero.state.current == HERO_STATE_AIMED_ATTACK) && (g_hero.state_timer >= 0xC)) {
                        auto_aim = 0;
                    } else if ((g_hero.anim_changing == 0) && (g_hero.anim_frame > 6.0f)) {
                        auto_aim = 0;
                    }
                    if (auto_aim != 0) {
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
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_state_params[g_hero.attack_record].w[0x20/4])) {
            *(s8 *)((char *)&g_hero + 0x1239) = 2;
        }
        lunge_target_moby = (s32)g_hero.melee_target;
        g_hero.target_speed = 0.0f;
        attack_params = (g_hero.attack_record * 0x2C) + (s32)g_hero_state_params;
        if ((lunge_target_moby != 0) && (g_hero.state_timer < 4)) {
            position_lunge = &g_hero.motion;
            target_gap = vec_distance_xy(lunge_target_moby + 0x10, (s32) position_lunge);
            if ((*(s32*)&g_hero_l03_block_flag) != 0) {
                target_gap = fast_vec_dist((s32)g_hero.melee_target + 0x10, (s32) position_lunge);
            }
            target_gap = target_gap - 0.5f;
            if (target_gap < 0.0f) {
                target_gap = 0.0f;
            }
            attack_kind = (*(s32*)((s8 *)(attack_params) + 4));
            if (attack_kind == 0) {
                stop_distance = 0.75f;
                lunge_window = 0.8f;
                max_lunge_scale = 4.0f;
            } else if (attack_kind == 1) {
                stop_distance = 0.6f;
                lunge_window = 1.7f;
                max_lunge_scale = 4.0f;
            } else {
                stop_distance = 1.3f;
                lunge_window = 1.7f;
                max_lunge_scale = 1.9f;
            }
            distance_error = target_gap - stop_distance;
            if (math_fabs(distance_error) < (lunge_window + 3.0f)) {
                lunge_scale = distance_error * 1.1111112f;
                if (max_lunge_scale < lunge_scale) {
                    lunge_scale = max_lunge_scale;
                }
                if (lunge_scale > 1.0f) {
                    g_hero.speed_scale = lunge_scale;
                }
            }
        }
        attack_kind_switch = (*(s32*)((s8 *)(attack_params) + 4));
        switch (attack_kind_switch) {
        case 0:
            if (g_hero.anim_frame < 18.0f) {
                g_hero.target_speed = g_hero.speed_scale * 0.07333334f;
            }
            break;
        case 1:
            attack_frame = g_hero.anim_frame;
            if ((g_hero.anim_changing != 0) || (attack_frame < 9.0f)) {
                if (attack_frame > 8.0f) {
                    g_hero.target_speed = g_hero.speed_scale * 0.050000004f;
                } else if (attack_frame > 7.0f) {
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
            lunge_turn_angle = hero_get_direction_angle_delta((s32)g_hero.melee_target_dir, 0);
        } else {
            lunge_turn_angle = fast_subtract_rotations(g_hero.attack_target_yaw, g_hero.motion.rot[2]);
        }
        lunge_turn_magnitude = math_fabs(lunge_turn_angle);
        if (((*(s32*)((s8 *)(attack_params) + 4)) == 1) && (lunge_turn_angle > 0.0f)) {
            g_hero.anim_speed = (f32) (1.0f / (lunge_turn_magnitude + 1.0f));
        }
        g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
        qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
        hero_steer_heading(0, 0.05f, 0.2f, 0.2821616f);
    } else {
        lunge_auto_aim = 1;
        if (((*(s32*)((s8 *)(attack_params) + 4)) == 1) && (g_hero.anim_changing == 0) && (g_hero.anim_frame > 7.0f)) {
            lunge_auto_aim = 0;
        }
        if (lunge_auto_aim != 0) {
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
            velocity_attack = g_hero.motion.velocity;
            hero_apply_mode_transform((s32) velocity_attack, (s32) velocity_attack, 0.015000001f);
        }
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
            break;
    case HERO_STATE_WALL_BONK:                                      /* switch 1 */
        ApproachValue((s32)&g_hero.ground_speed, 0.0f, 0.006666667f);
        if ((*(s32*)&g_hero_l03_block_flag) != 0) {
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
        move_start_frame = 0xA;
        move_end_frame = 0x12;
        combo_frames = g_hero.state_timer;
        g_hero.target_speed = 0.0f;
        if (combo_frames > move_start_frame) {
            if (combo_frames < 0x12) {
                g_hero.target_speed = 0.3f;
            }
        }
        if ((g_hero.state_timer == 8) && (g_hero.motion.platform_speed < 0.33333334f)) {
            history_data = (char *)&g_hero + 0x18E0;
            level_init_pending_slot((s32) g_hero.moby, (s32) history_data);
            level_append_record_to_table((s32) history_data, 0x30, 2, 0.0f);
            level_append_record_to_table((s32) history_data, 0x17, 4, 0.0f);
            level_append_record_to_table((s32) history_data, 0xC, 6, 0.0f);
        }
        history_mode = (g_hero.state_timer > move_end_frame) ? 5 : 0;
        moby_update_transform_history_followers((s32) ((char *)&g_hero + 0x18E0), history_mode);
        if (g_hero.state_timer > move_start_frame) {
            hero_approach_speed(0.05277778f, 0.025f);
        }
        if (g_hero.heading_locked != 0) {
            hero_compute_push_direction(g_hero.attack_target_yaw);
        } else {
            hero_compute_push_direction(99999.0f);
        }
        if (g_hero.state.current == HERO_STATE_WALLOPER_ATTACK) {
            strike_frames = g_hero.state_timer;
            if ((strike_frames > move_start_frame) && (strike_frames < 0x16)) {
                held_moby = g_hero.items[0].moby;
                if (held_moby != 0) {
                    position_strike = &g_hero.motion;
                    vec30[0] = 2.0f * FastCos(g_hero.motion.rot[2]);
                    vec30[1] = 2.0f * FastSin(g_hero.motion.rot[2]);
                    vec30[2] = 1.3f;
                    make_hit_descriptor((s32)((VecQuad*)vec0), (s32) g_hero.moby, 0x30000, 3.0f, (s32) ((VecQuad*)vec30));
                    (*(u8*)((u8*)vec10+9)) = 3;
                    vec0[3] = HIT_PUSH_MARK;
                    (*(u8*)((u8*)vec10+8)) = 0;
                    probe_angle = g_hero.motion.rot[2];
                    (*(u16*)((u8*)vec10+10)) = (*(u16*)((s8 *)(held_moby) + 0xAA));
                    vec40[0] = FastCos(probe_angle) * 0.8f;
                    probe_y_center = FastSin(probe_angle) * 0.8f;
                    vec40[2] = 0.55f;
                    vec40[1] = probe_y_center;
                    FastVecAdd((s32) vec40, (s32) vec40, (s32) position_strike);
                    part_emit_effects_at_nearby_mobys((s32) held_moby, coll_process_hit(0.8f, (s32) vec40, 0, (s32) held_moby, (s32)((VecQuad*)vec0)));
                    probe_angle = FastAddRotations(g_hero.motion.rot[2], -0.8726647f);
                    vec40[0] = FastCos(probe_angle) * 0.8f;
                    probe_y_right = FastSin(probe_angle) * 0.8f;
                    vec40[2] = 0.55f;
                    vec40[1] = probe_y_right;
                    FastVecAdd((s32) vec40, (s32) vec40, (s32) position_strike);
                    part_emit_effects_at_nearby_mobys((s32) held_moby, coll_process_hit(0.8f, (s32) vec40, 0, (s32) g_hero.moby, (s32)((VecQuad*)vec0)));
                    probe_angle = FastAddRotations(g_hero.motion.rot[2], 0.8726647f);
                    vec40[0] = FastCos(probe_angle) * 0.8f;
                    probe_y_left = FastSin(probe_angle) * 0.8f;
                    vec40[2] = 0.55f;
                    vec40[1] = probe_y_left;
                    FastVecAdd((s32) vec40, (s32) vec40, (s32) position_strike);
                    part_emit_effects_at_nearby_mobys((s32) held_moby, coll_process_hit(0.8f, (s32) vec40, 0, (s32) held_moby, (s32)((VecQuad*)vec0)));
                }
            }
        }
        if (g_hero.state_timer >= 0xB) {
            hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        }
        DeflectHeroOffSteepSurface(1);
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
            impulse = g_hero.move_impulse;
            hero_build_move_impulse(0.7f, 0.0f);
            (*(VecQuad*)vec0) = *(VecQuad *)g_hero.move_impulse;
            impulse_speed = g_hero.target_speed + hero_get_speed_along_forward((s32)((VecQuad*)vec0));
            g_hero.target_speed = impulse_speed;
            if (impulse_speed < 0.011666667f) {
                g_hero.target_speed = 0.011666667f;
            }
            vec_clear_128((s32) impulse);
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
                turn_error = math_fabs(g_hero.motion.yaw_error);
                if (((g_hero.stick_magnitude < 0.9f) || ((g_hero.item_anim_held != 0) && (g_hero.run_quick_turn == 0))) && (turn_error > 0.78539824f)) {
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
        sharp_turn_error = math_fabs(g_hero.motion.yaw_error);
        if ((g_hero.stick_magnitude < 0.75f) && (sharp_turn_error > 0.6108653f)) {
            sharp_turn_scale = 1.0f - (sharp_turn_error * 0.4f);
            if (sharp_turn_scale < 0.0f) {
                sharp_turn_scale = 0.0f;
            }
            g_hero.target_speed = (f32) (g_hero.target_speed * sharp_turn_scale);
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
        DeflectHeroOffSteepSurface(1);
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
        pad_clamp_stick_to_unit_range((s32)((VecQuad*)vec0), (s32) ((char *)&g_hero + 0x9F0), 0.17f);
        steer_turn = (g_hero.stick_magnitude * 0.020362178f) * vec0[0];
        if ((*(s32*)&g_hero_l03_block_flag) == 0) {
            if (g_hero.state_timer < 0x3C) {
                steer_turn *= 0.1f;
                g_hero.target_speed = 0.5f;
            }
        }
        if (g_hero.stick_magnitude > 0.2f) {
            hero_rotate_matrix(0.0f, 0.0f, steer_turn);
        }
        hero_approach_speed(0.027777778f, 0.004166667f);
        hero_compute_push_direction(99999.0f);
        if ((*(s32*)&g_hero_l03_block_flag) != 0) {
            qcopy(vec10, g_hero.ground_point);
            hero_apply_mode_transform_reversed((s32) ((VecQuad*)vec10), (s32) ((VecQuad*)vec10), 0.17f);
            vec_spring_to_target((s32) g_hero.motion.pos, (s32) ((VecQuad*)vec10), (s32) ((char *)&g_hero + 0xA00), 0.04f, 0.3f, 0.125f);
        } else {
            math_spring_float_to_goal((s32) &g_hero.motion.pos[2], (s32) ((char *)&g_hero + 0xA00), g_hero.ground_z + 0.17f, 0.04f, 0.3f, 0.125f);
        }
        FastVecScale((s32) ((VecQuad*)vec10), (s32)g_hero.motion.displacement, 3.0f);
        FastVecAdd((s32) ((VecQuad*)vec10), (s32) ((VecQuad*)vec10), (s32)g_hero.motion.body_center);
        hit_count = coll_process_hit(0.57f, (s32) ((VecQuad*)vec10), 0, (s32) g_hero.moby, 0);
        if (hit_count != 0) {
            FastVecScale((s32) ((VecQuad*)vec20), (s32)g_hero.motion.displacement, 7.0f);
            for (hit_index = 0; hit_index < hit_count; hit_index++) {
                if (moby_is_in_special_class_range(((s32 *)g_nearby_l03_moby_list)[hit_index]) != 0) {
                    moby_queue_hit(((s32 *)g_nearby_l03_moby_list)[hit_index], (s32) g_hero.moby, 0x10000, (s32) &g_hero.motion, (s32) ((VecQuad*)vec20), 1.0f);
                }
            }
        }
        cam_set_limits_first(0.017f, 0.3f);
        cam_set_limits_third(0.025f, 0.3f);
        cam_set_limits_fourth(0.03f, 0.27f);
        steer_lean = steer_turn * 27.0f;
        if (steer_lean > 1.7f) {
            steer_lean = 1.7f;
        } else if (steer_lean < -1.7f) {
            steer_lean = -1.7f;
        }
        half_steer_lean = steer_lean * 0.5f;
        ((HeroView *)g_hero_l03_motion_params)->f[0x60/4] = (f32) -steer_lean;
        ((HeroView *)g_hero_l03_motion_params)->f[0x278/4] = half_steer_lean;
        ((HeroView *)g_hero_l03_motion_params)->f[0x1C8/4] = half_steer_lean;
        break;
    case HERO_STATE_GRIND:                                      /* switch 1 */
    case HERO_STATE_GRIND_JUMP:                                      /* switch 1 */
    case HERO_STATE_GRIND_RAIL_TRANSFER:                                      /* switch 1 */
    case HERO_STATE_GRIND_ATTACK:                                      /* switch 1 */
    /* Rail states, probably grinding: follow a spline, optionally blending across to a second
       one. */
    case HERO_STATE_GRIND_HURT:                                      /* switch 1 */
        rail_state = g_hero.state.current;
        if (((u32) (rail_state - 0x28) >= 2U) && (rail_state != HERO_STATE_GRIND_HURT)) {
            snd_update_slot_object(0, (s32) g_hero.moby, 0);
        } else {
            voice_slot = g_hero.sound_slots[0];
            if (voice_slot != -1) {
                voice = VOICE_ROW(voice_slot);
                if (((s32)voice->voice.moby) == g_hero.moby) {
                    if ((voice->voice.state) != VOICE_FREE) {
                        snd_stop_voice(voice_slot);
                    }
                }
            }
            g_hero.sound_slots[0] = -1;
        }
        spark_state = g_hero.state.current;
        if ((spark_state == HERO_STATE_GRIND) || (spark_state == HERO_STATE_GRIND_ATTACK)) {
            qcopy(vec0, g_hero.motion.pos);
            spark_angle = FastAddRotations(g_hero.rail_dir_yaw, math_random_signed_float_range(0.0f, 0.52359885f));
            spark_speed = math_random_float_range(0.06666667f, 0.116666675f);
            vec10[0] = FastCos(spark_angle) * spark_speed;
            spark_velocity_y = FastSin(spark_angle) * spark_speed;
            vec10[2] = 0.0f;
            vec10[1] = spark_velocity_y;
            vec10[2] = math_random_float_range(0.050000004f, 0.083333336f);
            vec10[3] = -0.008333334f;
            part_spawn_white_flash((s32)((VecQuad*)vec0), (s32) ((VecQuad*)vec10), 0, -1.0f);
        }
        held_item_id = (void *)g_hero.items[0].item_id;
        can_lean = 0;
        aims_item = ((&g_item_l03_record_table[g_item_slot_to_record[(s32)held_item_id]])->hold_type != 0);
        if ((s32)held_item_id == 0xD) {
            aims_item = 0;
        }
        if (aims_item != 0) {
            can_lean = g_hero.item_anim_held != 0;
        }
        position_rail = &g_hero.motion;
        find_nearest_path_point((s32)g_hero.rail_spline, (s32) position_rail, (s32) g_hero.rail_point, (s32) &g_hero.rail_segment, (s32) &g_hero.rail_seg_frac, g_hero.rail_spline_loops, 999.0f, 2.0f, 2.5f);
        if (g_hero.rail_switching != 0) {
            find_nearest_path_point((s32)g_hero.transfer_from_spline, (s32) position_rail, (s32) g_hero.prev_rail_point, (s32) &g_hero.prev_rail_segment, (s32) &g_hero.prev_rail_seg_frac, g_hero.transfer_from_loops, 999.0f, 2.0f, 2.5f);
        }
        left_rail_high = 0;
        if (g_hero.ground_distance > 1.0699999f) {
            height_check_state = g_hero.state.current;
            if ((height_check_state != HERO_STATE_GRIND_JUMP) && (height_check_state != HERO_STATE_GRIND_HURT) && (g_hero.rail_switching == 0)) {
                left_rail_high = g_hero.control_mode_timer >= 0x1F;
            }
        }
        if (left_rail_high != 0) {
            g_hero.unk_6C8 = (s32) (g_hero.unk_6C8 + 1);
        } else {
            g_hero.unk_6C8 = 0;
        }
        rail_end_frames = g_hero.rail_off_frames;
        if (((rail_end_frames != 0) && ((g_hero.rail_off_frames = rail_end_frames + 1) != 0)) || (left_rail_high != 0)) {
            qcopy(g_hero.motion.velocity, g_hero.motion.resolved_velocity);
            rail_hero = ((void*)((char *)&g_hero + 0xF0)) - 0xF0;
            if ((u32) ((*(s32*)((s8 *)(rail_hero) + 0x2294)) - 0x28) < 2U) {
                ApplyHeroGravityAndJumpMotion();
            } else {
                (*(f32*)((s8 *)(rail_hero) + 0xF8)) = (f32) ((*(f32*)((s8 *)(rail_hero) + 0xF8)) - 0.0061111115f);
            }
        } else {
            rail_direction = (f32) g_hero.grind_direction;
            advance_distance = g_hero.grind_speed * rail_direction;
            if (g_hero.state.current == HERO_STATE_GRIND_HURT) {
                advance_distance = g_hero.grind_recoil_speed * rail_direction;
            }
            Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32)((VecQuad*)vec0), (s32) &g_hero.rail_segment, (s32) &g_hero.rail_seg_frac, g_hero.rail_spline_loops, advance_distance);
            if (g_hero.rail_switching != 0) {
                Spline_AdvanceByDistance((s32)g_hero.transfer_from_spline, (s32) ((VecQuad*)vec10), (s32) &g_hero.prev_rail_segment, (s32) &g_hero.prev_rail_seg_frac, g_hero.transfer_from_loops, advance_distance);
            }
            if (g_hero.control_mode_timer >= 0x5B) {
                lookahead_distance = g_hero.motion.full_speed * 30.0f;
                qcopy(vec20, g_hero.motion.pos);
                probe_segment = g_hero.rail_segment;
                probe_fraction = g_hero.rail_seg_frac;
                probe_hit_end = Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32) ((VecQuad*)vec20), (s32) &probe_segment, (s32) &probe_fraction, g_hero.rail_spline_loops, lookahead_distance);
                qcopy(vec30, g_hero.motion.pos);
                probe_segment = g_hero.rail_segment;
                probe_fraction = g_hero.rail_seg_frac;
                if ((((probe_hit_end | Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32) ((VecQuad*)vec30), (s32) &probe_segment, (s32) &probe_fraction, g_hero.rail_spline_loops, lookahead_distance + 0.1f)) == 0) || (g_hero.rail_spline_loops != 0)) && (g_hero.state.current == HERO_STATE_GRIND)) {
                    curve_lean = fast_subtract_rotations(g_hero.rail_dir_yaw, fast_arc_tan(vec30[0] - vec20[0], vec30[1] - vec20[1])) * 0.47f;
                    if (curve_lean > 0.78539824f) {
                        curve_lean = 0.78539824f;
                    }
                    if (curve_lean < -0.78539824f) {
                        curve_lean = -0.78539824f;
                    }
                    cam_set_limits_first(0.03f, 0.2f);
                    if (g_hero.grind_anim_variant != 0) {
                        (*(f32*)&g_hero_l03_signed_scalar) = -curve_lean;
                    } else {
                        (*(f32*)&g_hero_l03_signed_scalar) = curve_lean;
                    }
                }
            }
            slope_state = g_hero.state.current;
            if ((slope_state != HERO_STATE_GRIND_JUMP) && (slope_state != HERO_STATE_GRIND_HURT) && (slope_state != HERO_STATE_GRIND_RAIL_TRANSFER)) {
                (*(f32*)&g_hero_l03_speed_value) = fast_arc_tan(vec_length_xy((s32) g_hero.motion.displacement), g_hero.motion.displacement[2]);
            }
            if (aims_item != 0) {
                aim_blend = 0.3f;
                cam_set_limits_fourth(0.017f, aim_blend);
                cam_set_limits_second(0.027f, aim_blend);
                cam_set_limits_third(0.027f, aim_blend);
                aim_target_moby = (s32)g_hero.grind_look_moby;
                if (aim_target_moby != 0) {
                    FastVecSub((s32) ((VecQuad*)vec20), aim_target_moby + 0x10, (s32) g_hero.motion.pos);
                    matrix_mul_vec3((s32) ((VecQuad*)vec20), (s32) ((VecQuad*)vec20), (s32) g_hero.inv_rot_matrix);
                    aim_angle = fast_arc_tan(vec20[0], vec20[1]);
                    if ((*(u8*)((s8 *)((char *)g_hero.moby) + 0x42)) == 0x31) {
                        aim_angle = fast_subtract_rotations(aim_angle, 1.5707965f);
                        aim_weight = 0.2f;
                    } else {
                        aim_angle = fast_subtract_rotations(aim_angle, -1.5707965f);
                        aim_weight = 0.5f;
                    }
                    ((HeroView *)g_hero_l03_motion_params)->f[0x1C8/4] = (f32) (aim_angle * aim_weight);
                    ((HeroView *)g_hero_l03_motion_params)->f[0x278/4] = (f32) (aim_angle * aim_blend);
                } else {
                    aim_anim_id = (*(u8*)((s8 *)((char *)g_hero.moby) + 0x43));
                    if (aim_anim_id == 0x31) {
                        aim_scale = 0.58823526f;
                        aim_joint_angle = FastAddRotations(-0.8203048f, g_hero.rail_lean);
                        aim_base_angle = 0.73303837f;
                        ((HeroView *)g_hero_l03_motion_params)->f[0x278/4] = aim_joint_angle;
                        ((HeroView *)g_hero_l03_motion_params)->f[0x118/4] = FastAddRotations(aim_base_angle, g_hero.rail_lean * aim_scale);
                        ((HeroView *)g_hero_l03_motion_params)->f[0x1C8/4] = FastAddRotations(aim_base_angle, g_hero.rail_lean * aim_scale);
                    } else if (aim_anim_id == 0x48) {
                        aim_scale = 0.5f;
                        aim_joint_angle = FastAddRotations(0.13962635f, g_hero.rail_lean);
                        aim_base_angle = -0.06981318f;
                        ((HeroView *)g_hero_l03_motion_params)->f[0x278/4] = aim_joint_angle;
                        ((HeroView *)g_hero_l03_motion_params)->f[0x118/4] = FastAddRotations(aim_base_angle, g_hero.rail_lean * aim_scale);
                        ((HeroView *)g_hero_l03_motion_params)->f[0x1C8/4] = FastAddRotations(aim_base_angle, g_hero.rail_lean * aim_scale);
                    } else if (aim_anim_id == 0x47) {
                        aim_scale = 0.58823526f;
                        aim_joint_angle = FastAddRotations(-0.8203048f, g_hero.rail_lean);
                        aim_base_angle = 0.73303837f;
                        ((HeroView *)g_hero_l03_motion_params)->f[0x278/4] = aim_joint_angle;
                        ((HeroView *)g_hero_l03_motion_params)->f[0x118/4] = FastAddRotations(aim_base_angle, g_hero.rail_lean * aim_scale);
                        ((HeroView *)g_hero_l03_motion_params)->f[0x1C8/4] = FastAddRotations(aim_base_angle, g_hero.rail_lean * aim_scale);
                    }
                }
            }
            next_path_node = path_advance_index((s32)g_hero.rail_spline, g_hero.rail_segment, g_hero.grind_direction, g_hero.rail_spline_loops);
            FastVecSub((s32) ((VecQuad*)vec20), (s32) &((VecQuad *)g_hero.rail_spline)[next_path_node + 1], (s32)((VecQuad*)vec0));
            if (FastVecLength((s32) ((VecQuad*)vec20)) < 0.001f) {
                if (g_hero.rail_segment == next_path_node) {
                    g_hero.rail_off_frames = 1;
                } else {
                    goto block_807;
                }
            } else {
                g_hero.rail_dir_yaw = fast_arc_tan(vec20[0], vec20[1]);
                g_hero.rail_pitch = fast_arc_tan(vec_length_xy((s32) ((VecQuad*)vec20)), M2C_BITWISE(f32, vec20[2]));
block_807:
                g_hero.motion.move_yaw = FastAddRotations(g_hero.rail_dir_yaw, g_hero.grind_yaw_offset);
                hero_steer_heading(0, 0.015f, 0.15f, 0.10471977f);
                follow_state = g_hero.state.current;
                if ((((u32) (follow_state - 0x28) < 2U) && (g_hero.frames_since_landing == 0)) || (follow_state == HERO_STATE_GRIND_HURT)) {
                    if (g_hero.rail_gap_jump != 0) {
                        yaw_to_other_rail = fast_arc_tan(g_hero.jump_target_pos[0] - g_hero.motion.pos[0], g_hero.jump_target_pos[1] - g_hero.motion.pos[1]);
                        if (FastDiffRots(g_hero.motion.rot[2], yaw_to_other_rail) < 1.5707965f) {
                            g_hero.motion.move_yaw = yaw_to_other_rail;
                            hero_steer_heading(0, 0.04f, 0.2f, 0.10471977f);
                        }
                    }
                    if ((g_hero.rail_switching != 0) && (g_hero.rail_transfer_frames < 0x31)) {
                        FastVecSub((s32) ((VecQuad*)vec20), (s32)((VecQuad*)vec0), (s32) ((VecQuad*)vec10));
                        switch_frames = g_hero.rail_transfer_frames + 1;
                        g_hero.rail_transfer_frames = switch_frames;
                        FastVecScale((s32) ((VecQuad*)vec20), (s32) ((VecQuad*)vec20), (f32) switch_frames * 0.020833334f);
                        prev_switch_blend = (f32) (g_hero.rail_transfer_frames - 1) * 0.020833334f;
                        FastVecSub((s32) ((VecQuad*)vec30), (s32)((VecQuad*)vec0), (s32) ((VecQuad*)vec10));
                        FastVecScale((s32) ((VecQuad*)vec30), (s32) ((VecQuad*)vec30), prev_switch_blend);
                        g_hero.motion.pos[2] = (f32) (g_hero.motion.pos[2] + (M2C_BITWISE(f32, vec20[2]) - vec30[2]));
                        FastVecAdd((s32) ((VecQuad*)vec30), (s32) ((VecQuad*)vec10), (s32) ((VecQuad*)vec20));
                        FastVecSub((s32) ((VecQuad*)vec20), (s32) ((VecQuad*)vec30), (s32) g_hero.motion.pos);
                        g_hero.motion.velocity[0] = vec20[0];
                        g_hero.motion.velocity[1] = vec20[1];
                        FastVecSub((s32) ((VecQuad*)vec20), (s32)((VecQuad*)vec0), (s32) g_hero.rail_point);
                        rail_floor_z = g_hero.rail_point[2];
                        new_z = g_hero.motion.pos[2] + M2C_BITWISE(f32, vec20[2]);
                        g_hero.motion.pos[2] = new_z;
                        if (new_z < rail_floor_z) {
                            if (g_hero.rail_transfer_frames < 0x31) {
                                if (new_z < rail_floor_z) {
                                    g_hero.motion.pos[2] = rail_floor_z;
                                }
                            }
                        }
                    } else {
                        FastVecSub((s32) ((VecQuad*)vec20), (s32)((VecQuad*)vec0), (s32)g_hero.rail_point);
                        g_hero.motion.velocity[0] = vec20[0];
                        g_hero.motion.velocity[1] = vec20[1];
                        g_hero.motion.pos[2] = (f32) (g_hero.motion.pos[2] + M2C_BITWISE(f32, vec20[2]));
                        FastVecSub((s32) ((VecQuad*)vec30), (s32)g_hero.rail_point, (s32)g_hero.motion.pos);
                        vec30[2] = 0.0f;
                        if (FastVecLength((s32) ((VecQuad*)vec30)) > 0.016666668f) {
                            vec_scale_to_length((s32) ((VecQuad*)vec30), (s32) ((VecQuad*)vec30), 0.016666668f);
                        }
                        g_hero.motion.pos[0] = (f32) (g_hero.motion.pos[0] + vec30[0]);
                        g_hero.motion.pos[1] = (f32) (g_hero.motion.pos[1] + vec30[1]);
                    }
                    if (g_hero.state.current == HERO_STATE_GRIND_HURT) {
                        g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - 0.006388889f);
                    } else {
                        ApplyHeroGravityAndJumpMotion();
                    }
                } else {
                    g_hero.rail_switching = 0;
                    lean_target = 0.0f;
                    if ((g_hero.stick_magnitude > 0.2f) && (can_lean != 0)) {
                        hero_resolve_stick_direction(1.0f, 0);
                        lean_target = fast_subtract_rotations(g_hero.motion.move_yaw, g_hero.rail_dir_yaw);
                        if (lean_target > 0.78539824f) {
                            lean_target = 0.78539824f;
                        } else if (lean_target < -0.78539824f) {
                            lean_target = -0.78539824f;
                        }
                    }
                    math_approach_with_velocity((s32)&g_hero.rail_lean, lean_target, (s32)&g_hero.grind_lean_vel, 0.015f, 0.3f, 0.0f, 0);
                    ApproachValue((s32)&g_hero.grind_base_speed, 0.20000002f, 0.004166667f);
                    ahead_segment = g_hero.rail_segment;
                    ahead_fraction = g_hero.rail_seg_frac;
                    qcopy(vec20, g_hero.motion.pos);
                    Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32) ((VecQuad*)vec20), (s32) &ahead_segment, (s32) &ahead_fraction, g_hero.rail_spline_loops, 0.3f);
                    slope_angle = fast_arc_tan(vec_distance_xy((s32)g_hero.rail_point, (s32) ((VecQuad*)vec20)), M2C_BITWISE(f32, vec20[2]) - g_hero.rail_point[2]);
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
                    rail_speed = g_hero.grind_base_speed + g_hero.grind_slope_speed;
                    g_hero.grind_speed = rail_speed;
                    if (rail_speed < 0.0f) {
                        g_hero.grind_speed = 0.0f;
                    }
                    rail_point = g_hero.rail_point;
                    FastVecSub((s32) g_hero.motion.velocity, (s32)((VecQuad*)vec0), (s32) rail_point);
                    position_on_rail = &g_hero.motion;
                    FastVecSub((s32) ((VecQuad*)vec20), (s32) rail_point, (s32) position_on_rail);
                    sprung_offset = -FastVecLength((s32) ((VecQuad*)vec20));
                    math_spring_float_to_goal((s32) &sprung_offset, (s32) &g_hero.rail_pull_speed, 0.0f, 0.03f, 0.3f, 0.116666675f);
                    offset_length = FastVecLength((s32) ((VecQuad*)vec20));
                    if (offset_length < g_hero.rail_pull_speed) {
                        g_hero.rail_pull_speed = offset_length;
                    }
                    max_offset = g_hero.rail_pull_speed;
                    if (max_offset < offset_length) {
                        vec_scale_to_length((s32) ((VecQuad*)vec20), (s32) ((VecQuad*)vec20), max_offset);
                    }
                    FastVecAdd((s32) position_on_rail, (s32) position_on_rail, (s32) ((VecQuad*)vec20));
                    rail_position_z = g_hero.motion.pos[2];
                    rail_point_z = g_hero.rail_point[2];
                    if (rail_position_z < rail_point_z) {
                        if (g_hero.ground_distance < 1.0f) {
                            if (rail_position_z < rail_point_z) {
                                g_hero.motion.pos[2] = rail_point_z;
                            }
                        }
                    }
                }
                if (g_hero.state.current == HERO_STATE_GRIND_ATTACK) {
                    if (g_hero.state_timer < 0x14) {
                        hit_angle = FastAddRotations(g_hero.rail_dir_yaw, math_random_signed_float_range(0.3490659f, 0.6108653f));
                        vec50[0] = FastCos(hit_angle);
                        vec50[1] = FastSin(hit_angle);
                        vec50[2] = 0.0f;
                        make_hit_descriptor((s32) ((VecQuad*)vec20), (s32) g_hero.moby, 0x10000, 1.0f, (s32) vec50);
                        qcopy(vec60, g_hero.motion.pos);
                        vec60[2] += 0.6f;
                        coll_process_hit(1.0f, (s32) ((VecQuad*)vec60), 0x10, (s32) g_hero.moby, (s32) ((VecQuad*)vec20));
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
        FastVecSub((s32) ((VecQuad*)vec60), (s32)g_hero.ledge_hang_pos, (s32)g_hero.unk_550);
        vec_clear_128((s32)g_hero.motion.velocity);
        if (g_hero.state.current == HERO_STATE_LEDGE_SHIMMY_POSITIVE_YAW) {
            FastVecCross((s32) vec40, (s32)g_hero.gravity_dir, (s32) ((VecQuad*)vec60));
        } else {
            FastVecCross((s32) vec40, (s32) ((VecQuad*)vec60), (s32)g_hero.gravity_dir);
        }
        vec_scale_to_length((s32) vec40, (s32) vec40, 0.2f);
        FastVecAdd((s32) vec50, (s32)g_hero.motion.pos, (s32) vec40);
        if ((hero_find_ledge_grab((s32)&g_hero.motion, (s32)g_hero.motion.rot, 0) != 0) && (hero_find_ledge_grab((s32) vec50, (s32)g_hero.motion.rot, (s32)((VecQuad*)vec0)) != 0)) {
            FastVecSub((s32)g_hero.motion.velocity, (s32)((VecQuad*)vec0), (s32)g_hero.motion.pos);
            scale_offset = FloatToInt(g_hero.anim_frame) * 4;
            scale_table = (s32)g_hero_state_buffer;
            vec_scale_to_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, *(f32*)(scale_offset + scale_table) * 0.5f);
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
            lean_angle = 0.0f;
            if (g_hero.ground_distance > 4.0f) {
                lean_angle = 0.43633235f;
            }
            qcopy(vec0, g_hero.motion.rot);
            math_approach_with_velocity((s32) &vec0[1], lean_angle, (s32) &g_hero.motion.rot_spring_vel[1], 0.02f, 0.3f, 0.043633237f, 0);
            math_approach_with_velocity((s32)((VecQuad*)vec0), 0.0f, (s32) g_hero.motion.rot_spring_vel, 0.02f, 0.3f, 0.043633237f, 0);
            hero_start_pose_offset(g_hero.motion.rot_spring_vel[0], g_hero.motion.rot_spring_vel[1], 0.0f);
            if (g_hero.ground_distance > 1.0f) {
                g_hero.state.step = 1;
            }
        }
        hero_refresh_speed_from_timer();
        if (g_hero.move_lock_timer == 0) {
            HeroUpdateHopVelocity();
        }
        velocity_hop = g_hero.motion.velocity;
        hero_apply_mode_pose_offsets();
        hero_build_move_impulse(0.7f, 0.0f);
        hero_apply_mode_transform((s32) velocity_hop, (s32) velocity_hop, g_hero.fall_state_gravity);
        if (cam_get_view_space_height((s32) velocity_hop) < -0.8333334f) {
            cam_set_view_space_height((s32) velocity_hop, (s32) velocity_hop, -0.8333334f);
        }
        break;
    case HERO_STATE_FATAL_FALL:                                      /* switch 1 */
        g_hero.item_use_locked = 1;
        velocity_state_74 = g_hero.motion.velocity;
        ApproachValue((s32) &g_hero.fatal_fall_roll_rate, g_hero.pivot_rot_x_target, 0.0024240687f);
        ApproachValue((s32) &g_hero.fixed_pivot_rot_y, g_hero.fatal_fall_tumble_target_y, 0.0024240687f);
        hero_start_pose_offset(g_hero.fatal_fall_roll_rate, g_hero.fixed_pivot_rot_y, 0.0f);
        func_L00_002EE4D8((s32) velocity_state_74, (s32) velocity_state_74, vec_length_xy((s32) velocity_state_74) * 0.9f);
        hero_apply_mode_transform((s32) velocity_state_74, (s32) velocity_state_74, g_hero.fall_state_gravity);
        if (cam_get_view_space_height((s32) velocity_state_74) < -0.8333334f) {
            cam_set_view_space_height((s32) velocity_state_74, (s32) velocity_state_74, -0.8333334f);
        }
        break;
    case HERO_STATE_LEVITATOR:                                      /* switch 1 */
        snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        pulse_step = (f32) math_lerp_int(0x2D0, 0xB4, g_hero.levitator_power * 0.02f) * 0.00029088825f;
        gauge_popup_show(2, math_update_angle_and_blend((s32) ((char *)&g_hero + 0x5A0), 0x60FFFFFF, 0x40FFC0A0, pulse_step), 0, 1.0f - (g_hero.levitator_power * 0.02f));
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
        hover_vertical_speed = cam_get_view_space_height((s32)g_hero.motion.velocity);
        if ((g_hero.levitator_power > 25.0f) && (g_hero.levitator_low_frames < 0x5A) && (hover_vertical_speed < 0.0f) && (hover_clearance = g_hero.ground_distance, (hover_clearance < 1.2f))) {
            hover_damping = (hover_clearance - 0.25f) * 1.0526315f;
            g_hero.levitator_low_frames = (s16) ((u16) g_hero.levitator_low_frames + 1);
            if (hover_damping < 0.0f) {
                hover_damping = 0.0f;
            }
            cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, hover_vertical_speed * hover_damping);
            if (g_hero.ground_distance < 0.25f) {
                math_spring_float_to_goal((s32)&g_hero.motion.pos[2], (s32)&g_hero.levitator_power_vel, g_hero.ground_z + 0.25f, 0.027f, 0.3f, 0.083333336f);
            }
        } else if (hover_vertical_speed > 0.0f) {
            g_hero.levitator_low_frames = 0;
        }
        (*(f32*)&g_hero_l03_view_space_height) = cam_get_view_space_height((s32)g_hero.motion.velocity);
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
            voice_slot_a = g_hero.sound_slots[4];
            if (voice_slot_a != -1) {
                voice_a = VOICE_ROW(voice_slot_a);
                if ((((s32)voice_a->voice.moby) == g_hero.moby) && ((voice_a->voice.state) != VOICE_FREE)) {
                    snd_stop_voice(voice_slot_a);
                }
            }
            g_hero.sound_slots[4] = -1;
            snd_update_slot_object(3, (s32) g_hero.moby, 2);
        } else {
            voice_slot_b = g_hero.sound_slots[3];
            if (voice_slot_b != -1) {
                voice_b = VOICE_ROW(voice_slot_b);
                if ((((s32)voice_b->voice.moby) == g_hero.moby) && ((voice_b->voice.state) != VOICE_FREE)) {
                    snd_stop_voice(voice_slot_b);
                }
            }
            g_hero.sound_slots[3] = -1;
            snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        }
        glide_speed = 0.050000004f;
        if (g_hero.items[3].item_id == ITEM_THRUSTER_PACK) {
            glide_speed = 0.083333336f;
        }
        glide_sink_ratio = 0.72f;
        sink_ratio_override = g_hero.glide_boost;
        if (g_hero.hover_active != 0) {
            glide_speed = 0.12833333f;
            glide_sink_ratio = 0.98640007f;
        }
        if (sink_ratio_override != 0.0f) {
            glide_sink_ratio = sink_ratio_override;
        }
        velocity_glide = g_hero.motion.velocity;
        glide_vertical_speed = cam_get_view_space_height((s32) velocity_glide);
        hero_resolve_stick_direction(glide_speed, 0);
        hero_steer_heading(0, 0.025f, 0.3f, 0.20943955f);
        hero_approach_speed(0.004166667f, 0.0019444445f);
        hero_compute_push_direction(99999.0f);
        hero_apply_mode_pose_offsets();
        cam_project_vector_onto_view_plane((s32) velocity_glide, (s32) velocity_glide);
        math_spring_float_to_goal((s32) &glide_vertical_speed, (s32) ((char *)&g_hero + 0xA98), -glide_speed * glide_sink_ratio, 0.025f, 0.3f, 0.28333336f);
        hero_apply_mode_transform((s32) velocity_glide, (s32) velocity_glide, -glide_vertical_speed);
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
        takeoff_frame = g_hero.takeoff_frame;
        air_frames = g_hero.state_timer;
        if (air_frames == takeoff_frame) {
            qcopy(g_hero.fall_look_point, g_hero.motion.pos);
        }
        if ((g_hero.frames_since_landing != 0) || ((air_frames < takeoff_frame) && (air_state = g_hero.state.current, (air_state != HERO_STATE_HIGH_JUMP)) && (air_state != HERO_STATE_PACK_LONG_JUMP) && (air_state != HERO_STATE_JUMP_12) && (air_state != HERO_STATE_WALL_JUMP) && (air_state != HERO_STATE_LEDGE_JUMP) && (air_state != HERO_STATE_JUMP_137) && (air_state != HERO_STATE_CLANK_LEDGE_JUMP))) {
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
                frames_state_9 = g_hero.state_timer;
                if (frames_state_9 < (g_hero.takeoff_frame + 4)) {
                    cam_offset_point_by_side_direction((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, (f32) frames_state_9 * 0.0044444446f);
                }
            }
            if (g_hero.state.current == HERO_STATE_PACK_JUMP) {
                frames_state_a = g_hero.state_timer;
                if (frames_state_a < 0x22) {
                    cam_offset_point_by_side_direction((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, (f32) frames_state_a * 0.014722222f);
                }
            }
            if ((g_hero.state_timer < 0xA) && (g_hero.stick_magnitude > 0.2f)) {
                qcopy(vec0, g_hero.motion.pos);
                cam_offset_point_in_view_space((s32)((VecQuad*)vec0), (s32)((VecQuad*)vec0), 0.5f);
                cam_offset_point_by_side_direction((s32) ((VecQuad*)vec10), (s32)((VecQuad*)vec0), 0.95f);
                if (CollLine((s32)((VecQuad*)vec0), (s32) ((VecQuad*)vec10), 4, (s32) g_hero.moby, 0) != 0) {
                    g_hero.jump_blocked_ahead = 1;
                }
            }
        } else {
            HeroUpdateHopVelocity();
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
        position_z = g_hero.motion.pos[2];
        if (position_z < g_hero.smoothed_ground_z) {
            g_hero.smoothed_ground_z = position_z;
        }
        if ((g_hero.takeoff_frame < g_hero.state_timer) && (cam_get_view_space_height((s32) g_hero.motion.velocity) < 0.001f) && ((g_hero.velocity_keys_active == 0) || (g_hero.state_timer > g_hero.velocity_keys_end_frame)) && ((g_hero.state.current != HERO_STATE_DOUBLE_JUMP) || (g_hero.state_timer >= 0x12))) {
            override_value = g_hero.fall_gravity;
            g_hero.past_jump_apex = 1U;
            if (override_value != 0.0f) {
                g_hero.jump_gravity = override_value;
            }
        }
        if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            hero_apply_mode_pose_offsets();
        }
        if (g_hero.vehicle_mode == HERO_AS_CLANK) {
            UpdateHeroMotionResponseParameters();
        }
        history_state = g_hero.state.current;
        if ((history_state == HERO_STATE_PACK_LONG_JUMP) || (history_state == HERO_STATE_THRUSTER_JUMP)) {
            moby_update_transform_history_followers((s32) ((char *)&g_hero + 0x18E0), (g_hero.state_timer < 0xD) ? 0 : 2);
        }
        if (g_hero.state.current == HERO_STATE_BOUNCE_JUMP) {
            moby_update_transform_history_followers((s32) ((char *)&g_hero + 0x18E0), (g_hero.state_timer < 0xE) ? 0 : 2);
        }
        if (g_hero.state.current == HERO_STATE_PACK_LONG_JUMP) {
            if (g_hero.state_timer >= 9) {
                if (g_hero.anim_frame < 28.0f) {
                    hero_build_relative_point((s32)((VecQuad*)vec0), 1, 0.8f, 0.0f, 0.3f);
                    slam_hit_count = coll_process_hit(0.9f, (s32)((VecQuad*)vec0), 0, (s32) g_hero.moby, 0);
                    if (slam_hit_count != 0) {
                        FastVecScale((s32) ((VecQuad*)vec10), (s32) g_hero.motion.displacement, 7.0f);
                        for (slam_hit_index = 0; slam_hit_index < slam_hit_count; slam_hit_index++) {
                            if (moby_is_in_special_class_range(((s32 *)g_nearby_l03_moby_list)[slam_hit_index]) != 0) {
                                moby_queue_hit(((s32 *)g_nearby_l03_moby_list)[slam_hit_index], (s32) g_hero.moby, 0x10000, (s32) &g_hero.motion, (s32) ((VecQuad*)vec10), 1.0f);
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
        velocity_slide = g_hero.motion.velocity;
        cam_set_view_space_vector_length((s32) velocity_slide, (s32) velocity_slide, slide_speed);
        hero_apply_mode_transform((s32) velocity_slide, (s32) velocity_slide, 0.004f);
        break;
    case HERO_STATE_SURFACE_HURT:                                      /* switch 1 */
        qzero(g_drive_velocity_view);
        g_hero.motion.velocity[2] = -0.38333336f;
        break;
    case HERO_STATE_APPROACH_TARGET_POSE:                                      /* switch 1 */
        FastVecSub((s32)((VecQuad*)vec0), (s32)g_hero.target_pose, (s32)g_hero.motion.pos);
        g_hero.motion.move_yaw = fast_arc_tan(vec0[0], vec0[1]);
        goal_distance = vec_length_xy((s32)((VecQuad*)vec0));
        if (goal_distance > 0.2f) {
            hero = &g_hero;
            hero->stick_magnitude = 1.0f;
            g_hero.motion.move_yaw = fast_arc_tan(vec0[0], vec0[1]);
            g_hero.target_speed = goal_distance;
            if (goal_distance < g_hero_l03_speed_params[0][2]) {
                g_hero.target_speed = g_hero_l03_speed_params[0][1] * 0.016666668f;
            } else {
                g_hero.target_speed = g_hero_l03_speed_params[1][1] * 0.016666668f;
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
            DeflectHeroOffSteepSurface(1);
        }
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.displacement, 0.0069444445f);
            hero_cancel_velocity_into_wall();
            break;
        }
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.015000001f);
        break;
    case HERO_STATE_BRAKE_AT_TARGET_POSITION:                                      /* switch 1 */
        FastVecSub((s32)((VecQuad*)vec0), (s32)g_hero.target_pose, (s32)g_hero.motion.pos);
        if (FastVecDot((s32)((VecQuad*)vec0), (s32)g_hero.motion.momentum) < 0.0f) {
            vec_clear_128((s32)g_hero.motion.momentum);
        }
        vec_clear_128((s32)g_hero.motion.velocity);
        hero_shrink_vector_by_amount(0.0075000003f);
        DeflectHeroOffSteepSurface(0);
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
    case HERO_STATE_BURN_DEATH:                                      /* switch 1 */
        part_emit_hero_radial_particles();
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
        DeflectHeroOffSteepSurface(0);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) (g_hero.motion.velocity), (s32) g_hero.motion.resolved_velocity_z, 0.0069444445f);
            hero_cancel_velocity_into_wall();
            break;
        }
        hero_apply_mode_transform((s32) (g_hero.motion.velocity), (s32) (g_hero.motion.velocity), 0.015000001f);
        break;
    case HERO_STATE_CLANK_ATTACK:                                      /* switch 1 */
        g_hero.target_speed = 0.0f;
        attack_params_4d = (s32) &g_hero_state_params[g_hero.attack_record];
        attack_kind_4d = (*(s32*)((s8 *)(attack_params_4d) + 4));
        switch (attack_kind_4d) {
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
            attack_frame_4d = g_hero.anim_frame;
            if ((f32) (*(s32*)((s8 *)(attack_params_4d) + 0x1C)) <= attack_frame_4d) {
                if (attack_frame_4d <= (f32) (*(s32*)((s8 *)(attack_params_4d) + 0x20))) {
                    joint_index = (((*(s32*)((s8 *)(attack_params_4d) + 4)) ^ 1) == 0) ? 0 : 2;
                    moby_transform_joint_to_world((s32) g_hero.moby, joint_index, (s32) ((VecQuad*)vec10));
                    moby_transform_joint_to_world((s32) g_hero.moby, joint_index | 1, (s32) ((VecQuad*)vec20));
                    FastVecAdd((s32)((VecQuad*)vec0), (s32) ((VecQuad*)vec10), (s32) ((VecQuad*)vec20));
                    FastVecScale((s32)((VecQuad*)vec0), (s32)((VecQuad*)vec0), 0.5f);
                    coll_sweep_from_object((s32) g_hero.moby, (s32)((VecQuad*)vec0), 0x10000, 0.25f, 1.0f, 1.0f, 0, 1, 0);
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
        hero_approach_velocity(0.0069444445f);
        launch_accel = 0.005f;
        launch_velocity = g_hero.motion.resolved_velocity_z;
        hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32) launch_velocity, launch_accel);
        break;
    case HERO_STATE_CLANK_FALL:                                      /* switch 1 */
        hero_resolve_stick_direction(0.050000004f, 0);
        if (g_hero.move_lock_timer == 0) {
            HeroUpdateHopVelocity();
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
        turn_max_rate = 0.16580631f;
        turn_accel = 0.033f;
        if (g_hero.run_quick_turn != 0) {
            turn_max_rate = 0.19489513f;
            turn_accel = 0.037f;
        }
        hero_steer_heading(0, turn_accel, 0.15f, turn_max_rate);
        hero_approach_speed(0.005f, 0.0055555557f);
        if (g_hero.motion.flat_speed < 0.011666667f) {
            g_hero.run_turning = 1U;
            if ((math_fabs(g_hero.motion.yaw_error) > 1.7453294f) && (g_hero.stick_magnitude > 0.8f)) {
                g_hero.run_quick_turn = 1U;
            }
        }
        prior_stick_angle = ReadPadFloatHistory(0);
        if ((FastDiffRots(prior_stick_angle, ReadPadFloatHistory(2)) > 2.617994f) && (math_fabs(g_hero.motion.yaw_error) > 1.2217306f) && (g_hero.stick_magnitude > 0.8f)) {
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
                air_skid_cap = 0.050000004f - (math_fabs(g_hero.motion.yaw_error) * 0.02122066f);
                if (air_skid_cap < 0.0f) {
                    air_skid_cap = 0.0f;
                }
                if (air_skid_cap < g_hero.target_speed) {
                    g_hero.target_speed = air_skid_cap;
                }
            }
        }
        if (g_hero.run_turning != 0) {
            hero_compute_push_direction(g_hero.motion.move_yaw);
        } else {
            hero_compute_push_direction(99999.0f);
        }
        DeflectHeroOffSteepSurface(1);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.0069444445f);
            hero_cancel_velocity_into_wall();
        } else {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.015000001f);
        }
        break;
    case HERO_STATE_CLANK_HURT:                                      /* switch 1 */
        damped_speed = vec_length_xy((s32)g_hero.motion.velocity);
        if (g_hero.air_frames != 0) {
            damped_speed = damped_speed * 0.99f;
        } else {
            damped_speed = damped_speed * 0.92f;
        }
        func_L00_002EE4D8((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, damped_speed);
        hero_base = ((void*)((char *)&g_hero + 0xF0)) - 0xF0;
        (*(s32*)((s8 *)(hero_base) + 0xF8)) = 0;
        if ((*(s16*)((s8 *)(hero_base) + 0x34E)) != 0) {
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
        FastVecSub((s32) ((VecQuad*)vec60), (s32)g_hero.ledge_hang_pos, (s32)g_hero.unk_550);
        vec_clear_128((s32) g_hero.motion.velocity);
        if (g_hero.state.current == HERO_STATE_CLANK_LEDGE_SHIMMY_YAW_PLUS_90) {
            FastVecCross((s32) vec40, (s32) g_hero.gravity_dir, (s32) ((VecQuad*)vec60));
        } else {
            FastVecCross((s32) vec40, (s32) ((VecQuad*)vec60), (s32) g_hero.gravity_dir);
        }
        vec_scale_to_length((s32) vec40, (s32) vec40, 0.2f);
        FastVecAdd((s32) vec50, (s32)g_hero.motion.pos, (s32) vec40);
        if ((hero_find_ledge_grab((s32)&g_hero.motion, (s32)g_hero.motion.rot, 0) != 0) && (hero_find_ledge_grab((s32) vec50, (s32)g_hero.motion.rot, (s32)((VecQuad*)vec0)) != 0)) {
            FastVecSub((s32)g_hero.motion.velocity, (s32)((VecQuad*)vec0), (s32)g_hero.motion.pos);
            vec_scale_to_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, g_hero_scale_table[FloatToInt(g_hero.anim_frame)] * 0.5f);
            break;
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
    if (entry_anim_id != (hero_moby->next_seq)) {
        g_hero.anim_seq_frames = 0;
    }
}

