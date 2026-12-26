#include "include_asm.h"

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
extern f32 g_hero_l18_speed_params[][4] MACRO_ADDR;
extern s32 g_hero_l18_busy_flag MACRO_ADDR;
extern u8 g_hero_l18_state_byte_table[];
extern s32 g_hero_frozen_flag MACRO_ADDR;
extern s32 g_frame_l18_counter MACRO_ADDR;
extern s32 g_ripple_water_surface MACRO_ADDR;
extern s32 g_ripple_water_grid MACRO_ADDR;
extern u8 g_hero_l18_state_extra[];
extern u8 g_hero_matrix_source[];
extern u8 g_hero_l18_view_space_height[];
extern u8 g_nearby_hit_targets[];
extern u8 g_hero_l18_motion_params[];
extern u8 g_hero_l18_speed_value[];
extern u8 g_hero_turn_value[];
extern Rec2C g_hero_l18_state_records[];
extern u8 g_hero_l18_blend_table[];
extern WeaponRow g_weapon_l18_table[];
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
extern s32 math_random_int_below(s32);
extern s32 math_random_int_range(s32, s32);
extern f32 math_random_float_range(f32, f32);
extern f32 math_random_signed_float_range(f32, f32);
extern s32 math_solve_quadratic(s32, s32, f32, f32, f32);
extern void make_hit_descriptor(s32, s32, s32, f32, s32);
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
extern void ApproachHeroVelocity(f32);
extern void ApplyHeroGravityAndJumpMotion(void);
extern void hero_steer_airborne_by_state(void);
extern void hero_l00_select_aim_target(f32, f32, f32);
extern void hero_apply_mode_pose_offsets(void);
extern void UpdateHeroLeanAndSwayParameters(void);
extern void hero_shrink_vector_by_amount(f32);
extern void hero_steer_reference_point(void);
extern f32 hero_get_direction_angle_delta(s32, s32);
extern s32 hero_play_sound(s32, s32);
extern void snd_update_slot_object(s32, s32, s32);
extern void hero_try_surface_push_response(f32, f32, f32);
extern void part_emit_effects_at_nearby_mobys(s32, s32);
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
extern s32 hero_get_screen_id(s32);
extern void hero_detach_from_object_us2(s32);
extern void ClipHeroVelocityAtWall(s32);
extern s32 hero_l18_set_move_state_us2(s32, s32);
extern char g_impact_effect_data[] MACRO_ADDR;
extern void moby_raise_state_to_eight();
extern void moby_raise_state_to_eight_copy();

