#include "names.h"
/* func_L09_002BC490 (Dobbo): the hero's per-frame state handler, a 147-way switch on the
   state at 0x2294 over 45 bodies (23620 bytes, level 9 only).  One function: one prologue
   (frame 0x190), one return.

   The same engine routine as Yeedil's func_L20_002CD928 and Grelbin's func_L19_002BCA50, with
   fewer states: this jump table (jtbl_002A3890) lacks Grelbin's 0x7C, 0x86 and 0x8D-0x94 and
   has Yeedil's 0x65 and 0x78 instead.  State 0x79 falls into 0x78 here.  Like Grelbin's body
   it has none of Yeedil's b[0x1492] gates except in state 0x2F and the 0x7-0x12 group's first
   test, and no call on b[0x22B4] == 1.

   Stack: the hero-to-camera case works in v20/v40/m80 (v20 cleared, v40 its result, m80 the
   matrix), and the vector the other levels keep at 0xB0 is v30 here (retail shares the slot).
   v70 is declared only to put m80 at 0x80.

   The unit's flags (config/cflags.txt) are those of the Yeedil unit, each needed by retail's
   code here too:
   -ffast-math      max.s;
   -g               the line labels that put retail's nop pairs before the div.s;
   -frac2-zero-ti-por           the por+sq clears of 0($sp);
   -frac2-keep-block-order and  no Cygnus block counting before cse;
   -frac2-no-null-pointer-checks
   (the quadword clears' zero in $a0 is the compiler's one-GPR TImode reload);
   -frac2-hazard-labels         branch targets on the mtc1 hazard nops.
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
extern u8 g_hero_state_flags[];
extern u8 g_sound_state[];
extern char g_hero_state[];
extern char g_drive_velocity_view[];
extern char g_progress_statistics[];
extern u8 g_hero_state_machine_word[];
extern u32 g_frame_counter MACRO_ADDR;
extern s32 g_current_map_index MACRO_ADDR;
extern u8 g_status_flag_b[0x40] MACRO_ADDR;
extern u8 g_hero_override_flag MACRO_ADDR;
extern f32 g_hero_l09_speed_thresholds[][4] MACRO_ADDR;
extern s32 g_hero_l09_lock_flag_a MACRO_ADDR;
extern u8 g_hero_l09_state_machine_table[];
extern s32 g_frame_l09_counter MACRO_ADDR;
extern s32 g_ripple_surface_handle MACRO_ADDR;
extern s32 g_ripple_surface_param MACRO_ADDR;
extern u8 g_hero_l09_aux_state[];
extern u8 g_hero_camera_state[];
extern u8 g_hero_l09_view_height[];
extern u8 g_impact_l09_moby_table[];
extern u8 g_hero_l09_state_block[];
extern Rec2C g_hero_state_def_table[];
extern u8 g_hero_l09_blend_table[];
extern s32 CollLine(s32, s32, s32, s32, s32);
extern s32 coll_process_hit(f32, s32, s32, s32, s32);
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
extern void moby_transform_joint_to_world(s32, s32, s32);
extern s32 math_random_int_below(s32);
extern s32 math_random_int_range(s32, s32);
extern f32 math_random_float_range(f32, f32);
extern s32 math_solve_quadratic(s32, s32, f32, f32, f32);
extern void make_hit_descriptor(s32, s32, s32, f32, s32);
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
extern void *part_spawn_bubble(s32, s32, f32, f32);
extern void snd_stop_voice(s32);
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
extern void hero_approach_velocity(f32);
extern void ApplyHeroGravityAndJumpMotion(void);
extern void UpdateHeroVelocityForStateWithYawSpring(void);
extern void hero_l00_select_aim_target(f32, f32, f32);
extern void hero_apply_mode_pose_offsets(void);
extern void UpdateHeroLeanAndSwayParameters(void);
extern void hero_shrink_vector_by_amount(f32);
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
extern void UpdateHeroAimTarget(f32, f32, f32);
extern s32 hero_get_weapon_anim_id(s32);
extern void ClipHeroVelocityAgainstWall(s32);
/* Runs every frame for the player and handles whatever the current action is (walking, jumping, swinging, gliding and so on). */
void hero_l09_update_state_machine(void) {
    f32 approach_scale;
    s32 frames_per_step;
    s32 *cnt32;
    Hero *hero;
    f32 v0[4] __attribute__((aligned(16)));
    f32 v10[4] __attribute__((aligned(16)));
    f32 v20[4] __attribute__((aligned(16)));
    f32 v30[4] __attribute__((aligned(16)));
    f32 v40[4] __attribute__((aligned(16)));
    f32 v50[4] __attribute__((aligned(16)));
    f32 v60[4] __attribute__((aligned(16)));
    f32 v70[4] __attribute__((aligned(16)));
    f32 to_yaw_frame[16] __attribute__((aligned(16)));
    f32 rope_vector[4] __attribute__((aligned(16)));
    f32 hand_offset[4] __attribute__((aligned(16)));
    f32 pitch_accel;
    f32 k03;
    s32 next_anim;
    s32 blend_frames;
    f32 run_accel;
    void *impulse;
    void* watched_moby;
    void* fly_velocity;
    f32 scalar1;
    void* ptr3;
    s32 value1;
    void* ptr4;
    s32 value2;
    s32 value3;
    void* ptr5;
    s32 value4;
    void* ptr6;
    s32 strike_start_frame;
    s32 trail_change_frame;
    s32 launch_end_frame;
    s32 trail_mode;
    f32 min_pressure;
    s32 cross_frames;

    f32 drift_speed;
    f32 sink_drift_speed;
    f32 frame_slot4;
    f32 frame_slot5;
    f32 eased_speed;
    f32 eased_horizontal_speed;
    f32 rise_speed;
    s32 frame_slot9;
    f32 frame_slot10;
    s32 frame_slot11;
    f32 frame_slot12;
    f32 frame_slot13;
    f32 glide_vertical_speed;
    s32 prev_substate;
    s32 prev_anim_id;
    s32 frame_slot17;
    f32 anim_speed;
    f32 side_yaw;
    f32 hand_offset_y;
    f32 horizontal_speed_now;
    f32 swing_heading_y;
    f32 jump_target_distance;
    f32 center_offset_y;
    f32 scalar9;
    f32 right_offset_y;
    f32 scalar11;
    f32 left_offset_y;
    f32 half_lean;
    f32 scalar14;
    f32 scalar15;
    f32 scalar16;
    f32 scalar17;
    f32 scalar18;
    f32 scalar19;
    f32 scalar20;
    f32 scalar21;
    f32 raised_floor_z;
    f32 limb_roll;
    f32 move_distance;
    f32 pulsed_velocity_y;
    f32 target_distance;
    f32 side_offset_y;
    f32 frames_to_arrive;
    f32 scalar29;
    f32 pump_push_y;
    f32 swing_speed;
    f32 max_swing_speed;
    f32 scalar33;
    f32 scalar34;
    f32 vertical_speed;
    f32 position_z;
    f32 scalar37;
    f32 scalar38;
    f32 scalar39;
    f32 scalar40;
    f32 scalar41;
    f32 sink_ratio_override;
    f32 scalar43;
    f32 ground_z;
    f32 body_z;
    f32 pending_value;
    f32 scalar47;
    f32 swim_anim_time;
    f32 limb_pitch;
    f32 ground_anim_time;
    f32 scalar51;
    f32 ground_clearance;
    f32 attack_anim_time;
    f32 attack_angle_abs;
    f32 boosted_speed;
    f32 prev_pitch;
    f32 scalar57;
    f32 scalar58;
    f32 scalar59;
    f32 scalar60;
    f32 scalar61;
    f32 scalar62;
    f32 saved_speed;
    f32 scalar64;
    f32 scalar65;
    f32 scalar66;
    f32 pulsed_speed;
    f32 drag_length;
    f32 old_rope_length;
    f32 rope_length_change;
    f32 half_swing_frames;
    f32 scalar72;
    f32 reach_error;
    f32 latest_stick_angle;
    f32 neg_pitch;
    f32 target_roll;
    f32 scalar77;
    f32 pitch_delta;
    f32 sweep_yaw;
    f32 scalar80;
    f32 prev_vertical_velocity;
    f32 lean_angle;
    f32 turn_error;
    f32 sharp_turn_error;
    f32 scalar85;
    f32 scalar86;
    f32 hover_clearance;
    f32 floor_z;
    f32 scalar89;
    f32 scalar90;
    f32 hover_damping;
    f32 landing_speed;
    f32 coast_decel;
    f32 scalar94;
    f32 scalar95;
    f32 scalar96;
    f32 min_speed_scale;
    f32 aim_turn_amount;
    f32 attack_reach;
    f32 attack_angle_delta;
    f32 scalar101;
    f32 scalar102;
    f32 scalar103;
    f32 scalar104;
    f32 brake_scale;
    f32 scalar106;
    f32 scalar107;
    f32 attack_target_distance;
    f32 scalar109;
    f32 lunge_scale;
    f32 scalar111;
    f32 scalar112;
    f32 target_tilt;
    f32 drift_accel;
    f32 scalar115;
    f32 scalar116;
    f32 scalar117;
    f32 target_pitch;
    f32 cross_pitch;
    f32 square_pitch;
    f32 swim_speed;
    f32 scalar122;
    f32 scalar123;
    f32 scalar124;
    f32 scalar125;
    f32 frames_to_stop;
    f32 skid_scale;
    f32 turn_slow_scale;
    f32 scalar129;
    f32 scalar130;
    f32 brake_rate;
    f32 scalar132;
    f32 scalar133;
    f32 scalar134;
    f32 coast_speed;
    f32 target_yaw;
    f32 swing_target_yaw;
    f32 pump_push;
    f32 max_fall_speed;
    f32 aim_angle_delta;
    f32 accel_scale;
    f32 run_decel;
    f32 scalar143;
    f32 launch_rise_speed;
    f32 scalar145;
    f32 reach_margin;
    f32 turn_rate;
    f32 scalar148;
    f32 scalar149;
    f32 scalar150;
    f32 max_lunge_scale;
    f32 glide_speed;
    f32 sink_ratio;
    f32 speed_scale;
    f32 skid_speed_cap;
    f32 lean;
    f32 scalar157;
    f32 scalar158;
    s16 takeoff_frame;
    s32 value6;
    s16 swing_anim_phase;
    s32 dive_hold_frames;
    s32 square_frames;
    s32 value10;
    s32 turn_anim;
    s32 value12;
    s32 spray_count;
    s32 puff_count;
    s32 trail_particle_count;
    s32 value16;
    s32 jump_target_moby;
    s32 attack_target_moby;
    s32 value19;
    s32 airborne_frames;
    s32 splash_voice;
    s32 value22;
    s32 loop_voice;
    s32 other_voice;
    s32 value25;
    s32 value26;
    s32 value27;
    s32 value28;
    s32 bump_hit_count;
    s32 value30;
    s32 value31;
    s32 value32;
    s32 value33;
    s32 swipe_hit_count;
    s32 splash_frames;
    s32 frame_now;
    s32 sink_frames;
    s32 reach_substate;
    s32 jump_frames;
    s32 attack_kind;
    s32 lunge_kind;
    s32 swing_frames;
    s32 value43;
    s32 hit_frames;
    s32 value45;
    s32 hop_frames;
    s32 flip_frames;
    s32 value48;
    s32 value49;
    s32 value50;
    s32 surface_frames;
    s32 substate_now;
    s32 value53;
    s32 value54;
    s32 kick_up_dust;
    s32 thrusting;
    s32 velocity_addr;
    s32 bubble_delay_min;
    s32 value59;
    s32 keep_heading;
    s32 may_auto_aim;
    s32 bubble_delay_max;
    s32 value63;
    s32 bump_hit_index;
    s32 swipe_hit_index;
    s32 nozzle;
    s32 long_jump;
    s32 wide_turn;
    s32 below_anchor;
    s32 value70;
    s32 bubble_delay;
    s32 swinging_forward;
    s32 value73;
    s32 value74;
    s32 value75;
    s32 table_offset;
    s32 value77;
    s32 value78;
    s32 attack_may_aim;
    s32 table_base;
    s32* ptr7;
    s32* ptr8;
    u16 value81;
    u16 long_dive_count;
    u16 value83;
    u32 value84;
    u32 state_on_entry;
    u32 swim_state;
    u32 value87;
    u32 value88;
    u32 value89;
    u32 value90;
    u32 value91;
    u32 air_state;
    u32 air_state_now;
    u32 idle_state;
    u32 value95;
    u8 value96;
    u8 anim_id;
    u8 value98;
    u8 value99;
    void* pump_velocity;
    void* ptr10;
    void* slow_velocity;
    void* ptr12;
    void* thrust_velocity;
    void* loop_voice_slot;
    void* other_voice_slot;
    void* anim_moby;
    void* splash_voice_slot;
    void* ptr18;
    void* carrier_moby;
    void* ptr20;
    void* hero_moby;
    void* hero7C;
    f32 target_tilt_pitch;
    f32 pulse_step;
    f32 min_swing_speed;
    void* bubble_hero;
    void* limit_pvars;
    void* launch_velocity;
    void* aim_vector;
    void* weapon_trail;
    void* ptr26;
    void* glide_velocity;
    void* landing_velocity;
    void* puff_velocity;
    void* swing_velocity;
    void* limited_velocity;
    void* fall_velocity;
    void* attacker_position;
    void* hit_origin;
    void* ptr35;
    void* ptr36;
    void* hero_base;
    void* swing_position;
    void* attack_def;
    void* weapon_moby;
    void* ptr41;
    void* pack_moby;
    void* rope_velocity;
    void* rope_position;
    void* back_anim_moby;
    void* target_moby;
    void* swing_pvars;
    void* limit_moby;
    void* forward_anim_moby;
    void* landed_moby;
    void* swing_moby;
    void* ptr52;
    void* ptr53;
    void* ptr54;
    void* ptr55;
    void* ptr56;
    void* ptr57;
    void* ptr58;
    void* coast_velocity;
    void* air_velocity;
    void* facing_moby;

    prev_substate = ((Hero *)g_hero_state)->i[0x2298/4];
    hero_moby = ((Hero *)g_hero_state)->ptr[0x2290/4];
    prev_anim_id = (s32) M2C_FIELD(hero_moby, u8* , 0x43);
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
        hero_build_move_impulse(0.5f, 0.033333335f);
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        hero_resolve_stick_direction(1.0f, 0);
        state_on_entry = ((Hero *)g_hero_state)->u[0x2294/4];
        if ((state_on_entry == 1) || (state_on_entry == 0x1D)) {
            if (((Hero *)g_hero_state)->b[0x22B5] != 0) {
                (*(TI128*)v0) = 0;
                v0[0] = 1.0f;
                matrix_mul_vec3((s32) (((void*)g_hero_state) + 0x190), (s32)((TI128*)v0), (s32)&g_hero_camera_state[0x218]);
                ((Hero *)g_hero_state)->f[0x1A0/4] = ((Hero *)g_hero_camera_state)->f[0];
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
                    anim_speed = math_fabs(((Hero *)g_hero_state)->f[0x1A4/4]) * 18.093401f;
                    ((Hero *)g_hero_state)->f[0xC20/4] = anim_speed;
                    if (anim_speed < 0.55f) {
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
            idle_state = ((Hero *)g_hero_state)->u[0x2294/4];
            ((Hero *)g_hero_state)->f[0x1B0/4] = 0.0f;
            if (idle_state == 3) {
                brake_scale = ((Hero *)g_hero_state)->f[0x17C/4] + 1.0f;
                if (brake_scale > 1.0f) {
                    brake_scale = 1.0f;
                }
                anim_moby = ((Hero *)g_hero_state)->ptr[0x2290/4];
                brake_rate = brake_scale * 0.0075000003f;
                ((Hero *)g_hero_state)->f[0x24AC/4] = brake_rate;
                if (M2C_FIELD(anim_moby, u8* , 0x42) == M2C_FIELD(anim_moby, u8* , 0x43)) {
                    frames_to_stop = ((Hero *)g_hero_state)->f[0x174/4] / brake_rate;
                    if ((frames_to_stop > 5.0f) && ((f32) M2C_FIELD(anim_moby, u8* , 0x41) < 5.5f)) {
                        AdjustHeroAnimationSpeedForTargetFrame(13.0f, frames_to_stop, 0.5f, -1.0f);
                        if (((Hero *)g_hero_state)->f[0xC20/4] > 1.1f) {
                            ((Hero *)g_hero_state)->f[0xC20/4] = 1.1f;
                        }
                    } else if ((f32) M2C_FIELD(((Hero *)g_hero_state)->ptr[0x2290/4], u8* , 0x41) > 6.5f) {
                        ((Hero *)g_hero_state)->f[0xC20/4] = 1.0f;
                    }
                }
            } else if (idle_state == 4) {
                brake_rate = 0.0075000003f;
            } else {
                brake_rate = 0.004916667f;
            }
            hero_approach_speed(0.0f, brake_rate);
            vec_clear_128((s32)(g_hero_state + 0xF0));
            hero_shrink_vector_by_amount(brake_rate);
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
                ClipHeroVelocityAgainstWall(0);
                if (((Hero *)g_hero_state)->h[0x34E/2] == 0) {
                    hero_apply_mode_transform((s32) ((void*)g_hero_state) + 0xF0, (s32) ((void*)g_hero_state) + 0xF0, 0.015000001f);
                } else {
                    hero_apply_mode_transform((s32) ((void*)g_hero_state) + 0xF0, (s32) ((void*)g_hero_state) + 0x130, 0.0069444445f);
                    hero_cancel_velocity_into_wall();
                }
            }
        break;
    /* 0x32-0x34: probably swimming (bubbles, a water ripple, Cross and Square pressure drive the
       pitch). */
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
            splash_voice = ((Hero *)g_hero_state)->i[0x2440/4];
            if (splash_voice != -1) {
                splash_voice_slot = (splash_voice * 0x70) + (s32)g_sound_state;
                if (M2C_FIELD(splash_voice_slot, s32* , 0x88) == ((Hero *)g_hero_state)->ptr[0x2290/4]) {
                    if (M2C_FIELD(splash_voice_slot, u8* , 0x74) != 0) {
                        snd_stop_voice(splash_voice);
                    }
                }
            }
            ((Hero *)g_hero_state)->i[0x2440/4] = -1;
        }
        if (((Hero *)g_hero_state)->h[0xA4A/2] != 0) {
            FastDecTimer((s32) (((void*)g_hero_state) + 0xA4A));
            spray_count = (s32) ((u16) ((Hero *)g_hero_state)->h[0xA4A/2] << 0x10) >> 0x12;
            EmitHeroRandomizedMotionEffects((spray_count >= 9) ? 8 : spray_count, 0, 0);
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
                surface_frames = ((Hero *)g_hero_state)->i[0x1B8/4];
                if (surface_frames < 0xF) {
                    EmitHeroRandomizedMotionEffects(((s32) (0x14 - surface_frames) / 3) + 1, 1, 0);
                }
            }
        }
        substate_now = ((Hero *)g_hero_state)->i[0x2298/4];
        if (substate_now == 1) {
            if (((Hero *)g_hero_state)->i[0x1B8/4] == substate_now) {
                part_emit_hero_dust_and_debris(3, 0x10, 0);
                if (g_ripple_surface_handle != 0) {
                    RippleDisturb(g_ripple_surface_handle, g_ripple_surface_param, 0, ((Hero *)g_hero_state)->f[0x80/4], ((Hero *)g_hero_state)->f[0x84/4], 0.4f, -0.3f);
                }
                ((Hero *)g_hero_state)->h[0xA4A/2] = 0x46;
            }
            splash_frames = ((Hero *)g_hero_state)->i[0xA20/4] + 1;
            ((Hero *)g_hero_state)->i[0xA20/4] = splash_frames;
            if (splash_frames >= 0x29) {
                ((Hero *)g_hero_state)->i[0x2298/4] = 0;
            }
        }
        pitch_accel = 0.011635531f;
        pitch_accel += (((Hero *)g_pad_state)->f[0x12C/4] > ((Hero *)g_pad_state)->f[0x128/4] ? ((Hero *)g_pad_state)->f[0x12C/4] : ((Hero *)g_pad_state)->f[0x128/4]) * 0.008726647f;
        target_pitch = 0.0f;
        min_pressure = 0.2f;
        if ((((((Hero *)g_pad_state)->d[0x1A0/8] & 0xC0) == 0x80)) || (((Hero *)g_hero_state)->i[0x2298/4] == 1)) {
            square_pitch = ((Hero *)g_pad_state)->f[0x12C/4] * 1.5f;
            if (square_pitch > 1.0f) {
                square_pitch = 1.0f;
            }
            if (square_pitch < min_pressure) {
                square_pitch = min_pressure;
            }
            if (((Hero *)g_pad_state)->i[0x1DC/4] != 0x79) {
                square_frames = ((Hero *)g_hero_state)->uh[0xA42/2] + 1;
                ((Hero *)g_hero_state)->uh[0xA40/2] = 0U;
                square_pitch = ((f32) (s16) square_frames * 0.025f) + 0.5f;
                ((Hero *)g_hero_state)->uh[0xA42/2] = (u16) square_frames;
                if (square_pitch > 1.0f) {
                    square_pitch = 1.0f;
                }
            }
            if ((((Hero *)g_hero_state)->i[0x2298/4] == 1) && (square_pitch < 0.35f)) {
                square_pitch = 0.35f;
            }
            target_pitch = square_pitch * 1.361357f;
        } else if ((s32) ((Hero *)g_pad_state)->d[0x1A0/8] & 0x40) {
            cross_pitch = ((Hero *)g_pad_state)->f[0x128/4] * 1.5f;
            if (cross_pitch > 1.0f) {
                cross_pitch = 1.0f;
            }
            if (cross_pitch < min_pressure) {
                cross_pitch = min_pressure;
            }
            if (((Hero *)g_pad_state)->i[0x1DC/4] != 0x79) {
                cross_frames = ((Hero *)g_hero_state)->uh[0xA40/2] + 1;
                ((Hero *)g_hero_state)->uh[0xA42/2] = 0U;
                ((Hero *)g_hero_state)->h[0xA40/2] = cross_frames;
                cross_pitch = ((f32) (s16) cross_frames * 0.025f) + 0.5f;
                if (cross_pitch > 1.0f) {
                    cross_pitch = 1.0f;
                }
            }
            if ((f32) ((Hero *)g_hero_state)->i[0x24C0/4] < 1500.0f) {
                cross_pitch = 1.0f;
            }
            target_pitch = cross_pitch * -1.361357f;
        } else {
            ((Hero *)g_hero_state)->uh[0xA40/2] = 0U;
            ((Hero *)g_hero_state)->uh[0xA42/2] = 0U;
        }
        if ((s32) ((Hero *)g_pad_state)->d[0x1A0/8] & 0x40) {
            ((Hero *)g_hero_state)->uh[0xA4E/2] = (u16) (((Hero *)g_hero_state)->uh[0xA4E/2] + 1);
            if (((Hero *)g_pad_state)->f[0x128/4] > 0.75f) {
                dive_hold_frames = ((Hero *)g_hero_state)->uh[0xA4C/2] + 1;
                ((Hero *)g_hero_state)->h[0xA4C/2] = dive_hold_frames;
                if ((s16) dive_hold_frames >= 0x5B) {
                    long_dive_count = ((Hero *)g_progress_statistics)->uh[0x84/2];
                    if (long_dive_count <= 0xFFFEU) {
                        ((Hero *)g_progress_statistics)->uh[0x84/2] = (u16) (long_dive_count + 1);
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
            hero = (Hero *)g_hero_state;
            if ((g_frame_l09_counter - hero->i[0xA54/4]) < 0x46) {
                hero->i[0xA50/4]++;
            }
            hero->i[0xA54/4] = g_frame_l09_counter;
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
        prev_pitch = ((Hero *)g_hero_state)->f[0x94/4];
        math_approach_with_velocity((s32) (((void*)g_hero_state) + 0x94), target_pitch, (s32) (((void*)g_hero_state) + 0xA28), 0.015f, 0.2f, pitch_accel, 0);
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
        speed_scale = ((Hero *)g_hero_state)->f[0x24B8/4];
        if (((s32) ((Hero *)g_pad_state)->d[0x1A0/8] & 0xC0) || (((Hero *)g_hero_state)->i[0x2298/4] == 1)) {
            if (speed_scale < 1.0f) {
                speed_scale = 1.0f;
            }
        }
        if (((Hero *)g_hero_state)->f[0x24B8/4] > 0.15f) {
            min_speed_scale = 0.35f;
            if (((Hero *)g_hero_state)->u[0x2294/4] == 0x34) {
                min_speed_scale = 0.4f;
            }
            if (speed_scale < min_speed_scale) {
                speed_scale = min_speed_scale;
            }
        }
        if ((((Hero *)g_hero_state)->u[0x2294/4] != 0x34) || !((s32) ((Hero *)g_pad_state)->d[0x1A0/8] & 0xA)) {
            ((Hero *)g_hero_state)->f[0x1B0/4] = (f32) (((Hero *)g_hero_state)->f[0x1B0/4] * speed_scale);
        }
        if (math_fast_float_d((s32)(g_hero_state + 0xA30)) != 0) {
            bubble_hero = (void*)g_hero_state;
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
            ((Hero *)bubble_hero)->i[0xA30/4] = math_random_int_range(bubble_delay_min, bubble_delay_max);
        }
        if (((Hero *)g_hero_state)->u[0x2294/4] == 0x34) {
            if (FastDecTimer((s32) (((void*)g_hero_state) + 0xA38)) != 0) {
                pack_moby = ((Hero *)g_hero_state)->ptr[0x1310/4];
                if (pack_moby != 0) {
                    if (M2C_FIELD(pack_moby, s16* , 0xAA) == 0x261) {
                        for (nozzle = 0; nozzle < 4; nozzle++) {
                            moby_transform_joint_to_world((s32) pack_moby, nozzle % 2, (s32)((TI128*)v0));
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
        neg_pitch = FastAddRotations(-((Hero *)g_hero_state)->f[0x94/4], 0.0f);
        swim_state = ((Hero *)g_hero_state)->u[0x2294/4];
        if (swim_state == 0x34) {
            vec_build_spherical_offset((s32) (((void*)g_hero_state) + 0xF0), ((Hero *)g_hero_state)->f[0x1B4/4], ((Hero *)g_hero_state)->f[0x98/4], neg_pitch);
        } else if (swim_state == 0x32) {
            swim_speed = ((Hero *)g_hero_state)->f[0x1B4/4] * math_blend_table_entries_by_clock((s32)g_hero_l09_blend_table, 0x1E) * 5.0f;
            if ((((Hero *)g_hero_state)->i[0x22A0/4] == 0x34) && (((Hero *)g_hero_state)->i[0x1B8/4] < 0xF) && (swim_speed < 0.075f)) {
                swim_speed = 0.075f;
            }
            vec_build_spherical_offset((s32)(g_hero_state + 0xF0), swim_speed, ((Hero *)g_hero_state)->f[0x98/4], neg_pitch);
        } else if (swim_state == 0x33) {
            drift_speed = FastVecLength((s32) (((void*)g_hero_state) + 0x160));
            if (((Hero *)g_hero_state)->i[0x22A0/4] == 0x34) {
                ApproachValue((s32) &drift_speed, 0.0f, 0.0022222223f);
            } else {
                ApproachValue((s32) &drift_speed, 0.0f, 0.0011111111f);
            }
            vec_scale_to_length((s32)(g_hero_state + 0x160), (s32)(g_hero_state + 0x160), drift_speed);
            qcopy(&((Hero *)g_hero_state)->q[0xF0/16], &((Hero *)g_hero_state)->q[0x160/16]);
        }
        ClipHeroVelocityAgainstWall(0);
        target_roll = ((Hero *)g_hero_state)->f[0xA2C/4] * math_fast_sin_or_cos_a(neg_pitch) * -7.0f;
        math_approach_with_velocity((s32) (((void*)g_hero_state) + 0x90), target_roll, (s32) (((void*)g_hero_state) + 0xA24), 0.007f, 0.17f, 0.020362178f, 0);
        cam_set_limits_second(0.009f, 0.22f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        lean_angle = pitch_delta * 47.0f;
        ((Hero *)g_hero_l09_state_block)->f[0x114/4] = lean_angle;
        ((Hero *)g_hero_l09_state_block)->f[0x118/4] = (f32) (target_roll * 1.5f);
        ((Hero *)g_hero_l09_state_block)->f[0x110/4] = (f32) (target_roll * 1.4f);
        if (lean_angle > 0.8726647f) {
            ((Hero *)g_hero_l09_state_block)->f[0x114/4] = 0.8726647f;
        } else if (lean_angle < -0.8726647f) {
            ((Hero *)g_hero_l09_state_block)->f[0x114/4] = -0.8726647f;
        }
        limb_pitch = pitch_delta * 40.0f;
        limb_roll = target_roll * 1.1f;
        ((Hero *)g_hero_l09_state_block)->f[0x364/4] = 0.03f;
        ((Hero *)g_hero_l09_state_block)->f[0x368/4] = 0.22f;
        ((Hero *)g_hero_l09_state_block)->f[0x324/4] = limb_pitch;
        ((Hero *)g_hero_l09_state_block)->f[0x328/4] = limb_roll;
        ((Hero *)g_hero_l09_state_block)->f[0x414/4] = 0.03f;
        ((Hero *)g_hero_l09_state_block)->f[0x418/4] = 0.22f;
        ((Hero *)g_hero_l09_state_block)->f[0x3D4/4] = limb_pitch;
        ((Hero *)g_hero_l09_state_block)->f[0x3D8/4] = limb_roll;
        break;
    case 0x73:                                      /* switch 1 */
        puff_count = 0xA - ((s32) ((Hero *)g_hero_state)->i[0x1B8/4] / 3);
        puff_velocity = ((void*)g_hero_state) + 0xF0;
        EmitHeroRandomizedMotionEffects((puff_count >= 9) ? 8 : puff_count, 0, 0);
        ((Hero *)g_hero_state)->f[0xF8/4] = 0.0f;
        func_L00_002EE4D8((s32) puff_velocity, (s32) puff_velocity, vec_length_xy((s32) puff_velocity) * 0.92f);
        ClipHeroVelocityAgainstWall(0);
        break;
    case 0x72:                                      /* switch 1 */
        part_spawn_jittered_after_delay(0xF, 0x1E);
        ((Hero *)g_hero_state)->f[0xF8/4] = 0.0f;
        func_L00_002EE4D8((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), vec_length_xy((s32)(g_hero_state + 0xF0)) * 0.92f);
        ClipHeroVelocityAgainstWall(0);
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
            sink_frames = M2C_FIELD(hero_base, s32* , 0x1B8);
            if (sink_frames < 0x28) {
                frames_per_step = 5;
                bubble_delay = math_random_int_range(2, frames_per_step) + ((s32) M2C_FIELD(hero_base, s32* , 0x1B8) / frames_per_step);
                goto block_224;
            }
            if (sink_frames >= 0x47) {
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
            trail_particle_count = ((Hero *)g_hero_state)->h[0xA4A/2] >> 3;
            EmitHeroRandomizedMotionEffects((trail_particle_count >= 7) ? 6 : trail_particle_count, 0, 0);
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
            pulsed_speed = ((Hero *)g_hero_state)->f[0x1B4/4] * math_blend_table_entries_by_clock((s32)g_hero_l09_blend_table, 0x1E) * 5.5f;
            ((Hero *)g_hero_state)->f[0xF0/4] = (f32) (math_fast_sin_or_cos_a(((Hero *)g_hero_state)->f[0x98/4]) * pulsed_speed);
            pulsed_velocity_y = math_fast_sin_or_cos_b(((Hero *)g_hero_state)->f[0x98/4]) * pulsed_speed;
            ((Hero *)g_hero_state)->f[0xF8/4] = 0.0f;
            ((Hero *)g_hero_state)->f[0xF4/4] = pulsed_velocity_y;
        } else {
            ((Hero *)g_hero_state)->f[0x1B4/4] = 0.0f;
            vec_clear_128((s32)(g_hero_state + 0xF0));
        }
        if ((((Hero *)g_hero_state)->u[0x2294/4] == 0x35) && (((Hero *)g_hero_state)->i[0xC2C/4] == 0)) {
            ground_anim_time = ((Hero *)g_hero_state)->f[0xC38/4];
            if ((ground_anim_time > 0.0f) && (ground_anim_time < 10.0f)) {
                EmitHeroRandomizedMotionEffects(4, 1, 0);
            }
        }
        hero_shrink_vector_by_amount(0.0011666666f);
        ClipHeroVelocityAgainstWall(0);
        hero_update_height_offset();
        break;
    case 0x85:                                      /* switch 1 */
        carrier_moby = ((Hero *)g_hero_state)->ptr[0x1830/4];
        qcopy(&((Hero *)g_hero_state)->q[0x80/16], (u8 *)carrier_moby + 0x10);
        qcopy(&((Hero *)g_hero_state)->q[0x90/16], (u8 *)carrier_moby + 0xF0);
        break;
    case 0x2F:                                      /* switch 1 */
        next_anim = -1;
        blend_frames = 0;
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
            set_hero_animation(next_anim, 0, (f32) blend_frames);
        } else {
            landed_moby = ((Hero *)g_hero_state)->ptr[0x2290/4];
            if ((M2C_FIELD(landed_moby, u8* , 0x60) & 2) && (M2C_FIELD(landed_moby, u8* , 0x42) == 0x36)) {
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
        facing_moby = ((Hero *)g_hero_state)->ptr[0xB10/4];
        if (facing_moby != 0) {
            ((Hero *)g_hero_state)->f[0x1A0/4] = mat_fast_helper_a(M2C_FIELD(facing_moby, f32* , 0x10) - M2C_FIELD(hero_moby, f32* , 0x10), M2C_FIELD(facing_moby, f32* , 0x14) - M2C_FIELD(hero_moby, f32* , 0x14));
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
        watched_moby = ((Hero *)g_hero_state)->ptr[0xAA4/4];
        if (watched_moby != 0) {
            ((Hero *)g_hero_state)->f[0x1A0/4] = mat_fast_helper_a(M2C_FIELD(watched_moby, f32* , 0x10) - M2C_FIELD(hero_moby, f32* , 0x10), M2C_FIELD(watched_moby, f32* , 0x14) - M2C_FIELD(hero_moby, f32* , 0x14));
            hero_steer_heading(0, 0.02f, 0.15f, 0.10471977f);
        }
        break;
    case 0x24:                                      /* switch 1 */
        qcopy(v0, (u8 *)((Hero *)g_hero_state)->ptr[0xAA4/4] + 0x10);
        target_distance = fast_vec_dist((s32) (((void*)g_hero_state) + 0x80), (s32)((TI128*)v0));
        ((Hero *)g_hero_state)->f[0xAB0/4] = target_distance;
        ((Hero *)g_hero_state)->f[0xAAC/4] = 60.0f;
        if (((Hero *)g_hero_state)->f[0xAA0/4] > 0.0f) {
            ((Hero *)g_hero_state)->f[0xAAC/4] = (f32) (target_distance / ((Hero *)g_hero_state)->f[0x170/4]);
        }
        reach_substate = ((Hero *)g_hero_state)->i[0x2298/4];
        if (reach_substate == 0) {
            ApproachValue((s32) (((void*)g_hero_state) + 0xAA0), 0.45000002f, 0.022222223f);
            target_moby = ((Hero *)g_hero_state)->ptr[0xAA4/4];
            target_yaw = mat_fast_helper_a(M2C_FIELD(target_moby, f32* , 0x10) - M2C_FIELD(hero_moby, f32* , 0x10), M2C_FIELD(target_moby, f32* , 0x14) - M2C_FIELD(hero_moby, f32* , 0x14));
            if (((Hero *)g_hero_state)->i[0x3A0/4] != 0) {
                if (FastDiffRots(((Hero *)g_hero_state)->f[0x98/4], target_yaw) > 1.5707964f) {
                    target_yaw = FastAddRotations(target_yaw, 3.1415927f);
                }
            }
            ((Hero *)g_hero_state)->f[0x1A0/4] = target_yaw;
            hero_steer_heading(0, 0.03f, 0.15f, 0.12217307f);
        } else if (reach_substate == 1) {
            ApproachValue((s32) (((void*)g_hero_state) + 0xAA0), 0.0f, 0.011666667f);
        }
        if ((math_solve_quadratic((s32) &frame_slot4, (s32) &frame_slot5, -0.0058333334f, ((Hero *)g_hero_state)->f[0xAA0/4], 1.9f - ((Hero *)g_hero_state)->f[0xAB0/4]) > 0) && (frame_slot4 > 0.0f)) {
            ((Hero *)g_hero_state)->f[0xAAC/4] = frame_slot4;
            ((Hero *)g_hero_state)->i[0x2298/4] = 1;
        }
        ((Hero *)g_hero_state)->h[0x226/2] = 3;
        if (((Hero *)g_hero_state)->f[0xAAC/4] < 20.0f) {
            ((Hero *)g_hero_state)->i[0xAB4/4] = 1;
        }
        if (((Hero *)g_hero_state)->i[0xAB4/4] != 0) {
            StepAngleTowardTarget((s32) (((void*)g_hero_state) + 0x94), 0, 0.0f, 0.06399541f);
        } else {
            target_tilt_pitch = FastAddRotations(-mat_fast_helper_a(vec_distance_xy((s32) (((void*)g_hero_state) + 0x80), (s32)((TI128*)v0)), v0[2] - ((Hero *)g_hero_state)->f[0x88/4]), 1.5707965f);
            StepAngleTowardTarget((s32) (((void*)g_hero_state) + 0x94), 0, target_tilt_pitch, 0.10762865f);
        }
        v20[0] = math_fast_sin_or_cos_a(FastAddRotations(((Hero *)g_hero_state)->f[0x98/4], -1.5707965f)) * -0.57f;
        side_offset_y = math_fast_sin_or_cos_b(FastAddRotations(((Hero *)g_hero_state)->f[0x98/4], -1.5707965f)) * -0.57f;
        v20[2] = 0;
        v20[1] = side_offset_y;
        FastVecAdd((s32) ((TI128*)v20), (s32) ((TI128*)v20), (s32) (((void*)g_hero_state) + 0x80));
        FastVecSub((s32) ((TI128*)v10), (s32) (((Hero *)g_hero_state)->ptr[0xAA4/4] + 0x10), (s32) ((TI128*)v20));
        vec_scale_to_length((s32) (((void*)g_hero_state) + 0xF0), (s32) ((TI128*)v10), ((Hero *)g_hero_state)->f[0xAA0/4]);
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
        qcopy(v0, (u8 *)((Hero *)g_hero_state)->ptr[0xAA4/4] + 0x10);
        ((Hero *)g_hero_state)->f[0xAB0/4] = fast_vec_dist((s32)(g_hero_state + 0x80), (s32)((TI128*)v0));
        FastVecAdd((s32) ((TI128*)v10), (s32)(g_hero_state + 0x80), (s32)(g_hero_state + 0xF0));
        FastVecSub((s32) ((TI128*)v30), (s32) ((TI128*)v10), (s32)((TI128*)v0));
        vec_scale_to_length((s32) ((TI128*)v30), (s32) ((TI128*)v30), ((Hero *)g_hero_state)->f[0xABC/4]);
        FastVecAdd((s32) ((TI128*)v20), (s32)((TI128*)v0), (s32) ((TI128*)v30));
        FastVecSub((s32)(g_hero_state + 0xF0), (s32) ((TI128*)v20), (s32)(g_hero_state + 0x80));
        break;
    /* Probably swinging from an anchor moby (rope length, pendulum half-period). */
    case 0x2B:                                      /* switch 1 */
        if ((((Hero *)g_hero_state)->i[0xC28/4] & 2) && (M2C_FIELD(hero_moby, u8* , 0x43) == 0x34)) {
            set_hero_animation(0x35, 0xA, 12.0f);
            ((Hero *)g_hero_state)->f[0xC20/4] = 0.3f;
        }
        swing_moby = ((Hero *)g_hero_state)->ptr[0xAD4/4];
        prev_vertical_velocity = ((Hero *)g_hero_state)->f[0xF8/4];
        if (swing_moby != 0) {
            swing_pvars = M2C_FIELD(swing_moby, void** , 0x68);
            if ((swing_pvars != 0) && (M2C_FIELD(swing_pvars, s32* , 0x34) != 0)) {
                swing_target_yaw = M2C_FIELD(swing_moby, f32* , 0xF8);
                if (FastDiffRots(swing_target_yaw, ((Hero *)g_hero_state)->f[0x98/4]) > 90.0f) {
                    swing_target_yaw = FastAddRotations(swing_target_yaw, 3.1415927f);
                }
                math_approach_with_velocity((s32) (((void*)g_hero_state) + 0xAEC), swing_target_yaw, (s32) (((void*)g_hero_state) + 0xAF8), 0.02f, 0.3f, 0.0f, 0);
            }
        }
        ((Hero *)g_hero_state)->f[0x1A0/4] = (f32) ((Hero *)g_hero_state)->f[0xAEC/4];
        hero_steer_heading(0, 0.02f, 0.3f, 0.078539826f);
        FastVecSub((s32)((TI128*)v0), (s32) (((Hero *)g_hero_state)->ptr[0xAD4/4] + 0x10), (s32) (((void*)g_hero_state) + 0x80));
        vec_scale_to_length((s32)((TI128*)v0), (s32)((TI128*)v0), 1.0f);
        if (v0[2] < 0.23f) {
            v0[2] = 0.23f;
        }
        vec_clear_128((s32) ((TI128*)v20));
        v20[2] = ((Hero *)g_hero_state)->f[0x98/4];
        euler_to_matrix((s32) ((TI128*)v40), (s32) ((TI128*)v20));
        matrix_from_basis_rows((s32) ((TI128*)to_yaw_frame), (s32) ((TI128*)v40));
        transform_vector((s32)((TI128*)v0), (s32)((TI128*)v0), (s32) ((TI128*)to_yaw_frame));
        v10[0] = -mat_fast_helper_a(square_root((v0[0] * v0[0]) + (v0[2] * v0[2])), v0[1]);
        scalar29 = mat_fast_helper_a(v0[2], v0[0]);
        v10[1] = scalar29;
        math_approach_with_velocity((s32) (((void*)g_hero_state) + 0x94), scalar29, (s32) (((void*)g_hero_state) + 0xA4), 0.04f, 0.2f, 0.15998854f, 0);
        math_approach_with_velocity((s32) (((void*)g_hero_state) + 0x90), v10[0], (s32) (((void*)g_hero_state) + 0xA0), 0.04f, 0.2f, 0.15998854f, 0);
        below_anchor = ((Hero *)g_hero_state)->f[0x88/4] < M2C_FIELD(((Hero *)g_hero_state)->ptr[0xAD4/4], f32* , 0x18);
        if (((Hero *)g_hero_state)->h[0xADC/2] != 0) {
            if ((below_anchor != 0) && (((Hero *)g_hero_state)->i[0x1B8/4] >= 0x29) && (((Hero *)g_hero_state)->f[0x24B8/4] > 0.25f)) {
                hero_resolve_stick_direction(1.0f, 0);
                pump_push = ((Hero *)g_hero_state)->f[0x24B8/4] * 0.0035f;
                if (pump_push > 0.083333336f) {
                    pump_push = 0.083333336f;
                }
                v30[0] = math_fast_sin_or_cos_a(((Hero *)g_hero_state)->f[0x1A0/4]) * pump_push;
                pump_push_y = math_fast_sin_or_cos_b(((Hero *)g_hero_state)->f[0x1A0/4]) * pump_push;
                pump_velocity = ((void*)g_hero_state) + 0xF0;
                (*(s32*)&v30[2]) = 0;
                v30[1] = pump_push_y;
                FastVecAdd((s32) pump_velocity, (s32) pump_velocity, (s32) ((TI128*)v30));
            }
            if (((Hero *)g_hero_state)->h[0xADC/2] != 0) {
                swing_position = ((void*)g_hero_state) + 0x80;
                if ((vec_distance_xy((s32) swing_position, (s32) (((Hero *)g_hero_state)->ptr[0xAD4/4] + 0x10)) < (((Hero *)g_hero_state)->f[0xAE0/4] * 1.57f)) || (((Hero *)g_hero_state)->f[0x31C/4] > 1.5f)) {
                    swing_velocity = ((void*)g_hero_state) + 0xF0;
                    hero_apply_mode_transform((s32) swing_velocity, (s32) (((void*)g_hero_state) + 0x110), 0.011111111f);
                    if ((((Hero *)g_hero_state)->h[0xAFE/2] != 0) && (cam_get_view_space_height((s32) swing_velocity) > 0.0f)) {
                        FastVecSub((s32) ((TI128*)v30), (s32) swing_position, (s32) (((Hero *)g_hero_state)->ptr[0xAD4/4] + 0x10));
                        hero_apply_mode_transform((s32) swing_velocity, (s32) swing_velocity, 0.015833333f);
                    }
                }
                drag_length = FastVecLength((s32)(g_hero_state + 0xF0)) * 0.00025f;
                FastVecScale((s32) ((TI128*)v30), (s32)(g_hero_state + 0xF0), -1.0f);
                vec_scale_to_length((s32) ((TI128*)v30), (s32) ((TI128*)v30), drag_length);
                FastVecAdd((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), (s32) ((TI128*)v30));
            }
        }
        limit_moby = ((Hero *)g_hero_state)->ptr[0xAD4/4];
        if (limit_moby != 0) {
            limit_pvars = M2C_FIELD(limit_moby, void** , 0x68);
            limited_velocity = ((void*)g_hero_state) + 0xF0;
            if (limit_pvars != 0) {
                swing_speed = FastVecLength((s32) limited_velocity);
                max_swing_speed = M2C_FIELD(limit_pvars, f32* , 0xC);
                eased_speed = swing_speed;
                if (max_swing_speed < swing_speed) {
                    ApproachValue((s32) &eased_speed, max_swing_speed, 0.004166667f);
                    vec_scale_to_length((s32) limited_velocity, (s32) limited_velocity, eased_speed);
                }
            }
        }
        side_yaw = FastAddRotations(((Hero *)g_hero_state)->f[0x98/4], -1.5707965f);
        rope_position = ((void*)g_hero_state) + 0x80;
        rope_velocity = ((void*)g_hero_state) + 0xF0;
        hand_offset[0] = math_fast_sin_or_cos_a(side_yaw) * 0.15f;
        hand_offset_y = math_fast_sin_or_cos_b(side_yaw) * 0.15f;
        (*(s32*)&hand_offset[2]) = 0;
        hand_offset[1] = hand_offset_y;
        FastVecAdd((s32) &hand_offset[0], (s32) &hand_offset[0], (s32) rope_position);
        FastVecAdd((s32) ((TI128*)v30), (s32) &hand_offset[0], (s32) rope_velocity);
        FastVecSub((s32) ((TI128*)rope_vector), (s32) ((TI128*)v30), (s32) (((Hero *)g_hero_state)->ptr[0xAD4/4] + 0x10));
        vec_scale_to_length((s32) ((TI128*)rope_vector), (s32) ((TI128*)rope_vector), ((Hero *)g_hero_state)->f[0xAE4/4]);
        FastVecAdd((s32) ((TI128*)v30), (s32) (((Hero *)g_hero_state)->ptr[0xAD4/4] + 0x10), (s32) ((TI128*)rope_vector));
        FastVecSub((s32) rope_velocity, (s32) ((TI128*)v30), (s32) &hand_offset[0]);
        old_rope_length = ((Hero *)g_hero_state)->f[0xAE4/4];
        math_spring_float_to_goal((s32) (((void*)g_hero_state) + 0xAE4), (s32) (((void*)g_hero_state) + 0xAE8), ((Hero *)g_hero_state)->f[0xAE0/4], ((Hero *)g_hero_state)->f[0xB04/4], ((Hero *)g_hero_state)->f[0xB08/4], ((Hero *)g_hero_state)->f[0xB0C/4]);
        rope_length_change = ((Hero *)g_hero_state)->f[0xAE4/4] - old_rope_length;
        if (((Hero *)g_hero_state)->f[0xAE4/4] < FastVecLength((s32) ((TI128*)rope_vector))) {
            vec_scale_to_length((s32) ((TI128*)rope_vector), (s32) ((TI128*)rope_vector), rope_length_change);
            FastVecAdd((s32) rope_position, (s32) rope_position, (s32) ((TI128*)rope_vector));
        }
        if ((((Hero *)g_hero_state)->h[0xAFE/2] != 0) && (below_anchor != 0)) {
            min_swing_speed = 0.23333335f;
            horizontal_speed_now = vec_length_xy((s32) rope_velocity);
            eased_horizontal_speed = horizontal_speed_now;
            if (horizontal_speed_now < min_swing_speed) {
                math_spring_float_to_goal((s32) &eased_horizontal_speed, (s32) (((void*)g_hero_state) + 0xAF4), min_swing_speed, 0.047f, 0.3f, 0.0f);
                v30[0] = math_fast_sin_or_cos_a(((Hero *)g_hero_state)->f[0xAEC/4]) * ((Hero *)g_hero_state)->f[0xAF4/4];
                swing_heading_y = math_fast_sin_or_cos_b(((Hero *)g_hero_state)->f[0xAEC/4]);
                v30[2] = 0.0f;
                v30[1] = swing_heading_y * ((Hero *)g_hero_state)->f[0xAF4/4];
                FastVecAdd((s32) rope_velocity, (s32) rope_velocity, (s32) ((TI128*)v30));
            }
        }
        if ((((Hero *)g_hero_state)->h[0xADC/2] != 0) && (((Hero *)g_hero_state)->h[0x34E/2] != 0) && (((prev_vertical_velocity < 0.0f) && (((Hero *)g_hero_state)->f[0xF8/4] > 0.0f)) || (((Hero *)g_hero_state)->h[0xAFC/2] != 0))) {
            ((Hero *)g_hero_state)->h[0xAFE/2] = 0;
            half_swing_frames = square_root(((Hero *)g_hero_state)->f[0xAE0/4] / ((Hero *)g_hero_state)->f[0xAF0/4]) * 3.1415927f;
            swing_anim_phase = ((Hero *)g_hero_state)->h[0xAFC/2];
            if (swing_anim_phase != 0) {
                swinging_forward = swing_anim_phase == 1;
            } else {
                (*(TI128*)v30) = ((Hero *)g_hero_state)->q[0x110/16];
                swinging_forward = hero_get_speed_along_forward((s32) ((TI128*)v30)) > 0.0f;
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
                back_anim_moby = ((Hero *)g_hero_state)->ptr[0x2290/4];
                if (M2C_FIELD(back_anim_moby, u8* , 0x42) == M2C_FIELD(back_anim_moby, u8* , 0x43)) {
                    AdjustHeroAnimationSpeedForTargetFrame(12.0f, half_swing_frames, 0.5f, -1.0f);
                    ((Hero *)g_hero_state)->h[0xAFC/2] = 0;
                }
            }
        }
        break;
    case 0x14:                                      /* switch 1 */
        if ((((Hero *)g_hero_state)->i[0xC2C/4] != 0) || (((Hero *)g_hero_state)->f[0xC38/4] < (f32) g_hero_state_def_table[((Hero *)g_hero_state)->h[0xBFC/2]].w[0x18/4])) {
            ((Hero *)g_hero_state)->c[0x1239] = 2;
        }
        ((Hero *)g_hero_state)->f[0x1B0/4] = 0.0f;
        long_jump = 0;
        if ((((Hero *)g_hero_state)->d[0x1490/8] & (0xFFFFULL << 40)) || (((Hero *)g_hero_state)->b[0x149B] != 0) || (((Hero *)g_hero_state)->f[0x31C/4] > 4.0f)) {
            long_jump = 1;
        }
        jump_target_moby = ((Hero *)g_hero_state)->i[0xBE4/4];
        if (jump_target_moby != 0) {
            FastVecSub((s32)((TI128*)v0), jump_target_moby + 0x10, (s32) (((void*)g_hero_state) + 0x80));
            jump_target_distance = cam_get_view_space_vector_length((s32)((TI128*)v0));
            if (((jump_target_distance > 2.0f) && (jump_target_distance < 5.0f)) || (long_jump != 0)) {
                ((Hero *)g_hero_state)->f[0x1B0/4] = 0.075f;
            }
            hero_approach_speed(0.0069444445f, 0.0069444445f);
            vec_scale_to_length((s32) ((TI128*)v10), (s32)g_hero_state, ((Hero *)g_hero_state)->f[0x1B4/4]);
            cam_set_view_space_vector_length((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), 0.0f);
            FastVecAdd((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), (s32) ((TI128*)v10));
        } else {
            if ((long_jump != 0) && (((Hero *)g_hero_state)->i[0x1B8/4] < 0x46)) {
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
        launch_rise_speed = 0.12833333f;
        if (ground_clearance > 2.25f) {
            launch_rise_speed = 0.064166665f;
        } else if (ground_clearance > 1.8f) {
            launch_rise_speed = 0.08983333f;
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
                ((Hero *)g_hero_l09_aux_state)->f[0x180/4] = 0.1f;
                ((Hero *)g_hero_l09_aux_state)->i[0x188/4] = 0x1E;
                ((Hero *)g_hero_state)->h[0x224/2] = 0x23;
                ((Hero *)g_hero_l09_aux_state)->i[0x16C/4] = 0;
            }
        }
        jump_frames = ((Hero *)g_hero_state)->i[0x1B8/4];
        launch_end_frame = 0xE;
        if (jump_frames < 9) {
            launch_velocity = ((void*)g_hero_state) + 0xF0;
            rise_speed = cam_get_view_space_height((s32) launch_velocity);
            ApproachValue((s32) &rise_speed, launch_rise_speed, 0.041666668f);
            cam_set_view_space_height((s32) launch_velocity, (s32) launch_velocity, rise_speed);
        } else if (jump_frames > launch_end_frame) {
            fall_velocity = ((void*)g_hero_state) + 0xF0;
            hero_apply_mode_transform((s32) fall_velocity, (s32) fall_velocity, 0.036111113f);
            if (cam_get_view_space_height((s32) fall_velocity) < 0.0f) {
                ((Hero *)g_hero_state)->f[0xC00/4] = 1.0f;
            }
            max_fall_speed = -0.6166667f;
            if (g_hero_l09_lock_flag_a != 0) {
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
        if ((((Hero *)g_hero_state)->i[0xC2C/4] != 0) || (((Hero *)g_hero_state)->f[0xC38/4] < (f32) g_hero_state_def_table[((Hero *)g_hero_state)->h[0xBFC/2]].w[0x18/4])) {
            ((Hero *)g_hero_state)->c[0x1239] = 2;
        }
        keep_heading = (((Hero *)g_hero_state)->i[0x22A0/4] == 1) && (((Hero *)g_hero_state)->i[0x22A8/4] >= 0x15);
        if (keep_heading == 0) {
            if ((((Hero *)g_hero_state)->i[0xBE8/4] != 0) || (((Hero *)g_hero_state)->i[0xBE4/4] != 0)) {
                wide_turn = 0;
                if (((Hero *)g_hero_state)->b[0x22C3] != 0) {
                    aim_vector = ((void*)g_hero_state) + 0xBC0;
                    aim_angle_delta = hero_get_direction_angle_delta((s32) aim_vector, 0);
                    aim_turn_amount = hero_get_direction_angle_delta((s32) aim_vector, 1);
                } else {
                    aim_angle_delta = fast_subtract_rotations(((Hero *)g_hero_state)->f[0xBEC/4], ((Hero *)g_hero_state)->f[0x98/4]);
                    aim_turn_amount = math_shortest_angle_delta(1, ((Hero *)g_hero_state)->f[0xBEC/4], ((Hero *)g_hero_state)->f[0x98/4]);
                }
                if (aim_turn_amount < 4.3633237f) {
                    wide_turn = 1;
                }
                if (aim_angle_delta > 0.0f) {
                    ((Hero *)g_hero_state)->f[0xC20/4] = (f32) (1.0f / (aim_turn_amount + 1.0f));
                }
                ((Hero *)g_hero_state)->f[0x1A0/4] = (f32) ((Hero *)g_hero_state)->f[0xBEC/4];
                qcopy(&((Hero *)g_hero_state)->q[0x190/16], &((Hero *)g_hero_state)->q[0xBC0/16]);
                if (wide_turn != 0) {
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
        if ((((Hero *)g_hero_state)->i[0xC2C/4] != 0) || (((Hero *)g_hero_state)->f[0xC38/4] < (f32) g_hero_state_def_table[((Hero *)g_hero_state)->h[0xBFC/2]].w[0x20/4])) {
            ((Hero *)g_hero_state)->c[0x1239] = 2;
        }
        attack_target_moby = ((Hero *)g_hero_state)->i[0xBE4/4];
        ((Hero *)g_hero_state)->f[0x1B0/4] = 0.0f;
        attack_def = (((Hero *)g_hero_state)->h[0xBFC/2] * 0x2C) + (s32)g_hero_state_def_table;
        if ((attack_target_moby != 0) && (((Hero *)g_hero_state)->i[0x1B8/4] < 4)) {
            attacker_position = ((void*)g_hero_state) + 0x80;
            attack_target_distance = vec_distance_xy(attack_target_moby + 0x10, (s32) attacker_position);
            if ((*(s32*)&g_hero_l09_lock_flag_a) != 0) {
                attack_target_distance = fast_vec_dist(((Hero *)g_hero_state)->i[0xBE4/4] + 0x10, (s32) attacker_position);
            }
            attack_target_distance = attack_target_distance - 0.5f;
            if (attack_target_distance < 0.0f) {
                attack_target_distance = 0.0f;
            }
            attack_kind = M2C_FIELD(attack_def, s32* , 4);
            if (attack_kind == 0) {
                attack_reach = 0.75f;
                reach_margin = 0.8f;
                max_lunge_scale = 4.0f;
            } else if (attack_kind == 1) {
                attack_reach = 0.6f;
                reach_margin = 1.7f;
                max_lunge_scale = 4.0f;
            } else {
                attack_reach = 1.3f;
                reach_margin = 1.7f;
                max_lunge_scale = 1.9f;
            }
            reach_error = attack_target_distance - attack_reach;
            if (math_fabs(reach_error) < (reach_margin + 3.0f)) {
                lunge_scale = reach_error * 1.1111112f;
                if (max_lunge_scale < lunge_scale) {
                    lunge_scale = max_lunge_scale;
                }
                if (lunge_scale > 1.0f) {
                    ((Hero *)g_hero_state)->f[0xBF4/4] = lunge_scale;
                }
            }
        }
        lunge_kind = M2C_FIELD(attack_def, s32* , 4);
        switch (lunge_kind) {
        case 0:
            if (((Hero *)g_hero_state)->f[0xC38/4] < 18.0f) {
                ((Hero *)g_hero_state)->f[0x1B0/4] = ((Hero *)g_hero_state)->f[0xBF4/4] * 0.07333334f;
            }
            break;
        case 1:
            attack_anim_time = ((Hero *)g_hero_state)->f[0xC38/4];
            if ((((Hero *)g_hero_state)->i[0xC2C/4] != 0) || (attack_anim_time < 9.0f)) {
                if (attack_anim_time > 8.0f) {
                    ((Hero *)g_hero_state)->f[0x1B0/4] = ((Hero *)g_hero_state)->f[0xBF4/4] * 0.050000004f;
                } else if (attack_anim_time > 7.0f) {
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
            attack_angle_delta = hero_get_direction_angle_delta((s32)(g_hero_state + 0xBC0), 0);
        } else {
            attack_angle_delta = fast_subtract_rotations(((Hero *)g_hero_state)->f[0xBEC/4], ((Hero *)g_hero_state)->f[0x98/4]);
        }
        attack_angle_abs = math_fabs(attack_angle_delta);
        if ((M2C_FIELD(attack_def, s32* , 4) == 1) && (attack_angle_delta > 0.0f)) {
            ((Hero *)g_hero_state)->f[0xC20/4] = (f32) (1.0f / (attack_angle_abs + 1.0f));
        }
        ((Hero *)g_hero_state)->f[0x1A0/4] = (f32) ((Hero *)g_hero_state)->f[0xBEC/4];
        qcopy(&((Hero *)g_hero_state)->q[0x190/16], &((Hero *)g_hero_state)->q[0xBC0/16]);
        hero_steer_heading(0, 0.05f, 0.2f, 0.2821616f);
    } else {
        attack_may_aim = 1;
        if ((M2C_FIELD(attack_def, s32* , 4) == 1) && (((Hero *)g_hero_state)->i[0xC2C/4] == 0) && (((Hero *)g_hero_state)->f[0xC38/4] > 7.0f)) {
            attack_may_aim = 0;
        }
        if (attack_may_aim != 0) {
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
            slow_velocity = ((void*)g_hero_state) + 0xF0;
            hero_apply_mode_transform((s32) slow_velocity, (s32) slow_velocity, 0.015000001f);
        }
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
            break;
    case 0x77:                                      /* switch 1 */
        ApproachValue((s32)(g_hero_state + 0x1B4), 0.0f, 0.006666667f);
        if ((*(s32*)&g_hero_l09_lock_flag_a) != 0) {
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
        strike_start_frame = 0xA;
        trail_change_frame = 0x12;
        swing_frames = ((Hero *)g_hero_state)->i[0x1B8/4];
        ((Hero *)g_hero_state)->f[0x1B0/4] = 0.0f;
        if (swing_frames > strike_start_frame) {
            if (swing_frames < 0x12) {
                ((Hero *)g_hero_state)->f[0x1B0/4] = 0.3f;
            }
        }
        if ((((Hero *)g_hero_state)->i[0x1B8/4] == 8) && (((Hero *)g_hero_state)->f[0x184/4] < 0.33333334f)) {
            weapon_trail = ((void*)g_hero_state) + 0x18E0;
            level_init_pending_slot((s32) ((Hero *)g_hero_state)->ptr[0x2290/4], (s32) weapon_trail);
            level_append_record_to_table((s32) weapon_trail, 0x30, 2, 0.0f);
            level_append_record_to_table((s32) weapon_trail, 0x17, 4, 0.0f);
            level_append_record_to_table((s32) weapon_trail, 0xC, 6, 0.0f);
        }
        trail_mode = (((Hero *)g_hero_state)->i[0x1B8/4] > trail_change_frame) ? 5 : 0;
        moby_update_transform_history_followers((s32) (((void*)g_hero_state) + 0x18E0), trail_mode);
        if (((Hero *)g_hero_state)->i[0x1B8/4] > strike_start_frame) {
            hero_approach_speed(0.05277778f, 0.025f);
        }
        if (((Hero *)g_hero_state)->i[0xBE8/4] != 0) {
            hero_compute_push_direction(((Hero *)g_hero_state)->f[0xBEC/4]);
        } else {
            hero_compute_push_direction(99999.0f);
        }
        if (((Hero *)g_hero_state)->u[0x2294/4] == 0x1F) {
            hit_frames = ((Hero *)g_hero_state)->i[0x1B8/4];
            if ((hit_frames > strike_start_frame) && (hit_frames < 0x16)) {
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
                    sweep_yaw = ((Hero *)g_hero_state)->f[0x98/4];
                    (*(u16*)((u8*)v10+10)) = M2C_FIELD(weapon_moby, u16* , 0xAA);
                    v40[0] = math_fast_sin_or_cos_a(sweep_yaw) * 0.8f;
                    center_offset_y = math_fast_sin_or_cos_b(sweep_yaw) * 0.8f;
                    v40[2] = 0.55f;
                    v40[1] = center_offset_y;
                    FastVecAdd((s32) &v40[0], (s32) &v40[0], (s32) hit_origin);
                    part_emit_effects_at_nearby_mobys((s32) weapon_moby, coll_process_hit(0.8f, (s32) &v40[0], 0, (s32) weapon_moby, (s32)((TI128*)v0)));
                    sweep_yaw = FastAddRotations(((Hero *)g_hero_state)->f[0x98/4], -0.8726647f);
                    v40[0] = math_fast_sin_or_cos_a(sweep_yaw) * 0.8f;
                    right_offset_y = math_fast_sin_or_cos_b(sweep_yaw) * 0.8f;
                    v40[2] = 0.55f;
                    v40[1] = right_offset_y;
                    FastVecAdd((s32) &v40[0], (s32) &v40[0], (s32) hit_origin);
                    part_emit_effects_at_nearby_mobys((s32) weapon_moby, coll_process_hit(0.8f, (s32) &v40[0], 0, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], (s32)((TI128*)v0)));
                    sweep_yaw = FastAddRotations(((Hero *)g_hero_state)->f[0x98/4], 0.8726647f);
                    v40[0] = math_fast_sin_or_cos_a(sweep_yaw) * 0.8f;
                    left_offset_y = math_fast_sin_or_cos_b(sweep_yaw) * 0.8f;
                    v40[2] = 0.55f;
                    v40[1] = left_offset_y;
                    FastVecAdd((s32) &v40[0], (s32) &v40[0], (s32) hit_origin);
                    part_emit_effects_at_nearby_mobys((s32) weapon_moby, coll_process_hit(0.8f, (s32) &v40[0], 0, (s32) weapon_moby, (s32)((TI128*)v0)));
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
    /* 0x2 and 0x70: probably running on the ground, including skids and sharp turns. */
    case 0x2:                                       /* switch 1 */
    case 0x70:                                      /* switch 1 */
        kick_up_dust = 0;
        if ((((Hero *)g_hero_state)->b[0x1494] != 0) && (((Hero *)g_hero_state)->f[0x24C4/4] < 0.25f)) {
            kick_up_dust = 1;
        }
        if ((((Hero *)g_hero_state)->b[0x22B9] != 0) || (kick_up_dust != 0)) {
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
            latest_stick_angle = ReadPadFloatHistory(1);
            if ((FastDiffRots(latest_stick_angle, ReadPadFloatHistory(7)) > 1.9198624f) && (math_fabs(((Hero *)g_hero_state)->f[0x1A8/4]) > 1.2217306f) && (((Hero *)g_hero_state)->f[0x24B8/4] == 1.0f)) {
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
            impulse = ((void*)g_hero_state) + 0xA60;
            hero_build_move_impulse(0.7f, 0.0f);
            (*(TI128*)v0) = ((Hero *)g_hero_state)->q[0xA60/16];
            boosted_speed = ((Hero *)g_hero_state)->f[0x1B0/4] + hero_get_speed_along_forward((s32)((TI128*)v0));
            ((Hero *)g_hero_state)->f[0x1B0/4] = boosted_speed;
            if (boosted_speed < 0.011666667f) {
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
            turn_slow_scale = 1.0f - (sharp_turn_error * 0.4f);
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
        pad_clamp_stick_to_unit_range((s32)((TI128*)v0), (s32) (((void*)g_hero_state) + 0x9F0), 0.17f);
        turn_rate = (((Hero *)g_hero_state)->f[0x24B8/4] * 0.020362178f) * v0[0];
        if ((*(s32*)&g_hero_l09_lock_flag_a) == 0) {
            if (((Hero *)g_hero_state)->i[0x1B8/4] < 0x3C) {
                turn_rate *= 0.1f;
                ((Hero *)g_hero_state)->f[0x1B0/4] = 0.5f;
            }
        }
        if (((Hero *)g_hero_state)->f[0x24B8/4] > 0.2f) {
            hero_rotate_matrix(0.0f, 0.0f, turn_rate);
        }
        hero_approach_speed(0.027777778f, 0.004166667f);
        hero_compute_push_direction(99999.0f);
        if ((*(s32*)&g_hero_l09_lock_flag_a) != 0) {
            qcopy(v10, &((Hero *)g_hero_state)->q[0x2D0/16]);
            hero_apply_mode_transform_reversed((s32) ((TI128*)v10), (s32) ((TI128*)v10), 0.17f);
            vec_spring_to_target((s32) (((void*)g_hero_state) + 0x80), (s32) ((TI128*)v10), (s32) (((void*)g_hero_state) + 0xA00), 0.04f, 0.3f, 0.125f);
        } else {
            math_spring_float_to_goal((s32) (((void*)g_hero_state) + 0x88), (s32) (((void*)g_hero_state) + 0xA00), ((Hero *)g_hero_state)->f[0x318/4] + 0.17f, 0.04f, 0.3f, 0.125f);
        }
        FastVecScale((s32) ((TI128*)v10), (s32)(g_hero_state + 0x110), 3.0f);
        FastVecAdd((s32) ((TI128*)v10), (s32) ((TI128*)v10), (s32)(g_hero_state + 0xE0));
        bump_hit_count = coll_process_hit(0.57f, (s32) ((TI128*)v10), 0, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0);
        if (bump_hit_count != 0) {
            FastVecScale((s32) ((TI128*)v20), (s32)(g_hero_state + 0x110), 7.0f);
            for (bump_hit_index = 0; bump_hit_index < bump_hit_count; bump_hit_index++) {
                if (moby_is_in_special_class_range(((s32 *)g_impact_l09_moby_table)[bump_hit_index]) != 0) {
                    part_queue_impact_effect(((s32 *)g_impact_l09_moby_table)[bump_hit_index], (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0x10000, (s32) (((void*)g_hero_state) + 0x80), (s32) ((TI128*)v20), 1.0f);
                }
            }
        }
        cam_set_limits_first(0.017f, 0.3f);
        cam_set_limits_third(0.025f, 0.3f);
        cam_set_limits_fourth(0.03f, 0.27f);
        lean = turn_rate * 27.0f;
        if (lean > 1.7f) {
            lean = 1.7f;
        } else if (lean < -1.7f) {
            lean = -1.7f;
        }
        half_lean = lean * 0.5f;
        ((Hero *)g_hero_l09_state_block)->f[0x60/4] = (f32) -lean;
        ((Hero *)g_hero_l09_state_block)->f[0x278/4] = half_lean;
        ((Hero *)g_hero_l09_state_block)->f[0x1C8/4] = half_lean;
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
        FastVecSub((s32) ((TI128*)v60), (s32)(g_hero_state + 0x560), (s32)(g_hero_state + 0x550));
        vec_clear_128((s32)(g_hero_state + 0xF0));
        if (((Hero *)g_hero_state)->u[0x2294/4] == 0x19) {
            FastVecCross((s32) &v40[0], (s32)(g_hero_state + 0x2C0), (s32) ((TI128*)v60));
        } else {
            FastVecCross((s32) &v40[0], (s32) ((TI128*)v60), (s32)(g_hero_state + 0x2C0));
        }
        vec_scale_to_length((s32) &v40[0], (s32) &v40[0], 0.2f);
        FastVecAdd((s32) &v50[0], (s32)(g_hero_state + 0x80), (s32) &v40[0]);
        if ((ProbeLedgeGrab((s32)(g_hero_state + 0x80), (s32)(g_hero_state + 0x90), 0) != 0) && (ProbeLedgeGrab((s32) &v50[0], (s32)(g_hero_state + 0x90), (s32)((TI128*)v0)) != 0)) {
            FastVecSub((s32)(g_hero_state + 0xF0), (s32)((TI128*)v0), (s32)(g_hero_state + 0x80));
            table_offset = FloatToInt(((Hero *)g_hero_state)->f[0xC38/4]) * 4;
            table_base = (s32)g_hero_l09_state_machine_table;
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
            target_tilt = 0.0f;
            if (((Hero *)g_hero_state)->f[0x31C/4] > 4.0f) {
                target_tilt = 0.43633235f;
            }
            qcopy(v0, &((Hero *)g_hero_state)->q[0x90/16]);
            math_approach_with_velocity((s32) &v0[1], target_tilt, (s32) (((void*)g_hero_state) + 0xA4), 0.02f, 0.3f, 0.043633237f, 0);
            math_approach_with_velocity((s32)((TI128*)v0), 0.0f, (s32) (((void*)g_hero_state) + 0xA0), 0.02f, 0.3f, 0.043633237f, 0);
            hero_start_pose_offset(((Hero *)g_hero_state)->f[0xA0/4], ((Hero *)g_hero_state)->f[0xA4/4], 0.0f);
            if (((Hero *)g_hero_state)->f[0x31C/4] > 1.0f) {
                ((Hero *)g_hero_state)->i[0x2298/4] = 1;
            }
        }
        hero_update_target_speed();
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
        fly_velocity = ((void*)g_hero_state) + 0xF0;
        ApproachValue((s32) (((void*)g_hero_state) + 0xA88), ((Hero *)g_hero_state)->f[0xA90/4], 0.0024240687f);
        ApproachValue((s32) (((void*)g_hero_state) + 0xA8C), ((Hero *)g_hero_state)->f[0xA94/4], 0.0024240687f);
        hero_start_pose_offset(((Hero *)g_hero_state)->f[0xA88/4], ((Hero *)g_hero_state)->f[0xA8C/4], 0.0f);
        func_L00_002EE4D8((s32) fly_velocity, (s32) fly_velocity, vec_length_xy((s32) fly_velocity) * 0.9f);
        hero_apply_mode_transform((s32) fly_velocity, (s32) fly_velocity, ((Hero *)g_hero_state)->f[0xA80/4]);
        if (cam_get_view_space_height((s32) fly_velocity) < -0.8333334f) {
            cam_set_view_space_height((s32) fly_velocity, (s32) fly_velocity, -0.8333334f);
        }
        break;
    /* Shows a gauge popup; holding Cross thrusts while the value at 0x5B0 lasts. */
    case 0x82:                                      /* switch 1 */
        snd_update_slot_object(4, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0xD);
        pulse_step = (f32) math_lerp_int(0x2D0, 0xB4, ((Hero *)g_hero_state)->f[0x5B0/4] * 0.02f) * 0.00029088825f;
        gauge_popup_show(2, math_update_angle_and_blend((s32) (((void*)g_hero_state) + 0x5A0), 0x60FFFFFF, 0x40FFC0A0, pulse_step), 0, 1.0f - (((Hero *)g_hero_state)->f[0x5B0/4] * 0.02f));
        thrusting = (s32) ((Hero *)g_pad_state)->d[0x1A0/8] & 0x40;
        if (((Hero *)g_hero_state)->f[0x5B0/4] == 0.0f) {
            thrusting = 0;
        }
        if (thrusting != 0) {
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
        vertical_speed = cam_get_view_space_height((s32)(g_hero_state + 0xF0));
        if ((((Hero *)g_hero_state)->f[0x5B0/4] > 25.0f) && (((Hero *)g_hero_state)->h[0x5BE/2] < 0x5A) && (vertical_speed < 0.0f) && (hover_clearance = ((Hero *)g_hero_state)->f[0x31C/4], (hover_clearance < 1.2f))) {
            hover_damping = (hover_clearance - 0.25f) * 1.0526315f;
            ((Hero *)g_hero_state)->h[0x5BE/2] = (s16) ((u16) ((Hero *)g_hero_state)->h[0x5BE/2] + 1);
            if (hover_damping < 0.0f) {
                hover_damping = 0.0f;
            }
            cam_set_view_space_height((s32)(g_hero_state + 0xF0), (s32)(g_hero_state + 0xF0), vertical_speed * hover_damping);
            if (((Hero *)g_hero_state)->f[0x31C/4] < 0.25f) {
                math_spring_float_to_goal((s32)(g_hero_state + 0x88), (s32)(g_hero_state + 0x5B4), ((Hero *)g_hero_state)->f[0x318/4] + 0.25f, 0.027f, 0.3f, 0.083333336f);
            }
        } else if (vertical_speed > 0.0f) {
            ((Hero *)g_hero_state)->h[0x5BE/2] = 0;
        }
        (*(f32*)&g_hero_l09_view_height) = cam_get_view_space_height((s32)(g_hero_state + 0xF0));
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
    /* Probably gliding: the vertical speed eases toward a sink rate set from the forward speed. */
    case 0x8:                                       /* switch 1 */
        if (hero_slot_item_id(3) == 2) {
            loop_voice = ((Hero *)g_hero_state)->i[0x243C/4];
            if (loop_voice != -1) {
                loop_voice_slot = (loop_voice * 0x70) + (s32)g_sound_state;
                if ((M2C_FIELD(loop_voice_slot, s32* , 0x88) == ((Hero *)g_hero_state)->ptr[0x2290/4]) && (M2C_FIELD(loop_voice_slot, u8* , 0x74) != 0)) {
                    snd_stop_voice(loop_voice);
                }
            }
            ((Hero *)g_hero_state)->i[0x243C/4] = -1;
            snd_update_slot_object(3, (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 2);
        } else {
            other_voice = ((Hero *)g_hero_state)->i[0x2438/4];
            if (other_voice != -1) {
                other_voice_slot = (other_voice * 0x70) + (s32)g_sound_state;
                if ((M2C_FIELD(other_voice_slot, s32* , 0x88) == ((Hero *)g_hero_state)->ptr[0x2290/4]) && (M2C_FIELD(other_voice_slot, u8* , 0x74) != 0)) {
                    snd_stop_voice(other_voice);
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
        position_z = ((Hero *)g_hero_state)->f[0x88/4];
        if (position_z < ((Hero *)g_hero_state)->f[0x490/4]) {
            ApproachValue((s32) (((void*)g_hero_state) + 0x490), position_z, 0.06666667f);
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
                if (g_ripple_surface_handle != 0) {
                    RippleDisturb(g_ripple_surface_handle, g_ripple_surface_param, 0, ((Hero *)g_hero_state)->f[0x80/4], ((Hero *)g_hero_state)->f[0x84/4], 0.4f, 0.35f);
                }
            }
            scalar43 = ((Hero *)g_hero_state)->f[0xC38/4];
            if ((scalar43 >= 4.0f) && (scalar43 <= 7.0f)) {
                EmitHeroRandomizedMotionEffects(7, 0, 0);
            }
        }
        takeoff_frame = ((Hero *)g_hero_state)->h[0x4AC/2];
        airborne_frames = ((Hero *)g_hero_state)->i[0x1B8/4];
        if (airborne_frames == takeoff_frame) {
            qcopy(&((Hero *)g_hero_state)->q[0x460/16], &((Hero *)g_hero_state)->q[0x80/16]);
        }
        if ((((Hero *)g_hero_state)->b[0x49C] != 0) || ((airborne_frames < takeoff_frame) && (air_state = ((Hero *)g_hero_state)->u[0x2294/4], (air_state != 0xB)) && (air_state != 0x10) && (air_state != 0xC) && (air_state != 0x11) && (air_state != 0x1B) && (air_state != 0x89) && (air_state != 0x48))) {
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
                hop_frames = ((Hero *)g_hero_state)->i[0x1B8/4];
                if (hop_frames < (((Hero *)g_hero_state)->h[0x4AC/2] + 4)) {
                    cam_offset_point_by_side_direction((s32) (((void*)g_hero_state) + 0xF0), (s32) (((void*)g_hero_state) + 0xF0), (f32) hop_frames * 0.0044444446f);
                }
            }
            if (((Hero *)g_hero_state)->u[0x2294/4] == 0xA) {
                flip_frames = ((Hero *)g_hero_state)->i[0x1B8/4];
                if (flip_frames < 0x22) {
                    cam_offset_point_by_side_direction((s32) (((void*)g_hero_state) + 0xF0), (s32) (((void*)g_hero_state) + 0xF0), (f32) flip_frames * 0.014722222f);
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
        } else {
            UpdateHeroVelocityForStateWithYawSpring();
            if (((Hero *)g_hero_state)->u[0x2294/4] == 0x12) {
                landing_velocity = ((void*)g_hero_state) + 0xF0;
                landing_speed = vec_length_xy((s32) landing_velocity);
                if (landing_speed > 0.06166667f) {
                    landing_speed = 0.06166667f;
                }
                vec_fast_normalize_helper((s32) landing_velocity, (s32) landing_velocity, landing_speed);
            }
        }
        ground_z = ((Hero *)g_hero_state)->f[0x318/4];
        floor_z = ((Hero *)g_hero_state)->f[0x490/4];
        if (floor_z < ground_z) {
            raised_floor_z = floor_z + 0.10000001f;
            ((Hero *)g_hero_state)->f[0x490/4] = raised_floor_z;
            if (ground_z < raised_floor_z) {
                ((Hero *)g_hero_state)->f[0x490/4] = ground_z;
            }
        }
        body_z = ((Hero *)g_hero_state)->f[0x88/4];
        if (body_z < ((Hero *)g_hero_state)->f[0x490/4]) {
            ((Hero *)g_hero_state)->f[0x490/4] = body_z;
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
        air_state_now = ((Hero *)g_hero_state)->u[0x2294/4];
        if ((air_state_now == 0x10) || (air_state_now == 0xD)) {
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
                        for (swipe_hit_index = 0; swipe_hit_index < swipe_hit_count; swipe_hit_index++) {
                            if (moby_is_in_special_class_range(((s32 *)g_impact_l09_moby_table)[swipe_hit_index]) != 0) {
                                part_queue_impact_effect(((s32 *)g_impact_l09_moby_table)[swipe_hit_index], (s32) ((Hero *)g_hero_state)->ptr[0x2290/4], 0x10000, (s32) (((void*)g_hero_state) + 0x80), (s32) ((TI128*)v10), 1.0f);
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
        coast_speed = cam_get_view_space_vector_length((s32)(g_hero_state + 0xF0));
        coast_decel = 0.0011111111f;
        if ((((Hero *)g_hero_state)->h[0x34E/2] == 0) && (((Hero *)g_hero_state)->i[0x1B8/4] >= 0xB)) {
            coast_decel = 0.0027777778f;
        }
        coast_speed = coast_speed - coast_decel;
        if (coast_speed < 0.0f) {
            coast_speed = 0.0f;
        }
        if (((Hero *)g_hero_state)->b[0x1497] != 0) {
            hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        }
        coast_velocity = ((void*)g_hero_state) + 0xF0;
        cam_set_view_space_vector_length((s32) coast_velocity, (s32) coast_velocity, coast_speed);
        hero_apply_mode_transform((s32) coast_velocity, (s32) coast_velocity, 0.004f);
        break;
    case 0x8C:                                      /* switch 1 */
        qzero(g_drive_velocity_view);
        ((Hero *)g_hero_state)->f[0xF8/4] = -0.38333336f;
        break;
    case 0x62:                                      /* switch 1 */
        FastVecSub((s32)((TI128*)v0), (s32)(g_hero_state + 0x18A0), (s32)(g_hero_state + 0x80));
        ((Hero *)g_hero_state)->f[0x1A0/4] = mat_fast_helper_a(v0[0], v0[1]);
        move_distance = vec_length_xy((s32)((TI128*)v0));
        if (move_distance > 0.2f) {
            hero = (Hero *)g_hero_state;
            hero->f[0x24B8/4] = 1.0f;
            ((Hero *)g_hero_state)->f[0x1A0/4] = mat_fast_helper_a(v0[0], v0[1]);
            ((Hero *)g_hero_state)->f[0x1B0/4] = move_distance;
            if (move_distance < g_hero_l09_speed_thresholds[0][2]) {
                ((Hero *)g_hero_state)->f[0x1B0/4] = g_hero_l09_speed_thresholds[0][1] * 0.016666668f;
            } else {
                ((Hero *)g_hero_state)->f[0x1B0/4] = g_hero_l09_speed_thresholds[1][1] * 0.016666668f;
            }
            if (((Hero *)g_hero_state)->b[0x22B4] == 1) {
                ((Hero *)g_hero_state)->f[0x1B0/4] = 0.015000001f;
            }
        } else {
            ((Hero *)g_hero_state)->f[0x24B8/4] = 1.0f;
            ((Hero *)g_hero_state)->f[0x1A0/4] = (f32) ((Hero *)g_hero_state)->f[0x18AC/4];
            ((Hero *)g_hero_state)->f[0x1B0/4] = 0.0f;
        }
        approach_scale = 1.0f;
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
        hero_approach_speed(approach_scale * 0.005f, 0.0055555557f);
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
        FastVecSub((s32)((TI128*)v0), (s32)(g_hero_state + 0x18A0), (s32)(g_hero_state + 0x80));
        if (FastVecDot((s32)((TI128*)v0), (s32)(g_hero_state + 0x160)) < 0.0f) {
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
    if (prev_substate != ((Hero *)g_hero_state)->i[0x2298/4]) {
        ((Hero *)g_hero_state)->i[0x1C0/4] = 0;
    }
    if (prev_anim_id != M2C_FIELD(hero_moby, u8* , 0x43)) {
        ((Hero *)g_hero_state)->i[0x1C4/4] = 0;
    }
}

