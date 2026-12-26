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
extern void part_spawn_white_flash_pal(s32, s32, s32, f32);
extern void *part_spawn_bubble_pal(s32, s32, f32, f32);
extern void snd_stop_voice(s32);
extern s32 PlayMobySound(s32, s32, s32);
extern void RippleDisturb(s32, s32, void *, f32, f32, f32, f32);
extern void pad_clamp_stick_to_unit_range(s32, s32, f32);
extern float AdjustHeroAnimationSpeedForTargetFrame(f32, f32, f32, f32);
extern f32 math_blend_table_entries_by_clock(s32, s32);
extern void hero_start_pose_offset(f32, f32, f32);
extern void part_spawn_jittered_after_delay(s32, s32);
extern void part_emit_hero_side_particles_pal(s32, s32);
extern void part_emit_hero_trail_spark_pal(s32, s32);
extern void EmitHeroRandomizedMotionEffects_pal(s32, s32, s32);
extern void part_emit_hero_dust_and_debris_pal(s32, s32, s32);
extern void EmitHeroTimedEffects_pal(void);
extern void cam_set_limits_first(f32, f32);
extern void cam_set_limits_second(f32, f32);
extern void cam_set_limits_third(f32, f32);
extern void cam_set_limits_fourth(f32, f32);
extern void ProbeHeroAirborneWallContact_pal(void);
extern s32 hero_find_ledge_grab_pal(s32, s32, s32);
extern s32 hero_slot_item_id(s32);
extern void hero_update_turn_from_anim_pal(void);
extern s32 math_is_below_plane_within_depth(f32);
extern void hero_resolve_stick_direction(f32, s32);
extern void hero_update_target_speed_pal(void);
extern void hero_rotate_matrix(f32, f32, f32);
extern void hero_steer_heading(s32, f32, f32, f32);
extern void hero_set_turn_rates_pal(void);
extern void hero_approach_speed(f32, f32);
extern void hero_compute_push_direction(f32);
extern void hero_set_push_direction(s32);
extern void hero_cancel_velocity_into_wall_pal(void);
extern void hero_build_move_impulse(f32, f32);
extern f32 hero_get_speed_along_forward(s32);
extern void ApproachHeroVelocity_pal(f32);
extern void ApplyHeroGravityAndJumpMotion_pal(void);
extern void hero_update_airborne_steering_pal(void);
extern void hero_l00_select_aim_target(f32, f32, f32);
extern void hero_apply_mode_pose_offsets_pal(void);
extern void UpdateHeroMotionResponseParameters_pal(void);
extern void UpdateHeroLeanAndSwayParameters(void);
extern void hero_apply_reference_tilt_rotation(s32, s32, s32, f32, f32, f32);
extern void hero_shrink_vector_by_amount(f32);
extern void hero_steer_reference_point_pal(void);
extern f32 hero_get_direction_angle_delta(s32, s32);
extern s32 hero_play_sound(s32, s32);
extern void snd_update_slot_object(s32, s32, s32);
extern void hero_try_surface_push_response(f32, f32, f32);
extern void part_emit_effects_at_nearby_mobys_pal(s32, s32);
extern void part_emit_hero_radial_particles_pal(void);
extern void hero_setup_attached_object_transform_pal(void);
extern void hero_update_height_offset_pal(void);
extern s32 hero_try_start_grab_pal(void);
extern void set_hero_animation_pal(s32, s32, f32);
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
extern void hero_update_held_grab_pal(void);
extern s32 shooter_update_ranged_attack_pal(s32);
extern s32 SelectHeroStateAnimation(s32);
extern void hero_exit_vehicle_mode_pal(s32);
extern void hero_slide_along_wall_pal(s32);
extern s32 hero_l20_set_move_state_pal(s32, s32);
extern s32 g_hero_sound_flag_4;
extern char g_impact_effect_data[] MACRO_ADDR;
extern void moby_l00_raise_state_to_8();
extern void moby_raise_state_to_eight_copy();