/* Runs the hero's per-frame state machine, switching on the current state and updating movement, animation and effects (USA v2.00 copy). */
void hero_l18_update_state_machine_us2(void) {
    f32 move_speed;
    s32 random_limit;
    s32 *counter_ptr;
    Hero *hero_ptr;
    f32 vec0[4] __attribute__((aligned(16)));
    f32 vec10[4] __attribute__((aligned(16)));
    f32 vec20[4] __attribute__((aligned(16)));
    f32 vec30[4] __attribute__((aligned(16)));
    f32 vec40[4] __attribute__((aligned(16)));
    f32 vec50[4] __attribute__((aligned(16)));
    /* 32 bytes: retail puts the matrix at 0x80 */
    f32 vec60[8] __attribute__((aligned(16)));
    f32 matrix70[16] __attribute__((aligned(16)));
    f32 vec_c0[4] __attribute__((aligned(16)));
    f32 vec_d0[4] __attribute__((aligned(16)));
    f32 stick_turn;
    f32 cam_limit_scale;
    s32 queued_anim;
    s32 queued_blend;
    f32 scaled_speed;
    void *cleared_vec;
    void* object_ptr;
    void* hero_part;
    f32 float_value;
    void* object_ptr_2;
    s32 int_value;
    void* object_ptr_3;
    s32 int_value_2;
    s32 int_value_3;
    void* object_ptr_4;
    s32 int_value_4;
    void* object_ptr_5;
    s32 frame_limit;
    s32 frame_limit_2;
    s32 frame_limit_3;
    s32 follower_mode;
    f32 min_value;
    s32 anim_counter;

    f32 length;
    f32 length_2;
    f32 float_value_2;
    f32 float_value_3;
    f32 float_value_4;
    f32 float_value_5;
    f32 view_height;
    s32 hero_word;
    f32 hero_value;
    s32 hero_word_2;
    f32 hero_value_2;
    f32 length_3;
    f32 view_height_2;
    s32 hero_word_3;
    s32 int_value_5;
    s32 hero_word_4;
    f32 abs_value;
    f32 angle;
    f32 trig;
    f32 length_4;
    f32 trig_2;
    f32 view_height_3;
    f32 trig_3;
    f32 float_value_6;
    f32 trig_4;
    f32 float_value_7;
    f32 trig_5;
    f32 float_value_8;
    f32 trig_6;
    f32 float_value_9;
    f32 trig_7;
    f32 length_5;
    f32 hero_value_3;
    f32 length_6;
    f32 angle_2;
    f32 angle_3;
    f32 float_value_10;
    f32 float_value_11;
    f32 length_7;
    f32 trig_8;
    f32 length_8;
    f32 trig_9;
    f32 hero_value_4;
    f32 angle_4;
    f32 trig_10;
    f32 length_9;
    f32 float_value_12;
    f32 angle_5;
    f32 hero_value_5;
    f32 view_height_4;
    f32 hero_value_6;
    f32 float_value_13;
    f32 length_10;
    f32 float_value_14;
    f32 float_value_15;
    f32 hero_value_7;
    f32 hero_value_8;
    f32 hero_value_9;
    f32 hero_value_10;
    f32 hero_value_11;
    f32 hero_value_12;
    f32 float_value_16;
    f32 hero_value_13;
    f32 float_value_17;
    f32 hero_value_14;
    f32 length_11;
    f32 hero_value_15;
    f32 hero_value_16;
    f32 abs_value_2;
    f32 hero_value_17;
    f32 hero_value_18;
    f32 trig_11;
    f32 float_value_18;
    f32 float_value_19;
    f32 angle_6;
    f32 hero_value_19;
    f32 float_value_20;
    f32 hero_value_20;
    f32 float_value_21;
    f32 float_value_22;
    f32 stick_input;
    f32 hero_value_21;
    f32 length_12;
    f32 hero_value_22;
    f32 hero_value_23;
    f32 length_13;
    f32 angle_7;
    f32 float_value_23;
    f32 stick_input_2;
    f32 angle_8;
    f32 trig_12;
    f32 random_value;
    f32 hero_value_24;
    f32 angle_9;
    f32 angle_10;
    f32 hero_value_25;
    f32 float_value_24;
    f32 abs_value_3;
    f32 abs_value_4;
    f32 hero_value_26;
    f32 hero_value_27;
    f32 float_value_25;
    f32 hero_value_28;
    f32 hero_value_29;
    f32 float_value_26;
    f32 float_value_27;
    f32 length_14;
    f32 float_value_28;
    f32 float_value_29;
    f32 float_value_30;
    f32 float_value_31;
    f32 float_value_32;
    f32 hero_value_30;
    f32 float_value_33;
    f32 hero_value_31;
    f32 constant;
    f32 float_value_34;
    f32 angle_11;
    f32 hero_value_32;
    f32 hero_value_33;
    f32 float_value_35;
    f32 float_value_36;
    f32 length_15;
    f32 float_value_37;
    f32 float_value_38;
    f32 constant_2;
    f32 float_value_39;
    f32 float_value_40;
    f32 float_value_41;
    f32 float_value_42;
    f32 float_value_43;
    f32 float_value_44;
    f32 float_value_45;
    f32 hero_value_34;
    f32 hero_value_35;
    f32 hero_value_36;
    f32 float_value_46;
    f32 float_value_47;
    f32 float_value_48;
    f32 float_value_49;
    f32 hero_value_37;
    f32 hero_value_38;
    f32 float_value_50;
    f32 float_value_51;
    f32 float_value_52;
    f32 float_value_53;
    f32 hero_value_39;
    f32 angle_12;
    f32 float_value_54;
    f32 view_height_5;
    f32 angle_13;
    f32 angle_14;
    f32 hero_value_40;
    f32 float_value_55;
    f32 hero_value_41;
    f32 float_value_56;
    f32 float_value_57;
    f32 hero_value_42;
    f32 float_value_58;
    f32 float_value_59;
    f32 float_value_60;
    f32 hero_value_43;
    f32 hero_value_44;
    f32 float_value_61;
    f32 float_value_62;
    f32 float_value_63;
    f32 float_value_64;
    f32 float_value_65;
    f32 hero_value_45;
    f32 abs_value_5;
    f32 float_value_66;
    f32 float_value_67;
    f32 abs_value_6;
    s16 hero_word_5;
    s32 int_value_6;
    s16 hero_word_6;
    s32 int_value_7;
    s32 int_value_8;
    s32 int_value_9;
    s32 int_value_10;
    s32 int_value_11;
    s32 hero_word_7;
    s32 hero_word_8;
    s32 hero_word_9;
    s32 hero_word_10;
    s32 hero_word_11;
    s32 hero_word_12;
    s32 hero_word_13;
    s32 hero_word_14;
    s32 hero_word_15;
    s32 hero_word_16;
    s32 hero_word_17;
    s32 hero_word_18;
    s32 hero_word_19;
    s32 int_value_12;
    s32 int_value_13;
    s32 int_value_14;
    s32 int_value_15;
    s32 hero_word_20;
    s32 int_value_16;
    s32 hero_word_21;
    s32 hero_word_22;
    s32 int_value_17;
    s32 hero_word_23;
    s32 int_value_18;
    s32 int_value_19;
    s32 hero_word_24;
    s32 hero_word_25;
    s32 int_value_20;
    s32 int_value_21;
    s32 hero_word_26;
    s32 hero_word_27;
    s32 hero_word_28;
    s32 int_value_22;
    s32 hero_word_29;
    s32 hero_word_30;
    s32 int_value_23;
    s32 int_value_24;
    s32 int_value_25;
    s32 hero_word_31;
    s32 hero_word_32;
    s32 int_value_26;
    s32 int_value_27;
    s32 int_value_28;
    s32 int_value_29;
    s32 int_value_30;
    s32 int_value_31;
    s32 int_value_32;
    s32 hero_word_33;
    s32 int_value_33;
    s32 int_value_34;
    s32 hero_word_34;
    s32 int_value_35;
    s32 int_value_36;
    s32 int_value_37;
    s32 int_value_38;
    s32 int_value_39;
    s32 int_value_40;
    s32 int_value_41;
    s32 int_value_42;
    s32 int_value_43;
    s32 int_value_44;
    s32 int_value_45;
    s32 int_value_46;
    s32 int_value_47;
    s32 int_value_48;
    s32 int_value_49;
    s32 int_value_50;
    s32 int_value_51;
    s32* object_ptr_6;
    s32* object_ptr_7;
    u16 int_value_52;
    u16 int_value_53;
    u16 int_value_54;
    u32 int_value_55;
    u32 int_value_56;
    u32 int_value_57;
    u32 int_value_58;
    u32 int_value_59;
    u32 int_value_60;
    u32 int_value_61;
    u32 int_value_62;
    u32 int_value_63;
    u32 int_value_64;
    u32 int_value_65;
    u32 int_value_66;
    u8 int_value_67;
    u8 int_value_68;
    u8 int_value_69;
    u8 int_value_70;
    void* hero_part_2;
    void* hero_part_3;
    void* hero_part_4;
    VoicePoolRow *sound_voice;
    void* hero_part_5;
    VoicePoolRow *sound_voice_2;
    VoicePoolRow *sound_voice_3;
    Moby *hero_moby;
    VoicePoolRow *sound_voice_4;
    void* object_ptr_8;
    void* object_ptr_9;
    void* object_ptr_10;
    Moby *hero_moby_2;
    void* hero_local;
    f32 turn_angle;
    f32 gauge_angle;
    f32 min_distance;
    Hero *hero_record;
    void* object_ptr_11;
    void* hero_part_6;
    void* hero_part_7;
    void* hero_part_8;
    void* hero_part_9;
    void* hero_part_10;
    void* hero_part_11;
    void* hero_part_12;
    void* hero_part_13;
    void* hero_part_14;
    void* hero_part_15;
    void* hero_part_16;
    void* hero_part_17;
    void* hero_part_18;
    void* hero_part_19;
    void* hero_part_20;
    void* hero_part_21;
    void* object_ptr_12;
    void* object_ptr_13;
    void* hero_part_22;
    void* object_ptr_14;
    void* hero_part_23;
    void* hero_part_24;
    Moby *hero_moby_3;
    void* object_ptr_15;
    void* object_ptr_16;
    void* object_ptr_17;
    Moby *hero_moby_4;
    Moby *hero_moby_5;
    Moby *object_ptr_18;
    void* hero_part_25;
    void* object_ptr_19;
    void* object_ptr_20;
    void* hero_part_26;
    void* object_ptr_21;
    void* object_ptr_22;
    void* object_ptr_23;
    void* hero_part_27;
    void* hero_part_28;
    void* object_ptr_24;

    hero_word_3 = g_hero.state.step;
    hero_moby_2 = g_hero.moby;
    int_value_5 = (s32) (hero_moby_2->next_seq);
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
        int_value_56 = g_hero.state.current;
        if ((int_value_56 == HERO_STATE_LOOK) || (int_value_56 == HERO_STATE_LOOK_WITH_WEAPON)) {
            if (g_hero.hide_hero != 0) {
                (*(VecQuad*)vec0) = 0;
                vec0[0] = 1.0f;
                matrix_mul_vec3((s32) g_hero.motion.move_dir, (s32)((VecQuad*)vec0), (s32)&g_hero_matrix_source[0x218]);
                g_hero.motion.move_yaw = ((HeroView *)g_hero_matrix_source)->f[0];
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
            if ((g_hero.stick_magnitude > 0.2f) || (int_value_68 = (*(u8*)((s8 *)((char *)g_hero.moby) + 0x43)), (int_value_68 == 0xE)) || (int_value_68 == 0xF)) {
                if (g_hero.state.current == HERO_STATE_CROUCH) {
                    hero_steer_heading(0, 0.002f, 0.07f, 0.1163553f);
                }
                if (math_fabs(g_hero.motion.yaw_rate) > 0.0058177654f) {
                    int_value_10 = g_hero.motion.yaw_rate < 0.0f;
                    int_value_10 += 0xE;
                    if ((*(u8*)((s8 *)((char *)g_hero.moby) + 0x43)) != int_value_10) {
                        set_hero_animation(int_value_10, 0, 5.0f);
                    }
                    abs_value = math_fabs(g_hero.motion.yaw_rate) * 18.093401f;
                    g_hero.anim_speed = abs_value;
                    if (abs_value < 0.55f) {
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
            int_value_65 = g_hero.state.current;
            g_hero.target_speed = 0.0f;
            if (int_value_65 == HERO_STATE_STOP) {
                hero_value_33 = g_hero.motion.move_slope + 1.0f;
                if (hero_value_33 > 1.0f) {
                    hero_value_33 = 1.0f;
                }
                hero_moby = g_hero.moby;
                float_value_53 = hero_value_33 * 0.0075000003f;
                g_hero.stop_decel = float_value_53;
                if ((hero_moby->seq) == (hero_moby->next_seq)) {
                    hero_value_37 = g_hero.motion.flat_speed / float_value_53;
                    if ((hero_value_37 > 5.0f) && ((f32) (hero_moby->next_frame) < 5.5f)) {
                        AdjustHeroAnimationSpeedForTargetFrame(13.0f, hero_value_37, 0.5f, -1.0f);
                        if (g_hero.anim_speed > 1.1f) {
                            g_hero.anim_speed = 1.1f;
                        }
                    } else if ((f32) (*(u8*)((s8 *)((char *)g_hero.moby) + 0x41)) > 6.5f) {
                        g_hero.anim_speed = 1.0f;
                    }
                }
            } else if (int_value_65 == HERO_STATE_CROUCH) {
                float_value_53 = 0.0075000003f;
                if (g_hero.on_ice_ground != 0) {
                    float_value_53 = 0.00047222225f;
                }
            } else {
                float_value_53 = 0.004916667f;
            }
            hero_approach_speed(0.0f, float_value_53);
            vec_clear_128((s32)g_hero.motion.velocity);
            hero_shrink_vector_by_amount(float_value_53);
            if ((g_hero.on_magnet_ground != 0) && (g_status_flag_b[3] != 0)) {
                int_value_30 = (s32)g_hero.motion.velocity;
                if (g_hero.ground_distance > 0.2f) {
                    hero_apply_mode_transform(int_value_30, int_value_30 + 0x30, 0.0061111115f);
                } else {
                    hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.015000001f);
                    if (g_hero.ground_moby != 0) {
                        qcopy(g_hero.motion.pos, g_hero.ground_point);
                        g_hero.ground_distance = 0.0f;
                        g_hero.air_frames = 0;
                    }
                }
            } else {
                ClipHeroVelocityAtWall(0);
                if (g_hero.air_frames == 0) {
                    hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.015000001f);
                } else {
                    hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.0069444445f);
                    hero_cancel_velocity_into_wall();
                }
            }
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
            hero_word_15 = g_hero.sound_slots[5];
            if (hero_word_15 != -1) {
                sound_voice_4 = VOICE_ROW(hero_word_15);
                if (((s32)sound_voice_4->voice.moby) == g_hero.moby) {
                    if ((sound_voice_4->voice.state) != VOICE_FREE) {
                        snd_stop_voice(hero_word_15);
                    }
                }
            }
            g_hero.sound_slots[5] = -1;
        }
        if (g_hero.splash_effect_timer != 0) {
            FastDecTimer((s32) &g_hero.splash_effect_timer);
            hero_word_7 = (s32) ((u16) g_hero.splash_effect_timer << 0x10) >> 0x12;
            EmitHeroRandomizedMotionEffects((hero_word_7 >= 9) ? 8 : hero_word_7, 0, 0);
        }
        if ((g_hero.state.current == HERO_STATE_SWIM) && (g_hero.anim_changing == 0)) {
            hero_value_13 = g_hero.anim_frame;
            if (hero_value_13 > 0.0f) {
                if (hero_value_13 < 10.0f) {
                    EmitHeroRandomizedMotionEffects(4, 1, 0);
                }
            }
        }
        if (g_hero.state.current == HERO_STATE_SWIM_IDLE) {
            if (g_hero.state.prev == HERO_STATE_HYDRO_PACK_DASH) {
                hero_word_31 = g_hero.state_timer;
                if (hero_word_31 < 0xF) {
                    EmitHeroRandomizedMotionEffects(((s32) (0x14 - hero_word_31) / 3) + 1, 1, 0);
                }
            }
        }
        hero_word_32 = g_hero.state.step;
        if (hero_word_32 == 1) {
            if (g_hero.state_timer == hero_word_32) {
                part_emit_hero_dust_and_debris(3, 0x10, 0);
                if (g_ripple_water_surface != 0) {
                    RippleDisturb(g_ripple_water_surface, g_ripple_water_grid, 0, g_hero.motion.pos[0], g_hero.motion.pos[1], 0.4f, -0.3f);
                }
                g_hero.splash_effect_timer = 0x46;
            }
            hero_word_23 = g_hero.swim_enter_frames + 1;
            g_hero.swim_enter_frames = hero_word_23;
            if (hero_word_23 >= 0x29) {
                g_hero.state.step = 0;
            }
        }
        stick_turn = 0.011635531f;
        stick_turn += (g_pad_state.analog[11] > g_pad_state.analog[10] ? g_pad_state.analog[11] : g_pad_state.analog[10]) * 0.008726647f;
        float_value_45 = 0.0f;
        min_value = 0.2f;
        if ((((((PadDwords *)&g_pad_state)->held_pressed.l & (PAD_CROSS | PAD_SQUARE)) == 0x80)) || (g_hero.state.step == 1)) {
            hero_value_35 = g_pad_state.analog[11] * 1.5f;
            if (hero_value_35 > 1.0f) {
                hero_value_35 = 1.0f;
            }
            if (hero_value_35 < min_value) {
                hero_value_35 = min_value;
            }
            if (g_pad_state.model != 0x79) {
                int_value_8 = g_hero.swim_square_hold_frames + 1;
                g_hero.swim_cross_hold_frames = 0U;
                hero_value_35 = ((f32) (s16) int_value_8 * 0.025f) + 0.5f;
                g_hero.swim_square_hold_frames = (u16) int_value_8;
                if (hero_value_35 > 1.0f) {
                    hero_value_35 = 1.0f;
                }
            }
            if ((g_hero.state.step == 1) && (hero_value_35 < 0.35f)) {
                hero_value_35 = 0.35f;
            }
            float_value_45 = hero_value_35 * 1.361357f;
        } else if ((s32) ((PadDwords *)&g_pad_state)->held_pressed.l & PAD_CROSS) {
            hero_value_34 = g_pad_state.analog[10] * 1.5f;
            if (hero_value_34 > 1.0f) {
                hero_value_34 = 1.0f;
            }
            if (hero_value_34 < min_value) {
                hero_value_34 = min_value;
            }
            if (g_pad_state.model != 0x79) {
                anim_counter = g_hero.swim_cross_hold_frames + 1;
                g_hero.swim_square_hold_frames = 0U;
                g_hero.swim_cross_hold_frames = anim_counter;
                hero_value_34 = ((f32) (s16) anim_counter * 0.025f) + 0.5f;
                if (hero_value_34 > 1.0f) {
                    hero_value_34 = 1.0f;
                }
            }
            if ((f32) g_hero.underwater_air < 1500.0f) {
                hero_value_34 = 1.0f;
            }
            float_value_45 = hero_value_34 * -1.361357f;
        } else {
            g_hero.swim_cross_hold_frames = 0U;
            g_hero.swim_square_hold_frames = 0U;
        }
        if ((s32) ((PadDwords *)&g_pad_state)->held_pressed.l & PAD_CROSS) {
            g_hero.jump_button_frames = (u16) (g_hero.jump_button_frames + 1);
            if (g_pad_state.analog[10] > 0.75f) {
                int_value_7 = g_hero.swim_hard_press_frames + 1;
                g_hero.swim_hard_press_frames = int_value_7;
                if ((s16) int_value_7 >= 0x5B) {
                    int_value_53 = ((HeroView *)g_progress_statistics)->uh[0x84/2];
                    if (int_value_53 <= 0xFFFEU) {
                        ((HeroView *)g_progress_statistics)->uh[0x84/2] = (u16) (int_value_53 + 1);
                    }
                }
                int_value_18 = (*(s32*)&g_frame_counter);
                if ((u32) ((HeroView *)g_progress_statistics)->u[0x88/4] < (u32) int_value_18) {
                    ((HeroView *)g_progress_statistics)->u[0x88/4] = (u32) int_value_18;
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
            if ((g_frame_l18_counter - *(s32 *)((char *)(u8 *)hero_ptr + 0xA54)) < 0x46) {
                (hero_ptr->swim_cross_tap_count)++;
            }
            *(s32 *)((char *)(u8 *)hero_ptr + 0xA54) = g_frame_l18_counter;
        }
        if ((s16) g_hero.jump_button_frames >= 0x47) {
            g_hero.swim_cross_tap_count = 0;
        }
        if ((s32) ((PadDwords *)&g_pad_state)->held_pressed.l & PAD_SQUARE) {
            g_hero.swim_cross_tap_count = 0;
        }
        if (g_hero.state.current == HERO_STATE_SWIM_IDLE) {
            float_value_45 = 0.0f;
        }
        hero_value_18 = g_hero.motion.rot[1];
        math_approach_with_velocity((s32) &g_hero.motion.rot[1], float_value_45, (s32) ((char *)&g_hero + 0xA28), 0.015f, 0.2f, stick_turn, 0);
        hero_value_24 = fast_subtract_rotations(g_hero.motion.rot[1], hero_value_18);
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
        hero_value_45 = g_hero.stick_magnitude;
        if (((s32) ((PadDwords *)&g_pad_state)->held_pressed.l & (PAD_CROSS | PAD_SQUARE)) || (g_hero.state.step == 1)) {
            if (hero_value_45 < 1.0f) {
                hero_value_45 = 1.0f;
            }
        }
        if (g_hero.stick_magnitude > 0.15f) {
            float_value_32 = 0.35f;
            if (g_hero.state.current == HERO_STATE_HYDRO_PACK_DASH) {
                float_value_32 = 0.4f;
            }
            if (hero_value_45 < float_value_32) {
                hero_value_45 = float_value_32;
            }
        }
        if ((g_hero.state.current != HERO_STATE_HYDRO_PACK_DASH) || !((s32) ((PadDwords *)&g_pad_state)->held_pressed.l & (PAD_R2 | PAD_R1))) {
            g_hero.target_speed = (f32) (g_hero.target_speed * hero_value_45);
        }
        if (fast_dec_word_timer((s32)&g_hero.puff_timer) != 0) {
            hero_record = &g_hero;
            moby_transform_joint_to_world((s32) g_hero.moby, 4, (s32)((VecQuad*)vec0));
            (*(VecQuad*)vec20) = 0;
            vec20[0] = 0.4f;
            matrix_mul_vec3((s32) ((VecQuad*)vec20), (s32) ((VecQuad*)vec20), (s32) g_hero.moby->rot_rows);
            FastVecAdd((s32)((VecQuad*)vec0), (s32)((VecQuad*)vec0), (s32) ((VecQuad*)vec20));
            qcopy(vec10, g_hero.motion.displacement);
            vec_scale_to_length((s32) ((VecQuad*)vec20), (s32) ((VecQuad*)vec20), 0.025000002f);
            FastVecAdd((s32) ((VecQuad*)vec10), (s32) ((VecQuad*)vec10), (s32) ((VecQuad*)vec20));
            vec10[2] += 0.033333335f;
            part_spawn_bubble((s32)((VecQuad*)vec0), (s32) ((VecQuad*)vec10), 25200.0f, -1.0f);
            if ((f32) math_random_int_below(0x64) < 40.0f) {
                int_value_31 = 4;
                int_value_34 = 0xB;
            } else {
                int_value_31 = 0x28;
                int_value_34 = 0x5A;
            }
            hero_record->puff_timer = math_random_int_range(int_value_31, int_value_34);
        }
        if (g_hero.state.current == HERO_STATE_HYDRO_PACK_DASH) {
            if (FastDecTimer((s32) &g_hero.pack_particle_timer) != 0) {
                object_ptr_14 = g_hero.items[3].moby;
                if (object_ptr_14 != 0) {
                    if ((*(s16*)((s8 *)(object_ptr_14) + 0xAA)) == 0x261) {
                        for (int_value_37 = 0; int_value_37 < 4; int_value_37++) {
                            moby_transform_joint_to_world((s32) object_ptr_14, int_value_37 % 2, (s32)((VecQuad*)vec0));
                            (*(VecQuad*)vec20) = 0;
                            vec20[0] = -0.15f;
                            matrix_mul_vec3((s32) ((VecQuad*)vec20), (s32) ((VecQuad*)vec20), (s32) g_hero.moby->rot_rows);
                            FastVecAdd((s32)((VecQuad*)vec0), (s32)((VecQuad*)vec0), (s32) ((VecQuad*)vec20));
                            vec0[0] += math_random_float_range(0.0f, 0.03f);
                            vec0[1] += math_random_float_range(0.0f, 0.03f);
                            vec0[2] += math_random_float_range(0.0f, 0.03f);
                            qcopy(vec10, g_hero.motion.displacement);
                            vec_add_offset((s32) ((VecQuad*)vec10), (s32) ((VecQuad*)vec10), -0.012500001f, g_hero.motion.rot[2], g_hero.motion.rot[1]);
                            g_hero.pack_particle_timer = FloatToInt((0.116666675f - g_hero.ground_speed) * 42.85714f);
                            part_spawn_bubble((s32)((VecQuad*)vec0), (s32) ((VecQuad*)vec10), math_random_float_range(6300.0f, 9450.0f), -1.0f);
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
        angle_8 = FastAddRotations(-g_hero.motion.rot[1], 0.0f);
        int_value_57 = g_hero.state.current;
        if (int_value_57 == HERO_STATE_HYDRO_PACK_DASH) {
            vec_build_spherical_offset((s32) g_hero.motion.velocity, g_hero.ground_speed, g_hero.motion.rot[2], angle_8);
        } else if (int_value_57 == HERO_STATE_SWIM) {
            hero_value_36 = g_hero.ground_speed * math_blend_table_entries_by_clock((s32)g_hero_l18_blend_table, 0x1E) * 5.0f;
            if ((g_hero.state.prev == HERO_STATE_HYDRO_PACK_DASH) && (g_hero.state_timer < 0xF) && (hero_value_36 < 0.075f)) {
                hero_value_36 = 0.075f;
            }
            vec_build_spherical_offset((s32)g_hero.motion.velocity, hero_value_36, g_hero.motion.rot[2], angle_8);
        } else if (int_value_57 == HERO_STATE_SWIM_IDLE) {
            length = FastVecLength((s32) g_hero.motion.momentum);
            if (g_hero.state.prev == HERO_STATE_HYDRO_PACK_DASH) {
                ApproachValue((s32) &length, 0.0f, 0.0022222223f);
            } else {
                ApproachValue((s32) &length, 0.0f, 0.0011111111f);
            }
            vec_scale_to_length((s32)g_hero.motion.momentum, (s32)g_hero.motion.momentum, length);
            qcopy(g_hero.motion.velocity, g_hero.motion.momentum);
        }
        ClipHeroVelocityAtWall(0);
        trig_12 = g_hero.swim_yaw_rate * FastCos(angle_8) * -7.0f;
        math_approach_with_velocity((s32) g_hero.motion.rot, trig_12, (s32) ((char *)&g_hero + 0xA24), 0.007f, 0.17f, 0.020362178f, 0);
        cam_set_limits_second(0.009f, 0.22f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        float_value_24 = hero_value_24 * 47.0f;
        ((HeroView *)g_hero_l18_motion_params)->f[0x114/4] = float_value_24;
        ((HeroView *)g_hero_l18_motion_params)->f[0x118/4] = (f32) (trig_12 * 1.5f);
        ((HeroView *)g_hero_l18_motion_params)->f[0x110/4] = (f32) (trig_12 * 1.4f);
        if (float_value_24 > 0.8726647f) {
            ((HeroView *)g_hero_l18_motion_params)->f[0x114/4] = 0.8726647f;
        } else if (float_value_24 < -0.8726647f) {
            ((HeroView *)g_hero_l18_motion_params)->f[0x114/4] = -0.8726647f;
        }
        float_value_17 = hero_value_24 * 40.0f;
        float_value_11 = trig_12 * 1.1f;
        ((HeroView *)g_hero_l18_motion_params)->f[0x364/4] = 0.03f;
        ((HeroView *)g_hero_l18_motion_params)->f[0x368/4] = 0.22f;
        ((HeroView *)g_hero_l18_motion_params)->f[0x324/4] = float_value_17;
        ((HeroView *)g_hero_l18_motion_params)->f[0x328/4] = float_value_11;
        ((HeroView *)g_hero_l18_motion_params)->f[0x414/4] = 0.03f;
        ((HeroView *)g_hero_l18_motion_params)->f[0x418/4] = 0.22f;
        ((HeroView *)g_hero_l18_motion_params)->f[0x3D4/4] = float_value_17;
        ((HeroView *)g_hero_l18_motion_params)->f[0x3D8/4] = float_value_11;
        break;
    case HERO_STATE_SWIM_HURT:                                      /* switch 1 */
        hero_word_8 = 0xA - ((s32) g_hero.state_timer / 3);
        hero_part_12 = g_hero.motion.velocity;
        EmitHeroRandomizedMotionEffects((hero_word_8 >= 9) ? 8 : hero_word_8, 0, 0);
        g_hero.motion.velocity[2] = 0.0f;
        func_L00_002EE4D8((s32) hero_part_12, (s32) hero_part_12, vec_length_xy((s32) hero_part_12) * 0.92f);
        ClipHeroVelocityAtWall(0);
        break;
    case HERO_STATE_WATER_SURFACE_HURT:                                      /* switch 1 */
        part_spawn_jittered_after_delay(0xF, 0x1E);
        g_hero.motion.velocity[2] = 0.0f;
        func_L00_002EE4D8((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, vec_length_xy((s32)g_hero.motion.velocity) * 0.92f);
        ClipHeroVelocityAtWall(0);
        hero_update_height_offset();
        break;
    case HERO_STATE_DROWN:                                      /* switch 1 */
    case HERO_STATE_DYING_UNDERWATER:                                      /* switch 1 */
        length_2 = FastVecLength((s32)g_hero.motion.momentum);
        ApproachValue((s32) &length_2, 0.0f, 0.0011111111f);
        vec_scale_to_length((s32)g_hero.motion.momentum, (s32)g_hero.motion.momentum, length_2);
        qcopy(g_hero.motion.velocity, g_hero.motion.momentum);
        if (fast_dec_word_timer((s32) (((void*)((char *)&g_hero + 0x160)) + 0x8D0)) == 2) {
            hero_part_20 = ((void*)((char *)&g_hero + 0x160)) - 0x160;
            moby_transform_joint_to_world((*(s32*)((s8 *)(hero_part_20) + 0x2290)), 4, (s32)((VecQuad*)vec0));
            (*(VecQuad*)vec20) = 0;
            vec20[0] = 0.4f;
            matrix_mul_vec3((s32) ((VecQuad*)vec20), (s32) ((VecQuad*)vec20), (*(s32*)((s8 *)(hero_part_20) + 0x2290)) + 0xC0);
            FastVecAdd((s32)((VecQuad*)vec0), (s32)((VecQuad*)vec0), (s32) ((VecQuad*)vec20));
            qcopy(vec10, g_hero.motion.displacement);
            vec_scale_to_length((s32) ((VecQuad*)vec20), (s32) ((VecQuad*)vec20), 0.025000002f);
            FastVecAdd((s32) ((VecQuad*)vec10), (s32) ((VecQuad*)vec10), (s32) ((VecQuad*)vec20));
            vec10[2] += 0.033333335f;
            part_spawn_bubble((s32)((VecQuad*)vec0), (s32) ((VecQuad*)vec10), 25200.0f, -1.0f);
            int_value_19 = (*(s32*)((s8 *)(hero_part_20) + 0x1B8));
            if (int_value_19 < 0x28) {
                random_limit = 5;
                int_value_42 = math_random_int_range(2, random_limit) + ((s32) (*(s32*)((s8 *)(hero_part_20) + 0x1B8)) / random_limit);
                goto block_224;
            }
            if (int_value_19 >= 0x47) {
                int_value_42 = math_random_int_range(0xA, 0x14);
block_224:
                (*(s32*)((s8 *)(hero_part_20) + 0xA30)) = int_value_42;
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
            hero_word_9 = g_hero.splash_effect_timer >> 3;
            EmitHeroRandomizedMotionEffects((hero_word_9 >= 7) ? 6 : hero_word_9, 0, 0);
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
            hero_value_21 = g_hero.ground_speed * math_blend_table_entries_by_clock((s32)g_hero_l18_blend_table, 0x1E) * 5.5f;
            g_hero.motion.velocity[0] = (f32) (FastCos(g_hero.motion.rot[2]) * hero_value_21);
            trig_8 = FastSin(g_hero.motion.rot[2]) * hero_value_21;
            g_hero.motion.velocity[2] = 0.0f;
            g_hero.motion.velocity[1] = trig_8;
        } else {
            g_hero.ground_speed = 0.0f;
            vec_clear_128((s32)g_hero.motion.velocity);
        }
        if ((g_hero.state.current == HERO_STATE_WATER_SURFACE_MOVE) && (g_hero.anim_changing == 0)) {
            hero_value_14 = g_hero.anim_frame;
            if ((hero_value_14 > 0.0f) && (hero_value_14 < 10.0f)) {
                EmitHeroRandomizedMotionEffects(4, 1, 0);
            }
        }
        hero_shrink_vector_by_amount(0.0011666666f);
        ClipHeroVelocityAtWall(0);
        hero_update_height_offset();
        break;
    case HERO_STATE_BIKE_85:                                      /* switch 1 */
        object_ptr_9 = g_hero.ship_moby;
        qcopy(g_hero.motion.pos, (u8 *)object_ptr_9 + 0x10);
        qcopy(g_hero.motion.rot, (u8 *)object_ptr_9 + 0xF0);
        break;
    case HERO_STATE_WAIT_FOR_ITEM_RELEASE_THEN_IDLE:                                      /* switch 1 */
        queued_anim = -1;
        queued_blend = 0;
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
        if ((queued_anim != -1) && ((*(u8*)((s8 *)((char *)g_hero.moby) + 0x42)) != 0x36)) {
            set_hero_animation(queued_anim, 0, (f32) queued_blend);
        } else {
            hero_moby_5 = g_hero.moby;
            if (((hero_moby_5->anim_flags) & 2) && ((hero_moby_5->seq) == 0x36)) {
                set_hero_animation(hero_get_screen_id(0), 0, 5.0f);
            }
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
        object_ptr = g_hero.grapple_target;
        if (object_ptr != 0) {
            g_hero.motion.move_yaw = fast_arc_tan((*(f32*)((s8 *)(object_ptr) + 0x10)) - (hero_moby_2->position[0]), (*(f32*)((s8 *)(object_ptr) + 0x14)) - (hero_moby_2->position[1]));
            hero_steer_heading(0, 0.02f, 0.15f, 0.10471977f);
        }
        break;
    case HERO_STATE_GRAPPLE_PULL:                                      /* switch 1 */
        qcopy(vec0, g_hero.grapple_target->position);
        length_8 = fast_vec_dist((s32) g_hero.motion.pos, (s32)((VecQuad*)vec0));
        g_hero.grapple_distance = length_8;
        g_hero.target_arrival_frames = 60.0f;
        if (g_hero.grapple_pull_speed > 0.0f) {
            g_hero.target_arrival_frames = (f32) (length_8 / g_hero.motion.full_speed);
        }
        hero_word_24 = g_hero.state.step;
        if (hero_word_24 == 0) {
            ApproachValue((s32) &g_hero.grapple_pull_speed, 0.45000002f, 0.022222223f);
            object_ptr_15 = g_hero.grapple_target;
            angle_13 = fast_arc_tan((*(f32*)((s8 *)(object_ptr_15) + 0x10)) - (hero_moby_2->position[0]), (*(f32*)((s8 *)(object_ptr_15) + 0x14)) - (hero_moby_2->position[1]));
            if (g_hero.platform_moby != 0) {
                if (FastDiffRots(g_hero.motion.rot[2], angle_13) > 1.5707964f) {
                    angle_13 = FastAddRotations(angle_13, 3.1415927f);
                }
            }
            g_hero.motion.move_yaw = angle_13;
            hero_steer_heading(0, 0.03f, 0.15f, 0.12217307f);
        } else if (hero_word_24 == 1) {
            ApproachValue((s32) &g_hero.grapple_pull_speed, 0.0f, 0.011666667f);
        }
        if ((math_solve_quadratic((s32) &float_value_2, (s32) &float_value_3, -0.0058333334f, g_hero.grapple_pull_speed, 1.9f - g_hero.grapple_distance) > 0) && (float_value_2 > 0.0f)) {
            g_hero.target_arrival_frames = float_value_2;
            g_hero.state.step = 1;
        }
        g_hero.unk_226 = 3;
        if (g_hero.target_arrival_frames < 20.0f) {
            g_hero.grapple_pull_ending = 1;
        }
        if (g_hero.grapple_pull_ending != 0) {
            StepAngleTowardTarget((s32) &g_hero.motion.rot[1], 0, 0.0f, 0.06399541f);
        } else {
            turn_angle = FastAddRotations(-fast_arc_tan(vec_distance_xy((s32) g_hero.motion.pos, (s32)((VecQuad*)vec0)), vec0[2] - g_hero.motion.pos[2]), 1.5707965f);
            StepAngleTowardTarget((s32) &g_hero.motion.rot[1], 0, turn_angle, 0.10762865f);
        }
        vec20[0] = FastCos(FastAddRotations(g_hero.motion.rot[2], -1.5707965f)) * -0.57f;
        trig_9 = FastSin(FastAddRotations(g_hero.motion.rot[2], -1.5707965f)) * -0.57f;
        vec20[2] = 0;
        vec20[1] = trig_9;
        FastVecAdd((s32) ((VecQuad*)vec20), (s32) ((VecQuad*)vec20), (s32) g_hero.motion.pos);
        FastVecSub((s32) ((VecQuad*)vec10), (s32) g_hero.grapple_target->position, (s32) ((VecQuad*)vec20));
        vec_scale_to_length((s32) g_hero.motion.velocity, (s32) ((VecQuad*)vec10), g_hero.grapple_pull_speed);
        hero_value_4 = g_hero.target_arrival_frames;
        if (hero_value_4 < 30.0f) {
            g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - ((30.0f - hero_value_4) * 0.008055556f));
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
    case HERO_STATE_GRAPPLE_SWING:                                      /* switch 1 */
        if ((g_hero.anim_flags & 2) && ((hero_moby_2->next_seq) == 0x34)) {
            set_hero_animation(0x35, 0xA, 12.0f);
            g_hero.anim_speed = 0.3f;
        }
        object_ptr_18 = g_hero.swing_target_moby;
        hero_value_25 = g_hero.motion.velocity[2];
        if (object_ptr_18 != 0) {
            object_ptr_16 = (object_ptr_18->pvars);
            if ((object_ptr_16 != 0) && ((*(s32*)((s8 *)(object_ptr_16) + 0x34)) != 0)) {
                angle_14 = (object_ptr_18->rot[2]);
                if (FastDiffRots(angle_14, g_hero.motion.rot[2]) > 90.0f) {
                    angle_14 = FastAddRotations(angle_14, 3.1415927f);
                }
                math_approach_with_velocity((s32) &g_hero.swing_yaw, angle_14, (s32) &g_hero.swing_yaw_vel, 0.02f, 0.3f, 0.0f, 0);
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
        angle_4 = fast_arc_tan(vec0[2], vec0[0]);
        vec10[1] = angle_4;
        math_approach_with_velocity((s32) &g_hero.motion.rot[1], angle_4, (s32) &g_hero.motion.rot_spring_vel[1], 0.04f, 0.2f, 0.15998854f, 0);
        math_approach_with_velocity((s32) g_hero.motion.rot, vec10[0], (s32) g_hero.motion.rot_spring_vel, 0.04f, 0.2f, 0.15998854f, 0);
        int_value_40 = g_hero.motion.pos[2] < (*(f32*)((s8 *)((char *)g_hero.swing_target_moby) + 0x18));
        if (g_hero.swing_hooked != 0) {
            if ((int_value_40 != 0) && (g_hero.state_timer >= 0x29) && (g_hero.stick_magnitude > 0.25f)) {
                hero_resolve_stick_direction(1.0f, 0);
                hero_value_40 = g_hero.stick_magnitude * 0.0035f;
                if (hero_value_40 > 0.083333336f) {
                    hero_value_40 = 0.083333336f;
                }
                vec30[0] = FastCos(g_hero.motion.move_yaw) * hero_value_40;
                trig_10 = FastSin(g_hero.motion.move_yaw) * hero_value_40;
                hero_part_2 = g_hero.motion.velocity;
                (*(s32*)&vec30[2]) = 0;
                vec30[1] = trig_10;
                FastVecAdd((s32) hero_part_2, (s32) hero_part_2, (s32) ((VecQuad*)vec30));
            }
            if (g_hero.swing_hooked != 0) {
                hero_part_21 = &g_hero.motion;
                if ((vec_distance_xy((s32) hero_part_21, (s32) g_hero.swing_target_moby->position) < (g_hero.swing_rest_length * 1.57f)) || (g_hero.ground_distance > 1.5f)) {
                    hero_part_13 = g_hero.motion.velocity;
                    hero_apply_mode_transform((s32) hero_part_13, (s32) g_hero.motion.displacement, 0.011111111f);
                    if ((g_hero.swing_entry_push != 0) && (cam_get_view_space_height((s32) hero_part_13) > 0.0f)) {
                        FastVecSub((s32) ((VecQuad*)vec30), (s32) hero_part_21, (s32) g_hero.swing_target_moby->position);
                        hero_apply_mode_transform((s32) hero_part_13, (s32) hero_part_13, 0.015833333f);
                    }
                }
                length_12 = FastVecLength((s32)g_hero.motion.velocity) * 0.00025f;
                FastVecScale((s32) ((VecQuad*)vec30), (s32)g_hero.motion.velocity, -1.0f);
                vec_scale_to_length((s32) ((VecQuad*)vec30), (s32) ((VecQuad*)vec30), length_12);
                FastVecAdd((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, (s32) ((VecQuad*)vec30));
            }
        }
        object_ptr_17 = g_hero.swing_target_moby;
        if (object_ptr_17 != 0) {
            object_ptr_11 = (*(void**)((s8 *)(object_ptr_17) + 0x68));
            hero_part_14 = g_hero.motion.velocity;
            if (object_ptr_11 != 0) {
                length_9 = FastVecLength((s32) hero_part_14);
                float_value_12 = (*(f32*)((s8 *)(object_ptr_11) + 0xC));
                float_value_4 = length_9;
                if (float_value_12 < length_9) {
                    ApproachValue((s32) &float_value_4, float_value_12, 0.004166667f);
                    vec_scale_to_length((s32) hero_part_14, (s32) hero_part_14, float_value_4);
                }
            }
        }
        angle = FastAddRotations(g_hero.motion.rot[2], -1.5707965f);
        hero_part_24 = &g_hero.motion;
        hero_part_23 = g_hero.motion.velocity;
        vec_d0[0] = FastCos(angle) * 0.15f;
        trig = FastSin(angle) * 0.15f;
        (*(s32*)&vec_d0[2]) = 0;
        vec_d0[1] = trig;
        FastVecAdd((s32) vec_d0, (s32) vec_d0, (s32) hero_part_24);
        FastVecAdd((s32) ((VecQuad*)vec30), (s32) vec_d0, (s32) hero_part_23);
        FastVecSub((s32) ((VecQuad*)vec_c0), (s32) ((VecQuad*)vec30), (s32) g_hero.swing_target_moby->position);
        vec_scale_to_length((s32) ((VecQuad*)vec_c0), (s32) ((VecQuad*)vec_c0), g_hero.swing_length);
        FastVecAdd((s32) ((VecQuad*)vec30), (s32) g_hero.swing_target_moby->position, (s32) ((VecQuad*)vec_c0));
        FastVecSub((s32) hero_part_23, (s32) ((VecQuad*)vec30), (s32) vec_d0);
        hero_value_22 = g_hero.swing_length;
        math_spring_float_to_goal((s32) &g_hero.swing_length, (s32) &g_hero.swing_length_vel, g_hero.swing_rest_length, g_hero.swing_rope_spring_k, g_hero.swing_rope_damping, g_hero.swing_rope_max_speed);
        hero_value_23 = g_hero.swing_length - hero_value_22;
        if (g_hero.swing_length < FastVecLength((s32) ((VecQuad*)vec_c0))) {
            vec_scale_to_length((s32) ((VecQuad*)vec_c0), (s32) ((VecQuad*)vec_c0), hero_value_23);
            FastVecAdd((s32) hero_part_24, (s32) hero_part_24, (s32) ((VecQuad*)vec_c0));
        }
        if ((g_hero.swing_entry_push != 0) && (int_value_40 != 0)) {
            min_distance = 0.23333335f;
            length_4 = vec_length_xy((s32) hero_part_23);
            float_value_5 = length_4;
            if (length_4 < min_distance) {
                math_spring_float_to_goal((s32) &float_value_5, (s32) &g_hero.swing_push_speed, min_distance, 0.047f, 0.3f, 0.0f);
                vec30[0] = FastCos(g_hero.swing_yaw) * g_hero.swing_push_speed;
                trig_2 = FastSin(g_hero.swing_yaw);
                vec30[2] = 0.0f;
                vec30[1] = trig_2 * g_hero.swing_push_speed;
                FastVecAdd((s32) hero_part_23, (s32) hero_part_23, (s32) ((VecQuad*)vec30));
            }
        }
        if ((g_hero.swing_hooked != 0) && (g_hero.air_frames != 0) && (((hero_value_25 < 0.0f) && (g_hero.motion.velocity[2] > 0.0f)) || (g_hero.swing_anim_dir != 0))) {
            g_hero.swing_entry_push = 0;
            length_13 = square_root(g_hero.swing_rest_length / g_hero.swing_gravity) * 3.1415927f;
            hero_word_6 = g_hero.swing_anim_dir;
            if (hero_word_6 != 0) {
                int_value_43 = hero_word_6 == 1;
            } else {
                (*(VecQuad*)vec30) = *(VecQuad *)g_hero.motion.displacement;
                int_value_43 = hero_get_speed_along_forward((s32) ((VecQuad*)vec30)) > 0.0f;
            }
            if (int_value_43 != 0) {
                if ((hero_moby_2->next_seq) != 0x35) {
                    set_hero_animation(0x35, 6, 17.0f);
                    g_hero.swing_anim_dir = 1;
                } else {
                    hero_moby_4 = g_hero.moby;
                    if ((hero_moby_4->seq) == (hero_moby_4->next_seq)) {
                        AdjustHeroAnimationSpeedForTargetFrame(42.0f, length_13, 0.5f, -1.0f);
                        g_hero.swing_anim_dir = 0;
                    }
                }
            } else if ((hero_moby_2->next_seq) != 0x35) {
                set_hero_animation(0x35, 0x15, 9.0f);
                g_hero.swing_anim_dir = 2;
            } else {
                hero_moby_3 = g_hero.moby;
                if ((hero_moby_3->seq) == (hero_moby_3->next_seq)) {
                    AdjustHeroAnimationSpeedForTargetFrame(12.0f, length_13, 0.5f, -1.0f);
                    g_hero.swing_anim_dir = 0;
                }
            }
        }
        break;
    case HERO_STATE_WRENCH_SLAM:                                      /* switch 1 */
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_l18_state_records[g_hero.attack_record].w[0x18/4])) {
            *(s8 *)((char *)&g_hero + 0x1239) = 2;
        }
        g_hero.target_speed = 0.0f;
        if (g_hero.on_ice_ground != 0) {
            hero_word_10 = (s32)g_hero.melee_target;
            if (hero_word_10 != 0) {
                length_11 = vec_distance_xy((s32) g_hero.motion.pos, hero_word_10 + 0x10);
                int_value_49 = 0;
                if ((g_hero.on_quicksand != 0) || (g_hero.on_deadly_ground != 0) || (g_hero.on_burning_ground != 0)) {
                    int_value_49 = 1;
                }
                if (((length_11 > 2.0f) && (length_11 < 5.0f)) || (int_value_49 != 0)) {
                    g_hero.target_speed = 0.075f;
                }
                hero_approach_speed(0.0011111111f, 0.0011111111f);
                g_hero.motion.velocity[0] = (f32) (FastCos(g_hero.motion.rot[2]) * g_hero.ground_speed);
                g_hero.motion.velocity[1] = (f32) (FastSin(g_hero.motion.rot[2]) * g_hero.ground_speed);
            } else {
                hero_approach_speed(0.00055555557f, 0.00055555557f);
                hero_part_3 = g_hero.motion.velocity;
                cam_set_view_space_vector_length((s32) hero_part_3, (s32) hero_part_3, g_hero.ground_speed);
            }
        } else {
            int_value_38 = 0;
            if ((*(s64 *)&g_hero.ground_type & (0xFFFFULL << 40)) || (g_hero.on_deadly_ground != 0) || (g_hero.ground_distance > 4.0f)) {
                int_value_38 = 1;
            }
            hero_word_11 = (s32)g_hero.melee_target;
            if (hero_word_11 != 0) {
                FastVecSub((s32)((VecQuad*)vec0), hero_word_11 + 0x10, (s32) g_hero.motion.pos);
                view_height_3 = cam_get_view_space_vector_length((s32)((VecQuad*)vec0));
                if (((view_height_3 > 2.0f) && (view_height_3 < 5.0f)) || (int_value_38 != 0)) {
                    g_hero.target_speed = 0.075f;
                }
                hero_approach_speed(0.0069444445f, 0.0069444445f);
                vec_scale_to_length((s32) ((VecQuad*)vec10), (s32)((u8 *)&g_hero), g_hero.ground_speed);
                cam_set_view_space_vector_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0f);
                FastVecAdd((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, (s32) ((VecQuad*)vec10));
            } else {
                if ((int_value_38 != 0) && (g_hero.state_timer < 0x46)) {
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
        hero_value_15 = g_hero.ground_distance;
        float_value_58 = 0.12833333f;
        if (hero_value_15 > 2.25f) {
            float_value_58 = 0.064166665f;
        } else if (hero_value_15 > 1.8f) {
            float_value_58 = 0.08983333f;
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
                ((HeroView *)g_hero_l18_state_extra)->f[0x180/4] = 0.1f;
                ((HeroView *)g_hero_l18_state_extra)->i[0x188/4] = 0x1E;
                g_hero.charge_hit_timer = 0x23;
                ((HeroView *)g_hero_l18_state_extra)->i[0x16C/4] = 0;
            }
        }
        hero_word_25 = g_hero.state_timer;
        frame_limit_3 = 0xE;
        if (hero_word_25 < 9) {
            hero_part_6 = g_hero.motion.velocity;
            view_height = cam_get_view_space_height((s32) hero_part_6);
            ApproachValue((s32) &view_height, float_value_58, 0.041666668f);
            cam_set_view_space_height((s32) hero_part_6, (s32) hero_part_6, view_height);
        } else if (hero_word_25 > frame_limit_3) {
            hero_part_15 = g_hero.motion.velocity;
            hero_apply_mode_transform((s32) hero_part_15, (s32) hero_part_15, 0.036111113f);
            if (cam_get_view_space_height((s32) hero_part_15) < 0.0f) {
                g_hero.slam_descending = 1.0f;
            }
            float_value_55 = -0.6166667f;
            if (g_hero_l18_busy_flag != 0) {
                float_value_55 = -1.1666667f;
            }
            if (cam_get_view_space_height((s32) hero_part_15) < float_value_55) {
                cam_set_view_space_height((s32) hero_part_15, (s32) hero_part_15, float_value_55);
            }
        }
        break;
    case HERO_STATE_WRENCH_THROW:                                      /* switch 1 */
    case HERO_STATE_AIMED_ATTACK:                                      /* switch 1 */
        g_hero.target_speed = 0.0f;
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_l18_state_records[g_hero.attack_record].w[0x18/4])) {
            *(s8 *)((char *)&g_hero + 0x1239) = 2;
        }
        hero_word_33 = (g_hero.state.prev == HERO_STATE_LOOK) && (g_hero.state.prev_timer >= 0x15);
        if (hero_word_33 == 0) {
            if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
                int_value_39 = 0;
                if (g_hero.gravity_mode != HERO_GRAVITY_WORLD_DOWN) {
                    hero_part_7 = g_hero.melee_target_dir;
                    hero_value_41 = hero_get_direction_angle_delta((s32) hero_part_7, 0);
                    hero_value_30 = hero_get_direction_angle_delta((s32) hero_part_7, 1);
                } else {
                    hero_value_41 = fast_subtract_rotations(g_hero.attack_target_yaw, g_hero.motion.rot[2]);
                    hero_value_30 = math_shortest_angle_delta(1, g_hero.attack_target_yaw, g_hero.motion.rot[2]);
                }
                if (hero_value_30 < 4.3633237f) {
                    int_value_39 = 1;
                }
                if (hero_value_41 > 0.0f) {
                    g_hero.anim_speed = (f32) (1.0f / (hero_value_30 + 1.0f));
                }
                g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
                qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
                if (int_value_39 != 0) {
                    hero_steer_heading(1, 0.057f, 0.2f, 0.2821616f);
                } else {
                    hero_steer_heading(0, 0.057f, 0.2f, 0.2821616f);
                }
            } else {
                    int_value_33 = 1;
                    if ((g_hero.state.current == HERO_STATE_AIMED_ATTACK) && (g_hero.state_timer >= 0xC)) {
                        int_value_33 = 0;
                    } else if ((g_hero.anim_changing == 0) && (g_hero.anim_frame > 6.0f)) {
                        int_value_33 = 0;
                    }
                    if (int_value_33 != 0) {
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
                float_value_59 = 0.041666668f;
                angle_7 = FastAddRotations(g_hero.motion.rot[2], 3.1415927f);
                if ((*(s32*)&g_pad_pressed_flags) & 8) {
                    float_value_59 = 0.050000004f;
                }
                g_hero.motion.velocity[0] = (f32) (g_hero.motion.velocity[0] + (FastCos(angle_7) * float_value_59));
                g_hero.motion.velocity[1] = (f32) (g_hero.motion.velocity[1] + (FastSin(angle_7) * float_value_59));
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
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_l18_state_records[g_hero.attack_record].w[0x20/4])) {
            *(s8 *)((char *)&g_hero + 0x1239) = 2;
        }
        if (g_hero.on_ice_ground != 0) {
            hero_steer_reference_point();
            break;
        }
        hero_word_12 = (s32)g_hero.melee_target;
        g_hero.target_speed = 0.0f;
        object_ptr_12 = (g_hero.attack_record * 0x2C) + (s32)g_hero_l18_state_records;
        if ((hero_word_12 != 0) && (g_hero.state_timer < 4)) {
            hero_part_16 = &g_hero.motion;
            length_15 = vec_distance_xy(hero_word_12 + 0x10, (s32) hero_part_16);
            if ((*(s32*)&g_hero_l18_busy_flag) != 0) {
                length_15 = fast_vec_dist((s32)g_hero.melee_target + 0x10, (s32) hero_part_16);
            }
            length_15 = length_15 - 0.5f;
            if (length_15 < 0.0f) {
                length_15 = 0.0f;
            }
            int_value_20 = (*(s32*)((s8 *)(object_ptr_12) + 4));
            if (int_value_20 == 0) {
                float_value_33 = 0.75f;
                float_value_60 = 0.8f;
                float_value_63 = 4.0f;
            } else if (int_value_20 == 1) {
                float_value_33 = 0.6f;
                float_value_60 = 1.7f;
                float_value_63 = 4.0f;
            } else {
                float_value_33 = 1.3f;
                float_value_60 = 1.7f;
                float_value_63 = 1.9f;
            }
            float_value_23 = length_15 - float_value_33;
            if (math_fabs(float_value_23) < (float_value_60 + 3.0f)) {
                float_value_38 = float_value_23 * 1.1111112f;
                if (float_value_63 < float_value_38) {
                    float_value_38 = float_value_63;
                }
                if (float_value_38 > 1.0f) {
                    g_hero.speed_scale = float_value_38;
                }
            }
        }
        int_value_21 = (*(s32*)((s8 *)(object_ptr_12) + 4));
        switch (int_value_21) {
        case 0:
            if (g_hero.anim_frame < 18.0f) {
                g_hero.target_speed = g_hero.speed_scale * 0.07333334f;
            }
            break;
        case 1:
            hero_value_16 = g_hero.anim_frame;
            if ((g_hero.anim_changing != 0) || (hero_value_16 < 9.0f)) {
                if (hero_value_16 > 8.0f) {
                    g_hero.target_speed = g_hero.speed_scale * 0.050000004f;
                } else if (hero_value_16 > 7.0f) {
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
            hero_value_31 = hero_get_direction_angle_delta((s32)g_hero.melee_target_dir, 0);
        } else {
            hero_value_31 = fast_subtract_rotations(g_hero.attack_target_yaw, g_hero.motion.rot[2]);
        }
        abs_value_2 = math_fabs(hero_value_31);
        if (((*(s32*)((s8 *)(object_ptr_12) + 4)) == 1) && (hero_value_31 > 0.0f)) {
            g_hero.anim_speed = (f32) (1.0f / (abs_value_2 + 1.0f));
        }
        g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
        qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
        hero_steer_heading(0, 0.05f, 0.2f, 0.2821616f);
    } else {
        int_value_50 = 1;
        if (((*(s32*)((s8 *)(object_ptr_12) + 4)) == 1) && (g_hero.anim_changing == 0) && (g_hero.anim_frame > 7.0f)) {
            int_value_50 = 0;
        }
        if (int_value_50 != 0) {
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
            hero_part_4 = g_hero.motion.velocity;
            hero_apply_mode_transform((s32) hero_part_4, (s32) hero_part_4, 0.015000001f);
        }
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
            break;
    case HERO_STATE_WALL_BONK:                                      /* switch 1 */
        ApproachValue((s32)&g_hero.ground_speed, 0.0f, 0.006666667f);
        if ((*(s32*)&g_hero_l18_busy_flag) != 0) {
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
        frame_limit = 0xA;
        frame_limit_2 = 0x12;
        hero_word_26 = g_hero.state_timer;
        g_hero.target_speed = 0.0f;
        if (hero_word_26 > frame_limit) {
            if (hero_word_26 < 0x12) {
                g_hero.target_speed = 0.3f;
            }
        }
        if ((g_hero.state_timer == 8) && (g_hero.motion.platform_speed < 0.33333334f)) {
            hero_part_8 = (char *)&g_hero + 0x18E0;
            level_init_pending_slot((s32) g_hero.moby, (s32) hero_part_8);
            level_append_record_to_table((s32) hero_part_8, 0x30, 2, 0.0f);
            level_append_record_to_table((s32) hero_part_8, 0x17, 4, 0.0f);
            level_append_record_to_table((s32) hero_part_8, 0xC, 6, 0.0f);
        }
        follower_mode = (g_hero.state_timer > frame_limit_2) ? 5 : 0;
        moby_update_transform_history_followers((s32) ((char *)&g_hero + 0x18E0), follower_mode);
        if (g_hero.on_ice_ground != 0) {
            hero_word_27 = g_hero.state_timer;
            if ((hero_word_27 > frame_limit) && (hero_word_27 < 0x11) && (g_hero.motion.forward_speed < 0.14166668f)) {
                g_hero.motion.velocity[0] = (f32) (g_hero.motion.velocity[0] + (FastCos(g_hero.motion.rot[2]) * 0.020000001f));
                g_hero.motion.velocity[1] = (f32) (g_hero.motion.velocity[1] + (FastSin(g_hero.motion.rot[2]) * 0.020000001f));
                qcopy(g_hero.motion.resolved_velocity_xy, g_hero.motion.velocity);
            }
            hero_steer_reference_point();
        } else {
            if (g_hero.state_timer > frame_limit) {
                hero_approach_speed(0.05277778f, 0.025f);
            }
            if (g_hero.heading_locked != 0) {
                hero_compute_push_direction(g_hero.attack_target_yaw);
            } else {
                hero_compute_push_direction(99999.0f);
            }
        }
        if (g_hero.state.current == HERO_STATE_WALLOPER_ATTACK) {
            hero_word_28 = g_hero.state_timer;
            if ((hero_word_28 > frame_limit) && (hero_word_28 < 0x16)) {
                object_ptr_13 = g_hero.items[0].moby;
                if (object_ptr_13 != 0) {
                    hero_part_17 = &g_hero.motion;
                    vec30[0] = 2.0f * FastCos(g_hero.motion.rot[2]);
                    vec30[1] = 2.0f * FastSin(g_hero.motion.rot[2]);
                    vec30[2] = 1.3f;
                    make_hit_descriptor((s32)((VecQuad*)vec0), (s32) g_hero.moby, 0x30000, 3.0f, (s32) ((VecQuad*)vec30));
                    (*(u8*)((u8*)vec10+9)) = 3;
                    vec0[3] = HIT_PUSH_MARK;
                    (*(u8*)((u8*)vec10+8)) = 0;
                    angle_9 = g_hero.motion.rot[2];
                    (*(u16*)((u8*)vec10+10)) = (*(u16*)((s8 *)(object_ptr_13) + 0xAA));
                    vec40[0] = FastCos(angle_9) * 0.8f;
                    trig_3 = FastSin(angle_9) * 0.8f;
                    vec40[2] = 0.55f;
                    vec40[1] = trig_3;
                    FastVecAdd((s32) vec40, (s32) vec40, (s32) hero_part_17);
                    part_emit_effects_at_nearby_mobys((s32) object_ptr_13, coll_process_hit(0.8f, (s32) vec40, 0, (s32) object_ptr_13, (s32)((VecQuad*)vec0)));
                    angle_9 = FastAddRotations(g_hero.motion.rot[2], -0.8726647f);
                    vec40[0] = FastCos(angle_9) * 0.8f;
                    trig_4 = FastSin(angle_9) * 0.8f;
                    vec40[2] = 0.55f;
                    vec40[1] = trig_4;
                    FastVecAdd((s32) vec40, (s32) vec40, (s32) hero_part_17);
                    part_emit_effects_at_nearby_mobys((s32) object_ptr_13, coll_process_hit(0.8f, (s32) vec40, 0, (s32) g_hero.moby, (s32)((VecQuad*)vec0)));
                    angle_9 = FastAddRotations(g_hero.motion.rot[2], 0.8726647f);
                    vec40[0] = FastCos(angle_9) * 0.8f;
                    trig_5 = FastSin(angle_9) * 0.8f;
                    vec40[2] = 0.55f;
                    vec40[1] = trig_5;
                    FastVecAdd((s32) vec40, (s32) vec40, (s32) hero_part_17);
                    part_emit_effects_at_nearby_mobys((s32) object_ptr_13, coll_process_hit(0.8f, (s32) vec40, 0, (s32) object_ptr_13, (s32)((VecQuad*)vec0)));
                }
            }
        }
        if (g_hero.state_timer >= 0xB) {
            hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        }
        ClipHeroVelocityAtWall(1);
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
        int_value_28 = 0;
        if ((g_hero.in_water != 0) && (g_hero.water_depth < 0.25f)) {
            int_value_28 = 1;
        }
        if ((g_hero.wading != 0) || (int_value_28 != 0)) {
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
            stick_input_2 = ReadPadFloatHistory(1);
            if ((FastDiffRots(stick_input_2, ReadPadFloatHistory(7)) > 1.9198624f) && (math_fabs(g_hero.motion.yaw_error) > 1.2217306f) && (g_hero.stick_magnitude == 1.0f)) {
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
            cleared_vec = g_hero.move_impulse;
            hero_build_move_impulse(0.7f, 0.0f);
            (*(VecQuad*)vec0) = *(VecQuad *)g_hero.move_impulse;
            hero_value_17 = g_hero.target_speed + hero_get_speed_along_forward((s32)((VecQuad*)vec0));
            g_hero.target_speed = hero_value_17;
            if (hero_value_17 < 0.011666667f) {
                g_hero.target_speed = 0.011666667f;
            }
            vec_clear_128((s32) cleared_vec);
        }
        float_value_56 = 1.0f;
        if (g_hero.locked_on != 0) {
            hero_update_turn_from_anim();
        } else {
            g_hero.lock_yaw = (f32) g_hero.motion.rot[2];
            qcopy(g_hero.items[6].lock_dir, g_hero.rot_matrix);
            if ((g_hero.state.step == 1) && (g_hero.run_quick_turn == 0) && (g_hero.item_anim_held == 0)) {
                hero_steer_heading(0, 0.02f, 0.17f, 0.16580631f);
            } else {
                abs_value_3 = math_fabs(g_hero.motion.yaw_error);
                if (((g_hero.stick_magnitude < 0.9f) || ((g_hero.item_anim_held != 0) && (g_hero.run_quick_turn == 0))) && (abs_value_3 > 0.78539824f)) {
                    float_value_56 = 0.0f;
                }
                hero_set_turn_rates();
            }
        }
        hero_apply_mode_pose_offsets();
        UpdateHeroLeanAndSwayParameters();
        if (g_hero.run_quick_turn != 0) {
            abs_value_5 = 0.09916667f - (math_fabs(g_hero.motion.yaw_error) * 0.029178405f);
            if (abs_value_5 < 0.0f) {
                abs_value_5 = 0.0f;
            }
            if (abs_value_5 < g_hero.target_speed) {
                g_hero.target_speed = abs_value_5;
            }
        }
        scaled_speed = float_value_56 * 0.005f;
        float_value_57 = 0.0055555557f;
        if (g_hero.run_quick_turn != 0) {
            hero_value_38 = 2.617994f - g_hero.motion.yaw_error;
            if (hero_value_38 > 1.0f) {
                hero_value_38 = 1.0f;
            }
            if (hero_value_38 < 0.2f) {
                hero_value_38 = 0.2f;
            }
            float_value_57 = 0.004722222f;
            g_hero.target_speed = (f32) (g_hero.target_speed * hero_value_38);
        }
        abs_value_4 = math_fabs(g_hero.motion.yaw_error);
        if ((g_hero.stick_magnitude < 0.75f) && (abs_value_4 > 0.6108653f)) {
            float_value_50 = 1.0f - (abs_value_4 * 0.4f);
            if (float_value_50 < 0.0f) {
                float_value_50 = 0.0f;
            }
            g_hero.target_speed = (f32) (g_hero.target_speed * float_value_50);
        }
        hero_approach_speed(scaled_speed, float_value_57);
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
        ClipHeroVelocityAtWall(1);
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
        hero_value_43 = (g_hero.stick_magnitude * 0.020362178f) * vec0[0];
        if ((*(s32*)&g_hero_l18_busy_flag) == 0) {
            if (g_hero.state_timer < 0x3C) {
                hero_value_43 *= 0.1f;
                g_hero.target_speed = 0.5f;
            }
        }
        if (g_hero.stick_magnitude > 0.2f) {
            hero_rotate_matrix(0.0f, 0.0f, hero_value_43);
        }
        hero_approach_speed(0.027777778f, 0.004166667f);
        hero_compute_push_direction(99999.0f);
        if ((*(s32*)&g_hero_l18_busy_flag) != 0) {
            qcopy(vec10, g_hero.ground_point);
            hero_apply_mode_transform_reversed((s32) ((VecQuad*)vec10), (s32) ((VecQuad*)vec10), 0.17f);
            vec_spring_to_target((s32) g_hero.motion.pos, (s32) ((VecQuad*)vec10), (s32) ((char *)&g_hero + 0xA00), 0.04f, 0.3f, 0.125f);
        } else {
            math_spring_float_to_goal((s32) &g_hero.motion.pos[2], (s32) ((char *)&g_hero + 0xA00), g_hero.ground_z + 0.17f, 0.04f, 0.3f, 0.125f);
        }
        FastVecScale((s32) ((VecQuad*)vec10), (s32)g_hero.motion.displacement, 3.0f);
        FastVecAdd((s32) ((VecQuad*)vec10), (s32) ((VecQuad*)vec10), (s32)g_hero.motion.body_center);
        int_value_15 = coll_process_hit(0.57f, (s32) ((VecQuad*)vec10), 0, (s32) g_hero.moby, 0);
        if (int_value_15 != 0) {
            FastVecScale((s32) ((VecQuad*)vec20), (s32)g_hero.motion.displacement, 7.0f);
            for (int_value_35 = 0; int_value_35 < int_value_15; int_value_35++) {
                if (moby_is_in_special_class_range(((s32 *)g_nearby_hit_targets)[int_value_35]) != 0) {
                    moby_queue_hit(((s32 *)g_nearby_hit_targets)[int_value_35], (s32) g_hero.moby, 0x10000, (s32) &g_hero.motion, (s32) ((VecQuad*)vec20), 1.0f);
                }
            }
        }
        cam_set_limits_first(0.017f, 0.3f);
        cam_set_limits_third(0.025f, 0.3f);
        cam_set_limits_fourth(0.03f, 0.27f);
        float_value_66 = hero_value_43 * 27.0f;
        if (float_value_66 > 1.7f) {
            float_value_66 = 1.7f;
        } else if (float_value_66 < -1.7f) {
            float_value_66 = -1.7f;
        }
        float_value_8 = float_value_66 * 0.5f;
        ((HeroView *)g_hero_l18_motion_params)->f[0x60/4] = (f32) -float_value_66;
        ((HeroView *)g_hero_l18_motion_params)->f[0x278/4] = float_value_8;
        ((HeroView *)g_hero_l18_motion_params)->f[0x1C8/4] = float_value_8;
        break;
    case HERO_STATE_ICE_RUN:                                      /* switch 1 */
        hero_steer_reference_point();
        cam_set_limits_first(0.04f, 0.2f);
        cam_set_limits_second(0.04f, 0.2f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        int_value_69 = (hero_moby_2->next_seq);
        if (int_value_69 == 0x37) {
            constant = 1.4f;
            hero_value_42 = g_hero.motion.yaw_error;
            if ((hero_value_42 > 1.4f) || (constant = -1.4f, (hero_value_42 < -1.4f))) {
                hero_value_42 = constant;
            }
            ((HeroView *)g_hero_l18_motion_params)->f[0x60/4] = (f32) (hero_value_42 * -0.14f);
            ((HeroView *)g_hero_l18_motion_params)->f[0x118/4] = (f32) (hero_value_42 * 0.3f);
            ((HeroView *)g_hero_l18_motion_params)->f[0x1C0/4] = (f32) (hero_value_42 * -0.22f);
            ((HeroView *)g_hero_l18_motion_params)->f[0x278/4] = (f32) (hero_value_42 * 0.4f);
            ((HeroView *)g_hero_l18_motion_params)->f[0x274/4] = (f32) (math_fabs(hero_value_42) * -0.09f);
            ((HeroView *)g_hero_l18_motion_params)->f[0x270/4] = (f32) (math_fabs(hero_value_42) * 0.08f);
        } else if (int_value_69 == 0x66) {
            angle_10 = FastAddRotations(fast_subtract_rotations(fast_arc_tan(g_hero.motion.displacement[0], g_hero.motion.displacement[1]), g_hero.motion.rot[2]), 3.1415927f);
            hero_value_44 = g_hero.motion.flat_speed * 6.9813175f;
            if (hero_value_44 > 0.43633235f) {
                hero_value_44 = 0.43633235f;
            }
            trig_11 = FastCos(angle_10) * hero_value_44;
            trig_6 = -FastSin(angle_10);
            ((HeroView *)g_hero_l18_motion_params)->f[0x114/4] = trig_11;
            ((HeroView *)g_hero_l18_motion_params)->f[0x110/4] = (f32) (trig_6 * hero_value_44);
        }
        if (g_hero.air_frames != 0) {
            constant_2 = 0.0069444445f;
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32) g_hero.motion.displacement, constant_2);
        } else {
            g_hero.motion.velocity[2] = 0.0f;
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.041666668f);
            break;
        }
        break;
    case HERO_STATE_GRIND:                                      /* switch 1 */
    case HERO_STATE_GRIND_JUMP:                                      /* switch 1 */
    case HERO_STATE_GRIND_RAIL_TRANSFER:                                      /* switch 1 */
    case HERO_STATE_GRIND_ATTACK:                                      /* switch 1 */
    case HERO_STATE_GRIND_HURT:                                      /* switch 1 */
        int_value_58 = g_hero.state.current;
        if (((u32) (int_value_58 - 0x28) >= 2U) && (int_value_58 != HERO_STATE_GRIND_HURT)) {
            snd_update_slot_object(0, (s32) g_hero.moby, 0);
        } else {
            hero_word_16 = g_hero.sound_slots[0];
            if (hero_word_16 != -1) {
                sound_voice = VOICE_ROW(hero_word_16);
                if (((s32)sound_voice->voice.moby) == g_hero.moby) {
                    if ((sound_voice->voice.state) != VOICE_FREE) {
                        snd_stop_voice(hero_word_16);
                    }
                }
            }
            g_hero.sound_slots[0] = -1;
        }
        int_value_59 = g_hero.state.current;
        if ((int_value_59 == HERO_STATE_GRIND) || (int_value_59 == HERO_STATE_GRIND_ATTACK)) {
            qcopy(vec0, g_hero.motion.pos);
            angle_6 = FastAddRotations(g_hero.rail_dir_yaw, math_random_signed_float_range(0.0f, 0.52359885f));
            random_value = math_random_float_range(0.06666667f, 0.116666675f);
            vec10[0] = FastCos(angle_6) * random_value;
            trig_7 = FastSin(angle_6) * random_value;
            vec10[2] = 0.0f;
            vec10[1] = trig_7;
            vec10[2] = math_random_float_range(0.050000004f, 0.083333336f);
            vec10[3] = -0.008333334f;
            part_spawn_white_flash((s32)((VecQuad*)vec0), (s32) ((VecQuad*)vec10), 0, -1.0f);
        }
        object_ptr_10 = (void *)g_hero.items[0].item_id;
        hero_word_4 = 0;
        int_value_13 = ((&g_weapon_l18_table[g_item_slot_to_record[(s32)object_ptr_10]])->hold_type != 0);
        if ((s32)object_ptr_10 == 0xD) {
            int_value_13 = 0;
        }
        if (int_value_13 != 0) {
            hero_word_4 = g_hero.item_anim_held != 0;
        }
        hero_part_18 = &g_hero.motion;
        find_nearest_path_point((s32)g_hero.rail_spline, (s32) hero_part_18, (s32) g_hero.rail_point, (s32) &g_hero.rail_segment, (s32) &g_hero.rail_seg_frac, g_hero.rail_spline_loops, 999.0f, 2.0f, 2.5f);
        if (g_hero.rail_switching != 0) {
            find_nearest_path_point((s32)g_hero.transfer_from_spline, (s32) hero_part_18, (s32) g_hero.prev_rail_point, (s32) &g_hero.prev_rail_segment, (s32) &g_hero.prev_rail_seg_frac, g_hero.transfer_from_loops, 999.0f, 2.0f, 2.5f);
        }
        hero_word_34 = 0;
        if (g_hero.ground_distance > 1.0699999f) {
            int_value_60 = g_hero.state.current;
            if ((int_value_60 != HERO_STATE_GRIND_JUMP) && (int_value_60 != HERO_STATE_GRIND_HURT) && (g_hero.rail_switching == 0)) {
                hero_word_34 = g_hero.control_mode_timer >= 0x1F;
            }
        }
        if (hero_word_34 != 0) {
            g_hero.unk_6C8 = (s32) (g_hero.unk_6C8 + 1);
        } else {
            g_hero.unk_6C8 = 0;
        }
        hero_word_20 = g_hero.rail_off_frames;
        if (((hero_word_20 != 0) && ((g_hero.rail_off_frames = hero_word_20 + 1) != 0)) || (hero_word_34 != 0)) {
            qcopy(g_hero.motion.velocity, g_hero.motion.resolved_velocity);
            hero_part_25 = ((void*)((char *)&g_hero + 0xF0)) - 0xF0;
            if ((u32) ((*(s32*)((s8 *)(hero_part_25) + 0x2294)) - 0x28) < 2U) {
                ApplyHeroGravityAndJumpMotion();
            } else {
                if (vec_length_xy((s32)g_hero.motion.velocity) < 0.041666668f) {
                    ApproachValue((s32)((char *)&g_hero + 0xF0) + 0xC4, 0.06666667f, 0.011111111f);
                    (*(f32*)((s8 *)(hero_part_25) + 0xF0)) = FastCos((*(f32*)((s8 *)(hero_part_25) + 0x64C))) * (*(f32*)((s8 *)(hero_part_25) + 0x1B4));
                    (*(f32*)((s8 *)(hero_part_25) + 0xF4)) = FastSin((*(f32*)((s8 *)(hero_part_25) + 0x64C))) * (*(f32*)((s8 *)(hero_part_25) + 0x1B4));
                }
                (*(f32*)((s8 *)(hero_part_25) + 0xF8)) = (f32) ((*(f32*)((s8 *)(hero_part_25) + 0xF8)) - 0.0061111115f);
            }
        } else {
            float_value_15 = (f32) g_hero.grind_direction;
            hero_value_39 = g_hero.grind_speed * float_value_15;
            if (g_hero.state.current == HERO_STATE_GRIND_HURT) {
                hero_value_39 = g_hero.grind_recoil_speed * float_value_15;
            }
            Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32)((VecQuad*)vec0), (s32) &g_hero.rail_segment, (s32) &g_hero.rail_seg_frac, g_hero.rail_spline_loops, hero_value_39);
            if (g_hero.rail_switching != 0) {
                Spline_AdvanceByDistance((s32)g_hero.transfer_from_spline, (s32) ((VecQuad*)vec10), (s32) &g_hero.prev_rail_segment, (s32) &g_hero.prev_rail_seg_frac, g_hero.transfer_from_loops, hero_value_39);
            }
            if (g_hero.control_mode_timer >= 0x5B) {
                hero_value_19 = g_hero.motion.full_speed * 30.0f;
                qcopy(vec20, g_hero.motion.pos);
                hero_word = g_hero.rail_segment;
                hero_value = g_hero.rail_seg_frac;
                hero_word_19 = Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32) ((VecQuad*)vec20), (s32) &hero_word, (s32) &hero_value, g_hero.rail_spline_loops, hero_value_19);
                qcopy(vec30, g_hero.motion.pos);
                hero_word = g_hero.rail_segment;
                hero_value = g_hero.rail_seg_frac;
                if ((((hero_word_19 | Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32) ((VecQuad*)vec30), (s32) &hero_word, (s32) &hero_value, g_hero.rail_spline_loops, hero_value_19 + 0.1f)) == 0) || (g_hero.rail_spline_loops != 0)) && (g_hero.state.current == HERO_STATE_GRIND)) {
                    angle_12 = fast_subtract_rotations(g_hero.rail_dir_yaw, fast_arc_tan(vec30[0] - vec20[0], vec30[1] - vec20[1])) * 0.47f;
                    if (angle_12 > 0.78539824f) {
                        angle_12 = 0.78539824f;
                    }
                    if (angle_12 < -0.78539824f) {
                        angle_12 = -0.78539824f;
                    }
                    cam_set_limits_first(0.03f, 0.2f);
                    if (g_hero.grind_anim_variant != 0) {
                        (*(f32*)&g_hero_turn_value) = -angle_12;
                    } else {
                        (*(f32*)&g_hero_turn_value) = angle_12;
                    }
                }
            }
            int_value_61 = g_hero.state.current;
            if ((int_value_61 != HERO_STATE_GRIND_JUMP) && (int_value_61 != HERO_STATE_GRIND_HURT) && (int_value_61 != HERO_STATE_GRIND_RAIL_TRANSFER)) {
                (*(f32*)&g_hero_l18_speed_value) = fast_arc_tan(vec_length_xy((s32) g_hero.motion.displacement), g_hero.motion.displacement[2]);
            }
            if (int_value_13 != 0) {
                cam_limit_scale = 0.3f;
                cam_set_limits_fourth(0.017f, cam_limit_scale);
                cam_set_limits_second(0.027f, cam_limit_scale);
                cam_set_limits_third(0.027f, cam_limit_scale);
                hero_word_13 = (s32)g_hero.grind_look_moby;
                if (hero_word_13 != 0) {
                    FastVecSub((s32) ((VecQuad*)vec20), hero_word_13 + 0x10, (s32) g_hero.motion.pos);
                    matrix_mul_vec3((s32) ((VecQuad*)vec20), (s32) ((VecQuad*)vec20), (s32) g_hero.inv_rot_matrix);
                    angle_5 = fast_arc_tan(vec20[0], vec20[1]);
                    if ((*(u8*)((s8 *)((char *)g_hero.moby) + 0x42)) == 0x31) {
                        angle_5 = fast_subtract_rotations(angle_5, 1.5707965f);
                        float_value_51 = 0.2f;
                    } else {
                        angle_5 = fast_subtract_rotations(angle_5, -1.5707965f);
                        float_value_51 = 0.5f;
                    }
                    ((HeroView *)g_hero_l18_motion_params)->f[0x1C8/4] = (f32) (angle_5 * float_value_51);
                    ((HeroView *)g_hero_l18_motion_params)->f[0x278/4] = (f32) (angle_5 * cam_limit_scale);
                } else {
                    int_value_67 = (*(u8*)((s8 *)((char *)g_hero.moby) + 0x43));
                    if (int_value_67 == 0x31) {
                        float_value_62 = 0.58823526f;
                        angle_11 = FastAddRotations(-0.8203048f, g_hero.rail_lean);
                        float_value_54 = 0.73303837f;
                        ((HeroView *)g_hero_l18_motion_params)->f[0x278/4] = angle_11;
                        ((HeroView *)g_hero_l18_motion_params)->f[0x118/4] = FastAddRotations(float_value_54, g_hero.rail_lean * float_value_62);
                        ((HeroView *)g_hero_l18_motion_params)->f[0x1C8/4] = FastAddRotations(float_value_54, g_hero.rail_lean * float_value_62);
                    } else if (int_value_67 == 0x48) {
                        float_value_62 = 0.5f;
                        angle_11 = FastAddRotations(0.13962635f, g_hero.rail_lean);
                        float_value_54 = -0.06981318f;
                        ((HeroView *)g_hero_l18_motion_params)->f[0x278/4] = angle_11;
                        ((HeroView *)g_hero_l18_motion_params)->f[0x118/4] = FastAddRotations(float_value_54, g_hero.rail_lean * float_value_62);
                        ((HeroView *)g_hero_l18_motion_params)->f[0x1C8/4] = FastAddRotations(float_value_54, g_hero.rail_lean * float_value_62);
                    } else if (int_value_67 == 0x47) {
                        float_value_62 = 0.58823526f;
                        angle_11 = FastAddRotations(-0.8203048f, g_hero.rail_lean);
                        float_value_54 = 0.73303837f;
                        ((HeroView *)g_hero_l18_motion_params)->f[0x278/4] = angle_11;
                        ((HeroView *)g_hero_l18_motion_params)->f[0x118/4] = FastAddRotations(float_value_54, g_hero.rail_lean * float_value_62);
                        ((HeroView *)g_hero_l18_motion_params)->f[0x1C8/4] = FastAddRotations(float_value_54, g_hero.rail_lean * float_value_62);
                    }
                }
            }
            hero_word_21 = path_advance_index((s32)g_hero.rail_spline, g_hero.rail_segment, g_hero.grind_direction, g_hero.rail_spline_loops);
            FastVecSub((s32) ((VecQuad*)vec20), (s32) &((VecQuad *)g_hero.rail_spline)[hero_word_21 + 1], (s32)((VecQuad*)vec0));
            if (FastVecLength((s32) ((VecQuad*)vec20)) < 0.001f) {
                if (g_hero.rail_segment == hero_word_21) {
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
                int_value_62 = g_hero.state.current;
                if ((((u32) (int_value_62 - 0x28) < 2U) && (g_hero.frames_since_landing == 0)) || (int_value_62 == HERO_STATE_GRIND_HURT)) {
                    if (g_hero.rail_gap_jump != 0) {
                        angle_2 = fast_arc_tan(g_hero.jump_target_pos[0] - g_hero.motion.pos[0], g_hero.jump_target_pos[1] - g_hero.motion.pos[1]);
                        if (FastDiffRots(g_hero.motion.rot[2], angle_2) < 1.5707965f) {
                            g_hero.motion.move_yaw = angle_2;
                            hero_steer_heading(0, 0.04f, 0.2f, 0.10471977f);
                        }
                    }
                    if ((g_hero.rail_switching != 0) && (g_hero.rail_transfer_frames < 0x31)) {
                        FastVecSub((s32) ((VecQuad*)vec20), (s32)((VecQuad*)vec0), (s32) ((VecQuad*)vec10));
                        hero_word_22 = g_hero.rail_transfer_frames + 1;
                        g_hero.rail_transfer_frames = hero_word_22;
                        FastVecScale((s32) ((VecQuad*)vec20), (s32) ((VecQuad*)vec20), (f32) hero_word_22 * 0.020833334f);
                        float_value_20 = (f32) (g_hero.rail_transfer_frames - 1) * 0.020833334f;
                        FastVecSub((s32) ((VecQuad*)vec30), (s32)((VecQuad*)vec0), (s32) ((VecQuad*)vec10));
                        FastVecScale((s32) ((VecQuad*)vec30), (s32) ((VecQuad*)vec30), float_value_20);
                        g_hero.motion.pos[2] = (f32) (g_hero.motion.pos[2] + (M2C_BITWISE(f32, vec20[2]) - vec30[2]));
                        FastVecAdd((s32) ((VecQuad*)vec30), (s32) ((VecQuad*)vec10), (s32) ((VecQuad*)vec20));
                        FastVecSub((s32) ((VecQuad*)vec20), (s32) ((VecQuad*)vec30), (s32) g_hero.motion.pos);
                        g_hero.motion.velocity[0] = vec20[0];
                        g_hero.motion.velocity[1] = vec20[1];
                        FastVecSub((s32) ((VecQuad*)vec20), (s32)((VecQuad*)vec0), (s32) g_hero.rail_point);
                        hero_value_27 = g_hero.rail_point[2];
                        hero_value_7 = g_hero.motion.pos[2] + M2C_BITWISE(f32, vec20[2]);
                        g_hero.motion.pos[2] = hero_value_7;
                        if (hero_value_7 < hero_value_27) {
                            if (g_hero.rail_transfer_frames < 0x31) {
                                if (hero_value_7 < hero_value_27) {
                                    g_hero.motion.pos[2] = hero_value_27;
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
                    hero_value_32 = 0.0f;
                    if ((g_hero.stick_magnitude > 0.2f) && (hero_word_4 != 0)) {
                        hero_resolve_stick_direction(1.0f, 0);
                        hero_value_32 = fast_subtract_rotations(g_hero.motion.move_yaw, g_hero.rail_dir_yaw);
                        if (hero_value_32 > 0.78539824f) {
                            hero_value_32 = 0.78539824f;
                        } else if (hero_value_32 < -0.78539824f) {
                            hero_value_32 = -0.78539824f;
                        }
                    }
                    math_approach_with_velocity((s32)&g_hero.rail_lean, hero_value_32, (s32)&g_hero.grind_lean_vel, 0.015f, 0.3f, 0.0f, 0);
                    ApproachValue((s32)&g_hero.grind_base_speed, 0.20000002f, 0.004166667f);
                    hero_word_2 = g_hero.rail_segment;
                    hero_value_2 = g_hero.rail_seg_frac;
                    qcopy(vec20, g_hero.motion.pos);
                    Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32) ((VecQuad*)vec20), (s32) &hero_word_2, (s32) &hero_value_2, g_hero.rail_spline_loops, 0.3f);
                    length_5 = fast_arc_tan(vec_distance_xy((s32)g_hero.rail_point, (s32) ((VecQuad*)vec20)), M2C_BITWISE(f32, vec20[2]) - g_hero.rail_point[2]);
                    if (length_5 > 0.0f) {
                        float_value_39 = length_5 * -0.07957746f;
                        if (length_5 > 0.26179942f) {
                            g_hero.grind_pose = 0;
                        } else if ((length_5 < 0.13962635f) && (g_hero.grind_pose == 0)) {
                            g_hero.grind_pose = -1;
                        }
                    } else {
                        float_value_39 = -length_5 * 0.38197184f;
                        if (length_5 < -0.19198623f) {
                            g_hero.grind_pose = 1;
                        } else if ((length_5 > -0.122173056f) && (g_hero.grind_pose == 1)) {
                            g_hero.grind_pose = -1;
                        }
                    }
                    if (g_hero.grind_slope_speed < float_value_39) {
                        ApproachValue((s32) &g_hero.grind_slope_speed, float_value_39, 0.0022222223f);
                    } else {
                        ApproachValue((s32) &g_hero.grind_slope_speed, float_value_39, 0.00055555557f);
                    }
                    if (g_hero.grind_slope_speed > 0.20000002f) {
                        g_hero.grind_slope_speed = 0.20000002f;
                    }
                    if (g_hero.grind_slope_speed < -0.041666668f) {
                        g_hero.grind_slope_speed = -0.041666668f;
                    }
                    hero_value_3 = g_hero.grind_base_speed + g_hero.grind_slope_speed;
                    g_hero.grind_speed = hero_value_3;
                    if (hero_value_3 < 0.0f) {
                        g_hero.grind_speed = 0.0f;
                    }
                    hero_part_9 = g_hero.rail_point;
                    FastVecSub((s32) g_hero.motion.velocity, (s32)((VecQuad*)vec0), (s32) hero_part_9);
                    hero_part_22 = &g_hero.motion;
                    FastVecSub((s32) ((VecQuad*)vec20), (s32) hero_part_9, (s32) hero_part_22);
                    length_3 = -FastVecLength((s32) ((VecQuad*)vec20));
                    math_spring_float_to_goal((s32) &length_3, (s32) &g_hero.rail_pull_speed, 0.0f, 0.03f, 0.3f, 0.116666675f);
                    length_6 = FastVecLength((s32) ((VecQuad*)vec20));
                    if (length_6 < g_hero.rail_pull_speed) {
                        g_hero.rail_pull_speed = length_6;
                    }
                    hero_value_5 = g_hero.rail_pull_speed;
                    if (hero_value_5 < length_6) {
                        vec_scale_to_length((s32) ((VecQuad*)vec20), (s32) ((VecQuad*)vec20), hero_value_5);
                    }
                    FastVecAdd((s32) hero_part_22, (s32) hero_part_22, (s32) ((VecQuad*)vec20));
                    hero_value_29 = g_hero.motion.pos[2];
                    hero_value_26 = g_hero.rail_point[2];
                    if (hero_value_29 < hero_value_26) {
                        if (g_hero.ground_distance < 1.0f) {
                            if (hero_value_29 < hero_value_26) {
                                g_hero.motion.pos[2] = hero_value_26;
                            }
                        }
                    }
                }
                if (g_hero.state.current == HERO_STATE_GRIND_ATTACK) {
                    if (g_hero.state_timer < 0x14) {
                        angle_3 = FastAddRotations(g_hero.rail_dir_yaw, math_random_signed_float_range(0.3490659f, 0.6108653f));
                        vec50[0] = FastCos(angle_3);
                        vec50[1] = FastSin(angle_3);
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
        if ((ProbeLedgeGrab((s32)&g_hero.motion, (s32)g_hero.motion.rot, 0) != 0) && (ProbeLedgeGrab((s32) vec50, (s32)g_hero.motion.rot, (s32)((VecQuad*)vec0)) != 0)) {
            FastVecSub((s32)g_hero.motion.velocity, (s32)((VecQuad*)vec0), (s32)g_hero.motion.pos);
            int_value_47 = FloatToInt(g_hero.anim_frame) * 4;
            int_value_51 = (s32)g_hero_l18_state_byte_table;
            vec_scale_to_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, *(f32*)(int_value_47 + int_value_51) * 0.5f);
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
            float_value_40 = 0.0f;
            if (g_hero.ground_distance > 4.0f) {
                float_value_40 = 0.43633235f;
            }
            qcopy(vec0, g_hero.motion.rot);
            math_approach_with_velocity((s32) &vec0[1], float_value_40, (s32) &g_hero.motion.rot_spring_vel[1], 0.02f, 0.3f, 0.043633237f, 0);
            math_approach_with_velocity((s32)((VecQuad*)vec0), 0.0f, (s32) g_hero.motion.rot_spring_vel, 0.02f, 0.3f, 0.043633237f, 0);
            hero_start_pose_offset(g_hero.motion.rot_spring_vel[0], g_hero.motion.rot_spring_vel[1], 0.0f);
            if (g_hero.ground_distance > 1.0f) {
                g_hero.state.step = 1;
            }
        }
        hero_update_target_speed();
        if (g_hero.move_lock_timer == 0) {
            hero_steer_airborne_by_state();
        }
        hero_part_28 = g_hero.motion.velocity;
        hero_apply_mode_pose_offsets();
        hero_build_move_impulse(0.7f, 0.0f);
        hero_apply_mode_transform((s32) hero_part_28, (s32) hero_part_28, g_hero.fall_state_gravity);
        if (cam_get_view_space_height((s32) hero_part_28) < -0.8333334f) {
            cam_set_view_space_height((s32) hero_part_28, (s32) hero_part_28, -0.8333334f);
        }
        break;
    case HERO_STATE_FATAL_FALL:                                      /* switch 1 */
        g_hero.item_use_locked = 1;
        hero_part = g_hero.motion.velocity;
        ApproachValue((s32) &g_hero.fatal_fall_roll_rate, g_hero.pivot_rot_x_target, 0.0024240687f);
        ApproachValue((s32) &g_hero.fixed_pivot_rot_y, g_hero.fatal_fall_tumble_target_y, 0.0024240687f);
        hero_start_pose_offset(g_hero.fatal_fall_roll_rate, g_hero.fixed_pivot_rot_y, 0.0f);
        func_L00_002EE4D8((s32) hero_part, (s32) hero_part, vec_length_xy((s32) hero_part) * 0.9f);
        hero_apply_mode_transform((s32) hero_part, (s32) hero_part, g_hero.fall_state_gravity);
        if (cam_get_view_space_height((s32) hero_part) < -0.8333334f) {
            cam_set_view_space_height((s32) hero_part, (s32) hero_part, -0.8333334f);
        }
        break;
    case HERO_STATE_LEVITATOR:                                      /* switch 1 */
        snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        gauge_angle = (f32) math_lerp_int(0x2D0, 0xB4, g_hero.levitator_power * 0.02f) * 0.00029088825f;
        gauge_popup_show(2, math_update_angle_and_blend((s32) ((char *)&g_hero + 0x5A0), 0x60FFFFFF, 0x40FFC0A0, gauge_angle), 0, 1.0f - (g_hero.levitator_power * 0.02f));
        int_value_29 = (s32) ((PadDwords *)&g_pad_state)->held_pressed.l & PAD_CROSS;
        if (g_hero.levitator_power == 0.0f) {
            int_value_29 = 0;
        }
        if (int_value_29 != 0) {
            ApproachValue((s32) &g_hero.levitator_power, 0.0f, 0.1f);
            hero_part_5 = g_hero.motion.velocity;
            cam_offset_point_in_view_space((s32) hero_part_5, (s32) hero_part_5, 0.025f);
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
        view_height_4 = cam_get_view_space_height((s32)g_hero.motion.velocity);
        if ((g_hero.levitator_power > 25.0f) && (g_hero.levitator_low_frames < 0x5A) && (view_height_4 < 0.0f) && (float_value_25 = g_hero.ground_distance, (float_value_25 < 1.2f))) {
            float_value_27 = (float_value_25 - 0.25f) * 1.0526315f;
            g_hero.levitator_low_frames = (s16) ((u16) g_hero.levitator_low_frames + 1);
            if (float_value_27 < 0.0f) {
                float_value_27 = 0.0f;
            }
            cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, view_height_4 * float_value_27);
            if (g_hero.ground_distance < 0.25f) {
                math_spring_float_to_goal((s32)&g_hero.motion.pos[2], (s32)&g_hero.levitator_power_vel, g_hero.ground_z + 0.25f, 0.027f, 0.3f, 0.083333336f);
            }
        } else if (view_height_4 > 0.0f) {
            g_hero.levitator_low_frames = 0;
        }
        (*(f32*)&g_hero_l18_view_space_height) = cam_get_view_space_height((s32)g_hero.motion.velocity);
        hero_apply_mode_pose_offsets();
        hero_resolve_stick_direction(g_hero.stick_magnitude * 0.20000002f, 0);
        if (g_hero.stick_magnitude < 0.2f) {
            g_hero.motion.move_yaw = (f32) g_hero.motion.rot[2];
        }
        hero_steer_heading(0, 0.027f, 0.3f, g_hero.stick_magnitude * 0.087266475f);
        float_value_41 = 0.0013888889f;
        if (g_hero.stick_magnitude < 0.2f) {
            float_value_41 = 0.00055555557f;
        }
        ApproachHeroVelocity(float_value_41);
        break;
    case HERO_STATE_PACK_GLIDE:                                       /* switch 1 */
        if (hero_slot_item_id(3) == ITEM_HELI_PACK) {
            hero_word_17 = g_hero.sound_slots[4];
            if (hero_word_17 != -1) {
                sound_voice_2 = VOICE_ROW(hero_word_17);
                if ((((s32)sound_voice_2->voice.moby) == g_hero.moby) && ((sound_voice_2->voice.state) != VOICE_FREE)) {
                    snd_stop_voice(hero_word_17);
                }
            }
            g_hero.sound_slots[4] = -1;
            snd_update_slot_object(3, (s32) g_hero.moby, 2);
        } else {
            hero_word_18 = g_hero.sound_slots[3];
            if (hero_word_18 != -1) {
                sound_voice_3 = VOICE_ROW(hero_word_18);
                if ((((s32)sound_voice_3->voice.moby) == g_hero.moby) && ((sound_voice_3->voice.state) != VOICE_FREE)) {
                    snd_stop_voice(hero_word_18);
                }
            }
            g_hero.sound_slots[3] = -1;
            snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        }
        float_value_64 = 0.050000004f;
        if (g_hero.items[3].item_id == ITEM_THRUSTER_PACK) {
            float_value_64 = 0.083333336f;
        }
        float_value_65 = 0.72f;
        hero_value_8 = g_hero.glide_boost;
        if (g_hero.hover_active != 0) {
            float_value_64 = 0.12833333f;
            float_value_65 = 0.98640007f;
        }
        if (hero_value_8 != 0.0f) {
            float_value_65 = hero_value_8;
        }
        hero_part_10 = g_hero.motion.velocity;
        view_height_2 = cam_get_view_space_height((s32) hero_part_10);
        hero_resolve_stick_direction(float_value_64, 0);
        hero_steer_heading(0, 0.025f, 0.3f, 0.20943955f);
        hero_approach_speed(0.004166667f, 0.0019444445f);
        hero_compute_push_direction(99999.0f);
        hero_apply_mode_pose_offsets();
        cam_project_vector_onto_view_plane((s32) hero_part_10, (s32) hero_part_10);
        math_spring_float_to_goal((s32) &view_height_2, (s32) ((char *)&g_hero + 0xA98), -float_value_64 * float_value_65, 0.025f, 0.3f, 0.28333336f);
        hero_apply_mode_transform((s32) hero_part_10, (s32) hero_part_10, -view_height_2);
        hero_value_6 = g_hero.motion.pos[2];
        if (hero_value_6 < g_hero.smoothed_ground_z) {
            ApproachValue((s32) &g_hero.smoothed_ground_z, hero_value_6, 0.06666667f);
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
                if (g_ripple_water_surface != 0) {
                    RippleDisturb(g_ripple_water_surface, g_ripple_water_grid, 0, g_hero.motion.pos[0], g_hero.motion.pos[1], 0.4f, 0.35f);
                }
            }
            hero_value_9 = g_hero.anim_frame;
            if ((hero_value_9 >= 4.0f) && (hero_value_9 <= 7.0f)) {
                EmitHeroRandomizedMotionEffects(7, 0, 0);
            }
        }
        hero_word_5 = g_hero.takeoff_frame;
        hero_word_14 = g_hero.state_timer;
        if (hero_word_14 == hero_word_5) {
            qcopy(g_hero.fall_look_point, g_hero.motion.pos);
        }
        if ((g_hero.frames_since_landing != 0) || ((hero_word_14 < hero_word_5) && (int_value_63 = g_hero.state.current, (int_value_63 != HERO_STATE_HIGH_JUMP)) && (int_value_63 != HERO_STATE_PACK_LONG_JUMP) && (int_value_63 != HERO_STATE_JUMP_12) && (int_value_63 != HERO_STATE_WALL_JUMP) && (int_value_63 != HERO_STATE_LEDGE_JUMP) && (int_value_63 != HERO_STATE_JUMP_137) && (int_value_63 != HERO_STATE_CLANK_LEDGE_JUMP))) {
            if (g_hero.jump_from_ice != 0) {
                hero_steer_reference_point();
                if ((g_hero.state.current == HERO_STATE_PACK_JUMP) && (g_hero.state_timer < 0xA) && (g_hero.motion.forward_speed < 0.116666675f)) {
                    g_hero.motion.velocity[0] = (f32) (g_hero.motion.velocity[0] + (FastCos(g_hero.motion.rot[2]) * 0.011666667f));
                    g_hero.motion.velocity[1] = (f32) (g_hero.motion.velocity[1] + (FastSin(g_hero.motion.rot[2]) * 0.011666667f));
                    qcopy(g_hero.motion.resolved_velocity_xy, g_hero.motion.velocity);
                }
            } else {
                hero_steer_heading(0, 0.015f, 0.2f, 0.2501639f);
                hero_value_20 = g_hero.ground_speed;
                if ((u8) g_hero.frames_since_landing >= 2U) {
                    g_hero.ground_speed = (f32) (hero_value_20 * 0.4f);
                }
                if (g_hero.locked_on != 0) {
                    hero_compute_push_direction(g_hero.lock_yaw);
                } else {
                    hero_compute_push_direction(99999.0f);
                }
                g_hero.ground_speed = hero_value_20;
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
                    hero_word_29 = g_hero.state_timer;
                    if (hero_word_29 < (g_hero.takeoff_frame + 4)) {
                        cam_offset_point_by_side_direction((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, (f32) hero_word_29 * 0.0044444446f);
                    }
                }
                if (g_hero.state.current == HERO_STATE_PACK_JUMP) {
                    hero_word_30 = g_hero.state_timer;
                    if (hero_word_30 < 0x22) {
                        cam_offset_point_by_side_direction((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, (f32) hero_word_30 * 0.014722222f);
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
            }
        } else {
            hero_steer_airborne_by_state();
            if (g_hero.state.current == HERO_STATE_WATER_JUMP) {
                hero_part_11 = g_hero.motion.velocity;
                length_14 = vec_length_xy((s32) hero_part_11);
                if (length_14 > 0.06166667f) {
                    length_14 = 0.06166667f;
                }
                vec_set_length_xy((s32) hero_part_11, (s32) hero_part_11, length_14);
            }
        }
        hero_value_10 = g_hero.ground_z;
        hero_value_28 = g_hero.smoothed_ground_z;
        if (hero_value_28 < hero_value_10) {
            float_value_10 = hero_value_28 + 0.10000001f;
            g_hero.smoothed_ground_z = float_value_10;
            if (hero_value_10 < float_value_10) {
                g_hero.smoothed_ground_z = hero_value_10;
            }
        }
        hero_value_11 = g_hero.motion.pos[2];
        if (hero_value_11 < g_hero.smoothed_ground_z) {
            g_hero.smoothed_ground_z = hero_value_11;
        }
        if ((g_hero.takeoff_frame < g_hero.state_timer) && (cam_get_view_space_height((s32) g_hero.motion.velocity) < 0.001f) && ((g_hero.velocity_keys_active == 0) || (g_hero.state_timer > g_hero.velocity_keys_end_frame)) && ((g_hero.state.current != HERO_STATE_DOUBLE_JUMP) || (g_hero.state_timer >= 0x12))) {
            hero_value_12 = g_hero.fall_gravity;
            g_hero.past_jump_apex = 1U;
            if (hero_value_12 != 0.0f) {
                g_hero.jump_gravity = hero_value_12;
            }
        }
        if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            hero_apply_mode_pose_offsets();
        }
        int_value_64 = g_hero.state.current;
        if ((int_value_64 == HERO_STATE_PACK_LONG_JUMP) || (int_value_64 == HERO_STATE_THRUSTER_JUMP)) {
            moby_update_transform_history_followers((s32) ((char *)&g_hero + 0x18E0), (g_hero.state_timer < 0xD) ? 0 : 2);
        }
        if (g_hero.state.current == HERO_STATE_BOUNCE_JUMP) {
            moby_update_transform_history_followers((s32) ((char *)&g_hero + 0x18E0), (g_hero.state_timer < 0xE) ? 0 : 2);
        }
        if (g_hero.state.current == HERO_STATE_PACK_LONG_JUMP) {
            if (g_hero.state_timer >= 9) {
                if (g_hero.anim_frame < 28.0f) {
                    hero_build_relative_point((s32)((VecQuad*)vec0), 1, 0.8f, 0.0f, 0.3f);
                    int_value_17 = coll_process_hit(0.9f, (s32)((VecQuad*)vec0), 0, (s32) g_hero.moby, 0);
                    if (int_value_17 != 0) {
                        FastVecScale((s32) ((VecQuad*)vec10), (s32) g_hero.motion.displacement, 7.0f);
                        for (int_value_36 = 0; int_value_36 < int_value_17; int_value_36++) {
                            if (moby_is_in_special_class_range(((s32 *)g_nearby_hit_targets)[int_value_36]) != 0) {
                                moby_queue_hit(((s32 *)g_nearby_hit_targets)[int_value_36], (s32) g_hero.moby, 0x10000, (s32) &g_hero.motion, (s32) ((VecQuad*)vec10), 1.0f);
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
        view_height_5 = cam_get_view_space_vector_length((s32)g_hero.motion.velocity);
        float_value_28 = 0.0011111111f;
        if ((g_hero.air_frames == 0) && (g_hero.state_timer >= 0xB)) {
            float_value_28 = 0.0027777778f;
        }
        view_height_5 = view_height_5 - float_value_28;
        if (view_height_5 < 0.0f) {
            view_height_5 = 0.0f;
        }
        if (g_hero.on_magnet_ground != 0) {
            hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        }
        hero_part_27 = g_hero.motion.velocity;
        cam_set_view_space_vector_length((s32) hero_part_27, (s32) hero_part_27, view_height_5);
        hero_apply_mode_transform((s32) hero_part_27, (s32) hero_part_27, 0.004f);
        break;
    case HERO_STATE_SURFACE_HURT:                                      /* switch 1 */
        qzero(g_drive_velocity_view);
        g_hero.motion.velocity[2] = -0.38333336f;
        break;
    case HERO_STATE_APPROACH_TARGET_POSE:                                      /* switch 1 */
        FastVecSub((s32)((VecQuad*)vec0), (s32)g_hero.target_pose, (s32)g_hero.motion.pos);
        g_hero.motion.move_yaw = fast_arc_tan(vec0[0], vec0[1]);
        length_7 = vec_length_xy((s32)((VecQuad*)vec0));
        if (length_7 > 0.2f) {
            hero_ptr = &g_hero;
            hero_ptr->stick_magnitude = 1.0f;
            g_hero.motion.move_yaw = fast_arc_tan(vec0[0], vec0[1]);
            g_hero.target_speed = length_7;
            if (length_7 < g_hero_l18_speed_params[0][2]) {
                g_hero.target_speed = g_hero_l18_speed_params[0][1] * 0.016666668f;
            } else {
                g_hero.target_speed = g_hero_l18_speed_params[1][1] * 0.016666668f;
            }
            if (g_hero.vehicle_mode == HERO_AS_CLANK) {
                g_hero.target_speed = 0.015000001f;
            }
        } else {
            g_hero.stick_magnitude = 1.0f;
            g_hero.motion.move_yaw = (f32) g_hero.target_pose[3];
            g_hero.target_speed = 0.0f;
        }
        move_speed = 1.0f;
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
        hero_approach_speed(move_speed * 0.005f, 0.0055555557f);
        hero_compute_push_direction(99999.0f);
        if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            ClipHeroVelocityAtWall(1);
        }
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.displacement, 0.0069444445f);
            hero_cancel_velocity_into_wall();
        } else {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.015000001f);
        }
        {
            s32 found, k, m;
            qcopy(vec10, g_hero.motion.body_center);
            found = coll_process_hit(g_hero.capsule_radius + 0.2f, (s32)((VecQuad*)vec10), 0, (s32) g_hero.moby, 0);
            for (k = 0; k < found; k++) {
                m = ((s32 *)g_nearby_hit_targets)[k];
                if (m != 0) {
                    switch (*(s16 *)(m + 0xAA)) {
                    case 0xCB:
                        moby_queue_hit(m, (s32) g_hero.moby, 0x10000, (s32) g_hero.motion.body_center, (s32) g_impact_effect_data, 100.0f);
                        break;
                    case 0x1366:
                        moby_raise_state_to_eight();
                        break;
                    case 0x1367:
                        moby_raise_state_to_eight_copy();
                        break;
                    }
                }
            }
        }
        break;
    case HERO_STATE_BRAKE_AT_TARGET_POSITION:                                      /* switch 1 */
        FastVecSub((s32)((VecQuad*)vec0), (s32)g_hero.target_pose, (s32)g_hero.motion.pos);
        if (FastVecDot((s32)((VecQuad*)vec0), (s32)g_hero.motion.momentum) < 0.0f) {
            vec_clear_128((s32)g_hero.motion.momentum);
        }
        vec_clear_128((s32)g_hero.motion.velocity);
        hero_shrink_vector_by_amount(0.0075000003f);
        ClipHeroVelocityAtWall(0);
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
    case 0x8D:                                      /* switch 1 */
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        if (((*(s32*)&g_hero_frozen_flag) == 0) && (g_hero.state.current != HERO_STATE_STAND_STILL)) {
            hero_part_19 = g_hero.motion.velocity;
            hero_update_held_grab();
            hero_resolve_stick_direction(1.0f, 0);
            g_hero.target_speed = 0.0f;
            hero_approach_speed(0.0f, 0.0035f);
            vec_clear_128((s32) hero_part_19);
            ClipHeroVelocityAtWall(0);
            if (g_hero.air_frames != 0) {
                hero_apply_mode_transform((s32) hero_part_19, (s32) g_hero.motion.resolved_velocity_z, 0.0069444445f);
                hero_cancel_velocity_into_wall();
                break;
            }
            hero_apply_mode_transform((s32) hero_part_19, (s32) hero_part_19, 0.015000001f);
            break;
        }
        break;
    case HERO_STATE_DEATH_145:                                      /* switch 1 */
        if (g_hero.move_lock_timer < 0xA) {
            if (g_hero_frozen_flag == 0) {
                if (g_hero.state.current != HERO_STATE_STAND_STILL) {
                    g_hero.move_lock_timer = 0x28;
                    g_hero.state.control_mode = HERO_MODE_IDLE;
                    g_hero.camera_id = HERO_CAMERA_FOLLOW;
                    hero_detach_from_object_us2(0);
                    FadeToBlack(0x10);
                    g_hero.fall_fade_pending = 1;
                }
            }
        }
        break;
    case HERO_STATE_ATTACK_147:                                      /* switch 1 */
        if (((*(s32*)&g_hero_frozen_flag) == 0) && (g_hero.state.current != HERO_STATE_STAND_STILL)) {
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
            if (shooter_update_ranged_attack((s32) hero_moby_2) != 0) {
                hero_l18_set_move_state_us2(0x8D, 1);
            }
        }
        break;
    case 0x94:                                      /* switch 1 */
        if (((*(s32*)&g_hero_frozen_flag) == 0) && (g_hero.state.current != HERO_STATE_STAND_STILL)) {
            g_hero.motion.move_yaw = g_hero.downhill_yaw;
            g_hero.target_speed = 0.09166667f;
            ApproachHeroVelocity(0.0069444445f);
                    hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.005f);
            break;
        }
        break;
    case 0x8F:                                      /* switch 1 */
        if (((*(s32*)&g_hero_frozen_flag) == 0) && (g_hero.state.current != HERO_STATE_STAND_STILL)) {
            hero_update_held_grab();
            hero_resolve_stick_direction(0.09583334f, 0);
            if (g_hero.move_lock_timer == 0) {
                hero_steer_airborne_by_state();
            }
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0033333334f);
            if (g_hero.motion.velocity[2] < -0.16666667f) {
                g_hero.motion.velocity[2] = -0.16666667f;
            }
        }
        break;
    case 0x8E:                                      /* switch 1 */
        if (((*(s32*)&g_hero_frozen_flag) == 0) && (g_hero.state.current != HERO_STATE_STAND_STILL)) {
            hero_resolve_stick_direction(0.09583334f, 0);
            hero_update_held_grab();
            if (g_hero.locked_on != 0) {
                hero_update_turn_from_anim();
            } else {
                g_hero.lock_yaw = (f32) g_hero.motion.rot[2];
                qcopy(g_hero.items[6].lock_dir, g_hero.rot_matrix);
                float_value_49 = 0.10762865f;
                float_value_44 = 0.033f;
                if (g_hero.run_quick_turn != 0) {
                    float_value_49 = 0.13671748f;
                    float_value_44 = 0.037f;
                }
                hero_steer_heading(0, float_value_44, 0.15f, float_value_49);
            }
            hero_approach_speed(0.005f, 0.0055555557f);
            if (g_hero.motion.flat_speed < 0.011666667f) {
                g_hero.run_turning = 1U;
                if ((math_fabs(g_hero.motion.yaw_error) > 1.7453294f) && (g_hero.stick_magnitude > 0.8f)) {
                    g_hero.run_quick_turn = 1U;
                }
            }
            stick_input = ReadPadFloatHistory(0);
            if ((FastDiffRots(stick_input, ReadPadFloatHistory(2)) > 2.617994f) && (math_fabs(g_hero.motion.yaw_error) > 1.2217306f) && (g_hero.stick_magnitude > 0.8f)) {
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
                    abs_value_6 = 0.09583334f - (math_fabs(g_hero.motion.yaw_error) * 0.02122066f);
                    if (abs_value_6 < 0.0f) {
                        abs_value_6 = 0.0f;
                    }
                    if (abs_value_6 < g_hero.target_speed) {
                        g_hero.target_speed = abs_value_6;
                    }
                }
            }
            if (g_hero.locked_on != 0) {
                hero_set_push_direction((s32) g_hero.items[6].lock_dir);
            } else {
                hero_set_push_direction((s32) g_hero.motion.move_dir);
            }
            ClipHeroVelocityAtWall(1);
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
        if ((g_hero_frozen_flag == 0) && (g_hero.state.current != HERO_STATE_STAND_STILL)) {
            length_10 = vec_length_xy((s32)g_hero.motion.velocity);
            if (g_hero.air_frames != 0) {
                length_10 = length_10 * 0.99f;
            } else {
                length_10 = length_10 * 0.92f;
            }
            func_L00_002EE4D8((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, length_10);
            hero_part_26 = ((void*)((char *)&g_hero + 0xF0)) - 0xF0;
            (*(s32*)((s8 *)(hero_part_26) + 0xF8)) = 0;
            if ((*(s16*)((s8 *)(hero_part_26) + 0x34E)) != 0) {
                hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)((char *)&g_hero + 0xF0) + 0x30, 0.0061111115f);
            } else {
                hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.004f);
            }
        }
        break;
    case 0x60:                                      /* switch 1 */
    case HERO_STATE_CUTSCENE:                                      /* switch 1 */
        vec_clear_128((s32)g_hero.motion.velocity);
        break;
    }
    if (hero_word_3 != g_hero.state.step) {
        g_hero.step_frames = 0;
    }
    if (int_value_5 != (hero_moby_2->next_seq)) {
        g_hero.anim_seq_frames = 0;
    }
}
