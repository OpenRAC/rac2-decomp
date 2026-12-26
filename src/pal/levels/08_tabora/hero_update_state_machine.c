#include "include_asm.h"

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
extern PadState g_pad_state;
extern u8 g_pad_pressed_flags[];
extern u8 g_hero_state_flags[];
extern SoundVoices g_sound_state;
extern char g_drive_velocity_view[];
extern char g_progress_statistics[];
extern u8 g_hero_state_machine_word[];
extern u32 g_frame_counter MACRO_ADDR;
extern s32 g_current_map_index MACRO_ADDR;
extern u8 g_status_flag_b[0x40] MACRO_ADDR;
extern u8 g_hero_override_flag MACRO_ADDR;
extern f32 g_hero_l08_speed_params[][4] MACRO_ADDR;
extern s32 g_hero_l08_input_blocked MACRO_ADDR;
extern u8 g_hero_state_table_b[];
extern s32 g_frame_l08_counter MACRO_ADDR;
extern s32 g_ripple_water_id MACRO_ADDR;
extern s32 g_ripple_water_param MACRO_ADDR;
extern u8 g_hero_l08_extra_state[];
extern u8 g_hero_l08_matrix_block[];
extern u8 g_view_l08_space_height[];
extern u8 g_impact_l08_moby_list[];
extern u8 g_hero_l08_state_copy[];
extern Rec2C g_hero_l08_state_table[];
extern u8 g_hero_l08_blend_table[];
extern s32 CollLine(s32, s32, s32, s32, s32);
extern s32 coll_process_hit(f32, s32, s32, s32, s32);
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
extern void cam_set_limits_first(f32, f32);
extern void cam_set_limits_second(f32, f32);
extern void cam_set_limits_third(f32, f32);
extern void cam_set_limits_fourth(f32, f32);
extern void ProbeHeroAirborneWallContact_pal(void);
extern s32 ProbeLedgeGrab_pal(s32, s32, s32);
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
extern void hero_steer_airborne_by_state_pal(void);
extern void hero_l00_select_aim_target(f32, f32, f32);
extern void hero_apply_mode_pose_offsets_pal(void);
extern void UpdateHeroLeanAndSwayParameters(void);
extern void hero_shrink_vector_by_amount(f32);
extern void hero_steer_reference_point_pal(void);
extern f32 hero_get_direction_angle_delta(s32, s32);
extern s32 hero_play_sound(s32, s32);
extern void snd_update_slot_object(s32, s32, s32);
extern void hero_try_surface_push_response(f32, f32, f32);
extern void part_emit_effects_at_nearby_mobys_pal(s32, s32);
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
extern void UpdateHeroAimTarget(f32, f32, f32);
extern s32 hero_get_weapon_animation_id(s32);
extern void ClipHeroVelocityAgainstWall_pal(s32);
extern char g_impact_effect_data[] MACRO_ADDR;
extern void moby_l00_raise_state_to_8();
extern void moby_raise_state_to_eight_copy();