/* Runs the hero state machine for one frame: one big switch on the hero state decides movement and animation. (PAL version) */
void hero_l20_update_state_machine_pal(void) {
    f32 speed;
    s32 limit_a;
    s32 *frame_counter;
    Hero *hero_view;
    f32 vec_00[4] __attribute__((aligned(16)));
    f32 vec_10[4] __attribute__((aligned(16)));
    f32 vec_20[4] __attribute__((aligned(16)));
    f32 vec_30[4] __attribute__((aligned(16)));
    f32 vec_40[4] __attribute__((aligned(16)));
    f32 vec_50[4] __attribute__((aligned(16)));
    f32 vec_60[4] __attribute__((aligned(16)));
    f32 mat_70[16] __attribute__((aligned(16)));
    f32 vec_b0[4] __attribute__((aligned(16)));
    f32 vec_c0[4] __attribute__((aligned(16)));
    f32 vec_d0[4] __attribute__((aligned(16)));
    f32 stick_turn;
    f32 scale_a;
    f32 scale_b;
    s32 anim_id;
    s32 anim_blend;
    f32 scale_c;
    void *hero_field_a60;
    void* pval_1;
    void* pval_2;
    f32 fval_1;
    void* pval_3;
    s32 ival_1;
    void* pval_4;
    s32 ival_2;
    s32 ival_3;
    void* pval_5;
    s32 ival_4;
    void* pval_6;
    s32 lim;
    s32 lim2;
    s32 lim3;
    s32 selected;
    f32 scale_d;
    s32 count;

    f32 local_float_e0;
    f32 local_float_e4;
    f32 local_float_e8;
    f32 local_float_ec;
    f32 local_float_f0;
    f32 local_float_f4;
    f32 local_float_f8;
    s32 local_int_fc;
    f32 local_float_100;
    s32 local_int_104;
    f32 local_float_108;
    f32 local_float_10c;
    f32 local_float_110;
    s32 local_int_114;
    s32 local_int_118;
    s32 local_int_11c;
    f32 fval_2;
    f32 fval_3;
    f32 fval_4;
    f32 fval_5;
    f32 fval_6;
    f32 fval_7;
    f32 fval_8;
    f32 fval_9;
    f32 fval_10;
    f32 fval_11;
    f32 fval_12;
    f32 fval_13;
    f32 fval_14;
    f32 fval_15;
    f32 fval_16;
    f32 fval_17;
    f32 fval_18;
    f32 fval_19;
    f32 fval_20;
    f32 fval_21;
    f32 fval_22;
    f32 fval_23;
    f32 fval_24;
    f32 fval_25;
    f32 fval_26;
    f32 fval_27;
    f32 fval_28;
    f32 fval_29;
    f32 fval_30;
    f32 fval_31;
    f32 fval_32;
    f32 fval_33;
    f32 fval_34;
    f32 fval_35;
    f32 fval_36;
    f32 fval_37;
    f32 fval_38;
    f32 fval_39;
    f32 fval_40;
    f32 fval_41;
    f32 fval_42;
    f32 fval_43;
    f32 fval_44;
    f32 fval_45;
    f32 fval_46;
    f32 fval_47;
    f32 fval_48;
    f32 fval_49;
    f32 fval_50;
    f32 fval_51;
    f32 fval_52;
    f32 fval_53;
    f32 fval_54;
    f32 fval_55;
    f32 fval_56;
    f32 fval_57;
    f32 fval_58;
    f32 fval_59;
    f32 fval_60;
    f32 fval_61;
    f32 fval_62;
    f32 fval_63;
    f32 fval_64;
    f32 fval_65;
    f32 fval_66;
    f32 fval_67;
    f32 fval_68;
    f32 fval_69;
    f32 fval_70;
    f32 fval_71;
    f32 fval_72;
    f32 fval_73;
    f32 fval_74;
    f32 fval_75;
    f32 fval_76;
    f32 fval_77;
    f32 fval_78;
    f32 fval_79;
    f32 fval_80;
    f32 fval_81;
    f32 fval_82;
    f32 fval_83;
    f32 fval_84;
    f32 fval_85;
    f32 fval_86;
    f32 fval_87;
    f32 fval_88;
    f32 fval_89;
    f32 fval_90;
    f32 fval_91;
    f32 fval_92;
    f32 fval_93;
    f32 fval_94;
    f32 fval_95;
    f32 fval_96;
    f32 fval_97;
    f32 fval_98;
    f32 fval_99;
    f32 fval_100;
    f32 fval_101;
    f32 fval_102;
    f32 fval_103;
    f32 fval_104;
    f32 fval_105;
    f32 fval_106;
    f32 fval_107;
    f32 fval_108;
    f32 fval_109;
    f32 fval_110;
    f32 fval_111;
    f32 fval_112;
    f32 fval_113;
    f32 fval_114;
    f32 fval_115;
    f32 fval_116;
    f32 fval_117;
    f32 fval_118;
    f32 fval_119;
    f32 fval_120;
    f32 fval_121;
    f32 fval_122;
    f32 fval_123;
    f32 fval_124;
    f32 fval_125;
    f32 fval_126;
    f32 fval_127;
    f32 fval_128;
    f32 fval_129;
    f32 fval_130;
    f32 fval_131;
    f32 fval_132;
    f32 fval_133;
    f32 fval_134;
    f32 fval_135;
    f32 fval_136;
    f32 fval_137;
    f32 fval_138;
    f32 fval_139;
    f32 fval_140;
    f32 fval_141;
    f32 fval_142;
    f32 fval_143;
    f32 fval_144;
    f32 fval_145;
    f32 fval_146;
    f32 fval_147;
    f32 fval_148;
    f32 fval_149;
    f32 fval_150;
    f32 fval_151;
    f32 fval_152;
    f32 fval_153;
    f32 fval_154;
    f32 fval_155;
    f32 fval_156;
    f32 fval_157;
    f32 fval_158;
    s16 ival_5;
    s32 ival_6;
    s16 ival_7;
    s32 ival_8;
    s32 ival_9;
    s32 ival_10;
    s32 ival_11;
    s32 ival_12;
    s32 ival_13;
    s32 ival_14;
    s32 ival_15;
    s32 ival_16;
    s32 ival_17;
    s32 ival_18;
    s32 ival_19;
    s32 ival_20;
    s32 ival_21;
    s32 ival_22;
    s32 ival_23;
    s32 ival_24;
    s32 ival_25;
    s32 ival_26;
    s32 ival_27;
    s32 ival_28;
    s32 ival_29;
    s32 ival_30;
    s32 ival_31;
    s32 ival_32;
    s32 ival_33;
    s32 ival_34;
    s32 ival_35;
    s32 ival_36;
    s32 ival_37;
    s32 ival_38;
    s32 ival_39;
    s32 ival_40;
    s32 ival_41;
    s32 ival_42;
    s32 ival_43;
    s32 ival_44;
    s32 ival_45;
    s32 ival_46;
    s32 ival_47;
    s32 ival_48;
    s32 ival_49;
    s32 ival_50;
    s32 ival_51;
    s32 ival_52;
    s32 ival_53;
    s32 ival_54;
    s32 ival_55;
    s32 ival_56;
    s32 ival_57;
    s32 ival_58;
    s32 ival_59;
    s32 ival_60;
    s32 ival_61;
    s32 ival_62;
    s32 ival_63;
    s32 ival_64;
    s32 ival_65;
    s32 ival_66;
    s32 ival_67;
    s32 ival_68;
    s32 ival_69;
    s32 ival_70;
    s32 ival_71;
    s32 ival_72;
    s32 ival_73;
    s32 ival_74;
    s32 ival_75;
    s32 ival_76;
    s32 ival_77;
    s32 ival_78;
    s32 ival_79;
    s32 ival_80;
    s32* pval_7;
    s32* pval_8;
    u16 ival_81;
    u16 ival_82;
    u16 ival_83;
    u32 ival_84;
    u32 ival_85;
    u32 ival_86;
    u32 ival_87;
    u32 ival_88;
    u32 ival_89;
    u32 ival_90;
    u32 ival_91;
    u32 ival_92;
    u32 ival_93;
    u32 ival_94;
    u32 ival_95;
    u8 ival_96;
    u8 ival_97;
    u8 ival_98;
    u8 ival_99;
    void* pval_9;
    void* pval_10;
    void* pval_11;
    VoicePoolRow *pval_12;
    void* pval_13;
    VoicePoolRow *pval_14;
    VoicePoolRow *pval_15;
    Moby *pval_16;
    VoicePoolRow *pval_17;
    void* pval_18;
    void* pval_19;
    void* pval_20;
    Moby *pval_21;
    Hero *hero_field_7c;
    f32 turn;
    f32 angle;
    f32 min_value;
    Hero *hero_field_a30;
    void* pval_22;
    void* pval_23;
    void* pval_24;
    void* pval_25;
    void* pval_26;
    void* pval_27;
    void* pval_28;
    void* pval_29;
    void* pval_30;
    void* pval_31;
    void* pval_32;
    void* pval_33;
    void* pval_34;
    void* pval_35;
    void* pval_36;
    void* pval_37;
    void* pval_38;
    void* pval_39;
    void* pval_40;
    void* pval_41;
    void* pval_42;
    void* pval_43;
    void* pval_44;
    Moby *pval_45;
    void* pval_46;
    void* pval_47;
    void* pval_48;
    Moby *pval_49;
    Moby *pval_50;
    Moby *pval_51;
    void* pval_52;
    void* pval_53;
    void* pval_54;
    void* pval_55;
    void* pval_56;
    void* pval_57;
    void* pval_58;
    void* pval_59;
    void* pval_60;
    void* pval_61;

    local_int_114 = g_hero.state.step;
    pval_21 = g_hero.moby;
    local_int_118 = (s32) (pval_21->next_seq);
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
            hero_build_move_impulse(0.5f, 0.040000003f);
        }
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        hero_resolve_stick_direction(1.0f, 0);
        ival_85 = g_hero.state.current;
        if ((ival_85 == HERO_STATE_LOOK) || (ival_85 == HERO_STATE_LOOK_WITH_WEAPON)) {
            if (g_hero.hide_hero != 0) {
                (*(VecQuad*)vec_00) = 0;
                vec_00[0] = 1.0f;
                matrix_mul_vec3((s32) g_hero.motion.move_dir, (s32)((VecQuad*)vec_00), (s32)&g_hero_aim_data[0x218]);
                g_hero.motion.move_yaw = ((HeroView *)g_hero_aim_data)->f[0];
                hero_steer_heading(0, 1.44f, 0.0f, 3.4906592f);
                if ((g_hero.item_hands != 0) && (g_hero.state_timer == 0x64)) {
                    if (((HeroView *)g_progress_statistics)->uh[0xD8/2] < 0xFFFF) {
                        ((HeroView *)g_progress_statistics)->uh[0xD8/2]++;
                    }
                    if (((s32)g_frame_counter * 5 + 2) / 6 > ((HeroView *)g_progress_statistics)->u[0xDC/4]) {
                        ((HeroView *)g_progress_statistics)->u[0xDC/4] = ((s32)g_frame_counter * 5 + 2) / 6;
                    }
                    ((HeroView *)g_progress_statistics)->u[0xE0/4] = ((HeroView *)g_progress_statistics)->u[0xE0/4] | (1 << g_current_map_index) | 0x80000000;
                }
            }
        }
        if (g_hero.state.current == HERO_STATE_STOP) {
            if (hero_try_start_grab_pal() != 0) {
                break;
            }
        }
        if (g_hero.state.current == HERO_STATE_CROUCH) {
            if ((g_hero.stick_magnitude > 0.2f) || (ival_97 = (*(u8*)((s8 *)((char *)g_hero.moby) + 0x43)), (ival_97 == 0xE)) || (ival_97 == 0xF)) {
                if (g_hero.state.current == HERO_STATE_CROUCH) {
                    hero_steer_heading(0, 0.0028800003f, 0.10080001f, 0.13962635f);
                }
                if (math_fabs(g_hero.motion.yaw_rate) > 0.0069813184f) {
                    ival_11 = g_hero.motion.yaw_rate < 0.0f;
                    ival_11 += 0xE;
                    if ((*(u8*)((s8 *)((char *)g_hero.moby) + 0x43)) != ival_11) {
                        set_hero_animation_pal(ival_11, 0, 4.0f);
                    }
                    fval_2 = math_fabs(g_hero.motion.yaw_rate) * 12.564863f;
                    g_hero.anim_speed = fval_2;
                    if (fval_2 < 0.55f) {
                        g_hero.anim_speed = 0.55f;
                    }
                    if (g_hero.anim_speed > 2.5f) {
                        g_hero.anim_speed = 2.5f;
                    }
                } else if (g_hero.motion.yaw_rate == 0.0f) {
                    if ((*(u8*)((s8 *)((char *)g_hero.moby) + 0x43)) != 0xD) {
                        set_hero_animation_pal(0xD, 0, 6.0f);
                    }
                }
            }
        }
            ival_94 = g_hero.state.current;
            g_hero.target_speed = 0.0f;
            if (ival_94 == HERO_STATE_STOP) {
                fval_105 = g_hero.motion.move_slope + 1.0f;
                if (fval_105 > 1.0f) {
                    fval_105 = 1.0f;
                }
                pval_16 = g_hero.moby;
                fval_131 = fval_105 * 0.0108f;
                g_hero.stop_decel = fval_131;
                if ((pval_16->seq) == (pval_16->next_seq)) {
                    fval_126 = g_hero.motion.flat_speed / fval_131;
                    if ((fval_126 > 4.0f) && ((f32) (pval_16->next_frame) < 5.5f)) {
                        AdjustHeroAnimationSpeedForTargetFrame(13.0f, fval_126, 0.5f, -1.0f);
                        if (g_hero.anim_speed > 1.1f) {
                            g_hero.anim_speed = 1.1f;
                        }
                    } else if ((f32) (*(u8*)((s8 *)((char *)g_hero.moby) + 0x41)) > 6.5f) {
                        g_hero.anim_speed = 1.0f;
                    }
                }
            } else if (ival_94 == HERO_STATE_CROUCH) {
                fval_131 = 0.0108f;
                if (g_hero.on_ice_ground != 0) {
                    fval_131 = 0.00068000006f;
                }
            } else {
                fval_131 = 0.007080001f;
            }
            hero_approach_speed(0.0f, fval_131);
            vec_clear_128((s32)g_hero.motion.velocity);
            hero_shrink_vector_by_amount(fval_131);
            if ((g_hero.on_magnet_ground != 0) && (g_status_flag_b[3] != 0)) {
                ival_57 = (s32)g_hero.motion.velocity;
                if (g_hero.ground_distance > 0.2f) {
                    hero_apply_mode_transform(ival_57, ival_57 + 0x30, 0.0088f);
                } else {
                    hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0216f);
                    if (g_hero.ground_moby != 0) {
                        qcopy(g_hero.motion.pos, g_hero.ground_point);
                        g_hero.ground_distance = 0.0f;
                        g_hero.air_frames = 0;
                    }
                }
            } else {
                hero_slide_along_wall_pal(0);
                if (g_hero.air_frames == 0) {
                    hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0216f);
                } else {
                    hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.010000001f);
                    hero_cancel_velocity_into_wall_pal();
                }
            }
        break;
    case HERO_STATE_FREEZE_IN_WATER:                                      /* switch 1 */
        hero_field_7c = &g_hero;
        if (*(s32 *)((char *)(u8 *)hero_field_7c + 0x7A4) == 0) {
            ival_28 = CreateMoby(0x52A);
            *(s32 *)((char *)(u8 *)hero_field_7c + 0x7A4) = ival_28;
            if (*(s32 *)((char *)(u8 *)hero_field_7c + 0x7A4) != 0) {
            qcopy((u8 *)ival_28 + 0x10, hero_field_7c->motion.pos);
            qcopy((u8 *)ival_28 + 0xF0, hero_field_7c->motion.rot);
            (*(s16*)((s8 *)(ival_28) + 0x32)) = 0x40;
            (*(s8*)((s8 *)(*(s32 *)((char *)(u8 *)hero_field_7c + 0x7A4)) + 0x31)) = 1;
            (*(s8*)((s8 *)(*(s32 *)((char *)(u8 *)hero_field_7c + 0x7A4)) + 0x30)) = 0;
            (*(u8*)((s8 *)(*(s32 *)((char *)(u8 *)hero_field_7c + 0x7A4)) + 0x23)) = 0U;
            ival_48 = *(s32 *)((char *)(u8 *)hero_field_7c + 0x7A4);
            (*(u16*)((s8 *)(ival_48) + 0x34)) = (u16) ((*(u16*)((s8 *)(ival_48) + 0x34)) | 0x800);
            func_002A0F48(*(s32 *)((char *)(u8 *)hero_field_7c + 0x7A4));
            PlayMobySound(0, 0, *(s32 *)((char *)(u8 *)hero_field_7c + 0x7A4));
            }
        }
        if (*(s32 *)((char *)(u8 *)hero_field_7c + 0x7A4) != 0) {
        (*(u8*)((s8 *)(*(s32 *)((char *)(u8 *)hero_field_7c + 0x7A4)) + 0x23)) += FloatToInt(6.0f);
        ival_50 = *(s32 *)((char *)(u8 *)hero_field_7c + 0x7A4);
        if ((u8) (*(u8*)((s8 *)(ival_50) + 0x23)) >= 0x81U) {
            (*(u8*)((s8 *)(ival_50) + 0x23)) = 0x80U;
        }
        ival_12 = *(s32 *)((char *)(u8 *)hero_field_7c + 0x7A4);
        pval_18 = hero_field_7c->moby;
        qcopy((u8 *)ival_12 + 0x10, (u8 *)pval_18 + 0x10);
        qcopy((u8 *)ival_12 + 0xF0, (u8 *)pval_18 + 0xF0);
        func_002A0F48(ival_12);
        }
        g_hero.motion.velocity[2] = 0.0f;
        func_L00_002EE4D8((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, vec_length_xy((s32)g_hero.motion.velocity) * 0.90400004f);
        hero_update_height_offset_pal();
        break;
    case HERO_STATE_SWIM:                                      /* switch 1 */
    case HERO_STATE_SWIM_IDLE:                                      /* switch 1 */
    case HERO_STATE_HYDRO_PACK_DASH:                                      /* switch 1 */
        if (g_hero.state.current == HERO_STATE_HYDRO_PACK_DASH) {
            if (g_hero.state_timer >= 0x3b) {
                (*(u16*)&g_hero_state_machine_word) = 0xFFFF;
            }
            snd_update_slot_object(5, (s32) g_hero.moby, 0xF);
            actuator_play_pattern(0x16);
        } else {
            ival_21 = g_hero.sound_slots[5];
            if (ival_21 != -1) {
                pval_17 = VOICE_ROW(ival_21);
                if (((s32)pval_17->voice.moby) == g_hero.moby) {
                    if ((pval_17->voice.state) != VOICE_FREE) {
                        snd_stop_voice(ival_21);
                    }
                }
            }
            g_hero.sound_slots[5] = -1;
        }
        if (g_hero.splash_effect_timer != 0) {
            FastDecTimer((s32) &g_hero.splash_effect_timer);
            ival_13 = (s32) ((u16) g_hero.splash_effect_timer << 0x10) >> 0x12;
            EmitHeroRandomizedMotionEffects_pal((ival_13 >= 9) ? 8 : ival_13, 0, 0);
        }
        if ((g_hero.state.current == HERO_STATE_SWIM) && (g_hero.anim_changing == 0)) {
            fval_48 = g_hero.anim_frame;
            if (fval_48 > 0.0f) {
                if (fval_48 < 10.0f) {
                    EmitHeroRandomizedMotionEffects_pal(4, 1, 0);
                }
            }
        }
        if (g_hero.state.current == HERO_STATE_SWIM_IDLE) {
            if (g_hero.state.prev == HERO_STATE_HYDRO_PACK_DASH) {
                ival_51 = g_hero.state_timer;
                if (ival_51 < 0xc) {
                    EmitHeroRandomizedMotionEffects_pal(((s32) (0x11 - ival_51) / 3) + 1, 1, 0);
                }
            }
        }
        ival_52 = g_hero.state.step;
        if (ival_52 == 1) {
            if (g_hero.state_timer == ival_52) {
                part_emit_hero_dust_and_debris_pal(3, 0x10, 0);
                if (g_ripple_surface != 0) {
                    RippleDisturb(g_ripple_surface, g_ripple_surface_data, 0, g_hero.motion.pos[0], g_hero.motion.pos[1], 0.4f, -0.3f);
                }
                g_hero.splash_effect_timer = 0x3a;
            }
            ival_35 = g_hero.swim_enter_frames + 1;
            g_hero.swim_enter_frames = ival_35;
            if (ival_35 >= 0x22) {
                g_hero.state.step = 0;
            }
        }
        stick_turn = 0.013962637f;
        stick_turn += (g_pad_state.analog[11] > g_pad_state.analog[10] ? g_pad_state.analog[11] : g_pad_state.analog[10]) * 0.010471976f;
        fval_118 = 0.0f;
        
        if ((((((PadDwords *)&g_pad_state)->held_pressed.l & (PAD_CROSS | PAD_SQUARE)) == 0x80)) || (g_hero.state.step == 1)) {
            fval_120 = g_pad_state.analog[11] * 1.5f;
            if (fval_120 > 1.0f) {
                fval_120 = 1.0f;
            }
            if (fval_120 < 0.2f) {
                fval_120 = 0.2f;
            }
            if (g_pad_state.model != 0x79) {
                ival_9 = g_hero.swim_square_hold_frames + 1;
                g_hero.swim_cross_hold_frames = 0U;
                fval_120 = ((f32) (s16) ival_9 * 0.029411765f) + 0.5f;
                g_hero.swim_square_hold_frames = (u16) ival_9;
                if (fval_120 > 1.0f) {
                    fval_120 = 1.0f;
                }
            }
            if ((g_hero.state.step == 1) && (fval_120 < 0.35f)) {
                fval_120 = 0.35f;
            }
            fval_118 = fval_120 * 1.361357f;
        } else if ((s32) ((PadDwords *)&g_pad_state)->held_pressed.l & PAD_CROSS) {
            fval_119 = g_pad_state.analog[10] * 1.5f;
            if (fval_119 > 1.0f) {
                fval_119 = 1.0f;
            }
            if (fval_119 < 0.2f) {
                fval_119 = 0.2f;
            }
            if (g_pad_state.model != 0x79) {
                count = g_hero.swim_cross_hold_frames + 1;
                g_hero.swim_square_hold_frames = 0U;
                g_hero.swim_cross_hold_frames = count;
                fval_119 = ((f32) (s16) count * 0.029411765f) + 0.5f;
                if (fval_119 > 1.0f) {
                    fval_119 = 1.0f;
                }
            }
            if ((f32) g_hero.underwater_air < 1500.0f) {
                fval_119 = 1.0f;
            }
            fval_118 = fval_119 * -1.361357f;
        } else {
            g_hero.swim_cross_hold_frames = 0U;
            g_hero.swim_square_hold_frames = 0U;
        }
        if ((s32) ((PadDwords *)&g_pad_state)->held_pressed.l & PAD_CROSS) {
            g_hero.jump_button_frames = (u16) (g_hero.jump_button_frames + 1);
            if (g_pad_state.analog[10] > 0.75f) {
                ival_8 = g_hero.swim_hard_press_frames + 1;
                g_hero.swim_hard_press_frames = ival_8;
                if ((s16) ival_8 >= 0x4c) {
                    ival_82 = ((HeroView *)g_progress_statistics)->uh[0x84/2];
                    if (ival_82 <= 0xFFFEU) {
                        ((HeroView *)g_progress_statistics)->uh[0x84/2] = (u16) (ival_82 + 1);
                    }
                }
                ival_36 = (*(s32*)&g_frame_counter);
                if ((u32) ((HeroView *)g_progress_statistics)->u[0x88/4] < (u32) (((s32)ival_36 * 5 + 2) / 6)) {
                    ((HeroView *)g_progress_statistics)->u[0x88/4] = (u32) (((s32)ival_36 * 5 + 2) / 6);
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
            hero_view = &g_hero;
            if ((g_frame_l20_counter - *(s32 *)((char *)(u8 *)hero_view + 0xA54)) < 0x3a) {
                (hero_view->swim_cross_tap_count)++;
            }
            *(s32 *)((char *)(u8 *)hero_view + 0xA54) = g_frame_l20_counter;
        }
        if ((s16) g_hero.jump_button_frames >= 0x3b) {
            g_hero.swim_cross_tap_count = 0;
        }
        if ((s32) ((PadDwords *)&g_pad_state)->held_pressed.l & PAD_SQUARE) {
            g_hero.swim_cross_tap_count = 0;
        }
        if (g_hero.state.current == HERO_STATE_SWIM_IDLE) {
            fval_118 = 0.0f;
        }
        fval_56 = g_hero.motion.rot[1];
        math_approach_with_velocity((s32) &g_hero.motion.rot[1], fval_118, (s32) ((char *)&g_hero + 0xA28), 0.0216f, 0.28800002f, stick_turn, 0);
        fval_78 = fast_subtract_rotations(g_hero.motion.rot[1], fval_56);
        hero_resolve_stick_direction(1.0f, 0);
        hero_steer_heading(0, 0.01008f, 0.115200005f, 0.10471977f);
        g_hero.swim_yaw_rate = (f32) g_hero.motion.yaw_rate;
        fast_dec_word_timer((s32) &g_hero.swim_enter_timer);
        if (g_hero.state.step == 1) {
            g_hero.target_speed = 0.120000005f;
        } else if (g_hero.state.current == HERO_STATE_HYDRO_PACK_DASH) {
            if ((s32) ((PadDwords *)&g_pad_state)->held_pressed.l & (PAD_R2 | PAD_R1)) {
                g_hero.target_speed = 0.14000002f;
            } else {
                g_hero.target_speed = 0.056000005f;
            }
        } else {
            g_hero.target_speed = 0.060000002f;
        }
        fval_154 = g_hero.stick_magnitude;
        if (((s32) ((PadDwords *)&g_pad_state)->held_pressed.l & (PAD_CROSS | PAD_SQUARE)) || (g_hero.state.step == 1)) {
            if (fval_154 < 1.0f) {
                fval_154 = 1.0f;
            }
        }
        if (g_hero.stick_magnitude > 0.15f) {
            fval_97 = 0.35f;
            if (g_hero.state.current == HERO_STATE_HYDRO_PACK_DASH) {
                fval_97 = 0.4f;
            }
            if (fval_154 < fval_97) {
                fval_154 = fval_97;
            }
        }
        if ((g_hero.state.current != HERO_STATE_HYDRO_PACK_DASH) || !((s32) ((PadDwords *)&g_pad_state)->held_pressed.l & (PAD_R2 | PAD_R1))) {
            g_hero.target_speed = (f32) (g_hero.target_speed * fval_154);
        }
        if (fast_dec_word_timer((s32)&g_hero.puff_timer) != 0) {
            hero_field_a30 = &g_hero;
            moby_transform_joint_to_world((s32) g_hero.moby, 4, (s32)((VecQuad*)vec_00));
            (*(VecQuad*)vec_20) = 0;
            vec_20[0] = 0.4f;
            matrix_mul_vec3((s32) ((VecQuad*)vec_20), (s32) ((VecQuad*)vec_20), (s32) g_hero.moby->rot_rows);
            FastVecAdd((s32)((VecQuad*)vec_00), (s32)((VecQuad*)vec_00), (s32) ((VecQuad*)vec_20));
            qcopy(vec_10, g_hero.motion.displacement);
            vec_scale_to_length((s32) ((VecQuad*)vec_20), (s32) ((VecQuad*)vec_20), 0.030000001f);
            FastVecAdd((s32) ((VecQuad*)vec_10), (s32) ((VecQuad*)vec_10), (s32) ((VecQuad*)vec_20));
            vec_10[2] += 0.040000003f;
            part_spawn_bubble_pal((s32)((VecQuad*)vec_00), (s32) ((VecQuad*)vec_10), 25200.0f, -1.0f);
            if ((f32) math_random_int_below(0x64) < 40.0f) {
                ival_58 = 3;
                ival_62 = 0x9;
            } else {
                ival_58 = 0x21;
                ival_62 = 0x4b;
            }
            hero_field_a30->puff_timer = math_random_int_range(ival_58, ival_62);
        }
        if (g_hero.state.current == HERO_STATE_HYDRO_PACK_DASH) {
            if (FastDecTimer((s32) &g_hero.pack_particle_timer) != 0) {
                pval_42 = g_hero.items[3].moby;
                if (pval_42 != 0) {
                    if ((*(s16*)((s8 *)(pval_42) + 0xAA)) == 0x261) {
                        for (ival_66 = 0; ival_66 < 4; ival_66++) {
                            moby_transform_joint_to_world((s32) pval_42, ival_66 % 2, (s32)((VecQuad*)vec_00));
                            (*(VecQuad*)vec_20) = 0;
                            vec_20[0] = -0.15f;
                            matrix_mul_vec3((s32) ((VecQuad*)vec_20), (s32) ((VecQuad*)vec_20), (s32) g_hero.moby->rot_rows);
                            FastVecAdd((s32)((VecQuad*)vec_00), (s32)((VecQuad*)vec_00), (s32) ((VecQuad*)vec_20));
                            vec_00[0] += math_random_float_range(0.0f, 0.03f);
                            vec_00[1] += math_random_float_range(0.0f, 0.03f);
                            vec_00[2] += math_random_float_range(0.0f, 0.03f);
                            qcopy(vec_10, g_hero.motion.displacement);
                            vec_add_offset((s32) ((VecQuad*)vec_10), (s32) ((VecQuad*)vec_10), -0.015000001f, g_hero.motion.rot[2], g_hero.motion.rot[1]);
                            g_hero.pack_particle_timer = FloatToInt((0.14000002f - g_hero.ground_speed) * 28.571424f);
                            part_spawn_bubble_pal((s32)((VecQuad*)vec_00), (s32) ((VecQuad*)vec_10), math_random_float_range(6300.0f, 9450.0f), -1.0f);
                        }
                    }
                }
            }
            if (g_hero.state.current == HERO_STATE_HYDRO_PACK_DASH) {
                hero_approach_speed(0.0052000005f, 0.0032000002f);
            } else {
                goto block_198;
            }
        } else {
block_198:
            hero_approach_speed(0.0028000001f, 0.0016000001f);
        }
        fval_75 = FastAddRotations(-g_hero.motion.rot[1], 0.0f);
        ival_86 = g_hero.state.current;
        if (ival_86 == HERO_STATE_HYDRO_PACK_DASH) {
            vec_build_spherical_offset((s32) g_hero.motion.velocity, g_hero.ground_speed, g_hero.motion.rot[2], fval_75);
        } else if (ival_86 == HERO_STATE_SWIM) {
            fval_121 = g_hero.ground_speed * math_blend_table_entries_by_clock((s32)g_hero_l20_blend_table, 0x1E) * 5.0f;
            if ((g_hero.state.prev == HERO_STATE_HYDRO_PACK_DASH) && (g_hero.state_timer < 0xc) && (fval_121 < 0.09f)) {
                fval_121 = 0.09f;
            }
            vec_build_spherical_offset((s32)g_hero.motion.velocity, fval_121, g_hero.motion.rot[2], fval_75);
        } else if (ival_86 == HERO_STATE_SWIM_IDLE) {
            local_float_e0 = FastVecLength((s32) g_hero.motion.momentum);
            if (g_hero.state.prev == HERO_STATE_HYDRO_PACK_DASH) {
                ApproachValue((s32) &local_float_e0, 0.0f, 0.0032000002f);
            } else {
                ApproachValue((s32) &local_float_e0, 0.0f, 0.0016000001f);
            }
            vec_scale_to_length((s32)g_hero.motion.momentum, (s32)g_hero.motion.momentum, local_float_e0);
            qcopy(g_hero.motion.velocity, g_hero.motion.momentum);
        }
        hero_slide_along_wall_pal(0);
        fval_76 = g_hero.swim_yaw_rate * FastCos(fval_75) * -7.0f;
        math_approach_with_velocity((s32) g_hero.motion.rot, fval_76, (s32) ((char *)&g_hero + 0xA24), 0.007f, 0.17f, 0.024434613f, 0);
        cam_set_limits_second(0.009f, 0.22f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        fval_82 = fval_78 * 47.0f;
        ((HeroView *)g_hero_l20_state_alias)->f[0x114/4] = fval_82;
        ((HeroView *)g_hero_l20_state_alias)->f[0x118/4] = (f32) (fval_76 * 1.5f);
        ((HeroView *)g_hero_l20_state_alias)->f[0x110/4] = (f32) (fval_76 * 1.4f);
        if (fval_82 > 0.8726647f) {
            ((HeroView *)g_hero_l20_state_alias)->f[0x114/4] = 0.8726647f;
        } else if (fval_82 < -0.8726647f) {
            ((HeroView *)g_hero_l20_state_alias)->f[0x114/4] = -0.8726647f;
        }
        fval_49 = fval_78 * 40.0f;
        fval_23 = fval_76 * 1.1f;
        ((HeroView *)g_hero_l20_state_alias)->f[0x364/4] = 0.03f;
        ((HeroView *)g_hero_l20_state_alias)->f[0x368/4] = 0.22f;
        ((HeroView *)g_hero_l20_state_alias)->f[0x324/4] = fval_49;
        ((HeroView *)g_hero_l20_state_alias)->f[0x328/4] = fval_23;
        ((HeroView *)g_hero_l20_state_alias)->f[0x414/4] = 0.03f;
        ((HeroView *)g_hero_l20_state_alias)->f[0x418/4] = 0.22f;
        ((HeroView *)g_hero_l20_state_alias)->f[0x3D4/4] = fval_49;
        ((HeroView *)g_hero_l20_state_alias)->f[0x3D8/4] = fval_23;
        break;
    case HERO_STATE_SWIM_HURT:                                      /* switch 1 */
        ival_14 = 0xA - ((s32) g_hero.state_timer / 3);
        pval_29 = g_hero.motion.velocity;
        EmitHeroRandomizedMotionEffects_pal((ival_14 >= 9) ? 8 : ival_14, 0, 0);
        g_hero.motion.velocity[2] = 0.0f;
        func_L00_002EE4D8((s32) pval_29, (s32) pval_29, vec_length_xy((s32) pval_29) * 0.90400004f);
        hero_slide_along_wall_pal(0);
        break;
    case HERO_STATE_WATER_SURFACE_HURT:                                      /* switch 1 */
        part_spawn_jittered_after_delay(0xF, 0x1E);
        g_hero.motion.velocity[2] = 0.0f;
        func_L00_002EE4D8((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, vec_length_xy((s32)g_hero.motion.velocity) * 0.90400004f);
        hero_slide_along_wall_pal(0);
        hero_update_height_offset_pal();
        break;
    case HERO_STATE_DROWN:                                      /* switch 1 */
    case HERO_STATE_DYING_UNDERWATER:                                      /* switch 1 */
        local_float_e4 = FastVecLength((s32)g_hero.motion.momentum);
        ApproachValue((s32) &local_float_e4, 0.0f, 0.0016000001f);
        vec_scale_to_length((s32)g_hero.motion.momentum, (s32)g_hero.motion.momentum, local_float_e4);
        qcopy(g_hero.motion.velocity, g_hero.motion.momentum);
        if (fast_dec_word_timer((s32) (((void*)((char *)&g_hero + 0x160)) + 0x8D0)) == 2) {
            pval_37 = ((void*)((char *)&g_hero + 0x160)) - 0x160;
            moby_transform_joint_to_world((*(s32*)((s8 *)(pval_37) + 0x2290)), 4, (s32)((VecQuad*)vec_00));
            (*(VecQuad*)vec_20) = 0;
            vec_20[0] = 0.4f;
            matrix_mul_vec3((s32) ((VecQuad*)vec_20), (s32) ((VecQuad*)vec_20), (*(s32*)((s8 *)(pval_37) + 0x2290)) + 0xC0);
            FastVecAdd((s32)((VecQuad*)vec_00), (s32)((VecQuad*)vec_00), (s32) ((VecQuad*)vec_20));
            qcopy(vec_10, g_hero.motion.displacement);
            vec_scale_to_length((s32) ((VecQuad*)vec_20), (s32) ((VecQuad*)vec_20), 0.030000001f);
            FastVecAdd((s32) ((VecQuad*)vec_10), (s32) ((VecQuad*)vec_10), (s32) ((VecQuad*)vec_20));
            vec_10[2] += 0.040000003f;
            part_spawn_bubble_pal((s32)((VecQuad*)vec_00), (s32) ((VecQuad*)vec_10), 25200.0f, -1.0f);
            ival_37 = (*(s32*)((s8 *)(pval_37) + 0x1B8));
            if (ival_37 < 0x21) {
                limit_a = 5;
                ival_71 = math_random_int_range(2, 4) + ((s32) (*(s32*)((s8 *)(pval_37) + 0x1B8)) / limit_a);
                goto block_224;
            }
            if (ival_37 >= 0x3b) {
                ival_71 = math_random_int_range(0x8, 0x11);
block_224:
                (*(s32*)((s8 *)(pval_37) + 0xA30)) = ival_71;
            }
        }
        if (g_hero.water_spring_vel > 0.0f) {
            g_hero.water_spring_vel = 0.0f;
        }
        ApproachValue((s32) &g_hero.water_spring_vel, -0.030000001f, 0.0006f);
        g_hero.motion.velocity[2] = (f32) g_hero.water_spring_vel;
        break;
    case HERO_STATE_WATER_SURFACE_MOVE:                                      /* switch 1 */
    case HERO_STATE_WATER_SURFACE_ENTRY:                                      /* switch 1 */
        if (g_hero.state.current == HERO_STATE_WATER_SURFACE_ENTRY) {
            part_spawn_jittered_after_delay(0xF, 0x1E);
        }
        if (g_hero.motion.flat_speed > 0.030000001f) {
            part_emit_hero_trail_spark_pal(4, 0xC);
        }
        if ((g_hero.state.current == HERO_STATE_WATER_SURFACE_MOVE) && (g_hero.motion.flat_speed > 0.020000001f)) {
            part_emit_hero_side_particles_pal(0, 1);
        }
        if (g_hero.splash_effect_timer != 0) {
            g_hero.splash_effect_timer -= 1;
            ival_15 = g_hero.splash_effect_timer >> 3;
            EmitHeroRandomizedMotionEffects_pal((ival_15 >= 7) ? 6 : ival_15, 0, 0);
        }
        g_hero.anim_speed = 0.6f;
        hero_resolve_stick_direction(0.060000002f, 0);
        if ((g_pad_state.no_direction == 0) && (g_hero.target_speed < 0.030000001f)) {
            g_hero.target_speed = 0.030000001f;
        }
        hero_steer_heading(0, 0.01008f, 0.115200005f, 0.10471977f);
        fast_dec_word_timer((s32)&g_hero.surface_still_timer);
        if (g_hero.state.current == HERO_STATE_WATER_SURFACE_MOVE) {
            if ((g_pad_state.no_direction != 0) && (g_hero.surface_still_timer != 0)) {
                g_hero.target_speed = 0.060000002f;
            }
            if (math_fabs(g_hero.motion.yaw_error) > 0.78539824f) {
                g_hero.target_speed = 0.0f;
            }
            hero_approach_speed(0.0016000001f, 0.002f);
            fval_67 = g_hero.ground_speed * math_blend_table_entries_by_clock((s32)g_hero_l20_blend_table, 0x1E) * 5.5f;
            g_hero.motion.velocity[0] = (f32) (FastCos(g_hero.motion.rot[2]) * fval_67);
            fval_25 = FastSin(g_hero.motion.rot[2]) * fval_67;
            g_hero.motion.velocity[2] = 0.0f;
            g_hero.motion.velocity[1] = fval_25;
        } else {
            g_hero.ground_speed = 0.0f;
            vec_clear_128((s32)g_hero.motion.velocity);
        }
        if ((g_hero.state.current == HERO_STATE_WATER_SURFACE_MOVE) && (g_hero.anim_changing == 0)) {
            fval_50 = g_hero.anim_frame;
            if ((fval_50 > 0.0f) && (fval_50 < 10.0f)) {
                EmitHeroRandomizedMotionEffects_pal(4, 1, 0);
            }
        }
        hero_shrink_vector_by_amount(0.00168f);
        hero_slide_along_wall_pal(0);
        hero_update_height_offset_pal();
        break;
    case HERO_STATE_BIKE_85:                                      /* switch 1 */
        pval_19 = g_hero.ship_moby;
        qcopy(g_hero.motion.pos, (u8 *)pval_19 + 0x10);
        qcopy(g_hero.motion.rot, (u8 *)pval_19 + 0xF0);
        break;
    case HERO_STATE_BIKE_RACE:                                      /* switch 1 */
        FastVecScale((s32)((VecQuad*)vec_00), (s32)g_hero.gravity_dir, -1.0f);
        fval_122 = 0.0f;
        if (g_hero.stick_magnitude > 0.2f) {
            fval_122 = -g_hero.stick_y * 0.75f;
        }
        math_spring_float_to_goal((s32)&g_hero.slip_lean, (s32)&g_hero.slip_lean_vel, fval_122, 0.01008f, 0.43200004f, 0.036000002f);
        FastVecScale((s32) ((VecQuad*)vec_10), (s32)((u8 *)&g_hero), g_hero.slip_lean);
        FastVecAdd((s32)((VecQuad*)vec_00), (s32)((VecQuad*)vec_00), (s32) ((VecQuad*)vec_10));
        vec_scale_to_length((s32)((VecQuad*)vec_00), (s32)((VecQuad*)vec_00), 1.0f);
        hero_apply_reference_tilt_rotation((s32)((VecQuad*)vec_00), (s32) ((VecQuad*)vec_30), 0, 0.036000002f, 0.57600003f, 0.0f);
        g_hero.ground_speed = 0.26000002f;
        vec_scale_to_length((s32)g_hero.motion.velocity, (s32)((u8 *)&g_hero), 0.26000002f);
        cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0f);
        vec_clear_128((s32)((VecQuad*)vec_00));
        vec_00[1] = -g_hero.stick_x;
        matrix_mul_vec3((s32)g_hero.motion.move_dir, (s32)((VecQuad*)vec_00), (s32)&g_hero_aim_data[0x218]);
        hero_steer_heading(0, 0.028800001f, 0.43200004f, 0.04188791f);
        break;
    case HERO_STATE_WAIT_FOR_ITEM_RELEASE_THEN_IDLE:                                      /* switch 1 */
        anim_id = -1;
        anim_blend = 0;
        if (g_hero.on_ice_ground != 0) {
            hero_build_move_impulse(0.7f, 0.0f);
        } else {
            hero_build_move_impulse(0.5f, 0.040000003f);
        }
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        hero_resolve_stick_direction(1.0f, 0);
        hero_approach_speed(0.007080001f, 0.007080001f);
        vec_clear_128((s32)g_hero.motion.velocity);
        hero_shrink_vector_by_amount(0.007080001f);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32) (((void*)((char *)&g_hero + 0xF0)) + 0x20), 0.010000001f);
            hero_cancel_velocity_into_wall_pal();
        } else {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0216f);
        }
        if ((anim_id != -1) && ((*(u8*)((s8 *)((char *)g_hero.moby) + 0x42)) != 0x36)) {
            set_hero_animation_pal(anim_id, 0, (f32) anim_blend);
        } else {
            pval_50 = g_hero.moby;
            if (((pval_50->anim_flags) & 2) && ((pval_50->seq) == 0x36)) {
                set_hero_animation_pal(SelectHeroStateAnimation(0), 0, 4.0f);
            }
        }
        break;
    case HERO_STATE_PULL_SHOOT:                                      /* switch 1 */
    case HERO_STATE_PULL:                                      /* switch 1 */
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        g_hero.target_speed = 0.0f;
        hero_approach_speed(0.007080001f, 0.007080001f);
        vec_clear_128((s32)g_hero.motion.velocity);
        hero_shrink_vector_by_amount(0.007080001f);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity, 0.0088f);
            hero_cancel_velocity_into_wall_pal();
        } else {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0216f);
        }
        pval_61 = g_hero.pull_target;
        if (pval_61 != 0) {
            g_hero.motion.move_yaw = fast_arc_tan((*(f32*)((s8 *)(pval_61) + 0x10)) - (pval_21->position[0]), (*(f32*)((s8 *)(pval_61) + 0x14)) - (pval_21->position[1]));
            hero_steer_heading(0, 0.028800001f, 0.21600002f, 0.12566373f);
        }
        break;
    case HERO_STATE_GRAPPLE_SHOOT:                                      /* switch 1 */
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        g_hero.target_speed = 0.0f;
        hero_approach_speed(0.007080001f, 0.007080001f);
        vec_clear_128((s32)g_hero.motion.velocity);
        hero_shrink_vector_by_amount(0.007080001f);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity, 0.0088f);
            hero_cancel_velocity_into_wall_pal();
        } else {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0216f);
        }
        pval_1 = g_hero.grapple_target;
        if (pval_1 != 0) {
            g_hero.motion.move_yaw = fast_arc_tan((*(f32*)((s8 *)(pval_1) + 0x10)) - (pval_21->position[0]), (*(f32*)((s8 *)(pval_1) + 0x14)) - (pval_21->position[1]));
            hero_steer_heading(0, 0.028800001f, 0.21600002f, 0.12566373f);
        }
        break;
    case HERO_STATE_GRAPPLE_PULL:                                      /* switch 1 */
        qcopy(vec_00, g_hero.grapple_target->position);
        fval_26 = fast_vec_dist((s32) g_hero.motion.pos, (s32)((VecQuad*)vec_00));
        g_hero.grapple_distance = fval_26;
        g_hero.target_arrival_frames = 5e1f;
        if (g_hero.grapple_pull_speed > 0.0f) {
            g_hero.target_arrival_frames = (f32) (fval_26 / g_hero.motion.full_speed);
        }
        ival_38 = g_hero.state.step;
        if (ival_38 == 0) {
            ApproachValue((s32) &g_hero.grapple_pull_speed, 0.54f, 0.032f);
            pval_46 = g_hero.grapple_target;
            fval_136 = fast_arc_tan((*(f32*)((s8 *)(pval_46) + 0x10)) - (pval_21->position[0]), (*(f32*)((s8 *)(pval_46) + 0x14)) - (pval_21->position[1]));
            if (g_hero.platform_moby != 0) {
                if (FastDiffRots(g_hero.motion.rot[2], fval_136) > 1.5707964f) {
                    fval_136 = FastAddRotations(fval_136, 3.1415927f);
                }
            }
            g_hero.motion.move_yaw = fval_136;
            hero_steer_heading(0, 0.0432f, 0.21600002f, 0.14660768f);
        } else if (ival_38 == 1) {
            ApproachValue((s32) &g_hero.grapple_pull_speed, 0.0f, 0.016800001f);
        }
        if ((math_solve_quadratic((s32) &local_float_e8, (s32) &local_float_ec, -0.008400001f, g_hero.grapple_pull_speed, 1.9f - g_hero.grapple_distance) > 0) && (local_float_e8 > 0.0f)) {
            g_hero.target_arrival_frames = local_float_e8;
            g_hero.state.step = 1;
        }
        g_hero.unk_226 = 3;
        if (g_hero.target_arrival_frames < 17.0f) {
            g_hero.grapple_pull_ending = 1;
        }
        if (g_hero.grapple_pull_ending != 0) {
            StepAngleTowardTarget((s32) &g_hero.motion.rot[1], 0, 0.0f, 0.0767945f);
        } else {
            turn = FastAddRotations(-fast_arc_tan(vec_distance_xy((s32) g_hero.motion.pos, (s32)((VecQuad*)vec_00)), vec_00[2] - g_hero.motion.pos[2]), 1.5707965f);
            StepAngleTowardTarget((s32) &g_hero.motion.rot[1], 0, turn, 0.12915438f);
        }
        vec_20[0] = FastCos(FastAddRotations(g_hero.motion.rot[2], -1.5707965f)) * -0.57f;
        fval_27 = FastSin(FastAddRotations(g_hero.motion.rot[2], -1.5707965f)) * -0.57f;
        vec_20[2] = 0;
        vec_20[1] = fval_27;
        FastVecAdd((s32) ((VecQuad*)vec_20), (s32) ((VecQuad*)vec_20), (s32) g_hero.motion.pos);
        FastVecSub((s32) ((VecQuad*)vec_10), (s32) g_hero.grapple_target->position, (s32) ((VecQuad*)vec_20));
        vec_scale_to_length((s32) g_hero.motion.velocity, (s32) ((VecQuad*)vec_10), g_hero.grapple_pull_speed);
        fval_28 = g_hero.target_arrival_frames;
        if (fval_28 < 25.0f) {
            g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - ((25.0f - fval_28) * 0.011600001f));
        }
        break;
    case HERO_STATE_GRAPPLE_HANG:                                      /* switch 1 */
        ApproachValue((s32)&g_hero.tether_radius, g_hero.grapple_target_radius, 0.20000002f);
        qcopy(g_hero.motion.velocity, g_hero.motion.displacement);
        FastVecScale((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.9f);
        g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - 0.006f);
        qcopy(vec_00, g_hero.grapple_target->position);
        g_hero.grapple_distance = fast_vec_dist((s32)g_hero.motion.pos, (s32)((VecQuad*)vec_00));
        FastVecAdd((s32) ((VecQuad*)vec_10), (s32)g_hero.motion.pos, (s32)g_hero.motion.velocity);
        FastVecSub((s32) ((VecQuad*)vec_30), (s32) ((VecQuad*)vec_10), (s32)((VecQuad*)vec_00));
        vec_scale_to_length((s32) ((VecQuad*)vec_30), (s32) ((VecQuad*)vec_30), g_hero.tether_radius);
        FastVecAdd((s32) ((VecQuad*)vec_20), (s32)((VecQuad*)vec_00), (s32) ((VecQuad*)vec_30));
        FastVecSub((s32)g_hero.motion.velocity, (s32) ((VecQuad*)vec_20), (s32)g_hero.motion.pos);
        break;
    case HERO_STATE_GRAPPLE_SWING:                                      /* switch 1 */
        if ((g_hero.anim_flags & 2) && ((pval_21->next_seq) == 0x34)) {
            set_hero_animation_pal(0x35, 0xA, 1e1f);
            g_hero.anim_speed = 0.3f;
        }
        pval_51 = g_hero.swing_target_moby;
        fval_81 = g_hero.motion.velocity[2];
        if (pval_51 != 0) {
            pval_47 = (pval_51->pvars);
            if ((pval_47 != 0) && ((*(s32*)((s8 *)(pval_47) + 0x34)) != 0)) {
                fval_137 = (pval_51->rot[2]);
                if (FastDiffRots(fval_137, g_hero.motion.rot[2]) > 90.0f) {
                    fval_137 = FastAddRotations(fval_137, 3.1415927f);
                }
                math_approach_with_velocity((s32) &g_hero.swing_yaw, fval_137, (s32) &g_hero.swing_yaw_vel, 0.028800001f, 0.43200004f, 0.0f, 0);
            }
        }
        g_hero.motion.move_yaw = (f32) g_hero.swing_yaw;
        hero_steer_heading(0, 0.028800001f, 0.43200004f, 0.094247796f);
        FastVecSub((s32)((VecQuad*)vec_00), (s32) g_hero.swing_target_moby->position, (s32) g_hero.motion.pos);
        vec_scale_to_length((s32)((VecQuad*)vec_00), (s32)((VecQuad*)vec_00), 1.0f);
        if (vec_00[2] < 0.23f) {
            vec_00[2] = 0.23f;
        }
        vec_clear_128((s32) ((VecQuad*)vec_60));
        vec_60[2] = g_hero.motion.rot[2];
        euler_to_matrix((s32) ((VecQuad*)vec_20), (s32) ((VecQuad*)vec_60));
        matrix_from_basis_rows((s32) ((VecQuad*)mat_70), (s32) ((VecQuad*)vec_20));
        transform_vector((s32)((VecQuad*)vec_00), (s32)((VecQuad*)vec_00), (s32) ((VecQuad*)mat_70));
        vec_10[0] = -fast_arc_tan(square_root((vec_00[0] * vec_00[0]) + (vec_00[2] * vec_00[2])), vec_00[1]);
        fval_29 = fast_arc_tan(vec_00[2], vec_00[0]);
        vec_10[1] = fval_29;
        math_approach_with_velocity((s32) &g_hero.motion.rot[1], fval_29, (s32) &g_hero.motion.rot_spring_vel[1], 0.057600003f, 0.28800002f, 0.19198625f, 0);
        math_approach_with_velocity((s32) g_hero.motion.rot, vec_10[0], (s32) g_hero.motion.rot_spring_vel, 0.057600003f, 0.28800002f, 0.19198625f, 0);
        ival_69 = g_hero.motion.pos[2] < (*(f32*)((s8 *)((char *)g_hero.swing_target_moby) + 0x18));
        if (g_hero.swing_hooked != 0) {
            if ((ival_69 != 0) && (g_hero.state_timer >= 0x22) && (g_hero.stick_magnitude > 0.25f)) {
                hero_resolve_stick_direction(1.0f, 0);
                fval_138 = g_hero.stick_magnitude * 0.0042000003f;
                if (fval_138 > 0.10000001f) {
                    fval_138 = 0.10000001f;
                }
                vec_b0[0] = FastCos(g_hero.motion.move_yaw) * fval_138;
                fval_30 = FastSin(g_hero.motion.move_yaw) * fval_138;
                pval_9 = g_hero.motion.velocity;
                (*(s32*)&vec_b0[2]) = 0;
                vec_b0[1] = fval_30;
                FastVecAdd((s32) pval_9, (s32) pval_9, (s32) ((VecQuad*)vec_b0));
            }
            if (g_hero.swing_hooked != 0) {
                pval_38 = &g_hero.motion;
                if ((vec_distance_xy((s32) pval_38, (s32) g_hero.swing_target_moby->position) < (g_hero.swing_rest_length * 1.57f)) || (g_hero.ground_distance > 1.5f)) {
                    pval_30 = g_hero.motion.velocity;
                    hero_apply_mode_transform((s32) pval_30, (s32) g_hero.motion.displacement, 0.016f);
                    if ((g_hero.swing_entry_push != 0) && (cam_get_view_space_height((s32) pval_30) > 0.0f)) {
                        FastVecSub((s32) ((VecQuad*)vec_b0), (s32) pval_38, (s32) g_hero.swing_target_moby->position);
                        hero_apply_mode_transform((s32) pval_30, (s32) pval_30, 0.0228f);
                    }
                }
                fval_68 = FastVecLength((s32)g_hero.motion.velocity) * 0.0003f;
                FastVecScale((s32) ((VecQuad*)vec_b0), (s32)g_hero.motion.velocity, -1.0f);
                vec_scale_to_length((s32) ((VecQuad*)vec_b0), (s32) ((VecQuad*)vec_b0), fval_68);
                FastVecAdd((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, (s32) ((VecQuad*)vec_b0));
            }
        }
        pval_48 = g_hero.swing_target_moby;
        if (pval_48 != 0) {
            pval_22 = (*(void**)((s8 *)(pval_48) + 0x68));
            pval_31 = g_hero.motion.velocity;
            if (pval_22 != 0) {
                fval_31 = FastVecLength((s32) pval_31);
                fval_32 = (*(f32*)((s8 *)(pval_22) + 0xC));
                local_float_f0 = fval_31;
                if (fval_32 < fval_31) {
                    ApproachValue((s32) &local_float_f0, fval_32, 0.006f);
                    vec_scale_to_length((s32) pval_31, (s32) pval_31, local_float_f0);
                }
            }
        }
        fval_3 = FastAddRotations(g_hero.motion.rot[2], -1.5707965f);
        pval_44 = &g_hero.motion;
        pval_43 = g_hero.motion.velocity;
        vec_d0[0] = FastCos(fval_3) * 0.15f;
        fval_4 = FastSin(fval_3) * 0.15f;
        (*(s32*)&vec_d0[2]) = 0;
        vec_d0[1] = fval_4;
        FastVecAdd((s32) vec_d0, (s32) vec_d0, (s32) pval_44);
        FastVecAdd((s32) ((VecQuad*)vec_b0), (s32) vec_d0, (s32) pval_43);
        FastVecSub((s32) ((VecQuad*)vec_c0), (s32) ((VecQuad*)vec_b0), (s32) g_hero.swing_target_moby->position);
        vec_scale_to_length((s32) ((VecQuad*)vec_c0), (s32) ((VecQuad*)vec_c0), g_hero.swing_length);
        FastVecAdd((s32) ((VecQuad*)vec_b0), (s32) g_hero.swing_target_moby->position, (s32) ((VecQuad*)vec_c0));
        FastVecSub((s32) pval_43, (s32) ((VecQuad*)vec_b0), (s32) vec_d0);
        fval_69 = g_hero.swing_length;
        math_spring_float_to_goal((s32) &g_hero.swing_length, (s32) &g_hero.swing_length_vel, g_hero.swing_rest_length, g_hero.swing_rope_spring_k, g_hero.swing_rope_damping, g_hero.swing_rope_max_speed);
        fval_70 = g_hero.swing_length - fval_69;
        if (g_hero.swing_length < FastVecLength((s32) ((VecQuad*)vec_c0))) {
            vec_scale_to_length((s32) ((VecQuad*)vec_c0), (s32) ((VecQuad*)vec_c0), fval_70);
            FastVecAdd((s32) pval_44, (s32) pval_44, (s32) ((VecQuad*)vec_c0));
        }
        if ((g_hero.swing_entry_push != 0) && (ival_69 != 0)) {
            min_value = 0.28000003f;
            fval_5 = vec_length_xy((s32) pval_43);
            local_float_f4 = fval_5;
            if (fval_5 < min_value) {
                math_spring_float_to_goal((s32) &local_float_f4, (s32) &g_hero.swing_push_speed, min_value, 0.06768f, 0.43200004f, 0.0f);
                vec_b0[0] = FastCos(g_hero.swing_yaw) * g_hero.swing_push_speed;
                fval_6 = FastSin(g_hero.swing_yaw);
                vec_b0[2] = 0.0f;
                vec_b0[1] = fval_6 * g_hero.swing_push_speed;
                FastVecAdd((s32) pval_43, (s32) pval_43, (s32) ((VecQuad*)vec_b0));
            }
        }
        if ((g_hero.swing_hooked != 0) && (g_hero.air_frames != 0) && (((fval_81 < 0.0f) && (g_hero.motion.velocity[2] > 0.0f)) || (g_hero.swing_anim_dir != 0))) {
            g_hero.swing_entry_push = 0;
            fval_71 = square_root(g_hero.swing_rest_length / g_hero.swing_gravity) * 3.1415927f;
            ival_7 = g_hero.swing_anim_dir;
            if (ival_7 != 0) {
                ival_72 = ival_7 == 1;
            } else {
                (*(VecQuad*)vec_b0) = *(VecQuad *)g_hero.motion.displacement;
                ival_72 = hero_get_speed_along_forward((s32) ((VecQuad*)vec_b0)) > 0.0f;
            }
            if (ival_72 != 0) {
                if ((pval_21->next_seq) != 0x35) {
                    set_hero_animation_pal(0x35, 6, 14.0f);
                    g_hero.swing_anim_dir = 1;
                } else {
                    pval_49 = g_hero.moby;
                    if ((pval_49->seq) == (pval_49->next_seq)) {
                        AdjustHeroAnimationSpeedForTargetFrame(42.0f, fval_71, 0.5f, -1.0f);
                        g_hero.swing_anim_dir = 0;
                    }
                }
            } else if ((pval_21->next_seq) != 0x35) {
                set_hero_animation_pal(0x35, 0x15, 7.0f);
                g_hero.swing_anim_dir = 2;
            } else {
                pval_45 = g_hero.moby;
                if ((pval_45->seq) == (pval_45->next_seq)) {
                    AdjustHeroAnimationSpeedForTargetFrame(12.0f, fval_71, 0.5f, -1.0f);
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
            ival_16 = (s32)g_hero.melee_target;
            if (ival_16 != 0) {
                fval_51 = vec_distance_xy((s32) g_hero.motion.pos, ival_16 + 0x10);
                ival_78 = 0;
                if ((g_hero.on_quicksand != 0) || (g_hero.on_deadly_ground != 0) || (g_hero.on_burning_ground != 0)) {
                    ival_78 = 1;
                }
                if (((fval_51 > 2.0f) && (fval_51 < 5.0f)) || (ival_78 != 0)) {
                    g_hero.target_speed = 0.09f;
                }
                hero_approach_speed(0.0016000001f, 0.0016000001f);
                g_hero.motion.velocity[0] = (f32) (FastCos(g_hero.motion.rot[2]) * g_hero.ground_speed);
                g_hero.motion.velocity[1] = (f32) (FastSin(g_hero.motion.rot[2]) * g_hero.ground_speed);
            } else {
                hero_approach_speed(0.00080000004f, 0.00080000004f);
                pval_10 = g_hero.motion.velocity;
                cam_set_view_space_vector_length((s32) pval_10, (s32) pval_10, g_hero.ground_speed);
            }
        } else {
            ival_67 = 0;
            if ((*(s64 *)&g_hero.ground_type & (0xFFFFULL << 40)) || (g_hero.on_deadly_ground != 0) || (g_hero.ground_distance > 4.0f)) {
                ival_67 = 1;
            }
            ival_17 = (s32)g_hero.melee_target;
            if (ival_17 != 0) {
                FastVecSub((s32)((VecQuad*)vec_00), ival_17 + 0x10, (s32) g_hero.motion.pos);
                fval_7 = cam_get_view_space_vector_length((s32)((VecQuad*)vec_00));
                if (((fval_7 > 2.0f) && (fval_7 < 5.0f)) || (ival_67 != 0)) {
                    g_hero.target_speed = 0.09f;
                }
                hero_approach_speed(0.010000001f, 0.010000001f);
                vec_scale_to_length((s32) ((VecQuad*)vec_10), (s32)((u8 *)&g_hero), g_hero.ground_speed);
                cam_set_view_space_vector_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0f);
                FastVecAdd((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, (s32) ((VecQuad*)vec_10));
            } else {
                if ((ival_67 != 0) && (g_hero.state_timer < 0x3a)) {
                    g_hero.target_speed = 0.09f;
                }
                hero_approach_speed(0.006f, 0.006f);
                cam_set_view_space_vector_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, g_hero.ground_speed);
            }
        }
        if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
            g_hero.motion.move_yaw = g_hero.attack_target_yaw;
            qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
            hero_steer_heading(0, 0.072000004f, 0.28800002f, 0.33859393f);
        } else if (g_hero.anim_frame < 25.0f) {
            hero_l00_select_aim_target(8.0f, 1.0471977f, 1.0471977f);
        }
        fval_52 = g_hero.ground_distance;
        fval_144 = 0.15400001f;
        if (fval_52 > 2.25f) {
            fval_144 = 0.07700001f;
        } else if (fval_52 > 1.8f) {
            fval_144 = 0.10780001f;
        }
        if ((g_hero.anim_changing == 0) && (g_hero.anim_frame > 23.5f) && (g_hero.motion.displacement[2] < 0.0f) && (g_hero.air_frames != 0)) {
            qcopy(vec_00, g_hero.motion.pos);
            hero_apply_mode_transform_reversed((s32)((VecQuad*)vec_00), (s32)((VecQuad*)vec_00), -0.5f);
            vec_scale_to_length((s32) vec_40, (s32)((u8 *)&g_hero), 2.0f);
            make_hit_descriptor((s32) ((VecQuad*)vec_10), (s32) g_hero.moby, 0x10000, 2.0f, (s32) vec_40);
            vec_10[3] = HIT_PUSH_MARK;
            (*(u8*)((u8*)vec_20+9)) = 1;
            (*(u16*)((u8*)vec_20+10)) = 0x47;
            (*(u8*)((u8*)vec_20+8)) = 0;
            coll_process_hit(0.4f, (s32)((VecQuad*)vec_00), 0x10, (s32) g_hero.moby, (s32) ((VecQuad*)vec_10));
        }
        if (math_is_below_plane_within_depth(25.7f) != 0) {
            actuator_play_pattern(0x19);
            g_hero.item_hold_up_timer = 0x2a;
            if (g_hero_override_flag != 0) {
                ((HeroView *)g_hero_l20_extra_state)->f[0x180/4] = 0.1f;
                ((HeroView *)g_hero_l20_extra_state)->i[0x188/4] = 0x19;
                g_hero.charge_hit_timer = 0x1d;
                ((HeroView *)g_hero_l20_extra_state)->i[0x16C/4] = 0;
            }
        }
        ival_39 = g_hero.state_timer;
        lim3 = 0xc;
        if (ival_39 < 7) {
            pval_23 = g_hero.motion.velocity;
            local_float_f8 = cam_get_view_space_height((s32) pval_23);
            ApproachValue((s32) &local_float_f8, fval_144, 0.060000002f);
            cam_set_view_space_height((s32) pval_23, (s32) pval_23, local_float_f8);
        } else if (ival_39 > lim3) {
            pval_32 = g_hero.motion.velocity;
            hero_apply_mode_transform((s32) pval_32, (s32) pval_32, 0.052f);
            if (cam_get_view_space_height((s32) pval_32) < 0.0f) {
                g_hero.slam_descending = 1.0f;
            }
            fval_139 = -0.74000007f;
            if (g_hero_l20_lock_flag_a != 0) {
                fval_139 = -1.4000001f;
            }
            if (cam_get_view_space_height((s32) pval_32) < fval_139) {
                cam_set_view_space_height((s32) pval_32, (s32) pval_32, fval_139);
            }
        }
        break;
    case HERO_STATE_WRENCH_THROW:                                      /* switch 1 */
    case HERO_STATE_AIMED_ATTACK:                                      /* switch 1 */
        g_hero.target_speed = 0.0f;
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_l20_action_table[g_hero.attack_record].w[0x18/4])) {
            *(s8 *)((char *)&g_hero + 0x1239) = 2;
        }
        ival_60 = (g_hero.state.prev == HERO_STATE_LOOK) && (g_hero.state.prev_timer >= 0x12);
        if (ival_60 == 0) {
            if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
                ival_68 = 0;
                if (g_hero.gravity_mode != HERO_GRAVITY_WORLD_DOWN) {
                    pval_24 = g_hero.melee_target_dir;
                    fval_140 = hero_get_direction_angle_delta((s32) pval_24, 0);
                    fval_98 = hero_get_direction_angle_delta((s32) pval_24, 1);
                } else {
                    fval_140 = fast_subtract_rotations(g_hero.attack_target_yaw, g_hero.motion.rot[2]);
                    fval_98 = math_shortest_angle_delta(1, g_hero.attack_target_yaw, g_hero.motion.rot[2]);
                }
                if (fval_98 < 4.3633237f) {
                    ival_68 = 1;
                }
                if (fval_140 > 0.0f) {
                    g_hero.anim_speed = (f32) (1.0f / (fval_98 + 1.0f));
                }
                g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
                qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
                if (ival_68 != 0) {
                    hero_steer_heading(1, 0.08208001f, 0.28800002f, 0.33859393f);
                } else {
                    hero_steer_heading(0, 0.08208001f, 0.28800002f, 0.33859393f);
                }
            } else {
                    ival_61 = 1;
                    if ((g_hero.state.current == HERO_STATE_AIMED_ATTACK) && (g_hero.state_timer >= 0xa)) {
                        ival_61 = 0;
                    } else if ((g_hero.anim_changing == 0) && (g_hero.anim_frame > 6.0f)) {
                        ival_61 = 0;
                    }
                    if (ival_61 != 0) {
                        if (g_hero.state.current == HERO_STATE_WRENCH_THROW) {
                            hero_l00_select_aim_target(14.0f, 0.52359885f, 0.78539824f);
                        } else {
                            UpdateHeroAimTarget(64.0f, 0.17453295f, 0.3490659f);
                        }
                    }
                }
        }
        if ((g_hero.anim_changing == 0) && ((*(u8*)((s8 *)((char *)g_hero.moby) + 0x43)) == 0x1A) && (math_is_below_plane_within_depth(33.0f) != 0)) {
            if ((g_hero.on_ice_ground != 0) && (g_hero.motion.full_speed < 0.040000003f)) {
                {
                    g_hero.motion.velocity[0] = (f32) (g_hero.motion.velocity[0] + (FastCos(g_hero.motion.rot[2]) * 0.026f));
                    g_hero.motion.velocity[1] = (f32) (g_hero.motion.velocity[1] + (FastSin(g_hero.motion.rot[2]) * 0.026f));
                    qcopy(g_hero.motion.resolved_velocity_xy, g_hero.motion.velocity);
                }
            }
            if (g_hero.state.current == HERO_STATE_WRENCH_THROW) {
                hero_setup_attached_object_transform_pal();
            }
        }
        if (g_hero.on_ice_ground != 0) {
            if (math_is_below_plane_within_depth(84.0f) != 0) {
                fval_145 = 0.050000004f;
                fval_72 = FastAddRotations(g_hero.motion.rot[2], 3.1415927f);
                if ((*(s32*)&g_pad_pressed_flags) & 8) {
                    fval_145 = 0.060000002f;
                }
                g_hero.motion.velocity[0] = (f32) (g_hero.motion.velocity[0] + (FastCos(fval_72) * fval_145));
                g_hero.motion.velocity[1] = (f32) (g_hero.motion.velocity[1] + (FastSin(fval_72) * fval_145));
                qcopy(g_hero.motion.resolved_velocity_xy, g_hero.motion.velocity);
            }
            hero_steer_reference_point_pal();
        } else {
            hero_approach_speed(0.014800001f, 0.0112000005f);
            hero_compute_push_direction(99999.0f);
            if (g_hero.air_frames != 0) {
                hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.010000001f);
            } else {
                hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0216f);
                break;
            }
        }
        break;
    case HERO_STATE_WRENCH_COMBO:                                      /* switch 1 */
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_l20_action_table[g_hero.attack_record].w[0x20/4])) {
            *(s8 *)((char *)&g_hero + 0x1239) = 2;
        }
        if (g_hero.on_ice_ground != 0) {
            hero_steer_reference_point_pal();
            break;
        }
        ival_18 = (s32)g_hero.melee_target;
        g_hero.target_speed = 0.0f;
        pval_39 = (g_hero.attack_record * 0x2C) + (s32)g_hero_l20_action_table;
        if ((ival_18 != 0) && (g_hero.state_timer < 3)) {
            pval_33 = &g_hero.motion;
            fval_108 = vec_distance_xy(ival_18 + 0x10, (s32) pval_33);
            if ((*(s32*)&g_hero_l20_lock_flag_a) != 0) {
                fval_108 = fast_vec_dist((s32)g_hero.melee_target + 0x10, (s32) pval_33);
            }
            fval_108 = fval_108 - 0.5f;
            if (fval_108 < 0.0f) {
                fval_108 = 0.0f;
            }
            ival_40 = (*(s32*)((s8 *)(pval_39) + 4));
            if (ival_40 == 0) {
                fval_99 = 0.75f;
                fval_146 = 0.8f;
                fval_151 = 4.0f;
            } else if (ival_40 == 1) {
                fval_99 = 0.6f;
                fval_146 = 1.7f;
                fval_151 = 4.0f;
            } else {
                fval_99 = 1.3f;
                fval_146 = 1.7f;
                fval_151 = 1.9f;
            }
            fval_73 = fval_108 - fval_99;
            if (math_fabs(fval_73) < (fval_146 + 3.0f)) {
                fval_110 = fval_73 * 1.1111112f;
                if (fval_151 < fval_110) {
                    fval_110 = fval_151;
                }
                if (fval_110 > 1.0f) {
                    g_hero.speed_scale = fval_110;
                }
            }
        }
        ival_41 = (*(s32*)((s8 *)(pval_39) + 4));
        switch (ival_41) {
        case 0:
            if (g_hero.anim_frame < 18.0f) {
                g_hero.target_speed = g_hero.speed_scale * 0.08800001f;
            }
            break;
        case 1:
            fval_53 = g_hero.anim_frame;
            if ((g_hero.anim_changing != 0) || (fval_53 < 9.0f)) {
                if (fval_53 > 8.0f) {
                    g_hero.target_speed = g_hero.speed_scale * 0.060000002f;
                } else if (fval_53 > 7.0f) {
                    g_hero.target_speed = g_hero.speed_scale * 0.09f;
                } else {
                    g_hero.target_speed = g_hero.speed_scale * 0.11400001f;
                }
            }
            break;
        case 2:
            if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < 12.0f)) {
                g_hero.target_speed = g_hero.speed_scale * 0.07400001f;
            }
            break;
        }
        ApproachValue((s32)&g_hero.anim_speed, 1.0f, 0.2f);
        if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
        if (g_hero.gravity_mode != HERO_GRAVITY_WORLD_DOWN) {
            fval_100 = hero_get_direction_angle_delta((s32)g_hero.melee_target_dir, 0);
        } else {
            fval_100 = fast_subtract_rotations(g_hero.attack_target_yaw, g_hero.motion.rot[2]);
        }
        fval_54 = math_fabs(fval_100);
        if (((*(s32*)((s8 *)(pval_39) + 4)) == 1) && (fval_100 > 0.0f)) {
            g_hero.anim_speed = (f32) (1.0f / (fval_54 + 1.0f));
        }
        g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
        qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
        hero_steer_heading(0, 0.072000004f, 0.28800002f, 0.33859393f);
    } else {
        ival_79 = 1;
        if (((*(s32*)((s8 *)(pval_39) + 4)) == 1) && (g_hero.anim_changing == 0) && (g_hero.anim_frame > 7.0f)) {
            ival_79 = 0;
        }
        if (ival_79 != 0) {
            hero_l00_select_aim_target(5.0f, 0.78539824f, 0.78539824f);
        }
    }
        hero_approach_speed(0.014800001f, 0.0112000005f);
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
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.010000001f);
        } else {
            pval_11 = g_hero.motion.velocity;
            hero_apply_mode_transform((s32) pval_11, (s32) pval_11, 0.0216f);
        }
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
            break;
    case HERO_STATE_WALL_BONK:                                      /* switch 1 */
        ApproachValue((s32)&g_hero.ground_speed, 0.0f, 0.0096f);
        if ((*(s32*)&g_hero_l20_lock_flag_a) != 0) {
            vec_scale_to_length((s32)g_hero.motion.velocity, (s32)g_hero.unk_BD0, g_hero.ground_speed);
            if (g_hero.ground_distance > 0.0f) {
                hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.resolved_velocity_z, 0.010000001f);
            } else {
                cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0f);
            }
            FastVecScale((s32)g_hero.motion.move_dir, (s32)g_hero.unk_BD0, -1.0f);
        } else {
            g_hero.motion.velocity[0] = (f32) (FastCos(g_hero.pushback_yaw) * g_hero.ground_speed);
            g_hero.motion.velocity[1] = (f32) (FastSin(g_hero.pushback_yaw) * g_hero.ground_speed);
            if (g_hero.ground_distance > 0.0f) {
                g_hero.motion.velocity[2] = (f32) (g_hero.motion.resolved_velocity[2] - 0.010000001f);
            } else {
                g_hero.motion.velocity[2] = 0.0f;
            }
            g_hero.motion.move_yaw = FastAddRotations(g_hero.pushback_yaw, 3.1415927f);
        }
        hero_steer_heading(0, 0.072000004f, 0.28800002f, 0.33859393f);
        break;
    case HERO_STATE_WALLOPER_ATTACK:                                      /* switch 1 */
        if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
            g_hero.motion.move_yaw = g_hero.attack_target_yaw;
            hero_steer_heading(0, 0.072000004f, 0.28800002f, 0.33859393f);
        } else if (g_hero.state_timer < 3) {
            hero_l00_select_aim_target(11.0f, 0.8726647f, -1.0f);
        }
        lim = 0x8;
        lim2 = 0xF;
        ival_42 = g_hero.state_timer;
        g_hero.target_speed = 0.0f;
        if (ival_42 > lim) {
            if (ival_42 < 0xf) {
                g_hero.target_speed = 0.36f;
            }
        }
        if ((g_hero.state_timer == 7) && (g_hero.motion.platform_speed < 0.40000004f)) {
            pval_25 = (char *)&g_hero + 0x18E0;
            level_init_pending_slot((s32) g_hero.moby, (s32) pval_25);
            level_append_record_to_table((s32) pval_25, 0x30, 2, 0.0f);
            level_append_record_to_table((s32) pval_25, 0x17, 4, 0.0f);
            level_append_record_to_table((s32) pval_25, 0xC, 6, 0.0f);
        }
        selected = (g_hero.state_timer > lim2) ? 5 : 0;
        moby_update_transform_history_followers((s32) ((char *)&g_hero + 0x18E0), selected);
        if (g_hero.on_ice_ground != 0) {
            ival_43 = g_hero.state_timer;
            if ((ival_43 > lim) && (ival_43 < 0xe) && (g_hero.motion.forward_speed < 0.17000002f)) {
                g_hero.motion.velocity[0] = (f32) (g_hero.motion.velocity[0] + (FastCos(g_hero.motion.rot[2]) * 0.024000002f));
                g_hero.motion.velocity[1] = (f32) (g_hero.motion.velocity[1] + (FastSin(g_hero.motion.rot[2]) * 0.024000002f));
                qcopy(g_hero.motion.resolved_velocity_xy, g_hero.motion.velocity);
            }
            hero_steer_reference_point_pal();
        } else {
            if (g_hero.state_timer > lim) {
                hero_approach_speed(0.076000005f, 0.036000002f);
            }
            if (g_hero.heading_locked != 0) {
                hero_compute_push_direction(g_hero.attack_target_yaw);
            } else {
                hero_compute_push_direction(99999.0f);
            }
        }
        if (g_hero.state.current == HERO_STATE_WALLOPER_ATTACK) {
            ival_44 = g_hero.state_timer;
            if ((ival_44 > lim) && (ival_44 < 0x12)) {
                pval_40 = g_hero.items[0].moby;
                if (pval_40 != 0) {
                    pval_34 = &g_hero.motion;
                    vec_30[0] = 2.0f * FastCos(g_hero.motion.rot[2]);
                    vec_30[1] = 2.0f * FastSin(g_hero.motion.rot[2]);
                    vec_30[2] = 1.3f;
                    make_hit_descriptor((s32)((VecQuad*)vec_00), (s32) g_hero.moby, 0x30000, 3.0f, (s32) ((VecQuad*)vec_30));
                    (*(u8*)((u8*)vec_10+9)) = 3;
                    vec_00[3] = HIT_PUSH_MARK;
                    (*(u8*)((u8*)vec_10+8)) = 0;
                    fval_79 = g_hero.motion.rot[2];
                    (*(u16*)((u8*)vec_10+10)) = (*(u16*)((s8 *)(pval_40) + 0xAA));
                    vec_40[0] = FastCos(fval_79) * 0.8f;
                    fval_8 = FastSin(fval_79) * 0.8f;
                    vec_40[2] = 0.55f;
                    vec_40[1] = fval_8;
                    FastVecAdd((s32) vec_40, (s32) vec_40, (s32) pval_34);
                    part_emit_effects_at_nearby_mobys_pal((s32) pval_40, coll_process_hit(0.8f, (s32) vec_40, 0, (s32) pval_40, (s32)((VecQuad*)vec_00)));
                    fval_79 = FastAddRotations(g_hero.motion.rot[2], -0.8726647f);
                    vec_40[0] = FastCos(fval_79) * 0.8f;
                    fval_10 = FastSin(fval_79) * 0.8f;
                    vec_40[2] = 0.55f;
                    vec_40[1] = fval_10;
                    FastVecAdd((s32) vec_40, (s32) vec_40, (s32) pval_34);
                    part_emit_effects_at_nearby_mobys_pal((s32) pval_40, coll_process_hit(0.8f, (s32) vec_40, 0, (s32) g_hero.moby, (s32)((VecQuad*)vec_00)));
                    fval_79 = FastAddRotations(g_hero.motion.rot[2], 0.8726647f);
                    vec_40[0] = FastCos(fval_79) * 0.8f;
                    fval_12 = FastSin(fval_79) * 0.8f;
                    vec_40[2] = 0.55f;
                    vec_40[1] = fval_12;
                    FastVecAdd((s32) vec_40, (s32) vec_40, (s32) pval_34);
                    part_emit_effects_at_nearby_mobys_pal((s32) pval_40, coll_process_hit(0.8f, (s32) vec_40, 0, (s32) pval_40, (s32)((VecQuad*)vec_00)));
                }
            }
        }
        if (g_hero.state_timer >= 0x9) {
            hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        }
        hero_slide_along_wall_pal(1);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity, 0.0088f);
            hero_cancel_velocity_into_wall_pal();
            break;
        }
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0216f);
        break;
    case HERO_STATE_GLOVE_THROW:                                      /* switch 1 */
        g_hero.target_speed = 0.0f;
        if (g_hero.heading_locked != 0) {
            g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
            qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
            hero_steer_heading(0, 0.057600003f, 0.28800002f, 0.33859393f);
        } else {
            hero_l00_select_aim_target(11.0f, 0.8726647f, -1.0f);
        }
        hero_approach_speed(0.012f, 0.014f);
        hero_compute_push_direction(99999.0f);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.displacement, 0.0216f);
            hero_cancel_velocity_into_wall_pal();
            break;
        }
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0216f);
        break;
    case HERO_STATE_RUN:                                       /* switch 1 */
    case HERO_STATE_WADE:                                      /* switch 1 */
        ival_55 = 0;
        if ((g_hero.in_water != 0) && (g_hero.water_depth < 0.25f)) {
            ival_55 = 1;
        }
        if ((g_hero.wading != 0) || (ival_55 != 0)) {
            if (g_hero.motion.flat_speed > 0.020000001f) {
                part_emit_hero_side_particles_pal(0, 2);
            }
            if (g_hero.motion.flat_speed > 0.010000001f) {
                part_emit_hero_trail_spark_pal(2, 4);
            }
            EmitHeroRandomizedMotionEffects_pal(5, 2, 0);
        }
        if (g_hero.locked_on == 0) {
            if (g_hero.motion.flat_speed < 0.034f) {
                g_hero.run_turning = 1U;
                if ((math_fabs(g_hero.motion.yaw_error) > 2.0943954f) && (g_hero.stick_magnitude == 1.0f)) {
                    g_hero.run_quick_turn = 1U;
                }
            }
            fval_74 = ReadPadFloatHistory(1);
            if ((FastDiffRots(fval_74, ReadPadFloatHistory(7)) > 1.9198624f) && (math_fabs(g_hero.motion.yaw_error) > 1.2217306f) && (g_hero.stick_magnitude == 1.0f)) {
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
            hero_update_target_speed_pal();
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
            hero_field_a60 = g_hero.move_impulse;
            hero_build_move_impulse(0.7f, 0.0f);
            (*(VecQuad*)vec_00) = *(VecQuad *)g_hero.move_impulse;
            fval_55 = g_hero.target_speed + hero_get_speed_along_forward((s32)((VecQuad*)vec_00));
            g_hero.target_speed = fval_55;
            if (fval_55 < 0.014f) {
                g_hero.target_speed = 0.014f;
            }
            vec_clear_128((s32) hero_field_a60);
        }
        fval_141 = 1.0f;
        if (g_hero.locked_on != 0) {
            hero_update_turn_from_anim_pal();
        } else {
            g_hero.lock_yaw = (f32) g_hero.motion.rot[2];
            qcopy(g_hero.items[6].lock_dir, g_hero.rot_matrix);
            if ((g_hero.state.step == 1) && (g_hero.run_quick_turn == 0) && (g_hero.item_anim_held == 0)) {
                hero_steer_heading(0, 0.028800001f, 0.24480002f, 0.19896756f);
            } else {
                fval_83 = math_fabs(g_hero.motion.yaw_error);
                if (((g_hero.stick_magnitude < 0.9f) || ((g_hero.item_anim_held != 0) && (g_hero.run_quick_turn == 0))) && (fval_83 > 0.78539824f)) {
                    fval_141 = 0.0f;
                }
                hero_set_turn_rates_pal();
            }
        }
        hero_apply_mode_pose_offsets_pal();
        UpdateHeroLeanAndSwayParameters();
        if (g_hero.run_quick_turn != 0) {
            fval_155 = 0.119f - (math_fabs(g_hero.motion.yaw_error) * 0.03501409f);
            if (fval_155 < 0.0f) {
                fval_155 = 0.0f;
            }
            if (fval_155 < g_hero.target_speed) {
                g_hero.target_speed = fval_155;
            }
        }
        scale_c = fval_141 * 0.0072000003f;
        fval_142 = 0.008f;
        if (g_hero.run_quick_turn != 0) {
            fval_127 = 2.617994f - g_hero.motion.yaw_error;
            if (fval_127 > 1.0f) {
                fval_127 = 1.0f;
            }
            if (fval_127 < 0.2f) {
                fval_127 = 0.2f;
            }
            fval_142 = 0.0068000006f;
            g_hero.target_speed = (f32) (g_hero.target_speed * fval_127);
        }
        fval_84 = math_fabs(g_hero.motion.yaw_error);
        if ((g_hero.stick_magnitude < 0.75f) && (fval_84 > 0.6108653f)) {
            fval_128 = 1.0f - (fval_84 * 0.4f);
            if (fval_128 < 0.0f) {
                fval_128 = 0.0f;
            }
            g_hero.target_speed = (f32) (g_hero.target_speed * fval_128);
        }
        hero_approach_speed(scale_c, fval_142);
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
        hero_slide_along_wall_pal(1);
        if (g_hero.carried_timer != 0) {
            hero_try_surface_push_response(5.0f, 0.2f, 0.35f);
        }
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.010000001f);
            hero_cancel_velocity_into_wall_pal();
            break;
        }
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0216f);
        break;
    case HERO_STATE_CHARGE_BOOTS:                                      /* switch 1 */
        snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        hero_resolve_stick_direction(1.0f, 0);
        g_hero.target_speed = 0.23000002f;
        pad_clamp_stick_to_unit_range((s32)((VecQuad*)vec_00), (s32) ((char *)&g_hero + 0x9F0), 0.24480002f);
        fval_147 = (g_hero.stick_magnitude * 0.024434613f) * vec_00[0];
        if ((*(s32*)&g_hero_l20_lock_flag_a) == 0) {
            if (g_hero.state_timer < 0x32) {
                fval_147 *= 0.1f;
                g_hero.target_speed = 0.6f;
            }
        }
        if (g_hero.stick_magnitude > 0.2f) {
            hero_rotate_matrix(0.0f, 0.0f, fval_147);
        }
        hero_approach_speed(0.040000003f, 0.006f);
        hero_compute_push_direction(99999.0f);
        if ((*(s32*)&g_hero_l20_lock_flag_a) != 0) {
            qcopy(vec_10, g_hero.ground_point);
            hero_apply_mode_transform_reversed((s32) ((VecQuad*)vec_10), (s32) ((VecQuad*)vec_10), 0.17f);
            vec_spring_to_target((s32) g_hero.motion.pos, (s32) ((VecQuad*)vec_10), (s32) ((char *)&g_hero + 0xA00), 0.057600003f, 0.43200004f, 0.15f);
        } else {
            math_spring_float_to_goal((s32) &g_hero.motion.pos[2], (s32) ((char *)&g_hero + 0xA00), g_hero.ground_z + 0.17f, 0.057600003f, 0.43200004f, 0.15f);
        }
        FastVecScale((s32) ((VecQuad*)vec_10), (s32)g_hero.motion.displacement, 3.0f);
        FastVecAdd((s32) ((VecQuad*)vec_10), (s32) ((VecQuad*)vec_10), (s32)g_hero.motion.body_center);
        ival_29 = coll_process_hit(0.57f, (s32) ((VecQuad*)vec_10), 0, (s32) g_hero.moby, 0);
        if (ival_29 != 0) {
            FastVecScale((s32) ((VecQuad*)vec_20), (s32)g_hero.motion.displacement, 7.0f);
            for (ival_64 = 0; ival_64 < ival_29; ival_64++) {
                if (moby_is_in_special_class_range(((s32 *)g_special_moby_table)[ival_64]) != 0) {
                    moby_queue_hit(((s32 *)g_special_moby_table)[ival_64], (s32) g_hero.moby, 0x10000, (s32) &g_hero.motion, (s32) ((VecQuad*)vec_20), 1.0f);
                }
            }
        }
        cam_set_limits_first(0.024480002f, 0.43200004f);
        cam_set_limits_third(0.036000002f, 0.43200004f);
        cam_set_limits_fourth(0.0432f, 0.38880002f);
        fval_156 = fval_147 * 27.0f;
        if (fval_156 > 1.7f) {
            fval_156 = 1.7f;
        } else if (fval_156 < -1.7f) {
            fval_156 = -1.7f;
        }
        fval_13 = fval_156 * 0.5f;
        ((HeroView *)g_hero_l20_state_alias)->f[0x60/4] = (f32) -fval_156;
        ((HeroView *)g_hero_l20_state_alias)->f[0x278/4] = fval_13;
        ((HeroView *)g_hero_l20_state_alias)->f[0x1C8/4] = fval_13;
        break;
    case HERO_STATE_ICE_RUN:                                      /* switch 1 */
        hero_steer_reference_point_pal();
        cam_set_limits_first(0.04f, 0.2f);
        cam_set_limits_second(0.04f, 0.2f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        ival_98 = (pval_21->next_seq);
        if (ival_98 == 0x37) {
            fval_101 = 1.4f;
            fval_143 = g_hero.motion.yaw_error;
            if ((fval_143 > 1.4f) || (fval_101 = -1.4f, (fval_143 < -1.4f))) {
                fval_143 = fval_101;
            }
            ((HeroView *)g_hero_l20_state_alias)->f[0x60/4] = (f32) (fval_143 * -0.14f);
            ((HeroView *)g_hero_l20_state_alias)->f[0x118/4] = (f32) (fval_143 * 0.3f);
            ((HeroView *)g_hero_l20_state_alias)->f[0x1C0/4] = (f32) (fval_143 * -0.22f);
            ((HeroView *)g_hero_l20_state_alias)->f[0x278/4] = (f32) (fval_143 * 0.4f);
            ((HeroView *)g_hero_l20_state_alias)->f[0x274/4] = (f32) (math_fabs(fval_143) * -0.09f);
            ((HeroView *)g_hero_l20_state_alias)->f[0x270/4] = (f32) (math_fabs(fval_143) * 0.08f);
        } else if (ival_98 == 0x66) {
            fval_80 = FastAddRotations(fast_subtract_rotations(fast_arc_tan(g_hero.motion.displacement[0], g_hero.motion.displacement[1]), g_hero.motion.rot[2]), 3.1415927f);
            fval_148 = g_hero.motion.flat_speed * 5.8177648f;
            if (fval_148 > 0.43633235f) {
                fval_148 = 0.43633235f;
            }
            fval_57 = FastCos(fval_80) * fval_148;
            fval_14 = -FastSin(fval_80);
            ((HeroView *)g_hero_l20_state_alias)->f[0x114/4] = fval_57;
            ((HeroView *)g_hero_l20_state_alias)->f[0x110/4] = (f32) (fval_14 * fval_148);
        }
        if (g_hero.air_frames != 0) {
            fval_111 = 0.010000001f;
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32) g_hero.motion.displacement, fval_111);
        } else {
            g_hero.motion.velocity[2] = 0.0f;
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.060000002f);
            break;
        }
        break;
    case HERO_STATE_SLIDE:                                      /* switch 1 */
        ival_45 = (*(s32*)&g_current_map_index);
        if (ival_45 == 0 || (ival_45 == 1 && g_hero_sound_flag_4 == 0)) {
            snd_update_slot_object(2, (s32) g_hero.moby, 0x13);
        }
        ival_74 = g_current_map_index;
        if ((u32) ival_74 < 2U) {
            EmitHeroRandomizedMotionEffects_pal(4, 2, 1);
        } else {
            EmitHeroRandomizedMotionEffects_pal(4, 2, 0);
            vec_00[0] = g_hero.motion.pos[0] + math_random_float_range(-0.25f, 0.25f);
            vec_00[1] = g_hero.motion.pos[1] + math_random_float_range(-0.25f, 0.25f);
            vec_00[2] = g_hero.motion.pos[2] + math_random_float_range(-0.1f, 0.4f);
            FastVecScale((s32) ((VecQuad*)vec_10), (s32) g_hero.motion.displacement, 0.9f);
            vec_10[0] += math_random_float_range(-0.014f, 0.014f);
            vec_10[1] += math_random_float_range(-0.014f, 0.014f);
            vec_10[2] = M2C_BITWISE(f32, vec_10[2]) + math_random_float_range(0.020000001f, 0.040000003f);
            part_spawn_two_point_effect((s32)((VecQuad*)vec_00), (s32) ((VecQuad*)vec_10), math_random_float_range(37800.0f, 75600.0f));
        }
        g_hero.motion.move_yaw = (f32) g_hero.slide_yaw;
        fval_58 = g_hero.motion.rot[2];
        hero_steer_heading(0, 0.04752f, 0.43200004f, 0.08377582f);
        fval_149 = FastDiffRots(g_hero.motion.rot[2], fval_58);
        vec_clear_128((s32) g_hero.motion.velocity);
        hero_shrink_vector_by_amount(0.0028000001f);
        fval_15 = g_hero.motion.displacement[2] - 0.020000001f;
        g_hero.motion.velocity[2] = fval_15;
        if (fval_15 > -0.016f) {
            g_hero.motion.velocity[2] = -0.016f;
        }
        if (fval_149 > 0.027925273f) {
            fval_149 = 0.027925273f;
        }
        fval_59 = fval_149 * 9.0f;
        math_approach_with_velocity((s32) g_hero.motion.rot, fval_59 * 0.5f, (s32) &g_hero.roll_spring_velocity, 0.007f, 0.17f, 0.024434613f, 0);
        math_approach_with_velocity((s32) &g_hero.motion.rot[1], -g_hero.slide_pitch, (s32) &g_hero.slide_pitch_vel, 0.050400004f, 0.43200004f, 0.03839725f, 0);
        cam_set_limits_second(0.009f, 0.22f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        ((HeroView *)g_hero_l20_state_alias)->f[0x118/4] = (f32) (fval_59 * 2.1f);
        ((HeroView *)g_hero_l20_state_alias)->f[0x110/4] = (f32) (fval_59 * 3.5f);
        break;
    case HERO_STATE_GRIND:                                      /* switch 1 */
    case HERO_STATE_GRIND_JUMP:                                      /* switch 1 */
    case HERO_STATE_GRIND_RAIL_TRANSFER:                                      /* switch 1 */
    case HERO_STATE_GRIND_ATTACK:                                      /* switch 1 */
    case HERO_STATE_GRIND_HURT:                                      /* switch 1 */
        ival_87 = g_hero.state.current;
        if (((u32) (ival_87 - 0x28) >= 2U) && (ival_87 != HERO_STATE_GRIND_HURT)) {
            snd_update_slot_object(0, (s32) g_hero.moby, 0);
        } else {
            ival_22 = g_hero.sound_slots[0];
            if (ival_22 != -1) {
                pval_12 = VOICE_ROW(ival_22);
                if (((s32)pval_12->voice.moby) == g_hero.moby) {
                    if ((pval_12->voice.state) != VOICE_FREE) {
                        snd_stop_voice(ival_22);
                    }
                }
            }
            g_hero.sound_slots[0] = -1;
        }
        ival_88 = g_hero.state.current;
        if ((ival_88 == HERO_STATE_GRIND) || (ival_88 == HERO_STATE_GRIND_ATTACK)) {
            qcopy(vec_00, g_hero.motion.pos);
            fval_60 = FastAddRotations(g_hero.rail_dir_yaw, math_random_signed_float_range(0.0f, 0.52359885f));
            fval_77 = math_random_float_range(0.080000006f, 0.14000002f);
            vec_10[0] = FastCos(fval_60) * fval_77;
            fval_16 = FastSin(fval_60) * fval_77;
            vec_10[2] = 0.0f;
            vec_10[1] = fval_16;
            vec_10[2] = math_random_float_range(0.060000002f, 0.10000001f);
            vec_10[3] = -0.012f;
            part_spawn_white_flash_pal((s32)((VecQuad*)vec_00), (s32) ((VecQuad*)vec_10), 0, -1.0f);
        }
        pval_20 = (void *)g_hero.items[0].item_id;
        local_int_11c = 0;
        ival_27 = ((&g_item_l20_record_table[g_item_slot_to_record[(s32)pval_20]])->hold_type != 0);
        if ((s32)pval_20 == 0xD) {
            ival_27 = 0;
        }
        if (ival_27 != 0) {
            local_int_11c = g_hero.item_anim_held != 0;
        }
        pval_35 = &g_hero.motion;
        find_nearest_path_point((s32)g_hero.rail_spline, (s32) pval_35, (s32) g_hero.rail_point, (s32) &g_hero.rail_segment, (s32) &g_hero.rail_seg_frac, g_hero.rail_spline_loops, 999.0f, 2.0f, 2.5f);
        if (g_hero.rail_switching != 0) {
            find_nearest_path_point((s32)g_hero.transfer_from_spline, (s32) pval_35, (s32) g_hero.prev_rail_point, (s32) &g_hero.prev_rail_segment, (s32) &g_hero.prev_rail_seg_frac, g_hero.transfer_from_loops, 999.0f, 2.0f, 2.5f);
        }
        ival_63 = 0;
        if (g_hero.ground_distance > 1.0699999f) {
            ival_89 = g_hero.state.current;
            if ((ival_89 != HERO_STATE_GRIND_JUMP) && (ival_89 != HERO_STATE_GRIND_HURT) && (g_hero.rail_switching == 0)) {
                ival_63 = g_hero.control_mode_timer >= 0x1a;
            }
        }
        if (ival_63 != 0) {
            g_hero.unk_6C8 = (s32) (g_hero.unk_6C8 + 1);
        } else {
            g_hero.unk_6C8 = 0;
        }
        ival_30 = g_hero.rail_off_frames;
        if (((ival_30 != 0) && ((g_hero.rail_off_frames = ival_30 + 1) != 0)) || (ival_63 != 0)) {
            qcopy(g_hero.motion.velocity, g_hero.motion.resolved_velocity);
            pval_52 = ((void*)((char *)&g_hero + 0xF0)) - 0xF0;
            if ((u32) ((*(s32*)((s8 *)(pval_52) + 0x2294)) - 0x28) < 2U) {
                ApplyHeroGravityAndJumpMotion_pal();
            } else {
                if (vec_length_xy((s32)g_hero.motion.velocity) < 0.050000004f) {
                    ApproachValue((s32)((char *)&g_hero + 0xF0) + 0xC4, 0.080000006f, 0.016f);
                    (*(f32*)((s8 *)(pval_52) + 0xF0)) = FastCos((*(f32*)((s8 *)(pval_52) + 0x64C))) * (*(f32*)((s8 *)(pval_52) + 0x1B4));
                    (*(f32*)((s8 *)(pval_52) + 0xF4)) = FastSin((*(f32*)((s8 *)(pval_52) + 0x64C))) * (*(f32*)((s8 *)(pval_52) + 0x1B4));
                }
                (*(f32*)((s8 *)(pval_52) + 0xF8)) = (f32) ((*(f32*)((s8 *)(pval_52) + 0xF8)) - 0.0088f);
            }
        } else {
            fval_40 = (f32) g_hero.grind_direction;
            fval_132 = g_hero.grind_speed * fval_40;
            if (g_hero.state.current == HERO_STATE_GRIND_HURT) {
                fval_132 = g_hero.grind_recoil_speed * fval_40;
            }
            Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32)((VecQuad*)vec_00), (s32) &g_hero.rail_segment, (s32) &g_hero.rail_seg_frac, g_hero.rail_spline_loops, fval_132);
            if (g_hero.rail_switching != 0) {
                Spline_AdvanceByDistance((s32)g_hero.transfer_from_spline, (s32) ((VecQuad*)vec_10), (s32) &g_hero.prev_rail_segment, (s32) &g_hero.prev_rail_seg_frac, g_hero.transfer_from_loops, fval_132);
            }
            if (g_hero.control_mode_timer >= 0x4c) {
                fval_61 = g_hero.motion.full_speed * 25.333334f;
                qcopy(vec_20, g_hero.motion.pos);
                local_int_fc = g_hero.rail_segment;
                local_float_100 = g_hero.rail_seg_frac;
                ival_25 = Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32) ((VecQuad*)vec_20), (s32) &local_int_fc, (s32) &local_float_100, g_hero.rail_spline_loops, fval_61);
                qcopy(vec_30, g_hero.motion.pos);
                local_int_fc = g_hero.rail_segment;
                local_float_100 = g_hero.rail_seg_frac;
                if ((((ival_25 | Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32) ((VecQuad*)vec_30), (s32) &local_int_fc, (s32) &local_float_100, g_hero.rail_spline_loops, fval_61 + 0.1f)) == 0) || (g_hero.rail_spline_loops != 0)) && (g_hero.state.current == HERO_STATE_GRIND)) {
                    fval_133 = fast_subtract_rotations(g_hero.rail_dir_yaw, fast_arc_tan(vec_30[0] - vec_20[0], vec_30[1] - vec_20[1])) * 0.47f;
                    if (fval_133 > 0.78539824f) {
                        fval_133 = 0.78539824f;
                    }
                    if (fval_133 < -0.78539824f) {
                        fval_133 = -0.78539824f;
                    }
                    cam_set_limits_first(0.03f, 0.2f);
                    if (g_hero.grind_anim_variant != 0) {
                        (*(f32*)&g_hero_l20_signed_scalar) = -fval_133;
                    } else {
                        (*(f32*)&g_hero_l20_signed_scalar) = fval_133;
                    }
                }
            }
            ival_90 = g_hero.state.current;
            if ((ival_90 != HERO_STATE_GRIND_JUMP) && (ival_90 != HERO_STATE_GRIND_HURT) && (ival_90 != HERO_STATE_GRIND_RAIL_TRANSFER)) {
                (*(f32*)&g_hero_speed_blend_value) = fast_arc_tan(vec_length_xy((s32) g_hero.motion.displacement), g_hero.motion.displacement[2]);
            }
            if (ival_27 != 0) {
                scale_a = 0.43200004f;
                cam_set_limits_fourth(0.024480002f, scale_a);
                cam_set_limits_second(0.03888f, scale_a);
                cam_set_limits_third(0.03888f, scale_a);
                ival_19 = (s32)g_hero.grind_look_moby;
                if (ival_19 != 0) {
                    FastVecSub((s32) ((VecQuad*)vec_20), ival_19 + 0x10, (s32) g_hero.motion.pos);
                    matrix_mul_vec3((s32) ((VecQuad*)vec_20), (s32) ((VecQuad*)vec_20), (s32) g_hero.inv_rot_matrix);
                    fval_33 = fast_arc_tan(vec_20[0], vec_20[1]);
                    if ((*(u8*)((s8 *)((char *)g_hero.moby) + 0x42)) == 0x31) {
                        fval_33 = fast_subtract_rotations(fval_33, 1.5707965f);
                        ((HeroView *)g_hero_l20_state_alias)->f[0x278/4] = (f32) (fval_33 * 0.3f);
                        ((HeroView *)g_hero_l20_state_alias)->f[0x1C8/4] = (f32) (fval_33 * 0.2f);
                    } else {
                        fval_33 = fast_subtract_rotations(fval_33, -1.5707965f);
                        ((HeroView *)g_hero_l20_state_alias)->f[0x278/4] = (f32) (fval_33 * 0.3f);
                        ((HeroView *)g_hero_l20_state_alias)->f[0x1C8/4] = (f32) (fval_33 * 0.5f);
                    }
                } else {
                    ival_96 = (*(u8*)((s8 *)((char *)g_hero.moby) + 0x43));
                    if (ival_96 == 0x31) {
                        fval_150 = 0.58823526f;
                        fval_103 = FastAddRotations(-0.8203048f, g_hero.rail_lean);
                        fval_134 = 0.73303837f;
                        ((HeroView *)g_hero_l20_state_alias)->f[0x278/4] = fval_103;
                        ((HeroView *)g_hero_l20_state_alias)->f[0x118/4] = FastAddRotations(fval_134, g_hero.rail_lean * fval_150);
                        ((HeroView *)g_hero_l20_state_alias)->f[0x1C8/4] = FastAddRotations(fval_134, g_hero.rail_lean * fval_150);
                    } else if (ival_96 == 0x48) {
                        fval_150 = 0.5f;
                        fval_103 = FastAddRotations(0.13962635f, g_hero.rail_lean);
                        fval_134 = -0.06981318f;
                        ((HeroView *)g_hero_l20_state_alias)->f[0x278/4] = fval_103;
                        ((HeroView *)g_hero_l20_state_alias)->f[0x118/4] = FastAddRotations(fval_134, g_hero.rail_lean * fval_150);
                        ((HeroView *)g_hero_l20_state_alias)->f[0x1C8/4] = FastAddRotations(fval_134, g_hero.rail_lean * fval_150);
                    } else if (ival_96 == 0x47) {
                        fval_150 = 0.58823526f;
                        fval_103 = FastAddRotations(-0.8203048f, g_hero.rail_lean);
                        fval_134 = 0.73303837f;
                        ((HeroView *)g_hero_l20_state_alias)->f[0x278/4] = fval_103;
                        ((HeroView *)g_hero_l20_state_alias)->f[0x118/4] = FastAddRotations(fval_134, g_hero.rail_lean * fval_150);
                        ((HeroView *)g_hero_l20_state_alias)->f[0x1C8/4] = FastAddRotations(fval_134, g_hero.rail_lean * fval_150);
                    }
                }
            }
            ival_32 = path_advance_index((s32)g_hero.rail_spline, g_hero.rail_segment, g_hero.grind_direction, g_hero.rail_spline_loops);
            FastVecSub((s32) ((VecQuad*)vec_20), (s32) &((VecQuad *)g_hero.rail_spline)[ival_32 + 1], (s32)((VecQuad*)vec_00));
            if (FastVecLength((s32) ((VecQuad*)vec_20)) < 0.001f) {
                if (g_hero.rail_segment == ival_32) {
                    g_hero.rail_off_frames = 1;
                } else {
                    goto block_807;
                }
            } else {
                g_hero.rail_dir_yaw = fast_arc_tan(vec_20[0], vec_20[1]);
                g_hero.rail_pitch = fast_arc_tan(vec_length_xy((s32) ((VecQuad*)vec_20)), M2C_BITWISE(f32, vec_20[2]));
block_807:
                g_hero.motion.move_yaw = FastAddRotations(g_hero.rail_dir_yaw, g_hero.grind_yaw_offset);
                hero_steer_heading(0, 0.0216f, 0.21600002f, 0.12566373f);
                ival_91 = g_hero.state.current;
                if ((((u32) (ival_91 - 0x28) < 2U) && (g_hero.frames_since_landing == 0)) || (ival_91 == HERO_STATE_GRIND_HURT)) {
                    if (g_hero.rail_gap_jump != 0) {
                        fval_20 = fast_arc_tan(g_hero.jump_target_pos[0] - g_hero.motion.pos[0], g_hero.jump_target_pos[1] - g_hero.motion.pos[1]);
                        if (FastDiffRots(g_hero.motion.rot[2], fval_20) < 1.5707965f) {
                            g_hero.motion.move_yaw = fval_20;
                            hero_steer_heading(0, 0.057600003f, 0.28800002f, 0.12566373f);
                        }
                    }
                    if ((g_hero.rail_switching != 0) && (g_hero.rail_transfer_frames < 0x29)) {
                        FastVecSub((s32) ((VecQuad*)vec_20), (s32)((VecQuad*)vec_00), (s32) ((VecQuad*)vec_10));
                        ival_33 = g_hero.rail_transfer_frames + 1;
                        g_hero.rail_transfer_frames = ival_33;
                        FastVecScale((s32) ((VecQuad*)vec_20), (s32) ((VecQuad*)vec_20), (f32) ival_33 * 0.025f);
                        fval_62 = (f32) (g_hero.rail_transfer_frames - 1) * 0.025f;
                        FastVecSub((s32) ((VecQuad*)vec_30), (s32)((VecQuad*)vec_00), (s32) ((VecQuad*)vec_10));
                        FastVecScale((s32) ((VecQuad*)vec_30), (s32) ((VecQuad*)vec_30), fval_62);
                        g_hero.motion.pos[2] = (f32) (g_hero.motion.pos[2] + (M2C_BITWISE(f32, vec_20[2]) - vec_30[2]));
                        FastVecAdd((s32) ((VecQuad*)vec_30), (s32) ((VecQuad*)vec_10), (s32) ((VecQuad*)vec_20));
                        FastVecSub((s32) ((VecQuad*)vec_20), (s32) ((VecQuad*)vec_30), (s32) g_hero.motion.pos);
                        g_hero.motion.velocity[0] = vec_20[0];
                        g_hero.motion.velocity[1] = vec_20[1];
                        FastVecSub((s32) ((VecQuad*)vec_20), (s32)((VecQuad*)vec_00), (s32) g_hero.rail_point);
                        fval_86 = g_hero.rail_point[2];
                        fval_41 = g_hero.motion.pos[2] + M2C_BITWISE(f32, vec_20[2]);
                        g_hero.motion.pos[2] = fval_41;
                        if (fval_41 < fval_86) {
                            if (g_hero.rail_transfer_frames < 0x29) {
                                if (fval_41 < fval_86) {
                                    g_hero.motion.pos[2] = fval_86;
                                }
                            }
                        }
                    } else {
                        FastVecSub((s32) ((VecQuad*)vec_20), (s32)((VecQuad*)vec_00), (s32)g_hero.rail_point);
                        g_hero.motion.velocity[0] = vec_20[0];
                        g_hero.motion.velocity[1] = vec_20[1];
                        g_hero.motion.pos[2] = (f32) (g_hero.motion.pos[2] + M2C_BITWISE(f32, vec_20[2]));
                        FastVecSub((s32) ((VecQuad*)vec_30), (s32)g_hero.rail_point, (s32)g_hero.motion.pos);
                        vec_30[2] = 0.0f;
                        if (FastVecLength((s32) ((VecQuad*)vec_30)) > 0.020000001f) {
                            vec_scale_to_length((s32) ((VecQuad*)vec_30), (s32) ((VecQuad*)vec_30), 0.020000001f);
                        }
                        g_hero.motion.pos[0] = (f32) (g_hero.motion.pos[0] + vec_30[0]);
                        g_hero.motion.pos[1] = (f32) (g_hero.motion.pos[1] + vec_30[1]);
                    }
                    if (g_hero.state.current == HERO_STATE_GRIND_HURT) {
                        g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - 0.0092f);
                    } else {
                        ApplyHeroGravityAndJumpMotion_pal();
                    }
                } else {
                    g_hero.rail_switching = 0;
                    fval_104 = 0.0f;
                    if ((g_hero.stick_magnitude > 0.2f) && (local_int_11c != 0)) {
                        hero_resolve_stick_direction(1.0f, 0);
                        fval_104 = fast_subtract_rotations(g_hero.motion.move_yaw, g_hero.rail_dir_yaw);
                        if (fval_104 > 0.78539824f) {
                            fval_104 = 0.78539824f;
                        } else if (fval_104 < -0.78539824f) {
                            fval_104 = -0.78539824f;
                        }
                    }
                    math_approach_with_velocity((s32)&g_hero.rail_lean, fval_104, (s32)&g_hero.grind_lean_vel, 0.0216f, 0.43200004f, 0.0f, 0);
                    ApproachValue((s32)&g_hero.grind_base_speed, 0.24000001f, 0.006f);
                    local_int_104 = g_hero.rail_segment;
                    local_float_108 = g_hero.rail_seg_frac;
                    scale_b = 0.3f;
                    qcopy(vec_20, g_hero.motion.pos);
                    Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32) ((VecQuad*)vec_20), (s32) &local_int_104, (s32) &local_float_108, g_hero.rail_spline_loops, scale_b);
                    fval_17 = fast_arc_tan(vec_distance_xy((s32)g_hero.rail_point, (s32) ((VecQuad*)vec_20)), M2C_BITWISE(f32, vec_20[2]) - g_hero.rail_point[2]);
                    if (fval_17 > 0.0f) {
                        fval_112 = fval_17 * -0.09549296f;
                        if (fval_17 > 0.26179942f) {
                            g_hero.grind_pose = 0;
                        } else if ((fval_17 < 0.13962635f) && (g_hero.grind_pose == 0)) {
                            g_hero.grind_pose = -1;
                        }
                    } else {
                        fval_112 = -fval_17 * 0.4583662f;
                        if (fval_17 < -0.19198623f) {
                            g_hero.grind_pose = 1;
                        } else if ((fval_17 > -0.122173056f) && (g_hero.grind_pose == 1)) {
                            g_hero.grind_pose = -1;
                        }
                    }
                    if (g_hero.grind_slope_speed < fval_112) {
                        ApproachValue((s32) &g_hero.grind_slope_speed, fval_112, 0.0032000002f);
                    } else {
                        ApproachValue((s32) &g_hero.grind_slope_speed, fval_112, 0.00080000004f);
                    }
                    if (g_hero.grind_slope_speed > 0.24000001f) {
                        g_hero.grind_slope_speed = 0.24000001f;
                    }
                    if (g_hero.grind_slope_speed < -0.050000004f) {
                        g_hero.grind_slope_speed = -0.050000004f;
                    }
                    fval_18 = g_hero.grind_base_speed + g_hero.grind_slope_speed;
                    g_hero.grind_speed = fval_18;
                    if (fval_18 < 0.0f) {
                        g_hero.grind_speed = 0.0f;
                    }
                    pval_26 = g_hero.rail_point;
                    FastVecSub((s32) g_hero.motion.velocity, (s32)((VecQuad*)vec_00), (s32) pval_26);
                    pval_41 = &g_hero.motion;
                    FastVecSub((s32) ((VecQuad*)vec_20), (s32) pval_26, (s32) pval_41);
                    local_float_10c = -FastVecLength((s32) ((VecQuad*)vec_20));
                    math_spring_float_to_goal((s32) &local_float_10c, (s32) &g_hero.rail_pull_speed, 0.0f, 0.0432f, 0.43200004f, 0.14000002f);
                    fval_19 = FastVecLength((s32) ((VecQuad*)vec_20));
                    if (fval_19 < g_hero.rail_pull_speed) {
                        g_hero.rail_pull_speed = fval_19;
                    }
                    fval_34 = g_hero.rail_pull_speed;
                    if (fval_34 < fval_19) {
                        vec_scale_to_length((s32) ((VecQuad*)vec_20), (s32) ((VecQuad*)vec_20), fval_34);
                    }
                    FastVecAdd((s32) pval_41, (s32) pval_41, (s32) ((VecQuad*)vec_20));
                    fval_89 = g_hero.motion.pos[2];
                    fval_85 = g_hero.rail_point[2];
                    if (fval_89 < fval_85) {
                        if (g_hero.ground_distance < 1.0f) {
                            if (fval_89 < fval_85) {
                                g_hero.motion.pos[2] = fval_85;
                            }
                        }
                    }
                }
                if (g_hero.state.current == HERO_STATE_GRIND_ATTACK) {
                    if (g_hero.state_timer < 0x11) {
                        fval_21 = FastAddRotations(g_hero.rail_dir_yaw, math_random_signed_float_range(0.3490659f, 0.6108653f));
                        vec_50[0] = FastCos(fval_21);
                        vec_50[1] = FastSin(fval_21);
                        vec_50[2] = 0.0f;
                        make_hit_descriptor((s32) ((VecQuad*)vec_20), (s32) g_hero.moby, 0x10000, 1.0f, (s32) vec_50);
                        qcopy(vec_60, g_hero.motion.pos);
                        vec_60[2] += 0.6f;
                        coll_process_hit(1.0f, (s32) ((VecQuad*)vec_60), 0x10, (s32) g_hero.moby, (s32) ((VecQuad*)vec_20));
                    }
                }
            }
        }
        break;
    case HERO_STATE_LEDGE_HANG_ENTRY:                                      /* switch 1 */
    case HERO_STATE_LEDGE_HANG:                                      /* switch 1 */
        FastVecSub((s32)g_hero.motion.move_dir, (s32)g_hero.ledge_hang_pos, (s32)g_hero.unk_550);
        g_hero.motion.move_yaw = fast_arc_tan(g_hero.motion.move_dir[0], g_hero.motion.move_dir[1]);
        hero_steer_heading(0, 0.057600003f, 0.28800002f, 0.12566373f);
        if (g_hero.gravity_mode != HERO_GRAVITY_TOWARD_REFERENCE_POINT) {
            StepAngleTowardTarget((s32)&g_hero.motion.rot[1], 0, 0.0f, 0.094247796f);
        }
        FastVecSub((s32)g_hero.motion.velocity, (s32)g_hero.unk_550, (s32)g_hero.motion.pos);
        vec_clamp_length((s32)g_hero.motion.velocity, 0.080000006f);
        ApproachValue((s32)&g_hero.ledge_smoothed_z, g_hero.motion.pos[2], 0.060000002f);
        break;
    case HERO_STATE_CLANK_LEDGE_HANG_ENTRY:                                      /* switch 1 */
    case HERO_STATE_CLANK_LEDGE_HANG:                                      /* switch 1 */
        FastVecSub((s32)g_hero.motion.move_dir, (s32)g_hero.ledge_hang_pos, (s32)g_hero.unk_550);
        g_hero.motion.move_yaw = fast_arc_tan(g_hero.motion.move_dir[0], g_hero.motion.move_dir[1]);
        hero_steer_heading(0, 0.028800001f, 0.28800002f, 0.094247796f);
        FastVecSub((s32)g_hero.motion.velocity, (s32)g_hero.unk_550, (s32)g_hero.motion.pos);
        vec_clamp_length((s32)g_hero.motion.velocity, 0.034f);
        ApproachValue((s32)&g_hero.ledge_smoothed_z, g_hero.motion.pos[2], 0.060000002f);
        break;
    case HERO_STATE_LEDGE_SHIMMY_POSITIVE_YAW:                                      /* switch 1 */
    case HERO_STATE_LEDGE_SHIMMY_NEGATIVE_YAW:                                      /* switch 1 */
        FastVecSub((s32)g_hero.motion.move_dir, (s32)g_hero.ledge_hang_pos, (s32)g_hero.unk_550);
        g_hero.motion.move_yaw = fast_arc_tan(g_hero.motion.move_dir[0], g_hero.motion.move_dir[1]);
        hero_steer_heading(0, 0.028800001f, 0.28800002f, 0.094247796f);
        FastVecSub((s32) ((VecQuad*)vec_60), (s32)g_hero.ledge_hang_pos, (s32)g_hero.unk_550);
        vec_clear_128((s32)g_hero.motion.velocity);
        if (g_hero.state.current == HERO_STATE_LEDGE_SHIMMY_POSITIVE_YAW) {
            FastVecCross((s32) vec_40, (s32)g_hero.gravity_dir, (s32) ((VecQuad*)vec_60));
        } else {
            FastVecCross((s32) vec_40, (s32) ((VecQuad*)vec_60), (s32)g_hero.gravity_dir);
        }
        vec_scale_to_length((s32) vec_40, (s32) vec_40, 0.2f);
        FastVecAdd((s32) vec_50, (s32)g_hero.motion.pos, (s32) vec_40);
        if ((hero_find_ledge_grab_pal((s32)&g_hero.motion, (s32)g_hero.motion.rot, 0) != 0) && (hero_find_ledge_grab_pal((s32) vec_50, (s32)g_hero.motion.rot, (s32)((VecQuad*)vec_00)) != 0)) {
            FastVecSub((s32)g_hero.motion.velocity, (s32)((VecQuad*)vec_00), (s32)g_hero.motion.pos);
            ival_76 = FloatToInt(g_hero.anim_frame) * 4;
            ival_80 = (s32)g_hero_state_machine_bytes;
            vec_scale_to_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, *(f32*)(ival_76 + ival_80) * 0.5f);
        }
        break;
    case HERO_STATE_SLIP:                                      /* switch 1 */
        g_hero.motion.move_yaw = g_hero.downhill_yaw;
        g_hero.target_speed = 0.11000001f;
        ApproachHeroVelocity_pal(0.010000001f);
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.0072000003f);
        break;
    case HERO_STATE_FALL:                                       /* switch 1 */
    case HERO_STATE_GRAPPLE_SWING_FALL:                                      /* switch 1 */
        if (g_hero.state.current == HERO_STATE_GRAPPLE_SWING_FALL) {
            fval_113 = 0.0f;
            if (g_hero.ground_distance > 4.0f) {
                fval_113 = 0.43633235f;
            }
            qcopy(vec_00, g_hero.motion.rot);
            math_approach_with_velocity((s32) &vec_00[1], fval_113, (s32) &g_hero.motion.rot_spring_vel[1], 0.028800001f, 0.43200004f, 0.052359886f, 0);
            math_approach_with_velocity((s32)((VecQuad*)vec_00), 0.0f, (s32) g_hero.motion.rot_spring_vel, 0.028800001f, 0.43200004f, 0.052359886f, 0);
            hero_start_pose_offset(g_hero.motion.rot_spring_vel[0], g_hero.motion.rot_spring_vel[1], 0.0f);
            if (g_hero.ground_distance > 1.0f) {
                g_hero.state.step = 1;
            }
        }
        hero_update_target_speed_pal();
        if (g_hero.move_lock_timer == 0) {
            hero_update_airborne_steering_pal();
        }
        pval_60 = g_hero.motion.velocity;
        hero_apply_mode_pose_offsets_pal();
        hero_build_move_impulse(0.7f, 0.0f);
        hero_apply_mode_transform((s32) pval_60, (s32) pval_60, g_hero.fall_state_gravity);
        if (cam_get_view_space_height((s32) pval_60) < -1.0000001f) {
            cam_set_view_space_height((s32) pval_60, (s32) pval_60, -1.0000001f);
        }
        break;
    case HERO_STATE_FATAL_FALL:                                      /* switch 1 */
        g_hero.item_use_locked = 1;
        pval_2 = g_hero.motion.velocity;
        ApproachValue((s32) &g_hero.fatal_fall_roll_rate, g_hero.pivot_rot_x_target, 0.0034906592f);
        ApproachValue((s32) &g_hero.fixed_pivot_rot_y, g_hero.fatal_fall_tumble_target_y, 0.0034906592f);
        hero_start_pose_offset(g_hero.fatal_fall_roll_rate, g_hero.fixed_pivot_rot_y, 0.0f);
        func_L00_002EE4D8((s32) pval_2, (s32) pval_2, vec_length_xy((s32) pval_2) * 0.88f);
        hero_apply_mode_transform((s32) pval_2, (s32) pval_2, g_hero.fall_state_gravity);
        if (cam_get_view_space_height((s32) pval_2) < -1.0000001f) {
            cam_set_view_space_height((s32) pval_2, (s32) pval_2, -1.0000001f);
        }
        break;
    case HERO_STATE_LEVITATOR:                                      /* switch 1 */
        snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        angle = (f32) math_lerp_int(0x2D0, 0xB4, g_hero.levitator_power * 0.02f) * 0.0003490659f;
        gauge_popup_show(2, math_update_angle_and_blend((s32) ((char *)&g_hero + 0x5A0), 0x60FFFFFF, 0x40FFC0A0, angle), 0, 1.0f - (g_hero.levitator_power * 0.02f));
        ival_56 = (s32) ((PadDwords *)&g_pad_state)->held_pressed.l & PAD_CROSS;
        if (g_hero.levitator_power == 0.0f) {
            ival_56 = 0;
        }
        if (ival_56 != 0) {
            ApproachValue((s32) &g_hero.levitator_power, 0.0f, 0.120000005f);
            pval_13 = g_hero.motion.velocity;
            cam_offset_point_in_view_space((s32) pval_13, (s32) pval_13, 0.036000002f);
        } else {
            ApproachValue((s32) &g_hero.levitator_power, 0.0f, 0.024f);
        }
        if (g_pad_state.pressed & PAD_CROSS) {
            ApproachValue((s32)&g_hero.levitator_power, 0.0f, 0.6f);
        }
        hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0108f);
        if (cam_get_view_space_height((s32)g_hero.motion.velocity) > 0.120000005f) {
            cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.120000005f);
        }
        if (cam_get_view_space_height((s32)g_hero.motion.velocity) < -0.24000001f) {
            cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, -0.24000001f);
        }
        fval_35 = cam_get_view_space_height((s32)g_hero.motion.velocity);
        if ((g_hero.levitator_power > 25.0f) && (g_hero.levitator_low_frames < 0x4b) && (fval_35 < 0.0f) && (fval_87 = g_hero.ground_distance, (fval_87 < 1.2f))) {
            fval_91 = (fval_87 - 0.25f) * 1.0526315f;
            g_hero.levitator_low_frames = (s16) ((u16) g_hero.levitator_low_frames + 1);
            if (fval_91 < 0.0f) {
                fval_91 = 0.0f;
            }
            cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, fval_35 * fval_91);
            if (g_hero.ground_distance < 0.25f) {
                math_spring_float_to_goal((s32)&g_hero.motion.pos[2], (s32)&g_hero.levitator_power_vel, g_hero.ground_z + 0.25f, 0.03888f, 0.43200004f, 0.10000001f);
            }
        } else if (fval_35 > 0.0f) {
            g_hero.levitator_low_frames = 0;
        }
        (*(f32*)&g_camera_l20_view_height) = cam_get_view_space_height((s32)g_hero.motion.velocity);
        hero_apply_mode_pose_offsets_pal();
        hero_resolve_stick_direction(g_hero.stick_magnitude * 0.24000001f, 0);
        if (g_hero.stick_magnitude < 0.2f) {
            g_hero.motion.move_yaw = (f32) g_hero.motion.rot[2];
        }
        hero_steer_heading(0, 0.03888f, 0.43200004f, g_hero.stick_magnitude * 0.10471977f);
        fval_114 = 0.002f;
        if (g_hero.stick_magnitude < 0.2f) {
            fval_114 = 0.00080000004f;
        }
        ApproachHeroVelocity_pal(fval_114);
        break;
    case HERO_STATE_PACK_GLIDE:                                       /* switch 1 */
        if (hero_slot_item_id(3) == ITEM_HELI_PACK) {
            ival_23 = g_hero.sound_slots[4];
            if (ival_23 != -1) {
                pval_14 = VOICE_ROW(ival_23);
                if ((((s32)pval_14->voice.moby) == g_hero.moby) && ((pval_14->voice.state) != VOICE_FREE)) {
                    snd_stop_voice(ival_23);
                }
            }
            g_hero.sound_slots[4] = -1;
            snd_update_slot_object(3, (s32) g_hero.moby, 2);
        } else {
            ival_24 = g_hero.sound_slots[3];
            if (ival_24 != -1) {
                pval_15 = VOICE_ROW(ival_24);
                if ((((s32)pval_15->voice.moby) == g_hero.moby) && ((pval_15->voice.state) != VOICE_FREE)) {
                    snd_stop_voice(ival_24);
                }
            }
            g_hero.sound_slots[3] = -1;
            snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        }
        fval_152 = 0.060000002f;
        if (g_hero.items[3].item_id == ITEM_THRUSTER_PACK) {
            fval_152 = 0.10000001f;
        }
        fval_153 = 0.72f;
        fval_42 = g_hero.glide_boost;
        if (g_hero.hover_active != 0) {
            fval_152 = 0.15400001f;
            fval_153 = 0.98640007f;
        }
        if (fval_42 != 0.0f) {
            fval_153 = fval_42;
        }
        pval_27 = g_hero.motion.velocity;
        local_float_110 = cam_get_view_space_height((s32) pval_27);
        hero_resolve_stick_direction(fval_152, 0);
        hero_steer_heading(0, 0.036000002f, 0.43200004f, 0.25132746f);
        hero_approach_speed(0.006f, 0.0028000001f);
        hero_compute_push_direction(99999.0f);
        hero_apply_mode_pose_offsets_pal();
        cam_project_vector_onto_view_plane((s32) pval_27, (s32) pval_27);
        math_spring_float_to_goal((s32) &local_float_110, (s32) ((char *)&g_hero + 0xA98), -fval_152 * fval_153, 0.036000002f, 0.43200004f, 0.34000003f);
        hero_apply_mode_transform((s32) pval_27, (s32) pval_27, -local_float_110);
        fval_36 = g_hero.motion.pos[2];
        if (fval_36 < g_hero.smoothed_ground_z) {
            ApproachValue((s32) &g_hero.smoothed_ground_z, fval_36, 0.080000006f);
        }
        ProbeHeroAirborneWallContact_pal();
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
                hero_resolve_stick_direction(0.119f, 0);
            }
            hero_resolve_stick_direction(g_hero.air_stick_speed, 0);
        }
        if (g_hero.state.current == HERO_STATE_WATER_JUMP) {
            if (g_hero.state_timer == 0x11) {
                part_emit_hero_dust_and_debris_pal(3, 0x10, 1);
                if (g_ripple_surface != 0) {
                    RippleDisturb(g_ripple_surface, g_ripple_surface_data, 0, g_hero.motion.pos[0], g_hero.motion.pos[1], 0.4f, 0.35f);
                }
            }
            fval_43 = g_hero.anim_frame;
            if ((fval_43 >= 4.0f) && (fval_43 <= 7.0f)) {
                EmitHeroRandomizedMotionEffects_pal(7, 0, 0);
            }
        }
        ival_5 = g_hero.takeoff_frame;
        ival_20 = g_hero.state_timer;
        if (ival_20 == ival_5) {
            qcopy(g_hero.fall_look_point, g_hero.motion.pos);
        }
        if ((g_hero.frames_since_landing != 0) || ((ival_20 < ival_5) && (ival_92 = g_hero.state.current, (ival_92 != HERO_STATE_HIGH_JUMP)) && (ival_92 != HERO_STATE_PACK_LONG_JUMP) && (ival_92 != HERO_STATE_JUMP_12) && (ival_92 != HERO_STATE_WALL_JUMP) && (ival_92 != HERO_STATE_LEDGE_JUMP) && (ival_92 != HERO_STATE_JUMP_137) && (ival_92 != HERO_STATE_CLANK_LEDGE_JUMP))) {
            if (g_hero.jump_from_ice != 0) {
                hero_steer_reference_point_pal();
                if ((g_hero.state.current == HERO_STATE_PACK_JUMP) && (g_hero.state_timer < 0x8) && (g_hero.motion.forward_speed < 0.14000002f)) {
                    g_hero.motion.velocity[0] = (f32) (g_hero.motion.velocity[0] + (FastCos(g_hero.motion.rot[2]) * 0.014f));
                    g_hero.motion.velocity[1] = (f32) (g_hero.motion.velocity[1] + (FastSin(g_hero.motion.rot[2]) * 0.014f));
                    qcopy(g_hero.motion.resolved_velocity_xy, g_hero.motion.velocity);
                }
            } else {
                hero_steer_heading(0, 0.0216f, 0.28800002f, 0.30019668f);
                fval_63 = g_hero.ground_speed;
                if ((u8) g_hero.frames_since_landing >= 2U) {
                    g_hero.ground_speed = (f32) (fval_63 * 0.4f);
                }
                if (g_hero.locked_on != 0) {
                    hero_compute_push_direction(g_hero.lock_yaw);
                } else {
                    hero_compute_push_direction(99999.0f);
                }
                g_hero.ground_speed = fval_63;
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
                hero_build_move_impulse(0.5f, 0.040000003f);
                if (g_hero.state.current == HERO_STATE_RUN_JUMP) {
                    ival_46 = g_hero.state_timer;
                    if (ival_46 < (g_hero.takeoff_frame + 3)) {
                        cam_offset_point_by_side_direction((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, (f32) ival_46 * 0.0064000003f);
                    }
                }
                if (g_hero.state.current == HERO_STATE_PACK_JUMP) {
                    ival_47 = g_hero.state_timer;
                    if (ival_47 < 0x1c) {
                        cam_offset_point_by_side_direction((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, (f32) ival_47 * 0.021200001f);
                    }
                }
                if ((g_hero.state_timer < 0x8) && (g_hero.stick_magnitude > 0.2f)) {
                    qcopy(vec_00, g_hero.motion.pos);
                    cam_offset_point_in_view_space((s32)((VecQuad*)vec_00), (s32)((VecQuad*)vec_00), 0.5f);
                    cam_offset_point_by_side_direction((s32) ((VecQuad*)vec_10), (s32)((VecQuad*)vec_00), 0.95f);
                    if (CollLine((s32)((VecQuad*)vec_00), (s32) ((VecQuad*)vec_10), 4, (s32) g_hero.moby, 0) != 0) {
                        g_hero.jump_blocked_ahead = 1;
                    }
                }
            }
        } else {
            hero_update_airborne_steering_pal();
            if (g_hero.state.current == HERO_STATE_WATER_JUMP) {
                pval_28 = g_hero.motion.velocity;
                fval_92 = vec_length_xy((s32) pval_28);
                if (fval_92 > 0.07400001f) {
                    fval_92 = 0.07400001f;
                }
                vec_set_length_xy((s32) pval_28, (s32) pval_28, fval_92);
            }
        }
        fval_44 = g_hero.ground_z;
        fval_88 = g_hero.smoothed_ground_z;
        if (fval_88 < fval_44) {
            fval_22 = fval_88 + 0.120000005f;
            g_hero.smoothed_ground_z = fval_22;
            if (fval_44 < fval_22) {
                g_hero.smoothed_ground_z = fval_44;
            }
        }
        fval_45 = g_hero.motion.pos[2];
        if (fval_45 < g_hero.smoothed_ground_z) {
            g_hero.smoothed_ground_z = fval_45;
        }
        if ((g_hero.takeoff_frame < g_hero.state_timer) && (cam_get_view_space_height((s32) g_hero.motion.velocity) < 0.001f) && ((g_hero.velocity_keys_active == 0) || (g_hero.state_timer > g_hero.velocity_keys_end_frame)) && ((g_hero.state.current != HERO_STATE_DOUBLE_JUMP) || (g_hero.state_timer >= 0xf))) {
            fval_46 = g_hero.fall_gravity;
            g_hero.past_jump_apex = 1U;
            if (fval_46 != 0.0f) {
                g_hero.jump_gravity = fval_46;
            }
        }
        if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            hero_apply_mode_pose_offsets_pal();
        }
        if (g_hero.vehicle_mode == HERO_AS_CLANK) {
            UpdateHeroMotionResponseParameters_pal();
        }
        ival_93 = g_hero.state.current;
        if ((ival_93 == HERO_STATE_PACK_LONG_JUMP) || (ival_93 == HERO_STATE_THRUSTER_JUMP)) {
            moby_update_transform_history_followers((s32) ((char *)&g_hero + 0x18E0), (g_hero.state_timer < 0xb) ? 0 : 2);
        }
        if (g_hero.state.current == HERO_STATE_BOUNCE_JUMP) {
            moby_update_transform_history_followers((s32) ((char *)&g_hero + 0x18E0), (g_hero.state_timer < 0xc) ? 0 : 2);
        }
        if (g_hero.state.current == HERO_STATE_PACK_LONG_JUMP) {
            if (g_hero.state_timer >= 8) {
                if (g_hero.anim_frame < 28.0f) {
                    hero_build_relative_point((s32)((VecQuad*)vec_00), 1, 0.8f, 0.0f, 0.3f);
                    ival_34 = coll_process_hit(0.9f, (s32)((VecQuad*)vec_00), 0, (s32) g_hero.moby, 0);
                    if (ival_34 != 0) {
                        FastVecScale((s32) ((VecQuad*)vec_10), (s32) g_hero.motion.displacement, 7.0f);
                        for (ival_65 = 0; ival_65 < ival_34; ival_65++) {
                            if (moby_is_in_special_class_range(((s32 *)g_special_moby_table)[ival_65]) != 0) {
                                moby_queue_hit(((s32 *)g_special_moby_table)[ival_65], (s32) g_hero.moby, 0x10000, (s32) &g_hero.motion, (s32) ((VecQuad*)vec_10), 1.0f);
                            }
                        }
                    }
                }
            }
        }
        if ((g_hero.state.current == HERO_STATE_BURN_JUMP) && (g_hero.past_jump_apex == 0) && (g_hero.motion.velocity[2] > 0.030000001f)) {
            EmitHeroTimedEffects_pal();
        }
        ApplyHeroGravityAndJumpMotion_pal();
        ProbeHeroAirborneWallContact_pal();
        break;
    case HERO_STATE_HURT:                                      /* switch 1 */
        fval_135 = cam_get_view_space_vector_length((s32)g_hero.motion.velocity);
        fval_93 = 0.0016000001f;
        if ((g_hero.air_frames == 0) && (g_hero.state_timer >= 0x9)) {
            fval_93 = 0.004f;
        }
        fval_135 = fval_135 - fval_93;
        if (fval_135 < 0.0f) {
            fval_135 = 0.0f;
        }
        if (g_hero.on_magnet_ground != 0) {
            hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        }
        pval_59 = g_hero.motion.velocity;
        cam_set_view_space_vector_length((s32) pval_59, (s32) pval_59, fval_135);
        hero_apply_mode_transform((s32) pval_59, (s32) pval_59, 0.004f);
        break;
    case HERO_STATE_SURFACE_HURT:                                      /* switch 1 */
        qzero(g_drive_velocity_view);
        g_hero.motion.velocity[2] = -0.46000004f;
        break;
    case HERO_STATE_APPROACH_TARGET_POSE:                                      /* switch 1 */
        FastVecSub((s32)((VecQuad*)vec_00), (s32)g_hero.target_pose, (s32)g_hero.motion.pos);
        g_hero.motion.move_yaw = fast_arc_tan(vec_00[0], vec_00[1]);
        fval_24 = vec_length_xy((s32)((VecQuad*)vec_00));
        if (fval_24 > 0.2f) {
            hero_view = &g_hero;
            hero_view->stick_magnitude = 1.0f;
            g_hero.motion.move_yaw = fast_arc_tan(vec_00[0], vec_00[1]);
            g_hero.target_speed = fval_24;
            if (fval_24 < g_hero_l20_speed_params[0][2]) {
                g_hero.target_speed = g_hero_l20_speed_params[0][1] * 0.020000001f;
            } else {
                g_hero.target_speed = g_hero_l20_speed_params[1][1] * 0.020000001f;
            }
            if (g_hero.vehicle_mode == HERO_AS_CLANK) {
                g_hero.target_speed = 0.018000001f;
            }
        } else {
            g_hero.stick_magnitude = 1.0f;
            g_hero.motion.move_yaw = (f32) g_hero.target_pose[3];
            g_hero.target_speed = 0.0f;
        }
        speed = 1.0f;
        if (g_hero.vehicle_mode == 3) {
            hero_steer_heading(0, 0.0432f, 0.43200004f, 0.11170109f);
        } else if (g_hero.vehicle_mode == HERO_AS_CLANK) {
            hero_steer_heading(0, 0.0432f, 0.43200004f, 0.15707967f);
        } else if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            hero_steer_heading(0, 0.0432f, 0.43200004f, 0.15707967f);
        }
        if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            hero_apply_mode_pose_offsets_pal();
        }
        hero_approach_speed(speed * 0.0072000003f, 0.008f);
        hero_compute_push_direction(99999.0f);
        if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            hero_slide_along_wall_pal(1);
        }
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.displacement, 0.010000001f);
            hero_cancel_velocity_into_wall_pal();
        } else {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0216f);
        }
        {
            s32 found, k, m;
            qcopy(vec_10, g_hero.motion.body_center);
            found = coll_process_hit(g_hero.capsule_radius + 0.2f, (s32)((VecQuad*)vec_10), 0, (s32) g_hero.moby, 0);
            for (k = 0; k < found; k++) {
                m = ((s32 *)g_special_moby_table)[k];
                if (m != 0) {
                    switch (*(s16 *)(m + 0xAA)) {
                    case 0xCB:
                        moby_queue_hit(m, (s32) g_hero.moby, 0x10000, (s32) g_hero.motion.body_center, (s32) g_impact_effect_data, 100.0f);
                        break;
                    case 0x1366:
                        moby_l00_raise_state_to_8();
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
        FastVecSub((s32)((VecQuad*)vec_00), (s32)g_hero.target_pose, (s32)g_hero.motion.pos);
        if (FastVecDot((s32)((VecQuad*)vec_00), (s32)g_hero.motion.momentum) < 0.0f) {
            vec_clear_128((s32)g_hero.motion.momentum);
        }
        vec_clear_128((s32)g_hero.motion.velocity);
        hero_shrink_vector_by_amount(0.0108f);
        hero_slide_along_wall_pal(0);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) (g_hero.motion.velocity), (s32) (g_hero.target_pose) - 0x1790, 0.010000001f);
            hero_cancel_velocity_into_wall_pal();
            break;
        }
        hero_apply_mode_transform((s32) (g_hero.motion.velocity), (s32) (g_hero.motion.velocity), 0.0216f);
        break;
    case HERO_STATE_FIDGET:                                      /* switch 1 */
    case HERO_STATE_AT_TARGET_POSE:                                      /* switch 1 */
        vec_clear_128((s32)g_hero.motion.velocity);
        break;
    case HERO_STATE_QUICKSAND_STUCK:                                      /* switch 1 */
        vec_clear_128((s32)g_hero.motion.velocity);
        if (((f32) g_hero.sink_jump_count * 0.5f) < (g_hero.sink_surface_z - g_hero.motion.pos[2])) {
            g_hero.motion.velocity[2] = -0.0050000004f;
        } else {
            g_hero.motion.velocity[2] = -0.020000001f;
        }
        break;
    case HERO_STATE_BURN_DEATH:                                      /* switch 1 */
        part_emit_hero_radial_particles_pal();
        /* fallthrough */
    case HERO_STATE_DEADLY_GROUND_SINK:                                      /* switch 1 */
        vec_clear_128((s32)g_hero.motion.velocity);
        (*(f32*)((s8 *)((g_hero.motion.velocity)) + 8)) = -0.020000001f;
        break;
    case HERO_STATE_CLANK_BURN_DEATH:                                      /* switch 1 */
        vec_clear_128((s32)g_hero.motion.velocity);
        (*(f32*)((s8 *)((g_hero.motion.velocity)) + 8)) = -0.007f;
        break;
    case HERO_STATE_CLANK_IDLE:                                      /* switch 1 */
    case HERO_STATE_CLANK_DYING:                                      /* switch 1 */
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        hero_resolve_stick_direction(1.0f, 0);
        g_hero.target_speed = 0.0f;
        hero_approach_speed(0.0f, 0.00504f);
        vec_clear_128((s32)g_hero.motion.velocity);
        hero_slide_along_wall_pal(0);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) (g_hero.motion.velocity), (s32) g_hero.motion.resolved_velocity_z, 0.010000001f);
            hero_cancel_velocity_into_wall_pal();
            break;
        }
        hero_apply_mode_transform((s32) (g_hero.motion.velocity), (s32) (g_hero.motion.velocity), 0.0216f);
        break;
    case HERO_STATE_CLANK_ATTACK:                                      /* switch 1 */
        g_hero.target_speed = 0.0f;
        pval_53 = (s32) &g_hero_l20_action_table[g_hero.attack_record];
        ival_10 = (*(s32*)((s8 *)(pval_53) + 4));
        switch (ival_10) {
        case 0:
            if (g_hero.anim_frame < 5.5f) {
                g_hero.target_speed = 0.07000001f;
            }
            break;
        case 1:
            if (g_hero.anim_frame < 5.5f) {
                g_hero.target_speed = 0.07000001f;
            }
            break;
        }
        if (g_hero.anim_changing == 0) {
            fval_47 = g_hero.anim_frame;
            if ((f32) (*(s32*)((s8 *)(pval_53) + 0x1C)) <= fval_47) {
                if (fval_47 <= (f32) (*(s32*)((s8 *)(pval_53) + 0x20))) {
                    ival_26 = (((*(s32*)((s8 *)(pval_53) + 4)) ^ 1) == 0) ? 0 : 2;
                    moby_transform_joint_to_world((s32) g_hero.moby, ival_26, (s32) ((VecQuad*)vec_10));
                    moby_transform_joint_to_world((s32) g_hero.moby, ival_26 | 1, (s32) ((VecQuad*)vec_20));
                    FastVecAdd((s32)((VecQuad*)vec_00), (s32) ((VecQuad*)vec_10), (s32) ((VecQuad*)vec_20));
                    FastVecScale((s32)((VecQuad*)vec_00), (s32)((VecQuad*)vec_00), 0.5f);
                    coll_sweep_from_object((s32) g_hero.moby, (s32)((VecQuad*)vec_00), 0x10000, 0.25f, 1.0f, 1.0f, 0, 1, 0);
                }
            }
        }
        ApproachValue((s32)&g_hero.anim_speed, 1.0f, 0.2f);
        if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
            g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
            hero_steer_heading(0, 0.072000004f, 0.28800002f, 0.33859393f);
        } else {
            hero_l00_select_aim_target(5.0f, 0.78539824f, 0.78539824f);
        }
        hero_approach_speed(0.014800001f, 0.0112000005f);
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
            g_hero.motion.velocity[2] = (f32) (g_hero.motion.displacement[2] - 0.010000001f);
            hero_cancel_velocity_into_wall_pal();
        } else {
            g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - 0.0216f);
        }
        hero_try_surface_push_response(0.7f, 0.0f, 0.3f);
        break;
    case HERO_STATE_CLANK_GLIDE:                                      /* switch 1 */
        hero_resolve_stick_direction(0.040000003f, 0);
        hero_steer_heading(0, 0.057600003f, 0.28800002f, 0.17453296f);
        hero_approach_speed(0.006f, 0.0028000001f);
        hero_compute_push_direction(99999.0f);
        cam_project_vector_onto_view_plane((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity);
        hero_apply_mode_transform((s32) (g_hero.motion.velocity), (s32) (g_hero.motion.velocity), 0.028800003f);
        break;
    case HERO_STATE_CLANK_SLIP:                                      /* switch 1 */
        g_hero.motion.move_yaw = (f32) g_hero.downhill_yaw;
        g_hero.target_speed = 0.11000001f;
        ApproachHeroVelocity_pal(0.010000001f);
        fval_1 = 0.0072000003f;
        pval_3 = g_hero.motion.resolved_velocity_z;
        hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32) pval_3, fval_1);
        break;
    case HERO_STATE_CLANK_FALL:                                      /* switch 1 */
        hero_resolve_stick_direction(0.060000002f, 0);
        if (g_hero.move_lock_timer == 0) {
            hero_update_airborne_steering_pal();
        }
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0048f);
        if (g_hero.motion.velocity[2] < -0.20000002f) {
            g_hero.motion.velocity[2] = -0.20000002f;
        }
        break;
    case 0x44:                                      /* switch 1 */
        if (g_hero.motion.velocity[2] > 0.0f) {
            hero_start_pose_offset(0.0f, 0.25132746f, 0.0f);
        }
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.008f);
        break;
    case HERO_STATE_CLANK_RUN:                                      /* switch 1 */
    case 0x4C:                                      /* switch 1 */
        hero_resolve_stick_direction(0.060000002f, 0);
        fval_124 = 0.19896756f;
        fval_116 = 0.04752f;
        if (g_hero.run_quick_turn != 0) {
            fval_124 = 0.23387417f;
            fval_116 = 0.053280003f;
        }
        hero_steer_heading(0, fval_116, 0.21600002f, fval_124);
        hero_approach_speed(0.0072000003f, 0.008f);
        if (g_hero.motion.flat_speed < 0.014f) {
            g_hero.run_turning = 1U;
            if ((math_fabs(g_hero.motion.yaw_error) > 1.7453294f) && (g_hero.stick_magnitude > 0.8f)) {
                g_hero.run_quick_turn = 1U;
            }
        }
        fval_65 = ReadPadFloatHistory(0);
        if ((FastDiffRots(fval_65, ReadPadFloatHistory(2)) > 2.617994f) && (math_fabs(g_hero.motion.yaw_error) > 1.2217306f) && (g_hero.stick_magnitude > 0.8f)) {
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
                fval_157 = 0.060000002f - (math_fabs(g_hero.motion.yaw_error) * 0.025464792f);
                if (fval_157 < 0.0f) {
                    fval_157 = 0.0f;
                }
                if (fval_157 < g_hero.target_speed) {
                    g_hero.target_speed = fval_157;
                }
            }
        }
        if (g_hero.run_turning != 0) {
            hero_compute_push_direction(g_hero.motion.move_yaw);
        } else {
            hero_compute_push_direction(99999.0f);
        }
        hero_slide_along_wall_pal(1);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.010000001f);
            hero_cancel_velocity_into_wall_pal();
        } else {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0216f);
        }
        break;
    case HERO_STATE_CLANK_HURT:                                      /* switch 1 */
        fval_37 = vec_length_xy((s32)g_hero.motion.velocity);
        if (g_hero.air_frames != 0) {
            fval_37 = fval_37 * 0.98800004f;
        } else {
            fval_37 = fval_37 * 0.90400004f;
        }
        func_L00_002EE4D8((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, fval_37);
        pval_54 = ((void*)((char *)&g_hero + 0xF0)) - 0xF0;
        (*(s32*)((s8 *)(pval_54) + 0xF8)) = 0;
        if ((*(s16*)((s8 *)(pval_54) + 0x34E)) != 0) {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)((char *)&g_hero + 0xF0) + 0x30, 0.0088f);
        } else {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.004f);
        }
        break;
    case HERO_STATE_CLANK_LEDGE_SHIMMY_YAW_PLUS_90:                                      /* switch 1 */
    case HERO_STATE_CLANK_LEDGE_SHIMMY_YAW_MINUS_90:                                      /* switch 1 */
        g_hero.anim_speed = 1.3f;
        FastVecSub((s32)g_hero.motion.move_dir, (s32)g_hero.ledge_hang_pos, (s32)g_hero.unk_550);
        g_hero.motion.move_yaw = fast_arc_tan(g_hero.motion.move_dir[0], g_hero.motion.move_dir[1]);
        hero_steer_heading(0, 0.028800001f, 0.28800002f, 0.094247796f);
        FastVecSub((s32) ((VecQuad*)vec_60), (s32)g_hero.ledge_hang_pos, (s32)g_hero.unk_550);
        vec_clear_128((s32) g_hero.motion.velocity);
        if (g_hero.state.current == HERO_STATE_CLANK_LEDGE_SHIMMY_YAW_PLUS_90) {
            FastVecCross((s32) vec_40, (s32) g_hero.gravity_dir, (s32) ((VecQuad*)vec_60));
        } else {
            FastVecCross((s32) vec_40, (s32) ((VecQuad*)vec_60), (s32) g_hero.gravity_dir);
        }
        vec_scale_to_length((s32) vec_40, (s32) vec_40, 0.2f);
        FastVecAdd((s32) vec_50, (s32)g_hero.motion.pos, (s32) vec_40);
        if ((hero_find_ledge_grab_pal((s32)&g_hero.motion, (s32)g_hero.motion.rot, 0) != 0) && (hero_find_ledge_grab_pal((s32) vec_50, (s32)g_hero.motion.rot, (s32)((VecQuad*)vec_00)) != 0)) {
            FastVecSub((s32)g_hero.motion.velocity, (s32)((VecQuad*)vec_00), (s32)g_hero.motion.pos);
            vec_scale_to_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, g_hero_l20_speed_scale_table[FloatToInt(g_hero.anim_frame)] * 0.5f);
            break;
        }
        break;
    case 0x8D:                                      /* switch 1 */
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        if (((*(s32*)&g_hero_hazard_flag) == 0) && (g_hero.state.current != HERO_STATE_STAND_STILL)) {
            pval_36 = g_hero.motion.velocity;
            hero_update_held_grab_pal();
            hero_resolve_stick_direction(1.0f, 0);
            g_hero.target_speed = 0.0f;
            hero_approach_speed(0.0f, 0.00504f);
            vec_clear_128((s32) pval_36);
            hero_slide_along_wall_pal(0);
            if (g_hero.air_frames != 0) {
                hero_apply_mode_transform((s32) pval_36, (s32) g_hero.motion.resolved_velocity_z, 0.010000001f);
                hero_cancel_velocity_into_wall_pal();
                break;
            }
            hero_apply_mode_transform((s32) pval_36, (s32) pval_36, 0.0216f);
            break;
        }
        break;
    case HERO_STATE_DEATH_145:                                      /* switch 1 */
        if (g_hero.move_lock_timer < 0x8) {
            if (g_hero_hazard_flag == 0) {
                if (g_hero.state.current != HERO_STATE_STAND_STILL) {
                    g_hero.move_lock_timer = 0x21;
                    g_hero.state.control_mode = HERO_MODE_IDLE;
                    g_hero.camera_id = HERO_CAMERA_FOLLOW;
                    hero_exit_vehicle_mode_pal(0);
                    FadeToBlack(0xd);
                    g_hero.fall_fade_pending = 1;
                }
            }
        }
        break;
    case HERO_STATE_ATTACK_147:                                      /* switch 1 */
        if (((*(s32*)&g_hero_hazard_flag) == 0) && (g_hero.state.current != HERO_STATE_STAND_STILL)) {
            g_hero.target_speed = 0.0f;
            hero_approach_speed(0.014800001f, 0.0112000005f);
            hero_compute_push_direction(99999.0f);
            if (g_hero.air_frames != 0) {
                g_hero.motion.velocity[2] = (f32) (g_hero.motion.displacement[2] - 0.010000001f);
                hero_cancel_velocity_into_wall_pal();
            } else {
                g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - 0.0216f);
            }
            hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
            if (shooter_update_ranged_attack_pal((s32) pval_21) != 0) {
                hero_l20_set_move_state_pal(0x8D, 1);
            }
        }
        break;
    case 0x94:                                      /* switch 1 */
        if (((*(s32*)&g_hero_hazard_flag) == 0) && (g_hero.state.current != HERO_STATE_STAND_STILL)) {
            g_hero.motion.move_yaw = g_hero.downhill_yaw;
            g_hero.target_speed = 0.11000001f;
            ApproachHeroVelocity_pal(0.010000001f);
                    hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.0072000003f);
            break;
        }
        break;
    case 0x8F:                                      /* switch 1 */
        if (((*(s32*)&g_hero_hazard_flag) == 0) && (g_hero.state.current != HERO_STATE_STAND_STILL)) {
            hero_update_held_grab_pal();
            hero_resolve_stick_direction(0.11500001f, 0);
            if (g_hero.move_lock_timer == 0) {
                hero_update_airborne_steering_pal();
            }
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0048f);
            if (g_hero.motion.velocity[2] < -0.20000002f) {
                g_hero.motion.velocity[2] = -0.20000002f;
            }
        }
        break;
    case 0x8E:                                      /* switch 1 */
        if (((*(s32*)&g_hero_hazard_flag) == 0) && (g_hero.state.current != HERO_STATE_STAND_STILL)) {
            hero_resolve_stick_direction(0.11500001f, 0);
            hero_update_held_grab_pal();
            if (g_hero.locked_on != 0) {
                hero_update_turn_from_anim_pal();
            } else {
                g_hero.lock_yaw = (f32) g_hero.motion.rot[2];
                qcopy(g_hero.items[6].lock_dir, g_hero.rot_matrix);
                fval_125 = 0.12915438f;
                fval_117 = 0.04752f;
                if (g_hero.run_quick_turn != 0) {
                    fval_125 = 0.16406098f;
                    fval_117 = 0.053280003f;
                }
                hero_steer_heading(0, fval_117, 0.21600002f, fval_125);
            }
            hero_approach_speed(0.0072000003f, 0.008f);
            if (g_hero.motion.flat_speed < 0.014f) {
                g_hero.run_turning = 1U;
                if ((math_fabs(g_hero.motion.yaw_error) > 1.7453294f) && (g_hero.stick_magnitude > 0.8f)) {
                    g_hero.run_quick_turn = 1U;
                }
            }
            fval_66 = ReadPadFloatHistory(0);
            if ((FastDiffRots(fval_66, ReadPadFloatHistory(2)) > 2.617994f) && (math_fabs(g_hero.motion.yaw_error) > 1.2217306f) && (g_hero.stick_magnitude > 0.8f)) {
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
                    fval_158 = 0.11500001f - (math_fabs(g_hero.motion.yaw_error) * 0.025464792f);
                    if (fval_158 < 0.0f) {
                        fval_158 = 0.0f;
                    }
                    if (fval_158 < g_hero.target_speed) {
                        g_hero.target_speed = fval_158;
                    }
                }
            }
            if (g_hero.locked_on != 0) {
                hero_set_push_direction((s32) g_hero.items[6].lock_dir);
            } else {
                hero_set_push_direction((s32) g_hero.motion.move_dir);
            }
            hero_slide_along_wall_pal(1);
            if (g_hero.air_frames != 0) {
                hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.010000001f);
                hero_cancel_velocity_into_wall_pal();
                break;
            }
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0216f);
            break;
        }
        break;
    case 0x90:                                      /* switch 1 */
        if ((g_hero_hazard_flag == 0) && (g_hero.state.current != HERO_STATE_STAND_STILL)) {
            fval_38 = vec_length_xy((s32)g_hero.motion.velocity);
            if (g_hero.air_frames != 0) {
                fval_38 = fval_38 * 0.98800004f;
            } else {
                fval_38 = fval_38 * 0.90400004f;
            }
            func_L00_002EE4D8((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, fval_38);
            pval_55 = ((void*)((char *)&g_hero + 0xF0)) - 0xF0;
            (*(s32*)((s8 *)(pval_55) + 0xF8)) = 0;
            if ((*(s16*)((s8 *)(pval_55) + 0x34E)) != 0) {
                hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)((char *)&g_hero + 0xF0) + 0x30, 0.0088f);
            } else {
                hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.004f);
            }
        }
        break;
    case HERO_STATE_CRANK:                                      /* switch 1 */
        if ((*(u8*)((s8 *)((char *)g_hero.moby) + 0x43)) == 0x44) {
            hero_steer_heading(0, 0.19728f, 0.36f, 0.24434614f);
        } else {
            hero_steer_heading(0, 1.44f, 0.14400001f, 0.48869228f);
        }
        break;
    case 0x60:                                      /* switch 1 */
    case HERO_STATE_CUTSCENE:                                      /* switch 1 */
        vec_clear_128((s32)g_hero.motion.velocity);
        break;
    }
    if (local_int_114 != g_hero.state.step) {
        g_hero.step_frames = 0;
    }
    if (local_int_118 != (pval_21->next_seq)) {
        g_hero.anim_seq_frames = 0;
    }
}
