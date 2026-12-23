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
typedef int TI128 __attribute__((mode(TI)));
typedef union { u8 b[0x2600]; s8 c[0x2600]; s16 h[0x1300]; u16 uh[0x1300]; s32 i[0x980]; u32 u[0x980]; f32 f[0x980]; void *ptr[0x980]; s64 d[0x4C0]; TI128 q[0x260]; } Hero;
typedef struct { s32 x0[7]; s32 x1C; u8 x20[0xC0]; } LevelInfo;
#include "structs/record_2c.h"
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(d) (0)
extern char g_pad_state[];
extern u8 g_pad_pressed_flags[];
extern f32 g_hero_scale_table[];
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
extern u8 g_item_l03_record_table[];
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
    void* voice;
    void* velocity_boost;
    void* voice_a;
    void* voice_b;
    void* anim_moby;
    void* ptr17;
    void* ptr18;
    void* ride_moby;
    void* held_item_id;
    void* hero_moby;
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
    void* anim_moby_back;
    void* pull_target;
    void* swing_moby_pvars;
    void* speed_limit_moby;
    void* anim_moby_forward;
    void* anim_moby_2f;
    void* swing_moby;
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
    entry_substate = ((Hero *)g_hero_state)->i[0x2298/4];
    hero_moby = ((Hero *)g_hero_state)->ptr[0x2290/4];
    entry_anim_id = (s32) M2C_FIELD(hero_moby, u8* , 0x43);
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
        state_now = ((Hero *)g_hero_state)->u[0x2294/4];
        if ((state_now == 1) || (state_now == 0x1D)) {
            if (((Hero *)g_hero_state)->b[0x22B5] != 0) {
                (*(TI128*)vec0) = 0;
                vec0[0] = 1.0f;
                matrix_mul_vec3((s32) (((void*)g_hero_state) + 0x190), (s32)((TI128*)vec0), (s32)&g_hero_l03_aux_state[0x218]);
                ((Hero *)g_hero_state)->f[0x1A0/4] = ((Hero *)g_hero_l03_aux_state)->f[0];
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
            stop_state = ((Hero *)g_hero_state)->u[0x2294/4];
            ((Hero *)g_hero_state)->f[0x1B0/4] = 0.0f;
            if (stop_state == 3) {
                ramp = ((Hero *)g_hero_state)->f[0x17C/4] + 1.0f;
                if (ramp > 1.0f) {
                    ramp = 1.0f;
                }
                anim_moby = ((Hero *)g_hero_state)->ptr[0x2290/4];
                decel = ramp * 0.0075000003f;
                ((Hero *)g_hero_state)->f[0x24AC/4] = decel;
                if (M2C_FIELD(anim_moby, u8* , 0x42) == M2C_FIELD(anim_moby, u8* , 0x43)) {
                    anim_time_ratio = ((Hero *)g_hero_state)->f[0x174/4] / decel;
                    if ((anim_time_ratio > 5.0f) && ((f32) M2C_FIELD(anim_moby, u8* , 0x41) < 5.5f)) {
                        AdjustHeroAnimationSpeedForTargetFrame(13.0f, anim_time_ratio, 0.5f, -1.0f);
                        if (((Hero *)g_hero_state)->f[0xC20/4] > 1.1f) {
                            ((Hero *)g_hero_state)->f[0xC20/4] = 1.1f;
                        }
                    } else if ((f32) M2C_FIELD(((Hero *)g_hero_state)->ptr[0x2290/4], u8* , 0x41) > 6.5f) {
                        ((Hero *)g_hero_state)->f[0xC20/4] = 1.0f;
                    }
                }
            } else if (stop_state == 4) {
                decel = 0.0075000003f;
            } else {
                decel = 0.004916667f;
            }
            hero_approach_speed(0.0f, decel);
            vec_clear_128((s32)(g_hero_state + 0xF0));
            hero_shrink_vector_by_amount(decel);
            if ((((Hero *)g_hero_state)->b[0x1497] != 0) && (g_status_flag_b[3] != 0)) {
                velocity_addr = (s32)(g_hero_state + 0xF0);
                if (((Hero *)g_hero_state)->f[0x31C/4] > 0.2f) {
                    hero_apply_mode_transform(velocity_addr, velocity_addr + 0x30, 0.0061111115f);
                } else {
                    hero_apply_mode_transform((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), 0.015000001f);
                    if (((Hero *)g_hero_state)->i[0x33C/4] != 0) {
                        qcopy(&((Hero *)g_hero_state)->q[0x80/16], &((Hero *)g_hero_state)->q[0x2D0/16]);
                        ((Hero *)g_hero_state)->f[0x31C/4] = 0.0f;
                        ((Hero *)g_hero_state)->h[0x34E/2] = 0;
                    }
                }
            } else {
                DeflectHeroOffSteepSurface(0);
                if (((Hero *)g_hero_state)->h[0x34E/2] == 0) {
                    hero_apply_mode_transform((s32) ((void*)g_hero_state) + 0xF0, (s32) ((void*)g_hero_state) + 0xF0, 0.015000001f);
                } else {
                    hero_apply_mode_transform((s32) ((void*)g_hero_state) + 0xF0, (s32) ((void*)g_hero_state) + 0x130, 0.0069444445f);
                    hero_cancel_velocity_into_wall();
                }
            }
        break;
    case 0x85:                                      /* switch 1 */
        ride_moby = ((Hero *)g_hero_state)->ptr[0x1830/4];
        qcopy(&((Hero *)g_hero_state)->q[0x80/16], (u8 *)ride_moby + 0x10);
        qcopy(&((Hero *)g_hero_state)->q[0x90/16], (u8 *)ride_moby + 0xF0);
        break;
    case 0x2F:                                      /* switch 1 */
        forced_anim = -1;
        forced_blend = 0;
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
        if ((forced_anim != -1) && (M2C_FIELD(((Hero *)g_hero_state)->ptr[0x2290/4], u8* , 0x42) != 0x36)) {
            set_hero_animation(forced_anim, 0, (f32) forced_blend);
        } else {
            anim_moby_2f = ((Hero *)g_hero_state)->ptr[0x2290/4];
            if ((M2C_FIELD(anim_moby_2f, u8* , 0x60) & 2) && (M2C_FIELD(anim_moby_2f, u8* , 0x42) == 0x36)) {
                set_hero_animation(hero_get_gadget_value(0), 0, 5.0f);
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
        face_moby_8a = ((Hero *)g_hero_state)->ptr[0xB10/4];
        if (face_moby_8a != 0) {
            ((Hero *)g_hero_state)->f[0x1A0/4] = mat_fast_helper_a(M2C_FIELD(face_moby_8a, f32* , 0x10) - M2C_FIELD(hero_moby, f32* , 0x10), M2C_FIELD(face_moby_8a, f32* , 0x14) - M2C_FIELD(hero_moby, f32* , 0x14));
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
        face_moby_23 = ((Hero *)g_hero_state)->ptr[0xAA4/4];
        if (face_moby_23 != 0) {
            ((Hero *)g_hero_state)->f[0x1A0/4] = mat_fast_helper_a(M2C_FIELD(face_moby_23, f32* , 0x10) - M2C_FIELD(hero_moby, f32* , 0x10), M2C_FIELD(face_moby_23, f32* , 0x14) - M2C_FIELD(hero_moby, f32* , 0x14));
            hero_steer_heading(0, 0.02f, 0.15f, 0.10471977f);
        }
        break;
    /* Pulls toward the target moby; once the quadratic has a positive root, stores it as the
       frames left and enters the second phase. */
    case 0x24:                                      /* switch 1 */
        qcopy(vec0, (u8 *)((Hero *)g_hero_state)->ptr[0xAA4/4] + 0x10);
        target_distance = fast_vec_dist((s32) (((void*)g_hero_state) + 0x80), (s32)((TI128*)vec0));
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
        if ((math_solve_quadratic((s32) &arrival_frames, (s32) &arrival_frames_other, -0.0058333334f, ((Hero *)g_hero_state)->f[0xAA0/4], 1.9f - ((Hero *)g_hero_state)->f[0xAB0/4]) > 0) && (arrival_frames > 0.0f)) {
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
            target_pitch = FastAddRotations(-mat_fast_helper_a(vec_distance_xy((s32) (((void*)g_hero_state) + 0x80), (s32)((TI128*)vec0)), vec0[2] - ((Hero *)g_hero_state)->f[0x88/4]), 1.5707965f);
            StepAngleTowardTarget((s32) (((void*)g_hero_state) + 0x94), 0, target_pitch, 0.10762865f);
        }
        vec20[0] = math_fast_sin_or_cos_a(FastAddRotations(((Hero *)g_hero_state)->f[0x98/4], -1.5707965f)) * -0.57f;
        side_offset_y = math_fast_sin_or_cos_b(FastAddRotations(((Hero *)g_hero_state)->f[0x98/4], -1.5707965f)) * -0.57f;
        vec20[2] = 0;
        vec20[1] = side_offset_y;
        FastVecAdd((s32) ((TI128*)vec20), (s32) ((TI128*)vec20), (s32) (((void*)g_hero_state) + 0x80));
        FastVecSub((s32) ((TI128*)vec10), (s32) (((Hero *)g_hero_state)->ptr[0xAA4/4] + 0x10), (s32) ((TI128*)vec20));
        vec_scale_to_length((s32) (((void*)g_hero_state) + 0xF0), (s32) ((TI128*)vec10), ((Hero *)g_hero_state)->f[0xAA0/4]);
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
        qcopy(vec0, (u8 *)((Hero *)g_hero_state)->ptr[0xAA4/4] + 0x10);
        ((Hero *)g_hero_state)->f[0xAB0/4] = fast_vec_dist((s32)(g_hero_state + 0x80), (s32)((TI128*)vec0));
        FastVecAdd((s32) ((TI128*)vec10), (s32)(g_hero_state + 0x80), (s32)(g_hero_state + 0xF0));
        FastVecSub((s32) ((TI128*)vec30), (s32) ((TI128*)vec10), (s32)((TI128*)vec0));
        vec_scale_to_length((s32) ((TI128*)vec30), (s32) ((TI128*)vec30), ((Hero *)g_hero_state)->f[0xABC/4]);
        FastVecAdd((s32) ((TI128*)vec20), (s32)((TI128*)vec0), (s32) ((TI128*)vec30));
        FastVecSub((s32)(g_hero_state + 0xF0), (s32) ((TI128*)vec20), (s32)(g_hero_state + 0x80));
        break;
    /* Hanging from a moby and swinging, probably the swingshot. */
    case 0x2B:                                      /* switch 1 */
        if ((((Hero *)g_hero_state)->i[0xC28/4] & 2) && (M2C_FIELD(hero_moby, u8* , 0x43) == 0x34)) {
            set_hero_animation(0x35, 0xA, 12.0f);
            ((Hero *)g_hero_state)->f[0xC20/4] = 0.3f;
        }
        swing_moby = ((Hero *)g_hero_state)->ptr[0xAD4/4];
        prev_vertical_velocity = ((Hero *)g_hero_state)->f[0xF8/4];
        if (swing_moby != 0) {
            swing_moby_pvars = M2C_FIELD(swing_moby, void** , 0x68);
            if ((swing_moby_pvars != 0) && (M2C_FIELD(swing_moby_pvars, s32* , 0x34) != 0)) {
                swing_moby_yaw = M2C_FIELD(swing_moby, f32* , 0xF8);
                if (FastDiffRots(swing_moby_yaw, ((Hero *)g_hero_state)->f[0x98/4]) > 90.0f) {
                    swing_moby_yaw = FastAddRotations(swing_moby_yaw, 3.1415927f);
                }
                math_approach_with_velocity((s32) (((void*)g_hero_state) + 0xAEC), swing_moby_yaw, (s32) (((void*)g_hero_state) + 0xAF8), 0.02f, 0.3f, 0.0f, 0);
            }
        }
        ((Hero *)g_hero_state)->f[0x1A0/4] = (f32) ((Hero *)g_hero_state)->f[0xAEC/4];
        hero_steer_heading(0, 0.02f, 0.3f, 0.078539826f);
        FastVecSub((s32)((TI128*)vec0), (s32) (((Hero *)g_hero_state)->ptr[0xAD4/4] + 0x10), (s32) (((void*)g_hero_state) + 0x80));
        vec_scale_to_length((s32)((TI128*)vec0), (s32)((TI128*)vec0), 1.0f);
        if (vec0[2] < 0.23f) {
            vec0[2] = 0.23f;
        }
        vec_clear_128((s32) ((TI128*)vec20));
        vec20[2] = ((Hero *)g_hero_state)->f[0x98/4];
        euler_to_matrix((s32) ((TI128*)vec40), (s32) ((TI128*)vec20));
        matrix_from_basis_rows((s32) ((TI128*)matrix70), (s32) ((TI128*)vec40));
        transform_vector((s32)((TI128*)vec0), (s32)((TI128*)vec0), (s32) ((TI128*)matrix70));
        vec10[0] = -mat_fast_helper_a(square_root((vec0[0] * vec0[0]) + (vec0[2] * vec0[2])), vec0[1]);
        heading_yaw = mat_fast_helper_a(vec0[2], vec0[0]);
        vec10[1] = heading_yaw;
        math_approach_with_velocity((s32) (((void*)g_hero_state) + 0x94), heading_yaw, (s32) (((void*)g_hero_state) + 0xA4), 0.04f, 0.2f, 0.15998854f, 0);
        math_approach_with_velocity((s32) (((void*)g_hero_state) + 0x90), vec10[0], (s32) (((void*)g_hero_state) + 0xA0), 0.04f, 0.2f, 0.15998854f, 0);
        below_target = ((Hero *)g_hero_state)->f[0x88/4] < M2C_FIELD(((Hero *)g_hero_state)->ptr[0xAD4/4], f32* , 0x18);
        if (((Hero *)g_hero_state)->h[0xADC/2] != 0) {
            if ((below_target != 0) && (((Hero *)g_hero_state)->i[0x1B8/4] >= 0x29) && (((Hero *)g_hero_state)->f[0x24B8/4] > 0.25f)) {
                hero_resolve_stick_direction(1.0f, 0);
                stick_push = ((Hero *)g_hero_state)->f[0x24B8/4] * 0.0035f;
                if (stick_push > 0.083333336f) {
                    stick_push = 0.083333336f;
                }
                vec30[0] = math_fast_sin_or_cos_a(((Hero *)g_hero_state)->f[0x1A0/4]) * stick_push;
                stick_push_y = math_fast_sin_or_cos_b(((Hero *)g_hero_state)->f[0x1A0/4]) * stick_push;
                velocity_stick = ((void*)g_hero_state) + 0xF0;
                (*(s32*)&vec30[2]) = 0;
                vec30[1] = stick_push_y;
                FastVecAdd((s32) velocity_stick, (s32) velocity_stick, (s32) ((TI128*)vec30));
            }
            if (((Hero *)g_hero_state)->h[0xADC/2] != 0) {
                position_swing = ((void*)g_hero_state) + 0x80;
                if ((vec_distance_xy((s32) position_swing, (s32) (((Hero *)g_hero_state)->ptr[0xAD4/4] + 0x10)) < (((Hero *)g_hero_state)->f[0xAE0/4] * 1.57f)) || (((Hero *)g_hero_state)->f[0x31C/4] > 1.5f)) {
                    velocity_swing = ((void*)g_hero_state) + 0xF0;
                    hero_apply_mode_transform((s32) velocity_swing, (s32) (((void*)g_hero_state) + 0x110), 0.011111111f);
                    if ((((Hero *)g_hero_state)->h[0xAFE/2] != 0) && (cam_get_view_space_height((s32) velocity_swing) > 0.0f)) {
                        FastVecSub((s32) ((TI128*)vec30), (s32) position_swing, (s32) (((Hero *)g_hero_state)->ptr[0xAD4/4] + 0x10));
                        hero_apply_mode_transform((s32) velocity_swing, (s32) velocity_swing, 0.015833333f);
                    }
                }
                drag = FastVecLength((s32)(g_hero_state + 0xF0)) * 0.00025f;
                FastVecScale((s32) ((TI128*)vec30), (s32)(g_hero_state + 0xF0), -1.0f);
                vec_scale_to_length((s32) ((TI128*)vec30), (s32) ((TI128*)vec30), drag);
                FastVecAdd((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), (s32) ((TI128*)vec30));
            }
        }
        speed_limit_moby = ((Hero *)g_hero_state)->ptr[0xAD4/4];
        if (speed_limit_moby != 0) {
            speed_limit_pvars = M2C_FIELD(speed_limit_moby, void** , 0x68);
            velocity_limited = ((void*)g_hero_state) + 0xF0;
            if (speed_limit_pvars != 0) {
                speed = FastVecLength((s32) velocity_limited);
                max_speed = M2C_FIELD(speed_limit_pvars, f32* , 0xC);
                limited_speed = speed;
                if (max_speed < speed) {
                    ApproachValue((s32) &limited_speed, max_speed, 0.004166667f);
                    vec_scale_to_length((s32) velocity_limited, (s32) velocity_limited, limited_speed);
                }
            }
        }
        side_angle = FastAddRotations(((Hero *)g_hero_state)->f[0x98/4], -1.5707965f);
        position_rope = ((void*)g_hero_state) + 0x80;
        velocity_rope = ((void*)g_hero_state) + 0xF0;
        vec_d0[0] = math_fast_sin_or_cos_a(side_angle) * 0.15f;
        side_offset_dy = math_fast_sin_or_cos_b(side_angle) * 0.15f;
        (*(s32*)&vec_d0[2]) = 0;
        vec_d0[1] = side_offset_dy;
        FastVecAdd((s32) &vec_d0[0], (s32) &vec_d0[0], (s32) position_rope);
        FastVecAdd((s32) ((TI128*)vec30), (s32) &vec_d0[0], (s32) velocity_rope);
        FastVecSub((s32) ((TI128*)vec_c0), (s32) ((TI128*)vec30), (s32) (((Hero *)g_hero_state)->ptr[0xAD4/4] + 0x10));
        vec_scale_to_length((s32) ((TI128*)vec_c0), (s32) ((TI128*)vec_c0), ((Hero *)g_hero_state)->f[0xAE4/4]);
        FastVecAdd((s32) ((TI128*)vec30), (s32) (((Hero *)g_hero_state)->ptr[0xAD4/4] + 0x10), (s32) ((TI128*)vec_c0));
        FastVecSub((s32) velocity_rope, (s32) ((TI128*)vec30), (s32) &vec_d0[0]);
        prev_rope_length = ((Hero *)g_hero_state)->f[0xAE4/4];
        math_spring_float_to_goal((s32) (((void*)g_hero_state) + 0xAE4), (s32) (((void*)g_hero_state) + 0xAE8), ((Hero *)g_hero_state)->f[0xAE0/4], ((Hero *)g_hero_state)->f[0xB04/4], ((Hero *)g_hero_state)->f[0xB08/4], ((Hero *)g_hero_state)->f[0xB0C/4]);
        rope_length_change = ((Hero *)g_hero_state)->f[0xAE4/4] - prev_rope_length;
        if (((Hero *)g_hero_state)->f[0xAE4/4] < FastVecLength((s32) ((TI128*)vec_c0))) {
            vec_scale_to_length((s32) ((TI128*)vec_c0), (s32) ((TI128*)vec_c0), rope_length_change);
            FastVecAdd((s32) position_rope, (s32) position_rope, (s32) ((TI128*)vec_c0));
        }
        if ((((Hero *)g_hero_state)->h[0xAFE/2] != 0) && (below_target != 0)) {
            min_speed = 0.23333335f;
            horizontal_speed = vec_length_xy((s32) velocity_rope);
            sprung_speed = horizontal_speed;
            if (horizontal_speed < min_speed) {
                math_spring_float_to_goal((s32) &sprung_speed, (s32) (((void*)g_hero_state) + 0xAF4), min_speed, 0.047f, 0.3f, 0.0f);
                vec30[0] = math_fast_sin_or_cos_a(((Hero *)g_hero_state)->f[0xAEC/4]) * ((Hero *)g_hero_state)->f[0xAF4/4];
                push_cos = math_fast_sin_or_cos_b(((Hero *)g_hero_state)->f[0xAEC/4]);
                vec30[2] = 0.0f;
                vec30[1] = push_cos * ((Hero *)g_hero_state)->f[0xAF4/4];
                FastVecAdd((s32) velocity_rope, (s32) velocity_rope, (s32) ((TI128*)vec30));
            }
        }
        if ((((Hero *)g_hero_state)->h[0xADC/2] != 0) && (((Hero *)g_hero_state)->h[0x34E/2] != 0) && (((prev_vertical_velocity < 0.0f) && (((Hero *)g_hero_state)->f[0xF8/4] > 0.0f)) || (((Hero *)g_hero_state)->h[0xAFC/2] != 0))) {
            ((Hero *)g_hero_state)->h[0xAFE/2] = 0;
            swing_half_period = square_root(((Hero *)g_hero_state)->f[0xAE0/4] / ((Hero *)g_hero_state)->f[0xAF0/4]) * 3.1415927f;
            swing_phase = ((Hero *)g_hero_state)->h[0xAFC/2];
            if (swing_phase != 0) {
                swinging_forward = swing_phase == 1;
            } else {
                (*(TI128*)vec30) = ((Hero *)g_hero_state)->q[0x110/16];
                swinging_forward = hero_get_speed_along_forward((s32) ((TI128*)vec30)) > 0.0f;
            }
            if (swinging_forward != 0) {
                if (M2C_FIELD(hero_moby, u8* , 0x43) != 0x35) {
                    set_hero_animation(0x35, 6, 17.0f);
                    ((Hero *)g_hero_state)->h[0xAFC/2] = 1;
                } else {
                    anim_moby_forward = ((Hero *)g_hero_state)->ptr[0x2290/4];
                    if (M2C_FIELD(anim_moby_forward, u8* , 0x42) == M2C_FIELD(anim_moby_forward, u8* , 0x43)) {
                        AdjustHeroAnimationSpeedForTargetFrame(42.0f, swing_half_period, 0.5f, -1.0f);
                        ((Hero *)g_hero_state)->h[0xAFC/2] = 0;
                    }
                }
            } else if (M2C_FIELD(hero_moby, u8* , 0x43) != 0x35) {
                set_hero_animation(0x35, 0x15, 9.0f);
                ((Hero *)g_hero_state)->h[0xAFC/2] = 2;
            } else {
                anim_moby_back = ((Hero *)g_hero_state)->ptr[0x2290/4];
                if (M2C_FIELD(anim_moby_back, u8* , 0x42) == M2C_FIELD(anim_moby_back, u8* , 0x43)) {
                    AdjustHeroAnimationSpeedForTargetFrame(12.0f, swing_half_period, 0.5f, -1.0f);
                    ((Hero *)g_hero_state)->h[0xAFC/2] = 0;
                }
            }
        }
        break;
    case 0x14:                                      /* switch 1 */
        if ((((Hero *)g_hero_state)->i[0xC2C/4] != 0) || (((Hero *)g_hero_state)->f[0xC38/4] < (f32) g_hero_state_params[((Hero *)g_hero_state)->h[0xBFC/2]].w[0x18/4])) {
            ((Hero *)g_hero_state)->c[0x1239] = 2;
        }
        ((Hero *)g_hero_state)->f[0x1B0/4] = 0.0f;
        force_forward_speed = 0;
        if ((((Hero *)g_hero_state)->d[0x1490/8] & (0xFFFFULL << 40)) || (((Hero *)g_hero_state)->b[0x149B] != 0) || (((Hero *)g_hero_state)->f[0x31C/4] > 4.0f)) {
            force_forward_speed = 1;
        }
        jump_target_moby = ((Hero *)g_hero_state)->i[0xBE4/4];
        if (jump_target_moby != 0) {
            FastVecSub((s32)((TI128*)vec0), jump_target_moby + 0x10, (s32) (((void*)g_hero_state) + 0x80));
            jump_target_range = cam_get_view_space_vector_length((s32)((TI128*)vec0));
            if (((jump_target_range > 2.0f) && (jump_target_range < 5.0f)) || (force_forward_speed != 0)) {
                ((Hero *)g_hero_state)->f[0x1B0/4] = 0.075f;
            }
            hero_approach_speed(0.0069444445f, 0.0069444445f);
            vec_scale_to_length((s32) ((TI128*)vec10), (s32)g_hero_state, ((Hero *)g_hero_state)->f[0x1B4/4]);
            cam_set_view_space_vector_length((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), 0.0f);
            FastVecAdd((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), (s32) ((TI128*)vec10));
        } else {
            if ((force_forward_speed != 0) && (((Hero *)g_hero_state)->i[0x1B8/4] < 0x46)) {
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
        rise_speed = 0.12833333f;
        if (ground_clearance > 2.25f) {
            rise_speed = 0.064166665f;
        } else if (ground_clearance > 1.8f) {
            rise_speed = 0.08983333f;
        }
        if ((((Hero *)g_hero_state)->i[0xC2C/4] == 0) && (((Hero *)g_hero_state)->f[0xC38/4] > 23.5f) && (((Hero *)g_hero_state)->f[0x118/4] < 0.0f) && (((Hero *)g_hero_state)->h[0x34E/2] != 0)) {
            qcopy(vec0, &((Hero *)g_hero_state)->q[0x80/16]);
            hero_apply_mode_transform_reversed((s32)((TI128*)vec0), (s32)((TI128*)vec0), -0.5f);
            vec_scale_to_length((s32) &vec40[0], (s32)g_hero_state, 2.0f);
            make_hit_descriptor((s32) ((TI128*)vec10), (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0x10000, 2.0f, (s32) &vec40[0]);
            vec10[3] = 5627.925f;
            (*(u8*)((u8*)vec20+9)) = 1;
            (*(u16*)((u8*)vec20+10)) = 0x47;
            (*(u8*)((u8*)vec20+8)) = 0;
            coll_process_hit(0.4f, (s32)((TI128*)vec0), 0x10, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], (s32) ((TI128*)vec10));
        }
        if (math_is_below_plane_within_depth(25.7f) != 0) {
            actuator_play_pattern(0x19);
            ((Hero *)g_hero_state)->h[0x1FA/2] = 0x32;
            if (g_hero_override_flag != 0) {
                ((Hero *)g_hero_l03_state_alias)->f[0x180/4] = 0.1f;
                ((Hero *)g_hero_l03_state_alias)->i[0x188/4] = 0x1E;
                ((Hero *)g_hero_state)->h[0x224/2] = 0x23;
                ((Hero *)g_hero_l03_state_alias)->i[0x16C/4] = 0;
            }
        }
        jump_frames = ((Hero *)g_hero_state)->i[0x1B8/4];
        rise_end_frame = 0xE;
        if (jump_frames < 9) {
            velocity_rising = ((void*)g_hero_state) + 0xF0;
            vertical_speed = cam_get_view_space_height((s32) velocity_rising);
            ApproachValue((s32) &vertical_speed, rise_speed, 0.041666668f);
            cam_set_view_space_height((s32) velocity_rising, (s32) velocity_rising, vertical_speed);
        } else if (jump_frames > rise_end_frame) {
            velocity_falling = ((void*)g_hero_state) + 0xF0;
            hero_apply_mode_transform((s32) velocity_falling, (s32) velocity_falling, 0.036111113f);
            if (cam_get_view_space_height((s32) velocity_falling) < 0.0f) {
                ((Hero *)g_hero_state)->f[0xC00/4] = 1.0f;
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
    case 0x15:                                      /* switch 1 */
    case 0x83:                                      /* switch 1 */
        ((Hero *)g_hero_state)->f[0x1B0/4] = 0.0f;
        if ((((Hero *)g_hero_state)->i[0xC2C/4] != 0) || (((Hero *)g_hero_state)->f[0xC38/4] < (f32) g_hero_state_params[((Hero *)g_hero_state)->h[0xBFC/2]].w[0x18/4])) {
            ((Hero *)g_hero_state)->c[0x1239] = 2;
        }
        keep_heading = (((Hero *)g_hero_state)->i[0x22A0/4] == 1) && (((Hero *)g_hero_state)->i[0x22A8/4] >= 0x15);
        if (keep_heading == 0) {
            if ((((Hero *)g_hero_state)->i[0xBE8/4] != 0) || (((Hero *)g_hero_state)->i[0xBE4/4] != 0)) {
                use_turn_mode_1 = 0;
                if (((Hero *)g_hero_state)->b[0x22C3] != 0) {
                    input_direction = ((void*)g_hero_state) + 0xBC0;
                    turn_angle = hero_get_direction_angle_delta((s32) input_direction, 0);
                    turn_angle_magnitude = hero_get_direction_angle_delta((s32) input_direction, 1);
                } else {
                    turn_angle = fast_subtract_rotations(((Hero *)g_hero_state)->f[0xBEC/4], ((Hero *)g_hero_state)->f[0x98/4]);
                    turn_angle_magnitude = math_shortest_angle_delta(1, ((Hero *)g_hero_state)->f[0xBEC/4], ((Hero *)g_hero_state)->f[0x98/4]);
                }
                if (turn_angle_magnitude < 4.3633237f) {
                    use_turn_mode_1 = 1;
                }
                if (turn_angle > 0.0f) {
                    ((Hero *)g_hero_state)->f[0xC20/4] = (f32) (1.0f / (turn_angle_magnitude + 1.0f));
                }
                ((Hero *)g_hero_state)->f[0x1A0/4] = (f32) ((Hero *)g_hero_state)->f[0xBEC/4];
                qcopy(&((Hero *)g_hero_state)->q[0x190/16], &((Hero *)g_hero_state)->q[0xBC0/16]);
                if (use_turn_mode_1 != 0) {
                    hero_steer_heading(1, 0.057f, 0.2f, 0.2821616f);
                } else {
                    hero_steer_heading(0, 0.057f, 0.2f, 0.2821616f);
                }
            } else {
                    auto_aim = 1;
                    if ((((Hero *)g_hero_state)->u[0x2294/4] == 0x83) && (((Hero *)g_hero_state)->i[0x1B8/4] >= 0xC)) {
                        auto_aim = 0;
                    } else if ((((Hero *)g_hero_state)->i[0xC2C/4] == 0) && (((Hero *)g_hero_state)->f[0xC38/4] > 6.0f)) {
                        auto_aim = 0;
                    }
                    if (auto_aim != 0) {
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
        if ((((Hero *)g_hero_state)->i[0xC2C/4] != 0) || (((Hero *)g_hero_state)->f[0xC38/4] < (f32) g_hero_state_params[((Hero *)g_hero_state)->h[0xBFC/2]].w[0x20/4])) {
            ((Hero *)g_hero_state)->c[0x1239] = 2;
        }
        lunge_target_moby = ((Hero *)g_hero_state)->i[0xBE4/4];
        ((Hero *)g_hero_state)->f[0x1B0/4] = 0.0f;
        attack_params = (((Hero *)g_hero_state)->h[0xBFC/2] * 0x2C) + (s32)g_hero_state_params;
        if ((lunge_target_moby != 0) && (((Hero *)g_hero_state)->i[0x1B8/4] < 4)) {
            position_lunge = ((void*)g_hero_state) + 0x80;
            target_gap = vec_distance_xy(lunge_target_moby + 0x10, (s32) position_lunge);
            if ((*(s32*)&g_hero_l03_block_flag) != 0) {
                target_gap = fast_vec_dist(((Hero *)g_hero_state)->i[0xBE4/4] + 0x10, (s32) position_lunge);
            }
            target_gap = target_gap - 0.5f;
            if (target_gap < 0.0f) {
                target_gap = 0.0f;
            }
            attack_kind = M2C_FIELD(attack_params, s32* , 4);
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
                    ((Hero *)g_hero_state)->f[0xBF4/4] = lunge_scale;
                }
            }
        }
        attack_kind_switch = M2C_FIELD(attack_params, s32* , 4);
        switch (attack_kind_switch) {
        case 0:
            if (((Hero *)g_hero_state)->f[0xC38/4] < 18.0f) {
                ((Hero *)g_hero_state)->f[0x1B0/4] = ((Hero *)g_hero_state)->f[0xBF4/4] * 0.07333334f;
            }
            break;
        case 1:
            attack_frame = ((Hero *)g_hero_state)->f[0xC38/4];
            if ((((Hero *)g_hero_state)->i[0xC2C/4] != 0) || (attack_frame < 9.0f)) {
                if (attack_frame > 8.0f) {
                    ((Hero *)g_hero_state)->f[0x1B0/4] = ((Hero *)g_hero_state)->f[0xBF4/4] * 0.050000004f;
                } else if (attack_frame > 7.0f) {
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
            lunge_turn_angle = hero_get_direction_angle_delta((s32)(g_hero_state + 0xBC0), 0);
        } else {
            lunge_turn_angle = fast_subtract_rotations(((Hero *)g_hero_state)->f[0xBEC/4], ((Hero *)g_hero_state)->f[0x98/4]);
        }
        lunge_turn_magnitude = math_fabs(lunge_turn_angle);
        if ((M2C_FIELD(attack_params, s32* , 4) == 1) && (lunge_turn_angle > 0.0f)) {
            ((Hero *)g_hero_state)->f[0xC20/4] = (f32) (1.0f / (lunge_turn_magnitude + 1.0f));
        }
        ((Hero *)g_hero_state)->f[0x1A0/4] = (f32) ((Hero *)g_hero_state)->f[0xBEC/4];
        qcopy(&((Hero *)g_hero_state)->q[0x190/16], &((Hero *)g_hero_state)->q[0xBC0/16]);
        hero_steer_heading(0, 0.05f, 0.2f, 0.2821616f);
    } else {
        lunge_auto_aim = 1;
        if ((M2C_FIELD(attack_params, s32* , 4) == 1) && (((Hero *)g_hero_state)->i[0xC2C/4] == 0) && (((Hero *)g_hero_state)->f[0xC38/4] > 7.0f)) {
            lunge_auto_aim = 0;
        }
        if (lunge_auto_aim != 0) {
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
            velocity_attack = ((void*)g_hero_state) + 0xF0;
            hero_apply_mode_transform((s32) velocity_attack, (s32) velocity_attack, 0.015000001f);
        }
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
            break;
    case 0x77:                                      /* switch 1 */
        ApproachValue((s32)(g_hero_state + 0x1B4), 0.0f, 0.006666667f);
        if ((*(s32*)&g_hero_l03_block_flag) != 0) {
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
        move_start_frame = 0xA;
        move_end_frame = 0x12;
        combo_frames = ((Hero *)g_hero_state)->i[0x1B8/4];
        ((Hero *)g_hero_state)->f[0x1B0/4] = 0.0f;
        if (combo_frames > move_start_frame) {
            if (combo_frames < 0x12) {
                ((Hero *)g_hero_state)->f[0x1B0/4] = 0.3f;
            }
        }
        if ((((Hero *)g_hero_state)->i[0x1B8/4] == 8) && (((Hero *)g_hero_state)->f[0x184/4] < 0.33333334f)) {
            history_data = ((void*)g_hero_state) + 0x18E0;
            level_init_pending_slot((s32) ((Hero *)g_hero_state)->ptr[0x2290/4], (s32) history_data);
            level_append_record_to_table((s32) history_data, 0x30, 2, 0.0f);
            level_append_record_to_table((s32) history_data, 0x17, 4, 0.0f);
            level_append_record_to_table((s32) history_data, 0xC, 6, 0.0f);
        }
        history_mode = (((Hero *)g_hero_state)->i[0x1B8/4] > move_end_frame) ? 5 : 0;
        moby_update_transform_history_followers((s32) (((void*)g_hero_state) + 0x18E0), history_mode);
        if (((Hero *)g_hero_state)->i[0x1B8/4] > move_start_frame) {
            hero_approach_speed(0.05277778f, 0.025f);
        }
        if (((Hero *)g_hero_state)->i[0xBE8/4] != 0) {
            hero_compute_push_direction(((Hero *)g_hero_state)->f[0xBEC/4]);
        } else {
            hero_compute_push_direction(99999.0f);
        }
        if (((Hero *)g_hero_state)->u[0x2294/4] == 0x1F) {
            strike_frames = ((Hero *)g_hero_state)->i[0x1B8/4];
            if ((strike_frames > move_start_frame) && (strike_frames < 0x16)) {
                held_moby = ((Hero *)g_hero_state)->ptr[0x1220/4];
                if (held_moby != 0) {
                    position_strike = ((void*)g_hero_state) + 0x80;
                    vec30[0] = 2.0f * math_fast_sin_or_cos_a(((Hero *)g_hero_state)->f[0x98/4]);
                    vec30[1] = 2.0f * math_fast_sin_or_cos_b(((Hero *)g_hero_state)->f[0x98/4]);
                    vec30[2] = 1.3f;
                    make_hit_descriptor((s32)((TI128*)vec0), (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0x30000, 3.0f, (s32) ((TI128*)vec30));
                    (*(u8*)((u8*)vec10+9)) = 3;
                    vec0[3] = 5627.925f;
                    (*(u8*)((u8*)vec10+8)) = 0;
                    probe_angle = ((Hero *)g_hero_state)->f[0x98/4];
                    (*(u16*)((u8*)vec10+10)) = M2C_FIELD(held_moby, u16* , 0xAA);
                    vec40[0] = math_fast_sin_or_cos_a(probe_angle) * 0.8f;
                    probe_y_center = math_fast_sin_or_cos_b(probe_angle) * 0.8f;
                    vec40[2] = 0.55f;
                    vec40[1] = probe_y_center;
                    FastVecAdd((s32) &vec40[0], (s32) &vec40[0], (s32) position_strike);
                    part_emit_effects_at_nearby_mobys((s32) held_moby, coll_process_hit(0.8f, (s32) &vec40[0], 0, (s32) held_moby, (s32)((TI128*)vec0)));
                    probe_angle = FastAddRotations(((Hero *)g_hero_state)->f[0x98/4], -0.8726647f);
                    vec40[0] = math_fast_sin_or_cos_a(probe_angle) * 0.8f;
                    probe_y_right = math_fast_sin_or_cos_b(probe_angle) * 0.8f;
                    vec40[2] = 0.55f;
                    vec40[1] = probe_y_right;
                    FastVecAdd((s32) &vec40[0], (s32) &vec40[0], (s32) position_strike);
                    part_emit_effects_at_nearby_mobys((s32) held_moby, coll_process_hit(0.8f, (s32) &vec40[0], 0, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], (s32)((TI128*)vec0)));
                    probe_angle = FastAddRotations(((Hero *)g_hero_state)->f[0x98/4], 0.8726647f);
                    vec40[0] = math_fast_sin_or_cos_a(probe_angle) * 0.8f;
                    probe_y_left = math_fast_sin_or_cos_b(probe_angle) * 0.8f;
                    vec40[2] = 0.55f;
                    vec40[1] = probe_y_left;
                    FastVecAdd((s32) &vec40[0], (s32) &vec40[0], (s32) position_strike);
                    part_emit_effects_at_nearby_mobys((s32) held_moby, coll_process_hit(0.8f, (s32) &vec40[0], 0, (s32) held_moby, (s32)((TI128*)vec0)));
                }
            }
        }
        if (((Hero *)g_hero_state)->i[0x1B8/4] >= 0xB) {
            hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        }
        DeflectHeroOffSteepSurface(1);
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
            impulse = ((void*)g_hero_state) + 0xA60;
            hero_build_move_impulse(0.7f, 0.0f);
            (*(TI128*)vec0) = ((Hero *)g_hero_state)->q[0xA60/16];
            impulse_speed = ((Hero *)g_hero_state)->f[0x1B0/4] + hero_get_speed_along_forward((s32)((TI128*)vec0));
            ((Hero *)g_hero_state)->f[0x1B0/4] = impulse_speed;
            if (impulse_speed < 0.011666667f) {
                ((Hero *)g_hero_state)->f[0x1B0/4] = 0.011666667f;
            }
            vec_clear_128((s32) impulse);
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
                turn_error = math_fabs(((Hero *)g_hero_state)->f[0x1A8/4]);
                if (((((Hero *)g_hero_state)->f[0x24B8/4] < 0.9f) || ((((Hero *)g_hero_state)->b[0x22BA] != 0) && (((Hero *)g_hero_state)->b[0x40F] == 0))) && (turn_error > 0.78539824f)) {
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
        sharp_turn_error = math_fabs(((Hero *)g_hero_state)->f[0x1A8/4]);
        if ((((Hero *)g_hero_state)->f[0x24B8/4] < 0.75f) && (sharp_turn_error > 0.6108653f)) {
            sharp_turn_scale = 1.0f - (sharp_turn_error * 0.4f);
            if (sharp_turn_scale < 0.0f) {
                sharp_turn_scale = 0.0f;
            }
            ((Hero *)g_hero_state)->f[0x1B0/4] = (f32) (((Hero *)g_hero_state)->f[0x1B0/4] * sharp_turn_scale);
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
        DeflectHeroOffSteepSurface(1);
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
        pad_clamp_stick_to_unit_range((s32)((TI128*)vec0), (s32) (((void*)g_hero_state) + 0x9F0), 0.17f);
        steer_turn = (((Hero *)g_hero_state)->f[0x24B8/4] * 0.020362178f) * vec0[0];
        if ((*(s32*)&g_hero_l03_block_flag) == 0) {
            if (((Hero *)g_hero_state)->i[0x1B8/4] < 0x3C) {
                steer_turn *= 0.1f;
                ((Hero *)g_hero_state)->f[0x1B0/4] = 0.5f;
            }
        }
        if (((Hero *)g_hero_state)->f[0x24B8/4] > 0.2f) {
            hero_rotate_matrix(0.0f, 0.0f, steer_turn);
        }
        hero_approach_speed(0.027777778f, 0.004166667f);
        hero_compute_push_direction(99999.0f);
        if ((*(s32*)&g_hero_l03_block_flag) != 0) {
            qcopy(vec10, &((Hero *)g_hero_state)->q[0x2D0/16]);
            hero_apply_mode_transform_reversed((s32) ((TI128*)vec10), (s32) ((TI128*)vec10), 0.17f);
            vec_spring_to_target((s32) (((void*)g_hero_state) + 0x80), (s32) ((TI128*)vec10), (s32) (((void*)g_hero_state) + 0xA00), 0.04f, 0.3f, 0.125f);
        } else {
            math_spring_float_to_goal((s32) (((void*)g_hero_state) + 0x88), (s32) (((void*)g_hero_state) + 0xA00), ((Hero *)g_hero_state)->f[0x318/4] + 0.17f, 0.04f, 0.3f, 0.125f);
        }
        FastVecScale((s32) ((TI128*)vec10), (s32)(g_hero_state + 0x110), 3.0f);
        FastVecAdd((s32) ((TI128*)vec10), (s32) ((TI128*)vec10), (s32)(g_hero_state + 0xE0));
        hit_count = coll_process_hit(0.57f, (s32) ((TI128*)vec10), 0, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0);
        if (hit_count != 0) {
            FastVecScale((s32) ((TI128*)vec20), (s32)(g_hero_state + 0x110), 7.0f);
            for (hit_index = 0; hit_index < hit_count; hit_index++) {
                if (moby_is_in_special_class_range(((s32 *)g_nearby_l03_moby_list)[hit_index]) != 0) {
                    part_queue_impact_effect(((s32 *)g_nearby_l03_moby_list)[hit_index], (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0x10000, (s32) (((void*)g_hero_state) + 0x80), (s32) ((TI128*)vec20), 1.0f);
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
        ((Hero *)g_hero_l03_motion_params)->f[0x60/4] = (f32) -steer_lean;
        ((Hero *)g_hero_l03_motion_params)->f[0x278/4] = half_steer_lean;
        ((Hero *)g_hero_l03_motion_params)->f[0x1C8/4] = half_steer_lean;
        break;
    case 0x27:                                      /* switch 1 */
    case 0x28:                                      /* switch 1 */
    case 0x29:                                      /* switch 1 */
    case 0x2A:                                      /* switch 1 */
    /* Rail states, probably grinding: follow a spline, optionally blending across to a second
       one. */
    case 0x3E:                                      /* switch 1 */
        rail_state = ((Hero *)g_hero_state)->u[0x2294/4];
        if (((u32) (rail_state - 0x28) >= 2U) && (rail_state != 0x3E)) {
            snd_update_slot_object(0, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0);
        } else {
            voice_slot = ((Hero *)g_hero_state)->i[0x242C/4];
            if (voice_slot != -1) {
                voice = (voice_slot * 0x70) + (s32)g_sound_state;
                if (M2C_FIELD(voice, s32* , 0x88) == ((Hero *)g_hero_state)->ptr[0x2290/4]) {
                    if (M2C_FIELD(voice, u8* , 0x74) != 0) {
                        snd_stop_voice(voice_slot);
                    }
                }
            }
            ((Hero *)g_hero_state)->i[0x242C/4] = -1;
        }
        spark_state = ((Hero *)g_hero_state)->u[0x2294/4];
        if ((spark_state == 0x27) || (spark_state == 0x2A)) {
            qcopy(vec0, &((Hero *)g_hero_state)->q[0x80/16]);
            spark_angle = FastAddRotations(((Hero *)g_hero_state)->f[0x64C/4], math_random_signed_float_range(0.0f, 0.52359885f));
            spark_speed = math_random_float_range(0.06666667f, 0.116666675f);
            vec10[0] = math_fast_sin_or_cos_a(spark_angle) * spark_speed;
            spark_velocity_y = math_fast_sin_or_cos_b(spark_angle) * spark_speed;
            vec10[2] = 0.0f;
            vec10[1] = spark_velocity_y;
            vec10[2] = math_random_float_range(0.050000004f, 0.083333336f);
            vec10[3] = -0.008333334f;
            part_spawn_white_flash((s32)((TI128*)vec0), (s32) ((TI128*)vec10), 0, -1.0f);
        }
        held_item_id = ((Hero *)g_hero_state)->ptr[0x1248/4];
        can_lean = 0;
        aims_item = (((LevelInfo *)g_item_l03_record_table)[g_item_slot_to_record[(s32)held_item_id]].x1C != 0);
        if ((s32)held_item_id == 0xD) {
            aims_item = 0;
        }
        if (aims_item != 0) {
            can_lean = ((Hero *)g_hero_state)->b[0x22BA] != 0;
        }
        position_rail = ((void*)g_hero_state) + 0x80;
        find_nearest_path_point(((Hero *)g_hero_state)->i[0x630/4], (s32) position_rail, (s32) (((void*)g_hero_state) + 0x5D0), (s32) (((void*)g_hero_state) + 0x634), (s32) (((void*)g_hero_state) + 0x638), ((Hero *)g_hero_state)->i[0x654/4], 999.0f, 2.0f, 2.5f);
        if (((Hero *)g_hero_state)->i[0x660/4] != 0) {
            find_nearest_path_point(((Hero *)g_hero_state)->i[0x664/4], (s32) position_rail, (s32) (((void*)g_hero_state) + 0x610), (s32) (((void*)g_hero_state) + 0x668), (s32) (((void*)g_hero_state) + 0x66C), ((Hero *)g_hero_state)->i[0x670/4], 999.0f, 2.0f, 2.5f);
        }
        left_rail_high = 0;
        if (((Hero *)g_hero_state)->f[0x31C/4] > 1.0699999f) {
            height_check_state = ((Hero *)g_hero_state)->u[0x2294/4];
            if ((height_check_state != 0x28) && (height_check_state != 0x3E) && (((Hero *)g_hero_state)->i[0x660/4] == 0)) {
                left_rail_high = ((Hero *)g_hero_state)->i[0x1BC/4] >= 0x1F;
            }
        }
        if (left_rail_high != 0) {
            ((Hero *)g_hero_state)->i[0x6C8/4] = (s32) (((Hero *)g_hero_state)->i[0x6C8/4] + 1);
        } else {
            ((Hero *)g_hero_state)->i[0x6C8/4] = 0;
        }
        rail_end_frames = ((Hero *)g_hero_state)->i[0x640/4];
        if (((rail_end_frames != 0) && ((((Hero *)g_hero_state)->i[0x640/4] = rail_end_frames + 1) != 0)) || (left_rail_high != 0)) {
            qcopy(&((Hero *)g_hero_state)->q[0xF0/16], &((Hero *)g_hero_state)->q[0x120/16]);
            rail_hero = ((void*)(g_hero_state + 0xF0)) - 0xF0;
            if ((u32) (M2C_FIELD(rail_hero, s32* , 0x2294) - 0x28) < 2U) {
                ApplyHeroGravityAndJumpMotion();
            } else {
                M2C_FIELD(rail_hero, f32* , 0xF8) = (f32) (M2C_FIELD(rail_hero, f32* , 0xF8) - 0.0061111115f);
            }
        } else {
            rail_direction = (f32) ((Hero *)g_hero_state)->i[0x648/4];
            advance_distance = ((Hero *)g_hero_state)->f[0x644/4] * rail_direction;
            if (((Hero *)g_hero_state)->u[0x2294/4] == 0x3E) {
                advance_distance = ((Hero *)g_hero_state)->f[0x69C/4] * rail_direction;
            }
            Spline_AdvanceByDistance(((Hero *)g_hero_state)->i[0x630/4], (s32)((TI128*)vec0), (s32) (((void*)g_hero_state) + 0x634), (s32) (((void*)g_hero_state) + 0x638), ((Hero *)g_hero_state)->i[0x654/4], advance_distance);
            if (((Hero *)g_hero_state)->i[0x660/4] != 0) {
                Spline_AdvanceByDistance(((Hero *)g_hero_state)->i[0x664/4], (s32) ((TI128*)vec10), (s32) (((void*)g_hero_state) + 0x668), (s32) (((void*)g_hero_state) + 0x66C), ((Hero *)g_hero_state)->i[0x670/4], advance_distance);
            }
            if (((Hero *)g_hero_state)->i[0x1BC/4] >= 0x5B) {
                lookahead_distance = ((Hero *)g_hero_state)->f[0x170/4] * 30.0f;
                qcopy(vec20, &((Hero *)g_hero_state)->q[0x80/16]);
                probe_segment = ((Hero *)g_hero_state)->i[0x634/4];
                probe_fraction = ((Hero *)g_hero_state)->f[0x638/4];
                probe_hit_end = Spline_AdvanceByDistance(((Hero *)g_hero_state)->i[0x630/4], (s32) ((TI128*)vec20), (s32) &probe_segment, (s32) &probe_fraction, ((Hero *)g_hero_state)->i[0x654/4], lookahead_distance);
                qcopy(vec30, &((Hero *)g_hero_state)->q[0x80/16]);
                probe_segment = ((Hero *)g_hero_state)->i[0x634/4];
                probe_fraction = ((Hero *)g_hero_state)->f[0x638/4];
                if ((((probe_hit_end | Spline_AdvanceByDistance(((Hero *)g_hero_state)->i[0x630/4], (s32) ((TI128*)vec30), (s32) &probe_segment, (s32) &probe_fraction, ((Hero *)g_hero_state)->i[0x654/4], lookahead_distance + 0.1f)) == 0) || (((Hero *)g_hero_state)->i[0x654/4] != 0)) && (((Hero *)g_hero_state)->u[0x2294/4] == 0x27)) {
                    curve_lean = fast_subtract_rotations(((Hero *)g_hero_state)->f[0x64C/4], mat_fast_helper_a(vec30[0] - vec20[0], vec30[1] - vec20[1])) * 0.47f;
                    if (curve_lean > 0.78539824f) {
                        curve_lean = 0.78539824f;
                    }
                    if (curve_lean < -0.78539824f) {
                        curve_lean = -0.78539824f;
                    }
                    cam_set_limits_first(0.03f, 0.2f);
                    if (((Hero *)g_hero_state)->i[0x65C/4] != 0) {
                        (*(f32*)&g_hero_l03_signed_scalar) = -curve_lean;
                    } else {
                        (*(f32*)&g_hero_l03_signed_scalar) = curve_lean;
                    }
                }
            }
            slope_state = ((Hero *)g_hero_state)->u[0x2294/4];
            if ((slope_state != 0x28) && (slope_state != 0x3E) && (slope_state != 0x29)) {
                (*(f32*)&g_hero_l03_speed_value) = mat_fast_helper_a(vec_length_xy((s32) (((void*)g_hero_state) + 0x110)), ((Hero *)g_hero_state)->f[0x118/4]);
            }
            if (aims_item != 0) {
                aim_blend = 0.3f;
                cam_set_limits_fourth(0.017f, aim_blend);
                cam_set_limits_second(0.027f, aim_blend);
                cam_set_limits_third(0.027f, aim_blend);
                aim_target_moby = ((Hero *)g_hero_state)->i[0x6A8/4];
                if (aim_target_moby != 0) {
                    FastVecSub((s32) ((TI128*)vec20), aim_target_moby + 0x10, (s32) (((void*)g_hero_state) + 0x80));
                    matrix_mul_vec3((s32) ((TI128*)vec20), (s32) ((TI128*)vec20), (s32) (((void*)g_hero_state) + 0x40));
                    aim_angle = mat_fast_helper_a(vec20[0], vec20[1]);
                    if (M2C_FIELD(((Hero *)g_hero_state)->ptr[0x2290/4], u8* , 0x42) == 0x31) {
                        aim_angle = fast_subtract_rotations(aim_angle, 1.5707965f);
                        aim_weight = 0.2f;
                    } else {
                        aim_angle = fast_subtract_rotations(aim_angle, -1.5707965f);
                        aim_weight = 0.5f;
                    }
                    ((Hero *)g_hero_l03_motion_params)->f[0x1C8/4] = (f32) (aim_angle * aim_weight);
                    ((Hero *)g_hero_l03_motion_params)->f[0x278/4] = (f32) (aim_angle * aim_blend);
                } else {
                    aim_anim_id = M2C_FIELD(((Hero *)g_hero_state)->ptr[0x2290/4], u8* , 0x43);
                    if (aim_anim_id == 0x31) {
                        aim_scale = 0.58823526f;
                        aim_joint_angle = FastAddRotations(-0.8203048f, ((Hero *)g_hero_state)->f[0x6A0/4]);
                        aim_base_angle = 0.73303837f;
                        ((Hero *)g_hero_l03_motion_params)->f[0x278/4] = aim_joint_angle;
                        ((Hero *)g_hero_l03_motion_params)->f[0x118/4] = FastAddRotations(aim_base_angle, ((Hero *)g_hero_state)->f[0x6A0/4] * aim_scale);
                        ((Hero *)g_hero_l03_motion_params)->f[0x1C8/4] = FastAddRotations(aim_base_angle, ((Hero *)g_hero_state)->f[0x6A0/4] * aim_scale);
                    } else if (aim_anim_id == 0x48) {
                        aim_scale = 0.5f;
                        aim_joint_angle = FastAddRotations(0.13962635f, ((Hero *)g_hero_state)->f[0x6A0/4]);
                        aim_base_angle = -0.06981318f;
                        ((Hero *)g_hero_l03_motion_params)->f[0x278/4] = aim_joint_angle;
                        ((Hero *)g_hero_l03_motion_params)->f[0x118/4] = FastAddRotations(aim_base_angle, ((Hero *)g_hero_state)->f[0x6A0/4] * aim_scale);
                        ((Hero *)g_hero_l03_motion_params)->f[0x1C8/4] = FastAddRotations(aim_base_angle, ((Hero *)g_hero_state)->f[0x6A0/4] * aim_scale);
                    } else if (aim_anim_id == 0x47) {
                        aim_scale = 0.58823526f;
                        aim_joint_angle = FastAddRotations(-0.8203048f, ((Hero *)g_hero_state)->f[0x6A0/4]);
                        aim_base_angle = 0.73303837f;
                        ((Hero *)g_hero_l03_motion_params)->f[0x278/4] = aim_joint_angle;
                        ((Hero *)g_hero_l03_motion_params)->f[0x118/4] = FastAddRotations(aim_base_angle, ((Hero *)g_hero_state)->f[0x6A0/4] * aim_scale);
                        ((Hero *)g_hero_l03_motion_params)->f[0x1C8/4] = FastAddRotations(aim_base_angle, ((Hero *)g_hero_state)->f[0x6A0/4] * aim_scale);
                    }
                }
            }
            next_path_node = path_advance_index(((Hero *)g_hero_state)->i[0x630/4], ((Hero *)g_hero_state)->i[0x634/4], ((Hero *)g_hero_state)->i[0x648/4], ((Hero *)g_hero_state)->i[0x654/4]);
            FastVecSub((s32) ((TI128*)vec20), (s32) &((TI128 *)((Hero *)g_hero_state)->ptr[0x630/4])[next_path_node + 1], (s32)((TI128*)vec0));
            if (FastVecLength((s32) ((TI128*)vec20)) < 0.001f) {
                if (((Hero *)g_hero_state)->i[0x634/4] == next_path_node) {
                    ((Hero *)g_hero_state)->i[0x640/4] = 1;
                } else {
                    goto block_807;
                }
            } else {
                ((Hero *)g_hero_state)->f[0x64C/4] = mat_fast_helper_a(vec20[0], vec20[1]);
                ((Hero *)g_hero_state)->f[0x650/4] = mat_fast_helper_a(vec_length_xy((s32) ((TI128*)vec20)), M2C_BITWISE(f32, vec20[2]));
block_807:
                ((Hero *)g_hero_state)->f[0x1A0/4] = FastAddRotations(((Hero *)g_hero_state)->f[0x64C/4], ((Hero *)g_hero_state)->f[0x658/4]);
                hero_steer_heading(0, 0.015f, 0.15f, 0.10471977f);
                follow_state = ((Hero *)g_hero_state)->u[0x2294/4];
                if ((((u32) (follow_state - 0x28) < 2U) && (((Hero *)g_hero_state)->b[0x49C] == 0)) || (follow_state == 0x3E)) {
                    if (((Hero *)g_hero_state)->i[0x694/4] != 0) {
                        yaw_to_other_rail = mat_fast_helper_a(((Hero *)g_hero_state)->f[0x620/4] - ((Hero *)g_hero_state)->f[0x80/4], ((Hero *)g_hero_state)->f[0x624/4] - ((Hero *)g_hero_state)->f[0x84/4]);
                        if (FastDiffRots(((Hero *)g_hero_state)->f[0x98/4], yaw_to_other_rail) < 1.5707965f) {
                            ((Hero *)g_hero_state)->f[0x1A0/4] = yaw_to_other_rail;
                            hero_steer_heading(0, 0.04f, 0.2f, 0.10471977f);
                        }
                    }
                    if ((((Hero *)g_hero_state)->i[0x660/4] != 0) && (((Hero *)g_hero_state)->i[0x678/4] < 0x31)) {
                        FastVecSub((s32) ((TI128*)vec20), (s32)((TI128*)vec0), (s32) ((TI128*)vec10));
                        switch_frames = ((Hero *)g_hero_state)->i[0x678/4] + 1;
                        ((Hero *)g_hero_state)->i[0x678/4] = switch_frames;
                        FastVecScale((s32) ((TI128*)vec20), (s32) ((TI128*)vec20), (f32) switch_frames * 0.020833334f);
                        prev_switch_blend = (f32) (((Hero *)g_hero_state)->i[0x678/4] - 1) * 0.020833334f;
                        FastVecSub((s32) ((TI128*)vec30), (s32)((TI128*)vec0), (s32) ((TI128*)vec10));
                        FastVecScale((s32) ((TI128*)vec30), (s32) ((TI128*)vec30), prev_switch_blend);
                        ((Hero *)g_hero_state)->f[0x88/4] = (f32) (((Hero *)g_hero_state)->f[0x88/4] + (M2C_BITWISE(f32, vec20[2]) - vec30[2]));
                        FastVecAdd((s32) ((TI128*)vec30), (s32) ((TI128*)vec10), (s32) ((TI128*)vec20));
                        FastVecSub((s32) ((TI128*)vec20), (s32) ((TI128*)vec30), (s32) (((void*)g_hero_state) + 0x80));
                        ((Hero *)g_hero_state)->f[0xF0/4] = vec20[0];
                        ((Hero *)g_hero_state)->f[0xF4/4] = vec20[1];
                        FastVecSub((s32) ((TI128*)vec20), (s32)((TI128*)vec0), (s32) (((void*)g_hero_state) + 0x5D0));
                        rail_floor_z = ((Hero *)g_hero_state)->f[0x5D8/4];
                        new_z = ((Hero *)g_hero_state)->f[0x88/4] + M2C_BITWISE(f32, vec20[2]);
                        ((Hero *)g_hero_state)->f[0x88/4] = new_z;
                        if (new_z < rail_floor_z) {
                            if (((Hero *)g_hero_state)->i[0x678/4] < 0x31) {
                                if (new_z < rail_floor_z) {
                                    ((Hero *)g_hero_state)->f[0x88/4] = rail_floor_z;
                                }
                            }
                        }
                    } else {
                        FastVecSub((s32) ((TI128*)vec20), (s32)((TI128*)vec0), (s32)(g_hero_state + 0x5D0));
                        ((Hero *)g_hero_state)->f[0xF0/4] = vec20[0];
                        ((Hero *)g_hero_state)->f[0xF4/4] = vec20[1];
                        ((Hero *)g_hero_state)->f[0x88/4] = (f32) (((Hero *)g_hero_state)->f[0x88/4] + M2C_BITWISE(f32, vec20[2]));
                        FastVecSub((s32) ((TI128*)vec30), (s32)(g_hero_state + 0x5D0), (s32)(g_hero_state + 0x80));
                        vec30[2] = 0.0f;
                        if (FastVecLength((s32) ((TI128*)vec30)) > 0.016666668f) {
                            vec_scale_to_length((s32) ((TI128*)vec30), (s32) ((TI128*)vec30), 0.016666668f);
                        }
                        ((Hero *)g_hero_state)->f[0x80/4] = (f32) (((Hero *)g_hero_state)->f[0x80/4] + vec30[0]);
                        ((Hero *)g_hero_state)->f[0x84/4] = (f32) (((Hero *)g_hero_state)->f[0x84/4] + vec30[1]);
                    }
                    if (((Hero *)g_hero_state)->u[0x2294/4] == 0x3E) {
                        ((Hero *)g_hero_state)->f[0xF8/4] = (f32) (((Hero *)g_hero_state)->f[0xF8/4] - 0.006388889f);
                    } else {
                        ApplyHeroGravityAndJumpMotion();
                    }
                } else {
                    ((Hero *)g_hero_state)->i[0x660/4] = 0;
                    lean_target = 0.0f;
                    if ((((Hero *)g_hero_state)->f[0x24B8/4] > 0.2f) && (can_lean != 0)) {
                        hero_resolve_stick_direction(1.0f, 0);
                        lean_target = fast_subtract_rotations(((Hero *)g_hero_state)->f[0x1A0/4], ((Hero *)g_hero_state)->f[0x64C/4]);
                        if (lean_target > 0.78539824f) {
                            lean_target = 0.78539824f;
                        } else if (lean_target < -0.78539824f) {
                            lean_target = -0.78539824f;
                        }
                    }
                    math_approach_with_velocity((s32)(g_hero_state + 0x6A0), lean_target, (s32)(g_hero_state + 0x6A4), 0.015f, 0.3f, 0.0f, 0);
                    ApproachValue((s32)(g_hero_state + 0x680), 0.20000002f, 0.004166667f);
                    ahead_segment = ((Hero *)g_hero_state)->i[0x634/4];
                    ahead_fraction = ((Hero *)g_hero_state)->f[0x638/4];
                    qcopy(vec20, &((Hero *)g_hero_state)->q[0x80/16]);
                    Spline_AdvanceByDistance(((Hero *)g_hero_state)->i[0x630/4], (s32) ((TI128*)vec20), (s32) &ahead_segment, (s32) &ahead_fraction, ((Hero *)g_hero_state)->i[0x654/4], 0.3f);
                    slope_angle = mat_fast_helper_a(vec_distance_xy((s32)(g_hero_state + 0x5D0), (s32) ((TI128*)vec20)), M2C_BITWISE(f32, vec20[2]) - ((Hero *)g_hero_state)->f[0x5D8/4]);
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
                    rail_speed = ((Hero *)g_hero_state)->f[0x680/4] + ((Hero *)g_hero_state)->f[0x674/4];
                    ((Hero *)g_hero_state)->f[0x644/4] = rail_speed;
                    if (rail_speed < 0.0f) {
                        ((Hero *)g_hero_state)->f[0x644/4] = 0.0f;
                    }
                    rail_point = ((void*)g_hero_state) + 0x5D0;
                    FastVecSub((s32) (((void*)g_hero_state) + 0xF0), (s32)((TI128*)vec0), (s32) rail_point);
                    position_on_rail = ((void*)g_hero_state) + 0x80;
                    FastVecSub((s32) ((TI128*)vec20), (s32) rail_point, (s32) position_on_rail);
                    sprung_offset = -FastVecLength((s32) ((TI128*)vec20));
                    math_spring_float_to_goal((s32) &sprung_offset, (s32) (((void*)g_hero_state) + 0x6AC), 0.0f, 0.03f, 0.3f, 0.116666675f);
                    offset_length = FastVecLength((s32) ((TI128*)vec20));
                    if (offset_length < ((Hero *)g_hero_state)->f[0x6AC/4]) {
                        ((Hero *)g_hero_state)->f[0x6AC/4] = offset_length;
                    }
                    max_offset = ((Hero *)g_hero_state)->f[0x6AC/4];
                    if (max_offset < offset_length) {
                        vec_scale_to_length((s32) ((TI128*)vec20), (s32) ((TI128*)vec20), max_offset);
                    }
                    FastVecAdd((s32) position_on_rail, (s32) position_on_rail, (s32) ((TI128*)vec20));
                    rail_position_z = ((Hero *)g_hero_state)->f[0x88/4];
                    rail_point_z = ((Hero *)g_hero_state)->f[0x5D8/4];
                    if (rail_position_z < rail_point_z) {
                        if (((Hero *)g_hero_state)->f[0x31C/4] < 1.0f) {
                            if (rail_position_z < rail_point_z) {
                                ((Hero *)g_hero_state)->f[0x88/4] = rail_point_z;
                            }
                        }
                    }
                }
                if (((Hero *)g_hero_state)->u[0x2294/4] == 0x2A) {
                    if (((Hero *)g_hero_state)->i[0x1B8/4] < 0x14) {
                        hit_angle = FastAddRotations(((Hero *)g_hero_state)->f[0x64C/4], math_random_signed_float_range(0.3490659f, 0.6108653f));
                        vec50[0] = math_fast_sin_or_cos_a(hit_angle);
                        vec50[1] = math_fast_sin_or_cos_b(hit_angle);
                        vec50[2] = 0.0f;
                        make_hit_descriptor((s32) ((TI128*)vec20), (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0x10000, 1.0f, (s32) &vec50[0]);
                        qcopy(vec60, &((Hero *)g_hero_state)->q[0x80/16]);
                        vec60[2] += 0.6f;
                        coll_process_hit(1.0f, (s32) ((TI128*)vec60), 0x10, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], (s32) ((TI128*)vec20));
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
        FastVecSub((s32) ((TI128*)vec60), (s32)(g_hero_state + 0x560), (s32)(g_hero_state + 0x550));
        vec_clear_128((s32)(g_hero_state + 0xF0));
        if (((Hero *)g_hero_state)->u[0x2294/4] == 0x19) {
            FastVecCross((s32) &vec40[0], (s32)(g_hero_state + 0x2C0), (s32) ((TI128*)vec60));
        } else {
            FastVecCross((s32) &vec40[0], (s32) ((TI128*)vec60), (s32)(g_hero_state + 0x2C0));
        }
        vec_scale_to_length((s32) &vec40[0], (s32) &vec40[0], 0.2f);
        FastVecAdd((s32) &vec50[0], (s32)(g_hero_state + 0x80), (s32) &vec40[0]);
        if ((hero_find_ledge_grab((s32)(g_hero_state + 0x80), (s32)(g_hero_state + 0x90), 0) != 0) && (hero_find_ledge_grab((s32) &vec50[0], (s32)(g_hero_state + 0x90), (s32)((TI128*)vec0)) != 0)) {
            FastVecSub((s32)(g_hero_state + 0xF0), (s32)((TI128*)vec0), (s32)(g_hero_state + 0x80));
            scale_offset = FloatToInt(((Hero *)g_hero_state)->f[0xC38/4]) * 4;
            scale_table = (s32)g_hero_state_buffer;
            vec_scale_to_length((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), *(f32*)(scale_offset + scale_table) * 0.5f);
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
            lean_angle = 0.0f;
            if (((Hero *)g_hero_state)->f[0x31C/4] > 4.0f) {
                lean_angle = 0.43633235f;
            }
            qcopy(vec0, &((Hero *)g_hero_state)->q[0x90/16]);
            math_approach_with_velocity((s32) &vec0[1], lean_angle, (s32) (((void*)g_hero_state) + 0xA4), 0.02f, 0.3f, 0.043633237f, 0);
            math_approach_with_velocity((s32)((TI128*)vec0), 0.0f, (s32) (((void*)g_hero_state) + 0xA0), 0.02f, 0.3f, 0.043633237f, 0);
            hero_start_pose_offset(((Hero *)g_hero_state)->f[0xA0/4], ((Hero *)g_hero_state)->f[0xA4/4], 0.0f);
            if (((Hero *)g_hero_state)->f[0x31C/4] > 1.0f) {
                ((Hero *)g_hero_state)->i[0x2298/4] = 1;
            }
        }
        hero_refresh_speed_from_timer();
        if (((Hero *)g_hero_state)->h[0x1E0/2] == 0) {
            HeroUpdateHopVelocity();
        }
        velocity_hop = ((void*)g_hero_state) + 0xF0;
        hero_apply_mode_pose_offsets();
        hero_build_move_impulse(0.7f, 0.0f);
        hero_apply_mode_transform((s32) velocity_hop, (s32) velocity_hop, ((Hero *)g_hero_state)->f[0xA80/4]);
        if (cam_get_view_space_height((s32) velocity_hop) < -0.8333334f) {
            cam_set_view_space_height((s32) velocity_hop, (s32) velocity_hop, -0.8333334f);
        }
        break;
    case 0x74:                                      /* switch 1 */
        ((Hero *)g_hero_state)->c[0x22BC] = 1;
        velocity_state_74 = ((void*)g_hero_state) + 0xF0;
        ApproachValue((s32) (((void*)g_hero_state) + 0xA88), ((Hero *)g_hero_state)->f[0xA90/4], 0.0024240687f);
        ApproachValue((s32) (((void*)g_hero_state) + 0xA8C), ((Hero *)g_hero_state)->f[0xA94/4], 0.0024240687f);
        hero_start_pose_offset(((Hero *)g_hero_state)->f[0xA88/4], ((Hero *)g_hero_state)->f[0xA8C/4], 0.0f);
        func_L00_002EE4D8((s32) velocity_state_74, (s32) velocity_state_74, vec_length_xy((s32) velocity_state_74) * 0.9f);
        hero_apply_mode_transform((s32) velocity_state_74, (s32) velocity_state_74, ((Hero *)g_hero_state)->f[0xA80/4]);
        if (cam_get_view_space_height((s32) velocity_state_74) < -0.8333334f) {
            cam_set_view_space_height((s32) velocity_state_74, (s32) velocity_state_74, -0.8333334f);
        }
        break;
    case 0x82:                                      /* switch 1 */
        snd_update_slot_object(4, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0xD);
        pulse_step = (f32) math_lerp_int(0x2D0, 0xB4, ((Hero *)g_hero_state)->f[0x5B0/4] * 0.02f) * 0.00029088825f;
        gauge_popup_show(2, math_update_angle_and_blend((s32) (((void*)g_hero_state) + 0x5A0), 0x60FFFFFF, 0x40FFC0A0, pulse_step), 0, 1.0f - (((Hero *)g_hero_state)->f[0x5B0/4] * 0.02f));
        boost_held = (s32) ((Hero *)g_pad_state)->d[0x1A0/8] & 0x40;
        if (((Hero *)g_hero_state)->f[0x5B0/4] == 0.0f) {
            boost_held = 0;
        }
        if (boost_held != 0) {
            ApproachValue((s32) (((void*)g_hero_state) + 0x5B0), 0.0f, 0.1f);
            velocity_boost = ((void*)g_hero_state) + 0xF0;
            cam_offset_point_in_view_space((s32) velocity_boost, (s32) velocity_boost, 0.025f);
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
        if ((((Hero *)g_hero_state)->f[0x5B0/4] > 25.0f) && (((Hero *)g_hero_state)->h[0x5BE/2] < 0x5A) && (hover_vertical_speed < 0.0f) && (hover_clearance = ((Hero *)g_hero_state)->f[0x31C/4], (hover_clearance < 1.2f))) {
            hover_damping = (hover_clearance - 0.25f) * 1.0526315f;
            ((Hero *)g_hero_state)->h[0x5BE/2] = (s16) ((u16) ((Hero *)g_hero_state)->h[0x5BE/2] + 1);
            if (hover_damping < 0.0f) {
                hover_damping = 0.0f;
            }
            cam_set_view_space_height((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), hover_vertical_speed * hover_damping);
            if (((Hero *)g_hero_state)->f[0x31C/4] < 0.25f) {
                math_spring_float_to_goal((s32)(g_hero_state + 0x88), (s32)(g_hero_state + 0x5B4), ((Hero *)g_hero_state)->f[0x318/4] + 0.25f, 0.027f, 0.3f, 0.083333336f);
            }
        } else if (hover_vertical_speed > 0.0f) {
            ((Hero *)g_hero_state)->h[0x5BE/2] = 0;
        }
        (*(f32*)&g_hero_l03_view_space_height) = cam_get_view_space_height((s32)(g_hero_state + 0xF0));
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
        hero_approach_velocity(hover_accel);
        break;
    case 0x8:                                       /* switch 1 */
        if (hero_slot_item_id(3) == 2) {
            voice_slot_a = ((Hero *)g_hero_state)->i[0x243C/4];
            if (voice_slot_a != -1) {
                voice_a = (voice_slot_a * 0x70) + (s32)g_sound_state;
                if ((M2C_FIELD(voice_a, s32* , 0x88) == ((Hero *)g_hero_state)->ptr[0x2290/4]) && (M2C_FIELD(voice_a, u8* , 0x74) != 0)) {
                    snd_stop_voice(voice_slot_a);
                }
            }
            ((Hero *)g_hero_state)->i[0x243C/4] = -1;
            snd_update_slot_object(3, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 2);
        } else {
            voice_slot_b = ((Hero *)g_hero_state)->i[0x2438/4];
            if (voice_slot_b != -1) {
                voice_b = (voice_slot_b * 0x70) + (s32)g_sound_state;
                if ((M2C_FIELD(voice_b, s32* , 0x88) == ((Hero *)g_hero_state)->ptr[0x2290/4]) && (M2C_FIELD(voice_b, u8* , 0x74) != 0)) {
                    snd_stop_voice(voice_slot_b);
                }
            }
            ((Hero *)g_hero_state)->i[0x2438/4] = -1;
            snd_update_slot_object(4, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0xD);
        }
        glide_speed = 0.050000004f;
        if (((Hero *)g_hero_state)->i[0x1338/4] == 3) {
            glide_speed = 0.083333336f;
        }
        glide_sink_ratio = 0.72f;
        sink_ratio_override = ((Hero *)g_hero_state)->f[0x24C8/4];
        if (((Hero *)g_hero_state)->b[0x24EF] != 0) {
            glide_speed = 0.12833333f;
            glide_sink_ratio = 0.98640007f;
        }
        if (sink_ratio_override != 0.0f) {
            glide_sink_ratio = sink_ratio_override;
        }
        velocity_glide = ((void*)g_hero_state) + 0xF0;
        glide_vertical_speed = cam_get_view_space_height((s32) velocity_glide);
        hero_resolve_stick_direction(glide_speed, 0);
        hero_steer_heading(0, 0.025f, 0.3f, 0.20943955f);
        hero_approach_speed(0.004166667f, 0.0019444445f);
        hero_compute_push_direction(99999.0f);
        hero_apply_mode_pose_offsets();
        cam_project_vector_onto_view_plane((s32) velocity_glide, (s32) velocity_glide);
        math_spring_float_to_goal((s32) &glide_vertical_speed, (s32) (((void*)g_hero_state) + 0xA98), -glide_speed * glide_sink_ratio, 0.025f, 0.3f, 0.28333336f);
        hero_apply_mode_transform((s32) velocity_glide, (s32) velocity_glide, -glide_vertical_speed);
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
        takeoff_frame = ((Hero *)g_hero_state)->h[0x4AC/2];
        air_frames = ((Hero *)g_hero_state)->i[0x1B8/4];
        if (air_frames == takeoff_frame) {
            qcopy(&((Hero *)g_hero_state)->q[0x460/16], &((Hero *)g_hero_state)->q[0x80/16]);
        }
        if ((((Hero *)g_hero_state)->b[0x49C] != 0) || ((air_frames < takeoff_frame) && (air_state = ((Hero *)g_hero_state)->u[0x2294/4], (air_state != 0xB)) && (air_state != 0x10) && (air_state != 0xC) && (air_state != 0x11) && (air_state != 0x1B) && (air_state != 0x89) && (air_state != 0x48))) {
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
                frames_state_9 = ((Hero *)g_hero_state)->i[0x1B8/4];
                if (frames_state_9 < (((Hero *)g_hero_state)->h[0x4AC/2] + 4)) {
                    cam_offset_point_by_side_direction((s32) (((void*)g_hero_state) + 0xF0), (s32) (((void*)g_hero_state) + 0xF0), (f32) frames_state_9 * 0.0044444446f);
                }
            }
            if (((Hero *)g_hero_state)->u[0x2294/4] == 0xA) {
                frames_state_a = ((Hero *)g_hero_state)->i[0x1B8/4];
                if (frames_state_a < 0x22) {
                    cam_offset_point_by_side_direction((s32) (((void*)g_hero_state) + 0xF0), (s32) (((void*)g_hero_state) + 0xF0), (f32) frames_state_a * 0.014722222f);
                }
            }
            if ((((Hero *)g_hero_state)->i[0x1B8/4] < 0xA) && (((Hero *)g_hero_state)->f[0x24B8/4] > 0.2f)) {
                qcopy(vec0, &((Hero *)g_hero_state)->q[0x80/16]);
                cam_offset_point_in_view_space((s32)((TI128*)vec0), (s32)((TI128*)vec0), 0.5f);
                cam_offset_point_by_side_direction((s32) ((TI128*)vec10), (s32)((TI128*)vec0), 0.95f);
                if (CollLine((s32)((TI128*)vec0), (s32) ((TI128*)vec10), 4, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0) != 0) {
                    ((Hero *)g_hero_state)->h[0x524/2] = 1;
                }
            }
        } else {
            HeroUpdateHopVelocity();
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
        position_z = ((Hero *)g_hero_state)->f[0x88/4];
        if (position_z < ((Hero *)g_hero_state)->f[0x490/4]) {
            ((Hero *)g_hero_state)->f[0x490/4] = position_z;
        }
        if ((((Hero *)g_hero_state)->h[0x4AC/2] < ((Hero *)g_hero_state)->i[0x1B8/4]) && (cam_get_view_space_height((s32) (((void*)g_hero_state) + 0xF0)) < 0.001f) && ((((Hero *)g_hero_state)->b[0x49D] == 0) || (((Hero *)g_hero_state)->i[0x1B8/4] > ((Hero *)g_hero_state)->i[0x434/4])) && ((((Hero *)g_hero_state)->u[0x2294/4] != 0xE) || (((Hero *)g_hero_state)->i[0x1B8/4] >= 0x12))) {
            override_value = ((Hero *)g_hero_state)->f[0x458/4];
            ((Hero *)g_hero_state)->b[0x49E] = 1U;
            if (override_value != 0.0f) {
                ((Hero *)g_hero_state)->f[0x520/4] = override_value;
            }
        }
        if (((Hero *)g_hero_state)->b[0x22B4] == 0) {
            hero_apply_mode_pose_offsets();
        }
        if (((Hero *)g_hero_state)->b[0x22B4] == 1) {
            UpdateHeroMotionResponseParameters();
        }
        history_state = ((Hero *)g_hero_state)->u[0x2294/4];
        if ((history_state == 0x10) || (history_state == 0xD)) {
            moby_update_transform_history_followers((s32) (((void*)g_hero_state) + 0x18E0), (((Hero *)g_hero_state)->i[0x1B8/4] < 0xD) ? 0 : 2);
        }
        if (((Hero *)g_hero_state)->u[0x2294/4] == 0x81) {
            moby_update_transform_history_followers((s32) (((void*)g_hero_state) + 0x18E0), (((Hero *)g_hero_state)->i[0x1B8/4] < 0xE) ? 0 : 2);
        }
        if (((Hero *)g_hero_state)->u[0x2294/4] == 0x10) {
            if (((Hero *)g_hero_state)->i[0x1B8/4] >= 9) {
                if (((Hero *)g_hero_state)->f[0xC38/4] < 28.0f) {
                    hero_build_relative_point((s32)((TI128*)vec0), 1, 0.8f, 0.0f, 0.3f);
                    slam_hit_count = coll_process_hit(0.9f, (s32)((TI128*)vec0), 0, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0);
                    if (slam_hit_count != 0) {
                        FastVecScale((s32) ((TI128*)vec10), (s32) (((void*)g_hero_state) + 0x110), 7.0f);
                        for (slam_hit_index = 0; slam_hit_index < slam_hit_count; slam_hit_index++) {
                            if (moby_is_in_special_class_range(((s32 *)g_nearby_l03_moby_list)[slam_hit_index]) != 0) {
                                part_queue_impact_effect(((s32 *)g_nearby_l03_moby_list)[slam_hit_index], (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0x10000, (s32) (((void*)g_hero_state) + 0x80), (s32) ((TI128*)vec10), 1.0f);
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
        velocity_slide = ((void*)g_hero_state) + 0xF0;
        cam_set_view_space_vector_length((s32) velocity_slide, (s32) velocity_slide, slide_speed);
        hero_apply_mode_transform((s32) velocity_slide, (s32) velocity_slide, 0.004f);
        break;
    case 0x8C:                                      /* switch 1 */
        qzero(g_drive_velocity_view);
        ((Hero *)g_hero_state)->f[0xF8/4] = -0.38333336f;
        break;
    case 0x62:                                      /* switch 1 */
        FastVecSub((s32)((TI128*)vec0), (s32)(g_hero_state + 0x18A0), (s32)(g_hero_state + 0x80));
        ((Hero *)g_hero_state)->f[0x1A0/4] = mat_fast_helper_a(vec0[0], vec0[1]);
        goal_distance = vec_length_xy((s32)((TI128*)vec0));
        if (goal_distance > 0.2f) {
            hero = (Hero *)g_hero_state;
            hero->f[0x24B8/4] = 1.0f;
            ((Hero *)g_hero_state)->f[0x1A0/4] = mat_fast_helper_a(vec0[0], vec0[1]);
            ((Hero *)g_hero_state)->f[0x1B0/4] = goal_distance;
            if (goal_distance < g_hero_l03_speed_params[0][2]) {
                ((Hero *)g_hero_state)->f[0x1B0/4] = g_hero_l03_speed_params[0][1] * 0.016666668f;
            } else {
                ((Hero *)g_hero_state)->f[0x1B0/4] = g_hero_l03_speed_params[1][1] * 0.016666668f;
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
            DeflectHeroOffSteepSurface(1);
        }
        if (((Hero *)g_hero_state)->h[0x34E/2] != 0) {
            hero_apply_mode_transform((s32) ((void*)g_hero_state) + 0xF0, (s32) ((void*)g_hero_state) + 0x110, 0.0069444445f);
            hero_cancel_velocity_into_wall();
            break;
        }
        hero_apply_mode_transform((s32) ((void*)g_hero_state) + 0xF0, (s32) ((void*)g_hero_state) + 0xF0, 0.015000001f);
        break;
    case 0x63:                                      /* switch 1 */
        FastVecSub((s32)((TI128*)vec0), (s32)(g_hero_state + 0x18A0), (s32)(g_hero_state + 0x80));
        if (FastVecDot((s32)((TI128*)vec0), (s32)(g_hero_state + 0x160)) < 0.0f) {
            vec_clear_128((s32)(g_hero_state + 0x160));
        }
        vec_clear_128((s32)(g_hero_state + 0xF0));
        hero_shrink_vector_by_amount(0.0075000003f);
        DeflectHeroOffSteepSurface(0);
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
    case 0x79:                                      /* switch 1 */
        part_emit_hero_radial_particles();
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
        DeflectHeroOffSteepSurface(0);
        if (((Hero *)g_hero_state)->h[0x34E/2] != 0) {
            hero_apply_mode_transform((s32) ((void*)(g_hero_state + 0xF0)), (s32) ((void*)g_hero_state) + 0x130, 0.0069444445f);
            hero_cancel_velocity_into_wall();
            break;
        }
        hero_apply_mode_transform((s32) ((void*)(g_hero_state + 0xF0)), (s32) ((void*)(g_hero_state + 0xF0)), 0.015000001f);
        break;
    case 0x4D:                                      /* switch 1 */
        ((Hero *)g_hero_state)->f[0x1B0/4] = 0.0f;
        attack_params_4d = (s32) &g_hero_state_params[((Hero *)g_hero_state)->h[0xBFC/2]];
        attack_kind_4d = M2C_FIELD(attack_params_4d, s32* , 4);
        switch (attack_kind_4d) {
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
            attack_frame_4d = ((Hero *)g_hero_state)->f[0xC38/4];
            if ((f32) M2C_FIELD(attack_params_4d, s32* , 0x1C) <= attack_frame_4d) {
                if (attack_frame_4d <= (f32) M2C_FIELD(attack_params_4d, s32* , 0x20)) {
                    joint_index = ((M2C_FIELD(attack_params_4d, s32* , 4) ^ 1) == 0) ? 0 : 2;
                    moby_transform_joint_to_world((s32) ((Hero *)g_hero_state)->ptr[0x2290/4], joint_index, (s32) ((TI128*)vec10));
                    moby_transform_joint_to_world((s32) ((Hero *)g_hero_state)->ptr[0x2290/4], joint_index | 1, (s32) ((TI128*)vec20));
                    FastVecAdd((s32)((TI128*)vec0), (s32) ((TI128*)vec10), (s32) ((TI128*)vec20));
                    FastVecScale((s32)((TI128*)vec0), (s32)((TI128*)vec0), 0.5f);
                    coll_sweep_from_object((s32) ((Hero *)g_hero_state)->ptr[0x2290/4], (s32)((TI128*)vec0), 0x10000, 0.25f, 1.0f, 1.0f, 0, 1, 0);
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
        hero_approach_velocity(0.0069444445f);
        launch_accel = 0.005f;
        launch_velocity = ((void*)g_hero_state) + 0x130;
        hero_apply_mode_transform((s32)(g_hero_state + 0xF0), (s32) launch_velocity, launch_accel);
        break;
    case 0x41:                                      /* switch 1 */
        hero_resolve_stick_direction(0.050000004f, 0);
        if (((Hero *)g_hero_state)->h[0x1E0/2] == 0) {
            HeroUpdateHopVelocity();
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
        turn_max_rate = 0.16580631f;
        turn_accel = 0.033f;
        if (((Hero *)g_hero_state)->b[0x40F] != 0) {
            turn_max_rate = 0.19489513f;
            turn_accel = 0.037f;
        }
        hero_steer_heading(0, turn_accel, 0.15f, turn_max_rate);
        hero_approach_speed(0.005f, 0.0055555557f);
        if (((Hero *)g_hero_state)->f[0x174/4] < 0.011666667f) {
            ((Hero *)g_hero_state)->b[0x40C] = 1U;
            if ((math_fabs(((Hero *)g_hero_state)->f[0x1A8/4]) > 1.7453294f) && (((Hero *)g_hero_state)->f[0x24B8/4] > 0.8f)) {
                ((Hero *)g_hero_state)->b[0x40F] = 1U;
            }
        }
        prior_stick_angle = ReadPadFloatHistory(0);
        if ((FastDiffRots(prior_stick_angle, ReadPadFloatHistory(2)) > 2.617994f) && (math_fabs(((Hero *)g_hero_state)->f[0x1A8/4]) > 1.2217306f) && (((Hero *)g_hero_state)->f[0x24B8/4] > 0.8f)) {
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
                air_skid_cap = 0.050000004f - (math_fabs(((Hero *)g_hero_state)->f[0x1A8/4]) * 0.02122066f);
                if (air_skid_cap < 0.0f) {
                    air_skid_cap = 0.0f;
                }
                if (air_skid_cap < ((Hero *)g_hero_state)->f[0x1B0/4]) {
                    ((Hero *)g_hero_state)->f[0x1B0/4] = air_skid_cap;
                }
            }
        }
        if (((Hero *)g_hero_state)->b[0x40C] != 0) {
            hero_compute_push_direction(((Hero *)g_hero_state)->f[0x1A0/4]);
        } else {
            hero_compute_push_direction(99999.0f);
        }
        DeflectHeroOffSteepSurface(1);
        if (((Hero *)g_hero_state)->h[0x34E/2] != 0) {
            hero_apply_mode_transform((s32) ((void*)g_hero_state) + 0xF0, (s32) ((void*)g_hero_state) + 0x130, 0.0069444445f);
            hero_cancel_velocity_into_wall();
        } else {
            hero_apply_mode_transform((s32) ((void*)g_hero_state) + 0xF0, (s32) ((void*)g_hero_state) + 0xF0, 0.015000001f);
        }
        break;
    case 0x42:                                      /* switch 1 */
        damped_speed = vec_length_xy((s32)(g_hero_state + 0xF0));
        if (*(s16 *)(g_hero_state + 0x34E) != 0) {
            damped_speed = damped_speed * 0.99f;
        } else {
            damped_speed = damped_speed * 0.92f;
        }
        func_L00_002EE4D8((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), damped_speed);
        hero_base = ((void*)(g_hero_state + 0xF0)) - 0xF0;
        M2C_FIELD(hero_base, s32* , 0xF8) = 0;
        if (M2C_FIELD(hero_base, s16* , 0x34E) != 0) {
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
        FastVecSub((s32) ((TI128*)vec60), (s32)(g_hero_state + 0x560), (s32)(g_hero_state + 0x550));
        vec_clear_128((s32) (((void*)g_hero_state) + 0xF0));
        if (((Hero *)g_hero_state)->u[0x2294/4] == 0x49) {
            FastVecCross((s32) &vec40[0], (s32) (((void*)g_hero_state) + 0x2C0), (s32) ((TI128*)vec60));
        } else {
            FastVecCross((s32) &vec40[0], (s32) ((TI128*)vec60), (s32) (((void*)g_hero_state) + 0x2C0));
        }
        vec_scale_to_length((s32) &vec40[0], (s32) &vec40[0], 0.2f);
        FastVecAdd((s32) &vec50[0], (s32)(g_hero_state + 0x80), (s32) &vec40[0]);
        if ((hero_find_ledge_grab((s32)(g_hero_state + 0x80), (s32)(g_hero_state + 0x90), 0) != 0) && (hero_find_ledge_grab((s32) &vec50[0], (s32)(g_hero_state + 0x90), (s32)((TI128*)vec0)) != 0)) {
            FastVecSub((s32)(g_hero_state + 0xF0), (s32)((TI128*)vec0), (s32)(g_hero_state + 0x80));
            vec_scale_to_length((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), g_hero_scale_table[FloatToInt(((Hero *)g_hero_state)->f[0xC38/4])] * 0.5f);
            break;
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
    if (entry_anim_id != M2C_FIELD(hero_moby, u8* , 0x43)) {
        ((Hero *)g_hero_state)->i[0x1C4/4] = 0;
    }
}