/* Runs the hero's state handler each frame: walking, jumping, gliding and the other player actions (PAL version). */
void hero_l08_update_state_machine_pal(void) {
    f32 speed62;
    s32 lim67;
    s32 *cnt32;
    Hero *hp32;
    f32 vec_0[4] __attribute__((aligned(16)));
    f32 vec_10[4] __attribute__((aligned(16)));
    f32 vec_20[4] __attribute__((aligned(16)));
    f32 vec_30[4] __attribute__((aligned(16)));
    f32 vec_40[4] __attribute__((aligned(16)));
    f32 vec_50[4] __attribute__((aligned(16)));
    f32 vec_60[4] __attribute__((aligned(16)));
    f32 vec_70[4] __attribute__((aligned(16)));
    f32 mat_80[16] __attribute__((aligned(16)));
    f32 vec_c0[4] __attribute__((aligned(16)));
    f32 vec_d0[4] __attribute__((aligned(16)));
    f32 stick_turn;
    f32 k03;
    s32 anim2F;
    s32 blend2F;
    f32 k005;
    void *pA60;
    void* ref_1;
    void* ref_2;
    f32 fval_1;
    void* ref_3;
    s32 ival_1;
    void* ref_4;
    s32 ival_2;
    s32 ival_3;
    void* ref_5;
    s32 ival_4;
    void* ref_6;
    s32 lim;
    s32 lim2;
    s32 lim3;
    s32 sel1F;
    f32 k02;
    s32 cntA40;

    f32 fval_2;
    f32 fval_3;
    f32 fval_4;
    f32 fval_5;
    f32 fval_6;
    f32 fval_7;
    f32 fval_8;
    s32 ival_5;
    f32 fval_9;
    s32 ival_6;
    f32 fval_10;
    f32 fval_11;
    f32 fval_12;
    s32 ival_7;
    s32 ival_8;
    s32 ival_9;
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
    f32 fval_159;
    f32 fval_160;
    f32 fval_161;
    f32 fval_162;
    f32 fval_163;
    f32 fval_164;
    f32 fval_165;
    f32 fval_166;
    f32 fval_167;
    f32 fval_168;
    f32 fval_169;
    s16 ival_10;
    s32 ival_11;
    s16 ival_12;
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
    s32 ival_81;
    s32 ival_82;
    s32 ival_83;
    s32 ival_84;
    s32 ival_85;
    s32* ref_7;
    s32* ref_8;
    u16 ival_86;
    u16 ival_87;
    u16 ival_88;
    u32 ival_89;
    u32 ival_90;
    u32 ival_91;
    u32 ival_92;
    u32 ival_93;
    u32 ival_94;
    u32 ival_95;
    u32 ival_96;
    u32 ival_97;
    u32 ival_98;
    u32 ival_99;
    u32 ival_100;
    u8 ival_101;
    u8 ival_102;
    u8 ival_103;
    u8 ival_104;
    void* ref_9;
    void* ref_10;
    void* ref_11;
    void* ref_12;
    void* ref_13;
    VoicePoolRow *ref_14;
    VoicePoolRow *ref_15;
    Moby *ref_16;
    VoicePoolRow *ref_17;
    void* ref_18;
    void* ref_19;
    void* ref_20;
    Moby *ref_21;
    Hero *hero7C;
    f32 turn24;
    f32 ang82;
    f32 min2B;
    Hero *heroA30;
    void* ref_22;
    void* ref_23;
    void* ref_24;
    void* ref_25;
    void* ref_26;
    void* ref_27;
    void* ref_28;
    void* ref_29;
    void* ref_30;
    void* ref_31;
    void* ref_32;
    void* ref_33;
    void* ref_34;
    void* ref_35;
    void* ref_36;
    void* ref_37;
    void* ref_38;
    void* ref_39;
    void* ref_40;
    void* ref_41;
    void* ref_42;
    void* ref_43;
    void* ref_44;
    Moby *ref_45;
    void* ref_46;
    void* ref_47;
    void* ref_48;
    Moby *ref_49;
    Moby *ref_50;
    Moby *ref_51;
    void* ref_52;
    void* ref_53;
    void* ref_54;
    void* ref_55;
    void* ref_56;
    void* ref_57;
    void* ref_58;
    void* ref_59;
    void* ref_60;
    void* ref_61;

    ival_7 = g_hero.state.step;
    ref_21 = g_hero.moby;
    ival_8 = (s32) (ref_21->next_seq);
    switch (g_hero.state.current) {                              /* switch 1 */
    case HERO_STATE_IDLE:
    case HERO_STATE_LOOK:
    case HERO_STATE_STOP:
    case HERO_STATE_CROUCH:
    case HERO_STATE_VISIBOMB:
    case HERO_STATE_LOOK_WITH_WEAPON:
    case HERO_STATE_STAND_STILL_30:
    case HERO_STATE_DYING:
    case HERO_STATE_MAGNET_ATTACK:
    case HERO_STATE_STAND_STILL:
    case HERO_STATE_ELECTRIC_DEATH:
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
        ival_90 = g_hero.state.current;
        if ((ival_90 == HERO_STATE_LOOK) || (ival_90 == HERO_STATE_LOOK_WITH_WEAPON)) {
            if (g_hero.hide_hero != 0) {
                (*(VecQuad*)vec_0) = 0;
                vec_0[0] = 1.0f;
                matrix_mul_vec3((s32) g_hero.motion.move_dir, (s32)((VecQuad*)vec_0), (s32)&g_hero_l08_matrix_block[0x218]);
                g_hero.motion.move_yaw = ((HeroView *)g_hero_l08_matrix_block)->f[0];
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
            if ((g_hero.stick_magnitude > 0.2f) || (ival_102 = (*(u8*)((s8 *)((char *)g_hero.moby) + 0x43)), (ival_102 == 0xE)) || (ival_102 == 0xF)) {
                if (g_hero.state.current == HERO_STATE_CROUCH) {
                    hero_steer_heading(0, 0.0028800003f, 0.10080001f, 0.13962635f);
                }
                if (math_fabs(g_hero.motion.yaw_rate) > 0.0069813184f) {
                    ival_16 = g_hero.motion.yaw_rate < 0.0f;
                    ival_16 += 0xE;
                    if ((*(u8*)((s8 *)((char *)g_hero.moby) + 0x43)) != ival_16) {
                        set_hero_animation_pal(ival_16, 0, 4.0f);
                    }
                    fval_13 = math_fabs(g_hero.motion.yaw_rate) * 12.564863f;
                    g_hero.anim_speed = fval_13;
                    if (fval_13 < 0.55f) {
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
            ival_99 = g_hero.state.current;
            g_hero.target_speed = 0.0f;
            if (ival_99 == HERO_STATE_STOP) {
                fval_116 = g_hero.motion.move_slope + 1.0f;
                if (fval_116 > 1.0f) {
                    fval_116 = 1.0f;
                }
                ref_16 = g_hero.moby;
                fval_142 = fval_116 * 0.0108f;
                g_hero.stop_decel = fval_142;
                if ((ref_16->seq) == (ref_16->next_seq)) {
                    fval_137 = g_hero.motion.flat_speed / fval_142;
                    if ((fval_137 > 4.0f) && ((f32) (ref_16->next_frame) < 5.5f)) {
                        AdjustHeroAnimationSpeedForTargetFrame(13.0f, fval_137, 0.5f, -1.0f);
                        if (g_hero.anim_speed > 1.1f) {
                            g_hero.anim_speed = 1.1f;
                        }
                    } else if ((f32) (*(u8*)((s8 *)((char *)g_hero.moby) + 0x41)) > 6.5f) {
                        g_hero.anim_speed = 1.0f;
                    }
                }
            } else if (ival_99 == HERO_STATE_CROUCH) {
                fval_142 = 0.0108f;
                if (g_hero.on_ice_ground != 0) {
                    fval_142 = 0.00068000006f;
                }
            } else {
                fval_142 = 0.007080001f;
            }
            hero_approach_speed(0.0f, fval_142);
            vec_clear_128((s32)g_hero.motion.velocity);
            hero_shrink_vector_by_amount(fval_142);
            if ((g_hero.on_magnet_ground != 0) && (g_status_flag_b[3] != 0)) {
                ival_62 = (s32)g_hero.motion.velocity;
                if (g_hero.ground_distance > 0.2f) {
                    hero_apply_mode_transform(ival_62, ival_62 + 0x30, 0.0088f);
                } else {
                    hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0216f);
                    if (g_hero.ground_moby != 0) {
                        qcopy(g_hero.motion.pos, g_hero.ground_point);
                        g_hero.ground_distance = 0.0f;
                        g_hero.air_frames = 0;
                    }
                }
            } else {
                ClipHeroVelocityAgainstWall_pal(0);
                if (g_hero.air_frames == 0) {
                    hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0216f);
                } else {
                    hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.010000001f);
                    hero_cancel_velocity_into_wall_pal();
                }
            }
        break;
    case HERO_STATE_FREEZE_IN_WATER:
        hero7C = &g_hero;
        if (*(s32 *)((char *)(u8 *)hero7C + 0x7A4) == 0) {
            ival_33 = CreateMoby(0x52A);
            *(s32 *)((char *)(u8 *)hero7C + 0x7A4) = ival_33;
            if (*(s32 *)((char *)(u8 *)hero7C + 0x7A4) != 0) {
            qcopy((u8 *)ival_33 + 0x10, hero7C->motion.pos);
            qcopy((u8 *)ival_33 + 0xF0, hero7C->motion.rot);
            (*(s16*)((s8 *)(ival_33) + 0x32)) = 0x40;
            (*(s8*)((s8 *)(*(s32 *)((char *)(u8 *)hero7C + 0x7A4)) + 0x31)) = 1;
            (*(s8*)((s8 *)(*(s32 *)((char *)(u8 *)hero7C + 0x7A4)) + 0x30)) = 0;
            (*(u8*)((s8 *)(*(s32 *)((char *)(u8 *)hero7C + 0x7A4)) + 0x23)) = 0U;
            ival_53 = *(s32 *)((char *)(u8 *)hero7C + 0x7A4);
            (*(u16*)((s8 *)(ival_53) + 0x34)) = (u16) ((*(u16*)((s8 *)(ival_53) + 0x34)) | 0x800);
            func_002A0F48(*(s32 *)((char *)(u8 *)hero7C + 0x7A4));
            PlayMobySound(0, 0, *(s32 *)((char *)(u8 *)hero7C + 0x7A4));
            }
        }
        if (*(s32 *)((char *)(u8 *)hero7C + 0x7A4) != 0) {
        (*(u8*)((s8 *)(*(s32 *)((char *)(u8 *)hero7C + 0x7A4)) + 0x23)) += FloatToInt(6.0f);
        ival_55 = *(s32 *)((char *)(u8 *)hero7C + 0x7A4);
        if ((u8) (*(u8*)((s8 *)(ival_55) + 0x23)) >= 0x81U) {
            (*(u8*)((s8 *)(ival_55) + 0x23)) = 0x80U;
        }
        ival_17 = *(s32 *)((char *)(u8 *)hero7C + 0x7A4);
        ref_18 = hero7C->moby;
        qcopy((u8 *)ival_17 + 0x10, (u8 *)ref_18 + 0x10);
        qcopy((u8 *)ival_17 + 0xF0, (u8 *)ref_18 + 0xF0);
        func_002A0F48(ival_17);
        }
        g_hero.motion.velocity[2] = 0.0f;
        func_L00_002EE4D8((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, vec_length_xy((s32)g_hero.motion.velocity) * 0.90400004f);
        hero_update_height_offset_pal();
        break;
    case HERO_STATE_SWIM:
    case HERO_STATE_SWIM_IDLE:
    case HERO_STATE_HYDRO_PACK_DASH:
        if (g_hero.state.current == HERO_STATE_HYDRO_PACK_DASH) {
            if (g_hero.state_timer >= 0x3b) {
                (*(u16*)&g_hero_state_machine_word) = 0xFFFF;
            }
            snd_update_slot_object(5, (s32) g_hero.moby, 0xF);
            actuator_play_pattern(0x16);
        } else {
            ival_26 = g_hero.sound_slots[5];
            if (ival_26 != -1) {
                ref_17 = VOICE_ROW(ival_26);
                if (((s32)ref_17->voice.moby) == g_hero.moby) {
                    if ((ref_17->voice.state) != VOICE_FREE) {
                        snd_stop_voice(ival_26);
                    }
                }
            }
            g_hero.sound_slots[5] = -1;
        }
        if (g_hero.splash_effect_timer != 0) {
            FastDecTimer((s32) &g_hero.splash_effect_timer);
            ival_18 = (s32) ((u16) g_hero.splash_effect_timer << 0x10) >> 0x12;
            EmitHeroRandomizedMotionEffects_pal((ival_18 >= 9) ? 8 : ival_18, 0, 0);
        }
        if ((g_hero.state.current == HERO_STATE_SWIM) && (g_hero.anim_changing == 0)) {
            fval_59 = g_hero.anim_frame;
            if (fval_59 > 0.0f) {
                if (fval_59 < 10.0f) {
                    EmitHeroRandomizedMotionEffects_pal(4, 1, 0);
                }
            }
        }
        if (g_hero.state.current == HERO_STATE_SWIM_IDLE) {
            if (g_hero.state.prev == HERO_STATE_HYDRO_PACK_DASH) {
                ival_56 = g_hero.state_timer;
                if (ival_56 < 0xc) {
                    EmitHeroRandomizedMotionEffects_pal(((s32) (0x11 - ival_56) / 3) + 1, 1, 0);
                }
            }
        }
        ival_57 = g_hero.state.step;
        if (ival_57 == 1) {
            if (g_hero.state_timer == ival_57) {
                part_emit_hero_dust_and_debris_pal(3, 0x10, 0);
                if (g_ripple_water_id != 0) {
                    RippleDisturb(g_ripple_water_id, g_ripple_water_param, 0, g_hero.motion.pos[0], g_hero.motion.pos[1], 0.4f, -0.3f);
                }
                g_hero.splash_effect_timer = 0x3a;
            }
            ival_40 = g_hero.swim_enter_frames + 1;
            g_hero.swim_enter_frames = ival_40;
            if (ival_40 >= 0x22) {
                g_hero.state.step = 0;
            }
        }
        stick_turn = 0.013962637f;
        stick_turn += (g_pad_state.analog[11] > g_pad_state.analog[10] ? g_pad_state.analog[11] : g_pad_state.analog[10]) * 0.010471976f;
        fval_129 = 0.0f;
        
        if ((((((PadDwords *)&g_pad_state)->held_pressed.l & (PAD_CROSS | PAD_SQUARE)) == 0x80)) || (g_hero.state.step == 1)) {
            fval_131 = g_pad_state.analog[11] * 1.5f;
            if (fval_131 > 1.0f) {
                fval_131 = 1.0f;
            }
            if (fval_131 < 0.2f) {
                fval_131 = 0.2f;
            }
            if (g_pad_state.model != 0x79) {
                ival_14 = g_hero.swim_square_hold_frames + 1;
                g_hero.swim_cross_hold_frames = 0U;
                fval_131 = ((f32) (s16) ival_14 * 0.029411765f) + 0.5f;
                g_hero.swim_square_hold_frames = (u16) ival_14;
                if (fval_131 > 1.0f) {
                    fval_131 = 1.0f;
                }
            }
            if ((g_hero.state.step == 1) && (fval_131 < 0.35f)) {
                fval_131 = 0.35f;
            }
            fval_129 = fval_131 * 1.361357f;
        } else if ((s32) ((PadDwords *)&g_pad_state)->held_pressed.l & PAD_CROSS) {
            fval_130 = g_pad_state.analog[10] * 1.5f;
            if (fval_130 > 1.0f) {
                fval_130 = 1.0f;
            }
            if (fval_130 < 0.2f) {
                fval_130 = 0.2f;
            }
            if (g_pad_state.model != 0x79) {
                cntA40 = g_hero.swim_cross_hold_frames + 1;
                g_hero.swim_square_hold_frames = 0U;
                g_hero.swim_cross_hold_frames = cntA40;
                fval_130 = ((f32) (s16) cntA40 * 0.029411765f) + 0.5f;
                if (fval_130 > 1.0f) {
                    fval_130 = 1.0f;
                }
            }
            if ((f32) g_hero.underwater_air < 1500.0f) {
                fval_130 = 1.0f;
            }
            fval_129 = fval_130 * -1.361357f;
        } else {
            g_hero.swim_cross_hold_frames = 0U;
            g_hero.swim_square_hold_frames = 0U;
        }
        if ((s32) ((PadDwords *)&g_pad_state)->held_pressed.l & PAD_CROSS) {
            g_hero.jump_button_frames = (u16) (g_hero.jump_button_frames + 1);
            if (g_pad_state.analog[10] > 0.75f) {
                ival_13 = g_hero.swim_hard_press_frames + 1;
                g_hero.swim_hard_press_frames = ival_13;
                if ((s16) ival_13 >= 0x4c) {
                    ival_87 = ((HeroView *)g_progress_statistics)->uh[0x84/2];
                    if (ival_87 <= 0xFFFEU) {
                        ((HeroView *)g_progress_statistics)->uh[0x84/2] = (u16) (ival_87 + 1);
                    }
                }
                ival_41 = (*(s32*)&g_frame_counter);
                if ((u32) ((HeroView *)g_progress_statistics)->u[0x88/4] < (u32) (((s32)ival_41 * 5 + 2) / 6)) {
                    ((HeroView *)g_progress_statistics)->u[0x88/4] = (u32) (((s32)ival_41 * 5 + 2) / 6);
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
            hp32 = &g_hero;
            if ((g_frame_l08_counter - *(s32 *)((char *)(u8 *)hp32 + 0xA54)) < 0x3a) {
                (hp32->swim_cross_tap_count)++;
            }
            *(s32 *)((char *)(u8 *)hp32 + 0xA54) = g_frame_l08_counter;
        }
        if ((s16) g_hero.jump_button_frames >= 0x3b) {
            g_hero.swim_cross_tap_count = 0;
        }
        if ((s32) ((PadDwords *)&g_pad_state)->held_pressed.l & PAD_SQUARE) {
            g_hero.swim_cross_tap_count = 0;
        }
        if (g_hero.state.current == HERO_STATE_SWIM_IDLE) {
            fval_129 = 0.0f;
        }
        fval_67 = g_hero.motion.rot[1];
        math_approach_with_velocity((s32) &g_hero.motion.rot[1], fval_129, (s32) ((char *)&g_hero + 0xA28), 0.0216f, 0.28800002f, stick_turn, 0);
        fval_89 = fast_subtract_rotations(g_hero.motion.rot[1], fval_67);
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
        fval_165 = g_hero.stick_magnitude;
        if (((s32) ((PadDwords *)&g_pad_state)->held_pressed.l & (PAD_CROSS | PAD_SQUARE)) || (g_hero.state.step == 1)) {
            if (fval_165 < 1.0f) {
                fval_165 = 1.0f;
            }
        }
        if (g_hero.stick_magnitude > 0.15f) {
            fval_108 = 0.35f;
            if (g_hero.state.current == HERO_STATE_HYDRO_PACK_DASH) {
                fval_108 = 0.4f;
            }
            if (fval_165 < fval_108) {
                fval_165 = fval_108;
            }
        }
        if ((g_hero.state.current != HERO_STATE_HYDRO_PACK_DASH) || !((s32) ((PadDwords *)&g_pad_state)->held_pressed.l & (PAD_R2 | PAD_R1))) {
            g_hero.target_speed = (f32) (g_hero.target_speed * fval_165);
        }
        if (fast_dec_word_timer((s32)&g_hero.puff_timer) != 0) {
            heroA30 = &g_hero;
            moby_transform_joint_to_world((s32) g_hero.moby, 4, (s32)((VecQuad*)vec_0));
            (*(VecQuad*)vec_20) = 0;
            vec_20[0] = 0.4f;
            matrix_mul_vec3((s32) ((VecQuad*)vec_20), (s32) ((VecQuad*)vec_20), (s32) g_hero.moby->rot_rows);
            FastVecAdd((s32)((VecQuad*)vec_0), (s32)((VecQuad*)vec_0), (s32) ((VecQuad*)vec_20));
            qcopy(vec_10, g_hero.motion.displacement);
            vec_scale_to_length((s32) ((VecQuad*)vec_20), (s32) ((VecQuad*)vec_20), 0.030000001f);
            FastVecAdd((s32) ((VecQuad*)vec_10), (s32) ((VecQuad*)vec_10), (s32) ((VecQuad*)vec_20));
            vec_10[2] += 0.040000003f;
            part_spawn_bubble_pal((s32)((VecQuad*)vec_0), (s32) ((VecQuad*)vec_10), 25200.0f, -1.0f);
            if ((f32) math_random_int_below(0x64) < 40.0f) {
                ival_63 = 3;
                ival_67 = 0x9;
            } else {
                ival_63 = 0x21;
                ival_67 = 0x4b;
            }
            heroA30->puff_timer = math_random_int_range(ival_63, ival_67);
        }
        if (g_hero.state.current == HERO_STATE_HYDRO_PACK_DASH) {
            if (FastDecTimer((s32) &g_hero.pack_particle_timer) != 0) {
                ref_42 = g_hero.items[3].moby;
                if (ref_42 != 0) {
                    if ((*(s16*)((s8 *)(ref_42) + 0xAA)) == 0x261) {
                        for (ival_71 = 0; ival_71 < 4; ival_71++) {
                            moby_transform_joint_to_world((s32) ref_42, ival_71 % 2, (s32)((VecQuad*)vec_0));
                            (*(VecQuad*)vec_20) = 0;
                            vec_20[0] = -0.15f;
                            matrix_mul_vec3((s32) ((VecQuad*)vec_20), (s32) ((VecQuad*)vec_20), (s32) g_hero.moby->rot_rows);
                            FastVecAdd((s32)((VecQuad*)vec_0), (s32)((VecQuad*)vec_0), (s32) ((VecQuad*)vec_20));
                            vec_0[0] += math_random_float_range(0.0f, 0.03f);
                            vec_0[1] += math_random_float_range(0.0f, 0.03f);
                            vec_0[2] += math_random_float_range(0.0f, 0.03f);
                            qcopy(vec_10, g_hero.motion.displacement);
                            vec_add_offset((s32) ((VecQuad*)vec_10), (s32) ((VecQuad*)vec_10), -0.015000001f, g_hero.motion.rot[2], g_hero.motion.rot[1]);
                            g_hero.pack_particle_timer = FloatToInt((0.14000002f - g_hero.ground_speed) * 28.571424f);
                            part_spawn_bubble_pal((s32)((VecQuad*)vec_0), (s32) ((VecQuad*)vec_10), math_random_float_range(6300.0f, 9450.0f), -1.0f);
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
        fval_86 = FastAddRotations(-g_hero.motion.rot[1], 0.0f);
        ival_91 = g_hero.state.current;
        if (ival_91 == HERO_STATE_HYDRO_PACK_DASH) {
            vec_build_spherical_offset((s32) g_hero.motion.velocity, g_hero.ground_speed, g_hero.motion.rot[2], fval_86);
        } else if (ival_91 == HERO_STATE_SWIM) {
            fval_132 = g_hero.ground_speed * math_blend_table_entries_by_clock((s32)g_hero_l08_blend_table, 0x1E) * 5.0f;
            if ((g_hero.state.prev == HERO_STATE_HYDRO_PACK_DASH) && (g_hero.state_timer < 0xc) && (fval_132 < 0.09f)) {
                fval_132 = 0.09f;
            }
            vec_build_spherical_offset((s32)g_hero.motion.velocity, fval_132, g_hero.motion.rot[2], fval_86);
        } else if (ival_91 == HERO_STATE_SWIM_IDLE) {
            fval_2 = FastVecLength((s32) g_hero.motion.momentum);
            if (g_hero.state.prev == HERO_STATE_HYDRO_PACK_DASH) {
                ApproachValue((s32) &fval_2, 0.0f, 0.0032000002f);
            } else {
                ApproachValue((s32) &fval_2, 0.0f, 0.0016000001f);
            }
            vec_scale_to_length((s32)g_hero.motion.momentum, (s32)g_hero.motion.momentum, fval_2);
            qcopy(g_hero.motion.velocity, g_hero.motion.momentum);
        }
        ClipHeroVelocityAgainstWall_pal(0);
        fval_87 = g_hero.swim_yaw_rate * FastCos(fval_86) * -7.0f;
        math_approach_with_velocity((s32) g_hero.motion.rot, fval_87, (s32) ((char *)&g_hero + 0xA24), 0.007f, 0.17f, 0.024434613f, 0);
        cam_set_limits_second(0.009f, 0.22f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        fval_93 = fval_89 * 47.0f;
        ((HeroView *)g_hero_l08_state_copy)->f[0x114/4] = fval_93;
        ((HeroView *)g_hero_l08_state_copy)->f[0x118/4] = (f32) (fval_87 * 1.5f);
        ((HeroView *)g_hero_l08_state_copy)->f[0x110/4] = (f32) (fval_87 * 1.4f);
        if (fval_93 > 0.8726647f) {
            ((HeroView *)g_hero_l08_state_copy)->f[0x114/4] = 0.8726647f;
        } else if (fval_93 < -0.8726647f) {
            ((HeroView *)g_hero_l08_state_copy)->f[0x114/4] = -0.8726647f;
        }
        fval_60 = fval_89 * 40.0f;
        fval_34 = fval_87 * 1.1f;
        ((HeroView *)g_hero_l08_state_copy)->f[0x364/4] = 0.03f;
        ((HeroView *)g_hero_l08_state_copy)->f[0x368/4] = 0.22f;
        ((HeroView *)g_hero_l08_state_copy)->f[0x324/4] = fval_60;
        ((HeroView *)g_hero_l08_state_copy)->f[0x328/4] = fval_34;
        ((HeroView *)g_hero_l08_state_copy)->f[0x414/4] = 0.03f;
        ((HeroView *)g_hero_l08_state_copy)->f[0x418/4] = 0.22f;
        ((HeroView *)g_hero_l08_state_copy)->f[0x3D4/4] = fval_60;
        ((HeroView *)g_hero_l08_state_copy)->f[0x3D8/4] = fval_34;
        break;
    case HERO_STATE_SWIM_HURT:
        ival_19 = 0xA - ((s32) g_hero.state_timer / 3);
        ref_29 = g_hero.motion.velocity;
        EmitHeroRandomizedMotionEffects_pal((ival_19 >= 9) ? 8 : ival_19, 0, 0);
        g_hero.motion.velocity[2] = 0.0f;
        func_L00_002EE4D8((s32) ref_29, (s32) ref_29, vec_length_xy((s32) ref_29) * 0.90400004f);
        ClipHeroVelocityAgainstWall_pal(0);
        break;
    case HERO_STATE_WATER_SURFACE_HURT:
        part_spawn_jittered_after_delay(0xF, 0x1E);
        g_hero.motion.velocity[2] = 0.0f;
        func_L00_002EE4D8((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, vec_length_xy((s32)g_hero.motion.velocity) * 0.90400004f);
        ClipHeroVelocityAgainstWall_pal(0);
        hero_update_height_offset_pal();
        break;
    case HERO_STATE_DROWN:
    case HERO_STATE_DYING_UNDERWATER:
        fval_3 = FastVecLength((s32)g_hero.motion.momentum);
        ApproachValue((s32) &fval_3, 0.0f, 0.0016000001f);
        vec_scale_to_length((s32)g_hero.motion.momentum, (s32)g_hero.motion.momentum, fval_3);
        qcopy(g_hero.motion.velocity, g_hero.motion.momentum);
        if (fast_dec_word_timer((s32) (((void*)((char *)&g_hero + 0x160)) + 0x8D0)) == 2) {
            ref_37 = ((void*)((char *)&g_hero + 0x160)) - 0x160;
            moby_transform_joint_to_world((*(s32*)((s8 *)(ref_37) + 0x2290)), 4, (s32)((VecQuad*)vec_0));
            (*(VecQuad*)vec_20) = 0;
            vec_20[0] = 0.4f;
            matrix_mul_vec3((s32) ((VecQuad*)vec_20), (s32) ((VecQuad*)vec_20), (*(s32*)((s8 *)(ref_37) + 0x2290)) + 0xC0);
            FastVecAdd((s32)((VecQuad*)vec_0), (s32)((VecQuad*)vec_0), (s32) ((VecQuad*)vec_20));
            qcopy(vec_10, g_hero.motion.displacement);
            vec_scale_to_length((s32) ((VecQuad*)vec_20), (s32) ((VecQuad*)vec_20), 0.030000001f);
            FastVecAdd((s32) ((VecQuad*)vec_10), (s32) ((VecQuad*)vec_10), (s32) ((VecQuad*)vec_20));
            vec_10[2] += 0.040000003f;
            part_spawn_bubble_pal((s32)((VecQuad*)vec_0), (s32) ((VecQuad*)vec_10), 25200.0f, -1.0f);
            ival_42 = (*(s32*)((s8 *)(ref_37) + 0x1B8));
            if (ival_42 < 0x21) {
                lim67 = 5;
                ival_76 = math_random_int_range(2, 4) + ((s32) (*(s32*)((s8 *)(ref_37) + 0x1B8)) / lim67);
                goto block_224;
            }
            if (ival_42 >= 0x3b) {
                ival_76 = math_random_int_range(0x8, 0x11);
block_224:
                (*(s32*)((s8 *)(ref_37) + 0xA30)) = ival_76;
            }
        }
        if (g_hero.water_spring_vel > 0.0f) {
            g_hero.water_spring_vel = 0.0f;
        }
        ApproachValue((s32) &g_hero.water_spring_vel, -0.030000001f, 0.0006f);
        g_hero.motion.velocity[2] = (f32) g_hero.water_spring_vel;
        break;
    case HERO_STATE_WATER_SURFACE_MOVE:
    case HERO_STATE_WATER_SURFACE_ENTRY:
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
            ival_20 = g_hero.splash_effect_timer >> 3;
            EmitHeroRandomizedMotionEffects_pal((ival_20 >= 7) ? 6 : ival_20, 0, 0);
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
            fval_78 = g_hero.ground_speed * math_blend_table_entries_by_clock((s32)g_hero_l08_blend_table, 0x1E) * 5.5f;
            g_hero.motion.velocity[0] = (f32) (FastCos(g_hero.motion.rot[2]) * fval_78);
            fval_36 = FastSin(g_hero.motion.rot[2]) * fval_78;
            g_hero.motion.velocity[2] = 0.0f;
            g_hero.motion.velocity[1] = fval_36;
        } else {
            g_hero.ground_speed = 0.0f;
            vec_clear_128((s32)g_hero.motion.velocity);
        }
        if ((g_hero.state.current == HERO_STATE_WATER_SURFACE_MOVE) && (g_hero.anim_changing == 0)) {
            fval_61 = g_hero.anim_frame;
            if ((fval_61 > 0.0f) && (fval_61 < 10.0f)) {
                EmitHeroRandomizedMotionEffects_pal(4, 1, 0);
            }
        }
        hero_shrink_vector_by_amount(0.00168f);
        ClipHeroVelocityAgainstWall_pal(0);
        hero_update_height_offset_pal();
        break;
    case HERO_STATE_BIKE_85:
        ref_19 = g_hero.ship_moby;
        qcopy(g_hero.motion.pos, (u8 *)ref_19 + 0x10);
        qcopy(g_hero.motion.rot, (u8 *)ref_19 + 0xF0);
        break;
    case HERO_STATE_WAIT_FOR_ITEM_RELEASE_THEN_IDLE:
        anim2F = -1;
        blend2F = 0;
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
        if ((anim2F != -1) && ((*(u8*)((s8 *)((char *)g_hero.moby) + 0x42)) != 0x36)) {
            set_hero_animation_pal(anim2F, 0, (f32) blend2F);
        } else {
            ref_50 = g_hero.moby;
            if (((ref_50->anim_flags) & 2) && ((ref_50->seq) == 0x36)) {
                set_hero_animation_pal(hero_get_weapon_animation_id(0), 0, 4.0f);
            }
        }
        break;
    case HERO_STATE_PULL_SHOOT:
    case HERO_STATE_PULL:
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
        ref_61 = g_hero.pull_target;
        if (ref_61 != 0) {
            g_hero.motion.move_yaw = fast_arc_tan((*(f32*)((s8 *)(ref_61) + 0x10)) - (ref_21->position[0]), (*(f32*)((s8 *)(ref_61) + 0x14)) - (ref_21->position[1]));
            hero_steer_heading(0, 0.028800001f, 0.21600002f, 0.12566373f);
        }
        break;
    case HERO_STATE_GRAPPLE_SHOOT:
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
        ref_1 = g_hero.grapple_target;
        if (ref_1 != 0) {
            g_hero.motion.move_yaw = fast_arc_tan((*(f32*)((s8 *)(ref_1) + 0x10)) - (ref_21->position[0]), (*(f32*)((s8 *)(ref_1) + 0x14)) - (ref_21->position[1]));
            hero_steer_heading(0, 0.028800001f, 0.21600002f, 0.12566373f);
        }
        break;
    case HERO_STATE_GRAPPLE_PULL:
        qcopy(vec_0, g_hero.grapple_target->position);
        fval_37 = fast_vec_dist((s32) g_hero.motion.pos, (s32)((VecQuad*)vec_0));
        g_hero.grapple_distance = fval_37;
        g_hero.target_arrival_frames = 5e1f;
        if (g_hero.grapple_pull_speed > 0.0f) {
            g_hero.target_arrival_frames = (f32) (fval_37 / g_hero.motion.full_speed);
        }
        ival_43 = g_hero.state.step;
        if (ival_43 == 0) {
            ApproachValue((s32) &g_hero.grapple_pull_speed, 0.54f, 0.032f);
            ref_46 = g_hero.grapple_target;
            fval_147 = fast_arc_tan((*(f32*)((s8 *)(ref_46) + 0x10)) - (ref_21->position[0]), (*(f32*)((s8 *)(ref_46) + 0x14)) - (ref_21->position[1]));
            if (g_hero.platform_moby != 0) {
                if (FastDiffRots(g_hero.motion.rot[2], fval_147) > 1.5707964f) {
                    fval_147 = FastAddRotations(fval_147, 3.1415927f);
                }
            }
            g_hero.motion.move_yaw = fval_147;
            hero_steer_heading(0, 0.0432f, 0.21600002f, 0.14660768f);
        } else if (ival_43 == 1) {
            ApproachValue((s32) &g_hero.grapple_pull_speed, 0.0f, 0.016800001f);
        }
        if ((math_solve_quadratic((s32) &fval_4, (s32) &fval_5, -0.008400001f, g_hero.grapple_pull_speed, 1.9f - g_hero.grapple_distance) > 0) && (fval_4 > 0.0f)) {
            g_hero.target_arrival_frames = fval_4;
            g_hero.state.step = 1;
        }
        g_hero.unk_226 = 3;
        if (g_hero.target_arrival_frames < 17.0f) {
            g_hero.grapple_pull_ending = 1;
        }
        if (g_hero.grapple_pull_ending != 0) {
            StepAngleTowardTarget((s32) &g_hero.motion.rot[1], 0, 0.0f, 0.0767945f);
        } else {
            turn24 = FastAddRotations(-fast_arc_tan(vec_distance_xy((s32) g_hero.motion.pos, (s32)((VecQuad*)vec_0)), vec_0[2] - g_hero.motion.pos[2]), 1.5707965f);
            StepAngleTowardTarget((s32) &g_hero.motion.rot[1], 0, turn24, 0.12915438f);
        }
        vec_20[0] = FastCos(FastAddRotations(g_hero.motion.rot[2], -1.5707965f)) * -0.57f;
        fval_38 = FastSin(FastAddRotations(g_hero.motion.rot[2], -1.5707965f)) * -0.57f;
        vec_20[2] = 0;
        vec_20[1] = fval_38;
        FastVecAdd((s32) ((VecQuad*)vec_20), (s32) ((VecQuad*)vec_20), (s32) g_hero.motion.pos);
        FastVecSub((s32) ((VecQuad*)vec_10), (s32) g_hero.grapple_target->position, (s32) ((VecQuad*)vec_20));
        vec_scale_to_length((s32) g_hero.motion.velocity, (s32) ((VecQuad*)vec_10), g_hero.grapple_pull_speed);
        fval_39 = g_hero.target_arrival_frames;
        if (fval_39 < 25.0f) {
            g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - ((25.0f - fval_39) * 0.011600001f));
        }
        break;
    case HERO_STATE_GRAPPLE_HANG:
        ApproachValue((s32)&g_hero.tether_radius, g_hero.grapple_target_radius, 0.20000002f);
        qcopy(g_hero.motion.velocity, g_hero.motion.displacement);
        FastVecScale((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.9f);
        g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - 0.006f);
        qcopy(vec_0, g_hero.grapple_target->position);
        g_hero.grapple_distance = fast_vec_dist((s32)g_hero.motion.pos, (s32)((VecQuad*)vec_0));
        FastVecAdd((s32) ((VecQuad*)vec_10), (s32)g_hero.motion.pos, (s32)g_hero.motion.velocity);
        FastVecSub((s32) ((VecQuad*)vec_30), (s32) ((VecQuad*)vec_10), (s32)((VecQuad*)vec_0));
        vec_scale_to_length((s32) ((VecQuad*)vec_30), (s32) ((VecQuad*)vec_30), g_hero.tether_radius);
        FastVecAdd((s32) ((VecQuad*)vec_20), (s32)((VecQuad*)vec_0), (s32) ((VecQuad*)vec_30));
        FastVecSub((s32)g_hero.motion.velocity, (s32) ((VecQuad*)vec_20), (s32)g_hero.motion.pos);
        break;
    case HERO_STATE_GRAPPLE_SWING:
        if ((g_hero.anim_flags & 2) && ((ref_21->next_seq) == 0x34)) {
            set_hero_animation_pal(0x35, 0xA, 1e1f);
            g_hero.anim_speed = 0.3f;
        }
        ref_51 = g_hero.swing_target_moby;
        fval_92 = g_hero.motion.velocity[2];
        if (ref_51 != 0) {
            ref_47 = (ref_51->pvars);
            if ((ref_47 != 0) && ((*(s32*)((s8 *)(ref_47) + 0x34)) != 0)) {
                fval_148 = (ref_51->rot[2]);
                if (FastDiffRots(fval_148, g_hero.motion.rot[2]) > 90.0f) {
                    fval_148 = FastAddRotations(fval_148, 3.1415927f);
                }
                math_approach_with_velocity((s32) &g_hero.swing_yaw, fval_148, (s32) &g_hero.swing_yaw_vel, 0.028800001f, 0.43200004f, 0.0f, 0);
            }
        }
        g_hero.motion.move_yaw = (f32) g_hero.swing_yaw;
        hero_steer_heading(0, 0.028800001f, 0.43200004f, 0.094247796f);
        FastVecSub((s32)((VecQuad*)vec_0), (s32) g_hero.swing_target_moby->position, (s32) g_hero.motion.pos);
        vec_scale_to_length((s32)((VecQuad*)vec_0), (s32)((VecQuad*)vec_0), 1.0f);
        if (vec_0[2] < 0.23f) {
            vec_0[2] = 0.23f;
        }
        vec_clear_128((s32) ((VecQuad*)vec_20));
        vec_20[2] = g_hero.motion.rot[2];
        euler_to_matrix((s32) ((VecQuad*)vec_40), (s32) ((VecQuad*)vec_20));
        matrix_from_basis_rows((s32) ((VecQuad*)mat_80), (s32) ((VecQuad*)vec_40));
        transform_vector((s32)((VecQuad*)vec_0), (s32)((VecQuad*)vec_0), (s32) ((VecQuad*)mat_80));
        vec_10[0] = -fast_arc_tan(square_root((vec_0[0] * vec_0[0]) + (vec_0[2] * vec_0[2])), vec_0[1]);
        fval_40 = fast_arc_tan(vec_0[2], vec_0[0]);
        vec_10[1] = fval_40;
        math_approach_with_velocity((s32) &g_hero.motion.rot[1], fval_40, (s32) &g_hero.motion.rot_spring_vel[1], 0.057600003f, 0.28800002f, 0.19198625f, 0);
        math_approach_with_velocity((s32) g_hero.motion.rot, vec_10[0], (s32) g_hero.motion.rot_spring_vel, 0.057600003f, 0.28800002f, 0.19198625f, 0);
        ival_74 = g_hero.motion.pos[2] < (*(f32*)((s8 *)((char *)g_hero.swing_target_moby) + 0x18));
        if (g_hero.swing_hooked != 0) {
            if ((ival_74 != 0) && (g_hero.state_timer >= 0x22) && (g_hero.stick_magnitude > 0.25f)) {
                hero_resolve_stick_direction(1.0f, 0);
                fval_149 = g_hero.stick_magnitude * 0.0042000003f;
                if (fval_149 > 0.10000001f) {
                    fval_149 = 0.10000001f;
                }
                vec_30[0] = FastCos(g_hero.motion.move_yaw) * fval_149;
                fval_41 = FastSin(g_hero.motion.move_yaw) * fval_149;
                ref_9 = g_hero.motion.velocity;
                (*(s32*)&vec_30[2]) = 0;
                vec_30[1] = fval_41;
                FastVecAdd((s32) ref_9, (s32) ref_9, (s32) ((VecQuad*)vec_30));
            }
            if (g_hero.swing_hooked != 0) {
                ref_38 = &g_hero.motion;
                if ((vec_distance_xy((s32) ref_38, (s32) g_hero.swing_target_moby->position) < (g_hero.swing_rest_length * 1.57f)) || (g_hero.ground_distance > 1.5f)) {
                    ref_30 = g_hero.motion.velocity;
                    hero_apply_mode_transform((s32) ref_30, (s32) g_hero.motion.displacement, 0.016f);
                    if ((g_hero.swing_entry_push != 0) && (cam_get_view_space_height((s32) ref_30) > 0.0f)) {
                        FastVecSub((s32) ((VecQuad*)vec_30), (s32) ref_38, (s32) g_hero.swing_target_moby->position);
                        hero_apply_mode_transform((s32) ref_30, (s32) ref_30, 0.0228f);
                    }
                }
                fval_79 = FastVecLength((s32)g_hero.motion.velocity) * 0.0003f;
                FastVecScale((s32) ((VecQuad*)vec_30), (s32)g_hero.motion.velocity, -1.0f);
                vec_scale_to_length((s32) ((VecQuad*)vec_30), (s32) ((VecQuad*)vec_30), fval_79);
                FastVecAdd((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, (s32) ((VecQuad*)vec_30));
            }
        }
        ref_48 = g_hero.swing_target_moby;
        if (ref_48 != 0) {
            ref_22 = (*(void**)((s8 *)(ref_48) + 0x68));
            ref_31 = g_hero.motion.velocity;
            if (ref_22 != 0) {
                fval_42 = FastVecLength((s32) ref_31);
                fval_43 = (*(f32*)((s8 *)(ref_22) + 0xC));
                fval_6 = fval_42;
                if (fval_43 < fval_42) {
                    ApproachValue((s32) &fval_6, fval_43, 0.006f);
                    vec_scale_to_length((s32) ref_31, (s32) ref_31, fval_6);
                }
            }
        }
        fval_14 = FastAddRotations(g_hero.motion.rot[2], -1.5707965f);
        ref_44 = &g_hero.motion;
        ref_43 = g_hero.motion.velocity;
        vec_d0[0] = FastCos(fval_14) * 0.15f;
        fval_15 = FastSin(fval_14) * 0.15f;
        (*(s32*)&vec_d0[2]) = 0;
        vec_d0[1] = fval_15;
        FastVecAdd((s32) vec_d0, (s32) vec_d0, (s32) ref_44);
        FastVecAdd((s32) ((VecQuad*)vec_30), (s32) vec_d0, (s32) ref_43);
        FastVecSub((s32) ((VecQuad*)vec_c0), (s32) ((VecQuad*)vec_30), (s32) g_hero.swing_target_moby->position);
        vec_scale_to_length((s32) ((VecQuad*)vec_c0), (s32) ((VecQuad*)vec_c0), g_hero.swing_length);
        FastVecAdd((s32) ((VecQuad*)vec_30), (s32) g_hero.swing_target_moby->position, (s32) ((VecQuad*)vec_c0));
        FastVecSub((s32) ref_43, (s32) ((VecQuad*)vec_30), (s32) vec_d0);
        fval_80 = g_hero.swing_length;
        math_spring_float_to_goal((s32) &g_hero.swing_length, (s32) &g_hero.swing_length_vel, g_hero.swing_rest_length, g_hero.swing_rope_spring_k, g_hero.swing_rope_damping, g_hero.swing_rope_max_speed);
        fval_81 = g_hero.swing_length - fval_80;
        if (g_hero.swing_length < FastVecLength((s32) ((VecQuad*)vec_c0))) {
            vec_scale_to_length((s32) ((VecQuad*)vec_c0), (s32) ((VecQuad*)vec_c0), fval_81);
            FastVecAdd((s32) ref_44, (s32) ref_44, (s32) ((VecQuad*)vec_c0));
        }
        if ((g_hero.swing_entry_push != 0) && (ival_74 != 0)) {
            min2B = 0.28000003f;
            fval_16 = vec_length_xy((s32) ref_43);
            fval_7 = fval_16;
            if (fval_16 < min2B) {
                math_spring_float_to_goal((s32) &fval_7, (s32) &g_hero.swing_push_speed, min2B, 0.06768f, 0.43200004f, 0.0f);
                vec_30[0] = FastCos(g_hero.swing_yaw) * g_hero.swing_push_speed;
                fval_17 = FastSin(g_hero.swing_yaw);
                vec_30[2] = 0.0f;
                vec_30[1] = fval_17 * g_hero.swing_push_speed;
                FastVecAdd((s32) ref_43, (s32) ref_43, (s32) ((VecQuad*)vec_30));
            }
        }
        if ((g_hero.swing_hooked != 0) && (g_hero.air_frames != 0) && (((fval_92 < 0.0f) && (g_hero.motion.velocity[2] > 0.0f)) || (g_hero.swing_anim_dir != 0))) {
            g_hero.swing_entry_push = 0;
            fval_82 = square_root(g_hero.swing_rest_length / g_hero.swing_gravity) * 3.1415927f;
            ival_12 = g_hero.swing_anim_dir;
            if (ival_12 != 0) {
                ival_77 = ival_12 == 1;
            } else {
                (*(VecQuad*)vec_30) = *(VecQuad *)g_hero.motion.displacement;
                ival_77 = hero_get_speed_along_forward((s32) ((VecQuad*)vec_30)) > 0.0f;
            }
            if (ival_77 != 0) {
                if ((ref_21->next_seq) != 0x35) {
                    set_hero_animation_pal(0x35, 6, 14.0f);
                    g_hero.swing_anim_dir = 1;
                } else {
                    ref_49 = g_hero.moby;
                    if ((ref_49->seq) == (ref_49->next_seq)) {
                        AdjustHeroAnimationSpeedForTargetFrame(42.0f, fval_82, 0.5f, -1.0f);
                        g_hero.swing_anim_dir = 0;
                    }
                }
            } else if ((ref_21->next_seq) != 0x35) {
                set_hero_animation_pal(0x35, 0x15, 7.0f);
                g_hero.swing_anim_dir = 2;
            } else {
                ref_45 = g_hero.moby;
                if ((ref_45->seq) == (ref_45->next_seq)) {
                    AdjustHeroAnimationSpeedForTargetFrame(12.0f, fval_82, 0.5f, -1.0f);
                    g_hero.swing_anim_dir = 0;
                }
            }
        }
        break;
    case HERO_STATE_WRENCH_SLAM:
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_l08_state_table[g_hero.attack_record].w[0x18/4])) {
            *(s8 *)((char *)&g_hero + 0x1239) = 2;
        }
        g_hero.target_speed = 0.0f;
        if (g_hero.on_ice_ground != 0) {
            ival_21 = (s32)g_hero.melee_target;
            if (ival_21 != 0) {
                fval_62 = vec_distance_xy((s32) g_hero.motion.pos, ival_21 + 0x10);
                ival_83 = 0;
                if ((g_hero.on_quicksand != 0) || (g_hero.on_deadly_ground != 0) || (g_hero.on_burning_ground != 0)) {
                    ival_83 = 1;
                }
                if (((fval_62 > 2.0f) && (fval_62 < 5.0f)) || (ival_83 != 0)) {
                    g_hero.target_speed = 0.09f;
                }
                hero_approach_speed(0.0016000001f, 0.0016000001f);
                g_hero.motion.velocity[0] = (f32) (FastCos(g_hero.motion.rot[2]) * g_hero.ground_speed);
                g_hero.motion.velocity[1] = (f32) (FastSin(g_hero.motion.rot[2]) * g_hero.ground_speed);
            } else {
                hero_approach_speed(0.00080000004f, 0.00080000004f);
                ref_10 = g_hero.motion.velocity;
                cam_set_view_space_vector_length((s32) ref_10, (s32) ref_10, g_hero.ground_speed);
            }
        } else {
            ival_72 = 0;
            if ((*(s64 *)&g_hero.ground_type & (0xFFFFULL << 40)) || (g_hero.on_deadly_ground != 0) || (g_hero.ground_distance > 4.0f)) {
                ival_72 = 1;
            }
            ival_22 = (s32)g_hero.melee_target;
            if (ival_22 != 0) {
                FastVecSub((s32)((VecQuad*)vec_0), ival_22 + 0x10, (s32) g_hero.motion.pos);
                fval_18 = cam_get_view_space_vector_length((s32)((VecQuad*)vec_0));
                if (((fval_18 > 2.0f) && (fval_18 < 5.0f)) || (ival_72 != 0)) {
                    g_hero.target_speed = 0.09f;
                }
                hero_approach_speed(0.010000001f, 0.010000001f);
                vec_scale_to_length((s32) ((VecQuad*)vec_10), (s32)((u8 *)&g_hero), g_hero.ground_speed);
                cam_set_view_space_vector_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0f);
                FastVecAdd((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, (s32) ((VecQuad*)vec_10));
            } else {
                if ((ival_72 != 0) && (g_hero.state_timer < 0x3a)) {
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
        fval_63 = g_hero.ground_distance;
        fval_155 = 0.15400001f;
        if (fval_63 > 2.25f) {
            fval_155 = 0.07700001f;
        } else if (fval_63 > 1.8f) {
            fval_155 = 0.10780001f;
        }
        if ((g_hero.anim_changing == 0) && (g_hero.anim_frame > 23.5f) && (g_hero.motion.displacement[2] < 0.0f) && (g_hero.air_frames != 0)) {
            qcopy(vec_0, g_hero.motion.pos);
            hero_apply_mode_transform_reversed((s32)((VecQuad*)vec_0), (s32)((VecQuad*)vec_0), -0.5f);
            vec_scale_to_length((s32) vec_40, (s32)((u8 *)&g_hero), 2.0f);
            make_hit_descriptor((s32) ((VecQuad*)vec_10), (s32) g_hero.moby, 0x10000, 2.0f, (s32) vec_40);
            vec_10[3] = HIT_PUSH_MARK;
            (*(u8*)((u8*)vec_20+9)) = 1;
            (*(u16*)((u8*)vec_20+10)) = 0x47;
            (*(u8*)((u8*)vec_20+8)) = 0;
            coll_process_hit(0.4f, (s32)((VecQuad*)vec_0), 0x10, (s32) g_hero.moby, (s32) ((VecQuad*)vec_10));
        }
        if (math_is_below_plane_within_depth(25.7f) != 0) {
            actuator_play_pattern(0x19);
            g_hero.item_hold_up_timer = 0x2a;
            if (g_hero_override_flag != 0) {
                ((HeroView *)g_hero_l08_extra_state)->f[0x180/4] = 0.1f;
                ((HeroView *)g_hero_l08_extra_state)->i[0x188/4] = 0x19;
                g_hero.charge_hit_timer = 0x1d;
                ((HeroView *)g_hero_l08_extra_state)->i[0x16C/4] = 0;
            }
        }
        ival_44 = g_hero.state_timer;
        lim3 = 0xc;
        if (ival_44 < 7) {
            ref_23 = g_hero.motion.velocity;
            fval_8 = cam_get_view_space_height((s32) ref_23);
            ApproachValue((s32) &fval_8, fval_155, 0.060000002f);
            cam_set_view_space_height((s32) ref_23, (s32) ref_23, fval_8);
        } else if (ival_44 > lim3) {
            ref_32 = g_hero.motion.velocity;
            hero_apply_mode_transform((s32) ref_32, (s32) ref_32, 0.052f);
            if (cam_get_view_space_height((s32) ref_32) < 0.0f) {
                g_hero.slam_descending = 1.0f;
            }
            fval_150 = -0.74000007f;
            if (g_hero_l08_input_blocked != 0) {
                fval_150 = -1.4000001f;
            }
            if (cam_get_view_space_height((s32) ref_32) < fval_150) {
                cam_set_view_space_height((s32) ref_32, (s32) ref_32, fval_150);
            }
        }
        break;
    case HERO_STATE_WRENCH_THROW:
    case HERO_STATE_AIMED_ATTACK:
        g_hero.target_speed = 0.0f;
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_l08_state_table[g_hero.attack_record].w[0x18/4])) {
            *(s8 *)((char *)&g_hero + 0x1239) = 2;
        }
        ival_65 = (g_hero.state.prev == HERO_STATE_LOOK) && (g_hero.state.prev_timer >= 0x12);
        if (ival_65 == 0) {
            if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
                ival_73 = 0;
                if (g_hero.gravity_mode != HERO_GRAVITY_WORLD_DOWN) {
                    ref_24 = g_hero.melee_target_dir;
                    fval_151 = hero_get_direction_angle_delta((s32) ref_24, 0);
                    fval_109 = hero_get_direction_angle_delta((s32) ref_24, 1);
                } else {
                    fval_151 = fast_subtract_rotations(g_hero.attack_target_yaw, g_hero.motion.rot[2]);
                    fval_109 = math_shortest_angle_delta(1, g_hero.attack_target_yaw, g_hero.motion.rot[2]);
                }
                if (fval_109 < 4.3633237f) {
                    ival_73 = 1;
                }
                if (fval_151 > 0.0f) {
                    g_hero.anim_speed = (f32) (1.0f / (fval_109 + 1.0f));
                }
                g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
                qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
                if (ival_73 != 0) {
                    hero_steer_heading(1, 0.08208001f, 0.28800002f, 0.33859393f);
                } else {
                    hero_steer_heading(0, 0.08208001f, 0.28800002f, 0.33859393f);
                }
            } else {
                    ival_66 = 1;
                    if ((g_hero.state.current == HERO_STATE_AIMED_ATTACK) && (g_hero.state_timer >= 0xa)) {
                        ival_66 = 0;
                    } else if ((g_hero.anim_changing == 0) && (g_hero.anim_frame > 6.0f)) {
                        ival_66 = 0;
                    }
                    if (ival_66 != 0) {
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
                fval_156 = 0.050000004f;
                fval_83 = FastAddRotations(g_hero.motion.rot[2], 3.1415927f);
                if ((*(s32*)&g_pad_pressed_flags) & 8) {
                    fval_156 = 0.060000002f;
                }
                g_hero.motion.velocity[0] = (f32) (g_hero.motion.velocity[0] + (FastCos(fval_83) * fval_156));
                g_hero.motion.velocity[1] = (f32) (g_hero.motion.velocity[1] + (FastSin(fval_83) * fval_156));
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
    case HERO_STATE_WRENCH_COMBO:
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_l08_state_table[g_hero.attack_record].w[0x20/4])) {
            *(s8 *)((char *)&g_hero + 0x1239) = 2;
        }
        if (g_hero.on_ice_ground != 0) {
            hero_steer_reference_point_pal();
            break;
        }
        ival_23 = (s32)g_hero.melee_target;
        g_hero.target_speed = 0.0f;
        ref_39 = (g_hero.attack_record * 0x2C) + (s32)g_hero_l08_state_table;
        if ((ival_23 != 0) && (g_hero.state_timer < 3)) {
            ref_33 = &g_hero.motion;
            fval_119 = vec_distance_xy(ival_23 + 0x10, (s32) ref_33);
            if ((*(s32*)&g_hero_l08_input_blocked) != 0) {
                fval_119 = fast_vec_dist((s32)g_hero.melee_target + 0x10, (s32) ref_33);
            }
            fval_119 = fval_119 - 0.5f;
            if (fval_119 < 0.0f) {
                fval_119 = 0.0f;
            }
            ival_45 = (*(s32*)((s8 *)(ref_39) + 4));
            if (ival_45 == 0) {
                fval_110 = 0.75f;
                fval_157 = 0.8f;
                fval_162 = 4.0f;
            } else if (ival_45 == 1) {
                fval_110 = 0.6f;
                fval_157 = 1.7f;
                fval_162 = 4.0f;
            } else {
                fval_110 = 1.3f;
                fval_157 = 1.7f;
                fval_162 = 1.9f;
            }
            fval_84 = fval_119 - fval_110;
            if (math_fabs(fval_84) < (fval_157 + 3.0f)) {
                fval_121 = fval_84 * 1.1111112f;
                if (fval_162 < fval_121) {
                    fval_121 = fval_162;
                }
                if (fval_121 > 1.0f) {
                    g_hero.speed_scale = fval_121;
                }
            }
        }
        ival_46 = (*(s32*)((s8 *)(ref_39) + 4));
        switch (ival_46) {
        case 0:
            if (g_hero.anim_frame < 18.0f) {
                g_hero.target_speed = g_hero.speed_scale * 0.08800001f;
            }
            break;
        case 1:
            fval_64 = g_hero.anim_frame;
            if ((g_hero.anim_changing != 0) || (fval_64 < 9.0f)) {
                if (fval_64 > 8.0f) {
                    g_hero.target_speed = g_hero.speed_scale * 0.060000002f;
                } else if (fval_64 > 7.0f) {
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
            fval_111 = hero_get_direction_angle_delta((s32)g_hero.melee_target_dir, 0);
        } else {
            fval_111 = fast_subtract_rotations(g_hero.attack_target_yaw, g_hero.motion.rot[2]);
        }
        fval_65 = math_fabs(fval_111);
        if (((*(s32*)((s8 *)(ref_39) + 4)) == 1) && (fval_111 > 0.0f)) {
            g_hero.anim_speed = (f32) (1.0f / (fval_65 + 1.0f));
        }
        g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
        qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
        hero_steer_heading(0, 0.072000004f, 0.28800002f, 0.33859393f);
    } else {
        ival_84 = 1;
        if (((*(s32*)((s8 *)(ref_39) + 4)) == 1) && (g_hero.anim_changing == 0) && (g_hero.anim_frame > 7.0f)) {
            ival_84 = 0;
        }
        if (ival_84 != 0) {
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
            ref_11 = g_hero.motion.velocity;
            hero_apply_mode_transform((s32) ref_11, (s32) ref_11, 0.0216f);
        }
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
            break;
    case HERO_STATE_WALL_BONK:
        ApproachValue((s32)&g_hero.ground_speed, 0.0f, 0.0096f);
        if ((*(s32*)&g_hero_l08_input_blocked) != 0) {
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
    case HERO_STATE_WALLOPER_ATTACK:
        if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
            g_hero.motion.move_yaw = g_hero.attack_target_yaw;
            hero_steer_heading(0, 0.072000004f, 0.28800002f, 0.33859393f);
        } else if (g_hero.state_timer < 3) {
            hero_l00_select_aim_target(11.0f, 0.8726647f, -1.0f);
        }
        lim = 0x8;
        lim2 = 0xF;
        ival_47 = g_hero.state_timer;
        g_hero.target_speed = 0.0f;
        if (ival_47 > lim) {
            if (ival_47 < 0xf) {
                g_hero.target_speed = 0.36f;
            }
        }
        if ((g_hero.state_timer == 7) && (g_hero.motion.platform_speed < 0.40000004f)) {
            ref_25 = (char *)&g_hero + 0x18E0;
            level_init_pending_slot((s32) g_hero.moby, (s32) ref_25);
            level_append_record_to_table((s32) ref_25, 0x30, 2, 0.0f);
            level_append_record_to_table((s32) ref_25, 0x17, 4, 0.0f);
            level_append_record_to_table((s32) ref_25, 0xC, 6, 0.0f);
        }
        sel1F = (g_hero.state_timer > lim2) ? 5 : 0;
        moby_update_transform_history_followers((s32) ((char *)&g_hero + 0x18E0), sel1F);
        if (g_hero.on_ice_ground != 0) {
            ival_48 = g_hero.state_timer;
            if ((ival_48 > lim) && (ival_48 < 0xe) && (g_hero.motion.forward_speed < 0.17000002f)) {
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
            ival_49 = g_hero.state_timer;
            if ((ival_49 > lim) && (ival_49 < 0x12)) {
                ref_40 = g_hero.items[0].moby;
                if (ref_40 != 0) {
                    ref_34 = &g_hero.motion;
                    vec_30[0] = 2.0f * FastCos(g_hero.motion.rot[2]);
                    vec_30[1] = 2.0f * FastSin(g_hero.motion.rot[2]);
                    vec_30[2] = 1.3f;
                    make_hit_descriptor((s32)((VecQuad*)vec_0), (s32) g_hero.moby, 0x30000, 3.0f, (s32) ((VecQuad*)vec_30));
                    (*(u8*)((u8*)vec_10+9)) = 3;
                    vec_0[3] = HIT_PUSH_MARK;
                    (*(u8*)((u8*)vec_10+8)) = 0;
                    fval_90 = g_hero.motion.rot[2];
                    (*(u16*)((u8*)vec_10+10)) = (*(u16*)((s8 *)(ref_40) + 0xAA));
                    vec_40[0] = FastCos(fval_90) * 0.8f;
                    fval_19 = FastSin(fval_90) * 0.8f;
                    vec_40[2] = 0.55f;
                    vec_40[1] = fval_19;
                    FastVecAdd((s32) vec_40, (s32) vec_40, (s32) ref_34);
                    part_emit_effects_at_nearby_mobys_pal((s32) ref_40, coll_process_hit(0.8f, (s32) vec_40, 0, (s32) ref_40, (s32)((VecQuad*)vec_0)));
                    fval_90 = FastAddRotations(g_hero.motion.rot[2], -0.8726647f);
                    vec_40[0] = FastCos(fval_90) * 0.8f;
                    fval_21 = FastSin(fval_90) * 0.8f;
                    vec_40[2] = 0.55f;
                    vec_40[1] = fval_21;
                    FastVecAdd((s32) vec_40, (s32) vec_40, (s32) ref_34);
                    part_emit_effects_at_nearby_mobys_pal((s32) ref_40, coll_process_hit(0.8f, (s32) vec_40, 0, (s32) g_hero.moby, (s32)((VecQuad*)vec_0)));
                    fval_90 = FastAddRotations(g_hero.motion.rot[2], 0.8726647f);
                    vec_40[0] = FastCos(fval_90) * 0.8f;
                    fval_23 = FastSin(fval_90) * 0.8f;
                    vec_40[2] = 0.55f;
                    vec_40[1] = fval_23;
                    FastVecAdd((s32) vec_40, (s32) vec_40, (s32) ref_34);
                    part_emit_effects_at_nearby_mobys_pal((s32) ref_40, coll_process_hit(0.8f, (s32) vec_40, 0, (s32) ref_40, (s32)((VecQuad*)vec_0)));
                }
            }
        }
        if (g_hero.state_timer >= 0x9) {
            hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        }
        ClipHeroVelocityAgainstWall_pal(1);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity, 0.0088f);
            hero_cancel_velocity_into_wall_pal();
            break;
        }
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0216f);
        break;
    case HERO_STATE_GLOVE_THROW:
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
    case HERO_STATE_RUN:
    case HERO_STATE_WADE:
        ival_60 = 0;
        if ((g_hero.in_water != 0) && (g_hero.water_depth < 0.25f)) {
            ival_60 = 1;
        }
        if ((g_hero.wading != 0) || (ival_60 != 0)) {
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
            fval_85 = ReadPadFloatHistory(1);
            if ((FastDiffRots(fval_85, ReadPadFloatHistory(7)) > 1.9198624f) && (math_fabs(g_hero.motion.yaw_error) > 1.2217306f) && (g_hero.stick_magnitude == 1.0f)) {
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
            pA60 = g_hero.move_impulse;
            hero_build_move_impulse(0.7f, 0.0f);
            (*(VecQuad*)vec_0) = *(VecQuad *)g_hero.move_impulse;
            fval_66 = g_hero.target_speed + hero_get_speed_along_forward((s32)((VecQuad*)vec_0));
            g_hero.target_speed = fval_66;
            if (fval_66 < 0.014f) {
                g_hero.target_speed = 0.014f;
            }
            vec_clear_128((s32) pA60);
        }
        fval_152 = 1.0f;
        if (g_hero.locked_on != 0) {
            hero_update_turn_from_anim_pal();
        } else {
            g_hero.lock_yaw = (f32) g_hero.motion.rot[2];
            qcopy(g_hero.items[6].lock_dir, g_hero.rot_matrix);
            if ((g_hero.state.step == 1) && (g_hero.run_quick_turn == 0) && (g_hero.item_anim_held == 0)) {
                hero_steer_heading(0, 0.028800001f, 0.24480002f, 0.19896756f);
            } else {
                fval_94 = math_fabs(g_hero.motion.yaw_error);
                if (((g_hero.stick_magnitude < 0.9f) || ((g_hero.item_anim_held != 0) && (g_hero.run_quick_turn == 0))) && (fval_94 > 0.78539824f)) {
                    fval_152 = 0.0f;
                }
                hero_set_turn_rates_pal();
            }
        }
        hero_apply_mode_pose_offsets_pal();
        UpdateHeroLeanAndSwayParameters();
        if (g_hero.run_quick_turn != 0) {
            fval_166 = 0.119f - (math_fabs(g_hero.motion.yaw_error) * 0.03501409f);
            if (fval_166 < 0.0f) {
                fval_166 = 0.0f;
            }
            if (fval_166 < g_hero.target_speed) {
                g_hero.target_speed = fval_166;
            }
        }
        k005 = fval_152 * 0.0072000003f;
        fval_153 = 0.008f;
        if (g_hero.run_quick_turn != 0) {
            fval_138 = 2.617994f - g_hero.motion.yaw_error;
            if (fval_138 > 1.0f) {
                fval_138 = 1.0f;
            }
            if (fval_138 < 0.2f) {
                fval_138 = 0.2f;
            }
            fval_153 = 0.0068000006f;
            g_hero.target_speed = (f32) (g_hero.target_speed * fval_138);
        }
        fval_95 = math_fabs(g_hero.motion.yaw_error);
        if ((g_hero.stick_magnitude < 0.75f) && (fval_95 > 0.6108653f)) {
            fval_139 = 1.0f - (fval_95 * 0.4f);
            if (fval_139 < 0.0f) {
                fval_139 = 0.0f;
            }
            g_hero.target_speed = (f32) (g_hero.target_speed * fval_139);
        }
        hero_approach_speed(k005, fval_153);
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
        ClipHeroVelocityAgainstWall_pal(1);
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
    case HERO_STATE_CHARGE_BOOTS:
        snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        hero_resolve_stick_direction(1.0f, 0);
        g_hero.target_speed = 0.23000002f;
        pad_clamp_stick_to_unit_range((s32)((VecQuad*)vec_0), (s32) ((char *)&g_hero + 0x9F0), 0.24480002f);
        fval_158 = (g_hero.stick_magnitude * 0.024434613f) * vec_0[0];
        if ((*(s32*)&g_hero_l08_input_blocked) == 0) {
            if (g_hero.state_timer < 0x32) {
                fval_158 *= 0.1f;
                g_hero.target_speed = 0.6f;
            }
        }
        if (g_hero.stick_magnitude > 0.2f) {
            hero_rotate_matrix(0.0f, 0.0f, fval_158);
        }
        hero_approach_speed(0.040000003f, 0.006f);
        hero_compute_push_direction(99999.0f);
        if ((*(s32*)&g_hero_l08_input_blocked) != 0) {
            qcopy(vec_10, g_hero.ground_point);
            hero_apply_mode_transform_reversed((s32) ((VecQuad*)vec_10), (s32) ((VecQuad*)vec_10), 0.17f);
            vec_spring_to_target((s32) g_hero.motion.pos, (s32) ((VecQuad*)vec_10), (s32) ((char *)&g_hero + 0xA00), 0.057600003f, 0.43200004f, 0.15f);
        } else {
            math_spring_float_to_goal((s32) &g_hero.motion.pos[2], (s32) ((char *)&g_hero + 0xA00), g_hero.ground_z + 0.17f, 0.057600003f, 0.43200004f, 0.15f);
        }
        FastVecScale((s32) ((VecQuad*)vec_10), (s32)g_hero.motion.displacement, 3.0f);
        FastVecAdd((s32) ((VecQuad*)vec_10), (s32) ((VecQuad*)vec_10), (s32)g_hero.motion.body_center);
        ival_34 = coll_process_hit(0.57f, (s32) ((VecQuad*)vec_10), 0, (s32) g_hero.moby, 0);
        if (ival_34 != 0) {
            FastVecScale((s32) ((VecQuad*)vec_20), (s32)g_hero.motion.displacement, 7.0f);
            for (ival_69 = 0; ival_69 < ival_34; ival_69++) {
                if (moby_is_in_special_class_range(((s32 *)g_impact_l08_moby_list)[ival_69]) != 0) {
                    moby_queue_hit(((s32 *)g_impact_l08_moby_list)[ival_69], (s32) g_hero.moby, 0x10000, (s32) &g_hero.motion, (s32) ((VecQuad*)vec_20), 1.0f);
                }
            }
        }
        cam_set_limits_first(0.024480002f, 0.43200004f);
        cam_set_limits_third(0.036000002f, 0.43200004f);
        cam_set_limits_fourth(0.0432f, 0.38880002f);
        fval_167 = fval_158 * 27.0f;
        if (fval_167 > 1.7f) {
            fval_167 = 1.7f;
        } else if (fval_167 < -1.7f) {
            fval_167 = -1.7f;
        }
        fval_24 = fval_167 * 0.5f;
        ((HeroView *)g_hero_l08_state_copy)->f[0x60/4] = (f32) -fval_167;
        ((HeroView *)g_hero_l08_state_copy)->f[0x278/4] = fval_24;
        ((HeroView *)g_hero_l08_state_copy)->f[0x1C8/4] = fval_24;
        break;
    case HERO_STATE_ICE_RUN:
        hero_steer_reference_point_pal();
        cam_set_limits_first(0.04f, 0.2f);
        cam_set_limits_second(0.04f, 0.2f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        ival_103 = (ref_21->next_seq);
        if (ival_103 == 0x37) {
            fval_112 = 1.4f;
            fval_154 = g_hero.motion.yaw_error;
            if ((fval_154 > 1.4f) || (fval_112 = -1.4f, (fval_154 < -1.4f))) {
                fval_154 = fval_112;
            }
            ((HeroView *)g_hero_l08_state_copy)->f[0x60/4] = (f32) (fval_154 * -0.14f);
            ((HeroView *)g_hero_l08_state_copy)->f[0x118/4] = (f32) (fval_154 * 0.3f);
            ((HeroView *)g_hero_l08_state_copy)->f[0x1C0/4] = (f32) (fval_154 * -0.22f);
            ((HeroView *)g_hero_l08_state_copy)->f[0x278/4] = (f32) (fval_154 * 0.4f);
            ((HeroView *)g_hero_l08_state_copy)->f[0x274/4] = (f32) (math_fabs(fval_154) * -0.09f);
            ((HeroView *)g_hero_l08_state_copy)->f[0x270/4] = (f32) (math_fabs(fval_154) * 0.08f);
        } else if (ival_103 == 0x66) {
            fval_91 = FastAddRotations(fast_subtract_rotations(fast_arc_tan(g_hero.motion.displacement[0], g_hero.motion.displacement[1]), g_hero.motion.rot[2]), 3.1415927f);
            fval_159 = g_hero.motion.flat_speed * 5.8177648f;
            if (fval_159 > 0.43633235f) {
                fval_159 = 0.43633235f;
            }
            fval_68 = FastCos(fval_91) * fval_159;
            fval_25 = -FastSin(fval_91);
            ((HeroView *)g_hero_l08_state_copy)->f[0x114/4] = fval_68;
            ((HeroView *)g_hero_l08_state_copy)->f[0x110/4] = (f32) (fval_25 * fval_159);
        }
        if (g_hero.air_frames != 0) {
            fval_122 = 0.010000001f;
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32) g_hero.motion.displacement, fval_122);
        } else {
            g_hero.motion.velocity[2] = 0.0f;
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.060000002f);
            break;
        }
        break;
    case HERO_STATE_LEDGE_HANG_ENTRY:
    case HERO_STATE_LEDGE_HANG:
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
    case HERO_STATE_LEDGE_SHIMMY_POSITIVE_YAW:
    case HERO_STATE_LEDGE_SHIMMY_NEGATIVE_YAW:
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
        if ((ProbeLedgeGrab_pal((s32)&g_hero.motion, (s32)g_hero.motion.rot, 0) != 0) && (ProbeLedgeGrab_pal((s32) vec_50, (s32)g_hero.motion.rot, (s32)((VecQuad*)vec_0)) != 0)) {
            FastVecSub((s32)g_hero.motion.velocity, (s32)((VecQuad*)vec_0), (s32)g_hero.motion.pos);
            ival_81 = FloatToInt(g_hero.anim_frame) * 4;
            ival_85 = (s32)g_hero_state_table_b;
            vec_scale_to_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, *(f32*)(ival_81 + ival_85) * 0.5f);
        }
        break;
    case HERO_STATE_SLIP:
        g_hero.motion.move_yaw = g_hero.downhill_yaw;
        g_hero.target_speed = 0.11000001f;
        ApproachHeroVelocity_pal(0.010000001f);
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.0072000003f);
        break;
    case HERO_STATE_FALL:
    case HERO_STATE_GRAPPLE_SWING_FALL:
        if (g_hero.state.current == HERO_STATE_GRAPPLE_SWING_FALL) {
            fval_124 = 0.0f;
            if (g_hero.ground_distance > 4.0f) {
                fval_124 = 0.43633235f;
            }
            qcopy(vec_0, g_hero.motion.rot);
            math_approach_with_velocity((s32) &vec_0[1], fval_124, (s32) &g_hero.motion.rot_spring_vel[1], 0.028800001f, 0.43200004f, 0.052359886f, 0);
            math_approach_with_velocity((s32)((VecQuad*)vec_0), 0.0f, (s32) g_hero.motion.rot_spring_vel, 0.028800001f, 0.43200004f, 0.052359886f, 0);
            hero_start_pose_offset(g_hero.motion.rot_spring_vel[0], g_hero.motion.rot_spring_vel[1], 0.0f);
            if (g_hero.ground_distance > 1.0f) {
                g_hero.state.step = 1;
            }
        }
        hero_update_target_speed_pal();
        if (g_hero.move_lock_timer == 0) {
            hero_steer_airborne_by_state_pal();
        }
        ref_60 = g_hero.motion.velocity;
        hero_apply_mode_pose_offsets_pal();
        hero_build_move_impulse(0.7f, 0.0f);
        hero_apply_mode_transform((s32) ref_60, (s32) ref_60, g_hero.fall_state_gravity);
        if (cam_get_view_space_height((s32) ref_60) < -1.0000001f) {
            cam_set_view_space_height((s32) ref_60, (s32) ref_60, -1.0000001f);
        }
        break;
    case HERO_STATE_FATAL_FALL:
        g_hero.item_use_locked = 1;
        ref_2 = g_hero.motion.velocity;
        ApproachValue((s32) &g_hero.fatal_fall_roll_rate, g_hero.pivot_rot_x_target, 0.0034906592f);
        ApproachValue((s32) &g_hero.fixed_pivot_rot_y, g_hero.fatal_fall_tumble_target_y, 0.0034906592f);
        hero_start_pose_offset(g_hero.fatal_fall_roll_rate, g_hero.fixed_pivot_rot_y, 0.0f);
        func_L00_002EE4D8((s32) ref_2, (s32) ref_2, vec_length_xy((s32) ref_2) * 0.88f);
        hero_apply_mode_transform((s32) ref_2, (s32) ref_2, g_hero.fall_state_gravity);
        if (cam_get_view_space_height((s32) ref_2) < -1.0000001f) {
            cam_set_view_space_height((s32) ref_2, (s32) ref_2, -1.0000001f);
        }
        break;
    case HERO_STATE_LEVITATOR:
        snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        ang82 = (f32) math_lerp_int(0x2D0, 0xB4, g_hero.levitator_power * 0.02f) * 0.0003490659f;
        gauge_popup_show(2, math_update_angle_and_blend((s32) ((char *)&g_hero + 0x5A0), 0x60FFFFFF, 0x40FFC0A0, ang82), 0, 1.0f - (g_hero.levitator_power * 0.02f));
        ival_61 = (s32) ((PadDwords *)&g_pad_state)->held_pressed.l & PAD_CROSS;
        if (g_hero.levitator_power == 0.0f) {
            ival_61 = 0;
        }
        if (ival_61 != 0) {
            ApproachValue((s32) &g_hero.levitator_power, 0.0f, 0.120000005f);
            ref_13 = g_hero.motion.velocity;
            cam_offset_point_in_view_space((s32) ref_13, (s32) ref_13, 0.036000002f);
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
        fval_46 = cam_get_view_space_height((s32)g_hero.motion.velocity);
        if ((g_hero.levitator_power > 25.0f) && (g_hero.levitator_low_frames < 0x4b) && (fval_46 < 0.0f) && (fval_98 = g_hero.ground_distance, (fval_98 < 1.2f))) {
            fval_102 = (fval_98 - 0.25f) * 1.0526315f;
            g_hero.levitator_low_frames = (s16) ((u16) g_hero.levitator_low_frames + 1);
            if (fval_102 < 0.0f) {
                fval_102 = 0.0f;
            }
            cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, fval_46 * fval_102);
            if (g_hero.ground_distance < 0.25f) {
                math_spring_float_to_goal((s32)&g_hero.motion.pos[2], (s32)&g_hero.levitator_power_vel, g_hero.ground_z + 0.25f, 0.03888f, 0.43200004f, 0.10000001f);
            }
        } else if (fval_46 > 0.0f) {
            g_hero.levitator_low_frames = 0;
        }
        (*(f32*)&g_view_l08_space_height) = cam_get_view_space_height((s32)g_hero.motion.velocity);
        hero_apply_mode_pose_offsets_pal();
        hero_resolve_stick_direction(g_hero.stick_magnitude * 0.24000001f, 0);
        if (g_hero.stick_magnitude < 0.2f) {
            g_hero.motion.move_yaw = (f32) g_hero.motion.rot[2];
        }
        hero_steer_heading(0, 0.03888f, 0.43200004f, g_hero.stick_magnitude * 0.10471977f);
        fval_125 = 0.002f;
        if (g_hero.stick_magnitude < 0.2f) {
            fval_125 = 0.00080000004f;
        }
        ApproachHeroVelocity_pal(fval_125);
        break;
    case HERO_STATE_PACK_GLIDE:
        if (hero_slot_item_id(3) == ITEM_HELI_PACK) {
            ival_28 = g_hero.sound_slots[4];
            if (ival_28 != -1) {
                ref_14 = VOICE_ROW(ival_28);
                if ((((s32)ref_14->voice.moby) == g_hero.moby) && ((ref_14->voice.state) != VOICE_FREE)) {
                    snd_stop_voice(ival_28);
                }
            }
            g_hero.sound_slots[4] = -1;
            snd_update_slot_object(3, (s32) g_hero.moby, 2);
        } else {
            ival_29 = g_hero.sound_slots[3];
            if (ival_29 != -1) {
                ref_15 = VOICE_ROW(ival_29);
                if ((((s32)ref_15->voice.moby) == g_hero.moby) && ((ref_15->voice.state) != VOICE_FREE)) {
                    snd_stop_voice(ival_29);
                }
            }
            g_hero.sound_slots[3] = -1;
            snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        }
        fval_163 = 0.060000002f;
        if (g_hero.items[3].item_id == ITEM_THRUSTER_PACK) {
            fval_163 = 0.10000001f;
        }
        fval_164 = 0.72f;
        fval_53 = g_hero.glide_boost;
        if (g_hero.hover_active != 0) {
            fval_163 = 0.15400001f;
            fval_164 = 0.98640007f;
        }
        if (fval_53 != 0.0f) {
            fval_164 = fval_53;
        }
        ref_27 = g_hero.motion.velocity;
        fval_12 = cam_get_view_space_height((s32) ref_27);
        hero_resolve_stick_direction(fval_163, 0);
        hero_steer_heading(0, 0.036000002f, 0.43200004f, 0.25132746f);
        hero_approach_speed(0.006f, 0.0028000001f);
        hero_compute_push_direction(99999.0f);
        hero_apply_mode_pose_offsets_pal();
        cam_project_vector_onto_view_plane((s32) ref_27, (s32) ref_27);
        math_spring_float_to_goal((s32) &fval_12, (s32) ((char *)&g_hero + 0xA98), -fval_163 * fval_164, 0.036000002f, 0.43200004f, 0.34000003f);
        hero_apply_mode_transform((s32) ref_27, (s32) ref_27, -fval_12);
        fval_47 = g_hero.motion.pos[2];
        if (fval_47 < g_hero.smoothed_ground_z) {
            ApproachValue((s32) &g_hero.smoothed_ground_z, fval_47, 0.080000006f);
        }
        ProbeHeroAirborneWallContact_pal();
        break;
    case HERO_STATE_JUMP:
    case HERO_STATE_RUN_JUMP:
    case HERO_STATE_PACK_JUMP:
    case HERO_STATE_HIGH_JUMP:
    case HERO_STATE_JUMP_12:
    case HERO_STATE_THRUSTER_JUMP:
    case HERO_STATE_DOUBLE_JUMP:
    case HERO_STATE_HELI_JUMP:
    case HERO_STATE_PACK_LONG_JUMP:
    case HERO_STATE_WALL_JUMP:
    case HERO_STATE_WATER_JUMP:
    case HERO_STATE_LEDGE_JUMP:
    case HERO_STATE_BURN_JUMP:
    case HERO_STATE_CLANK_JUMP:
    case HERO_STATE_CLANK_LEDGE_JUMP:
    case HERO_STATE_GIANT_CLANK_JUMP:
    case HERO_STATE_QUICKSAND_JUMP:
    case HERO_STATE_MAGNET_JUMP:
    case HERO_STATE_BOUNCE_JUMP:
    case HERO_STATE_JUMP_137:
    case HERO_STATE_JUMP_146:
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
                if (g_ripple_water_id != 0) {
                    RippleDisturb(g_ripple_water_id, g_ripple_water_param, 0, g_hero.motion.pos[0], g_hero.motion.pos[1], 0.4f, 0.35f);
                }
            }
            fval_54 = g_hero.anim_frame;
            if ((fval_54 >= 4.0f) && (fval_54 <= 7.0f)) {
                EmitHeroRandomizedMotionEffects_pal(7, 0, 0);
            }
        }
        ival_10 = g_hero.takeoff_frame;
        ival_25 = g_hero.state_timer;
        if (ival_25 == ival_10) {
            qcopy(g_hero.fall_look_point, g_hero.motion.pos);
        }
        if ((g_hero.frames_since_landing != 0) || ((ival_25 < ival_10) && (ival_97 = g_hero.state.current, (ival_97 != HERO_STATE_HIGH_JUMP)) && (ival_97 != HERO_STATE_PACK_LONG_JUMP) && (ival_97 != HERO_STATE_JUMP_12) && (ival_97 != HERO_STATE_WALL_JUMP) && (ival_97 != HERO_STATE_LEDGE_JUMP) && (ival_97 != HERO_STATE_JUMP_137) && (ival_97 != HERO_STATE_CLANK_LEDGE_JUMP))) {
            if (g_hero.jump_from_ice != 0) {
                hero_steer_reference_point_pal();
                if ((g_hero.state.current == HERO_STATE_PACK_JUMP) && (g_hero.state_timer < 0x8) && (g_hero.motion.forward_speed < 0.14000002f)) {
                    g_hero.motion.velocity[0] = (f32) (g_hero.motion.velocity[0] + (FastCos(g_hero.motion.rot[2]) * 0.014f));
                    g_hero.motion.velocity[1] = (f32) (g_hero.motion.velocity[1] + (FastSin(g_hero.motion.rot[2]) * 0.014f));
                    qcopy(g_hero.motion.resolved_velocity_xy, g_hero.motion.velocity);
                }
            } else {
                hero_steer_heading(0, 0.0216f, 0.28800002f, 0.30019668f);
                fval_74 = g_hero.ground_speed;
                if ((u8) g_hero.frames_since_landing >= 2U) {
                    g_hero.ground_speed = (f32) (fval_74 * 0.4f);
                }
                if (g_hero.locked_on != 0) {
                    hero_compute_push_direction(g_hero.lock_yaw);
                } else {
                    hero_compute_push_direction(99999.0f);
                }
                g_hero.ground_speed = fval_74;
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
                    ival_51 = g_hero.state_timer;
                    if (ival_51 < (g_hero.takeoff_frame + 3)) {
                        cam_offset_point_by_side_direction((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, (f32) ival_51 * 0.0064000003f);
                    }
                }
                if (g_hero.state.current == HERO_STATE_PACK_JUMP) {
                    ival_52 = g_hero.state_timer;
                    if (ival_52 < 0x1c) {
                        cam_offset_point_by_side_direction((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, (f32) ival_52 * 0.021200001f);
                    }
                }
                if ((g_hero.state_timer < 0x8) && (g_hero.stick_magnitude > 0.2f)) {
                    qcopy(vec_0, g_hero.motion.pos);
                    cam_offset_point_in_view_space((s32)((VecQuad*)vec_0), (s32)((VecQuad*)vec_0), 0.5f);
                    cam_offset_point_by_side_direction((s32) ((VecQuad*)vec_10), (s32)((VecQuad*)vec_0), 0.95f);
                    if (CollLine((s32)((VecQuad*)vec_0), (s32) ((VecQuad*)vec_10), 4, (s32) g_hero.moby, 0) != 0) {
                        g_hero.jump_blocked_ahead = 1;
                    }
                }
            }
        } else {
            hero_steer_airborne_by_state_pal();
            if (g_hero.state.current == HERO_STATE_WATER_JUMP) {
                ref_28 = g_hero.motion.velocity;
                fval_103 = vec_length_xy((s32) ref_28);
                if (fval_103 > 0.07400001f) {
                    fval_103 = 0.07400001f;
                }
                vec_set_length_xy((s32) ref_28, (s32) ref_28, fval_103);
            }
        }
        fval_55 = g_hero.ground_z;
        fval_99 = g_hero.smoothed_ground_z;
        if (fval_99 < fval_55) {
            fval_33 = fval_99 + 0.120000005f;
            g_hero.smoothed_ground_z = fval_33;
            if (fval_55 < fval_33) {
                g_hero.smoothed_ground_z = fval_55;
            }
        }
        fval_56 = g_hero.motion.pos[2];
        if (fval_56 < g_hero.smoothed_ground_z) {
            g_hero.smoothed_ground_z = fval_56;
        }
        if ((g_hero.takeoff_frame < g_hero.state_timer) && (cam_get_view_space_height((s32) g_hero.motion.velocity) < 0.001f) && ((g_hero.velocity_keys_active == 0) || (g_hero.state_timer > g_hero.velocity_keys_end_frame)) && ((g_hero.state.current != HERO_STATE_DOUBLE_JUMP) || (g_hero.state_timer >= 0xf))) {
            fval_57 = g_hero.fall_gravity;
            g_hero.past_jump_apex = 1U;
            if (fval_57 != 0.0f) {
                g_hero.jump_gravity = fval_57;
            }
        }
        if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            hero_apply_mode_pose_offsets_pal();
        }
        ival_98 = g_hero.state.current;
        if ((ival_98 == HERO_STATE_PACK_LONG_JUMP) || (ival_98 == HERO_STATE_THRUSTER_JUMP)) {
            moby_update_transform_history_followers((s32) ((char *)&g_hero + 0x18E0), (g_hero.state_timer < 0xb) ? 0 : 2);
        }
        if (g_hero.state.current == HERO_STATE_BOUNCE_JUMP) {
            moby_update_transform_history_followers((s32) ((char *)&g_hero + 0x18E0), (g_hero.state_timer < 0xc) ? 0 : 2);
        }
        if (g_hero.state.current == HERO_STATE_PACK_LONG_JUMP) {
            if (g_hero.state_timer >= 8) {
                if (g_hero.anim_frame < 28.0f) {
                    hero_build_relative_point((s32)((VecQuad*)vec_0), 1, 0.8f, 0.0f, 0.3f);
                    ival_39 = coll_process_hit(0.9f, (s32)((VecQuad*)vec_0), 0, (s32) g_hero.moby, 0);
                    if (ival_39 != 0) {
                        FastVecScale((s32) ((VecQuad*)vec_10), (s32) g_hero.motion.displacement, 7.0f);
                        for (ival_70 = 0; ival_70 < ival_39; ival_70++) {
                            if (moby_is_in_special_class_range(((s32 *)g_impact_l08_moby_list)[ival_70]) != 0) {
                                moby_queue_hit(((s32 *)g_impact_l08_moby_list)[ival_70], (s32) g_hero.moby, 0x10000, (s32) &g_hero.motion, (s32) ((VecQuad*)vec_10), 1.0f);
                            }
                        }
                    }
                }
            }
        }
        ApplyHeroGravityAndJumpMotion_pal();
        ProbeHeroAirborneWallContact_pal();
        break;
    case HERO_STATE_HURT:
        fval_146 = cam_get_view_space_vector_length((s32)g_hero.motion.velocity);
        fval_104 = 0.0016000001f;
        if ((g_hero.air_frames == 0) && (g_hero.state_timer >= 0x9)) {
            fval_104 = 0.004f;
        }
        fval_146 = fval_146 - fval_104;
        if (fval_146 < 0.0f) {
            fval_146 = 0.0f;
        }
        if (g_hero.on_magnet_ground != 0) {
            hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        }
        ref_59 = g_hero.motion.velocity;
        cam_set_view_space_vector_length((s32) ref_59, (s32) ref_59, fval_146);
        hero_apply_mode_transform((s32) ref_59, (s32) ref_59, 0.004f);
        break;
    case HERO_STATE_SURFACE_HURT:
        qzero(g_drive_velocity_view);
        g_hero.motion.velocity[2] = -0.46000004f;
        break;
    case HERO_STATE_APPROACH_TARGET_POSE:
        FastVecSub((s32)((VecQuad*)vec_0), (s32)g_hero.target_pose, (s32)g_hero.motion.pos);
        g_hero.motion.move_yaw = fast_arc_tan(vec_0[0], vec_0[1]);
        fval_35 = vec_length_xy((s32)((VecQuad*)vec_0));
        if (fval_35 > 0.2f) {
            hp32 = &g_hero;
            hp32->stick_magnitude = 1.0f;
            g_hero.motion.move_yaw = fast_arc_tan(vec_0[0], vec_0[1]);
            g_hero.target_speed = fval_35;
            if (fval_35 < g_hero_l08_speed_params[0][2]) {
                g_hero.target_speed = g_hero_l08_speed_params[0][1] * 0.020000001f;
            } else {
                g_hero.target_speed = g_hero_l08_speed_params[1][1] * 0.020000001f;
            }
            if (g_hero.vehicle_mode == HERO_AS_CLANK) {
                g_hero.target_speed = 0.018000001f;
            }
        } else {
            g_hero.stick_magnitude = 1.0f;
            g_hero.motion.move_yaw = (f32) g_hero.target_pose[3];
            g_hero.target_speed = 0.0f;
        }
        speed62 = 1.0f;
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
        hero_approach_speed(speed62 * 0.0072000003f, 0.008f);
        hero_compute_push_direction(99999.0f);
        if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            ClipHeroVelocityAgainstWall_pal(1);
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
                m = ((s32 *)g_impact_l08_moby_list)[k];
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
    case HERO_STATE_BRAKE_AT_TARGET_POSITION:
        FastVecSub((s32)((VecQuad*)vec_0), (s32)g_hero.target_pose, (s32)g_hero.motion.pos);
        if (FastVecDot((s32)((VecQuad*)vec_0), (s32)g_hero.motion.momentum) < 0.0f) {
            vec_clear_128((s32)g_hero.motion.momentum);
        }
        vec_clear_128((s32)g_hero.motion.velocity);
        hero_shrink_vector_by_amount(0.0108f);
        ClipHeroVelocityAgainstWall_pal(0);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) (g_hero.motion.velocity), (s32) (g_hero.target_pose) - 0x1790, 0.010000001f);
            hero_cancel_velocity_into_wall_pal();
            break;
        }
        hero_apply_mode_transform((s32) (g_hero.motion.velocity), (s32) (g_hero.motion.velocity), 0.0216f);
        break;
    case HERO_STATE_FIDGET:
    case HERO_STATE_AT_TARGET_POSE:
        vec_clear_128((s32)g_hero.motion.velocity);
        break;
    case HERO_STATE_QUICKSAND_STUCK:
        vec_clear_128((s32)g_hero.motion.velocity);
        if (((f32) g_hero.sink_jump_count * 0.5f) < (g_hero.sink_surface_z - g_hero.motion.pos[2])) {
            g_hero.motion.velocity[2] = -0.0050000004f;
        } else {
            g_hero.motion.velocity[2] = -0.020000001f;
        }
        break;
    case HERO_STATE_DEADLY_GROUND_SINK:
        vec_clear_128((s32)g_hero.motion.velocity);
        (*(f32*)((s8 *)((g_hero.motion.velocity)) + 8)) = -0.020000001f;
        break;
    case 0x60:
    case HERO_STATE_CUTSCENE:
        vec_clear_128((s32)g_hero.motion.velocity);
        break;
    }
    if (ival_7 != g_hero.state.step) {
        g_hero.step_frames = 0;
    }
    if (ival_8 != (ref_21->next_seq)) {
        g_hero.anim_seq_frames = 0;
    }
}
