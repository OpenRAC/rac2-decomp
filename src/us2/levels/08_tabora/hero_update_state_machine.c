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
extern void UpdateHeroAimTarget(f32, f32, f32);
extern s32 hero_get_weapon_animation_id(s32);
extern void ClipHeroVelocityAgainstWall(s32);
extern char g_impact_effect_data[] MACRO_ADDR;
extern void moby_raise_state_to_eight();
extern void moby_raise_state_to_eight_copy();

/* Runs the hero's state handler each frame: walking, jumping, gliding and the other player actions (USA v2.00). */
void hero_l08_update_state_machine_us2(void) {
    f32 speed62;
    s32 lim67;
    s32 *cnt32;
    Hero *hp32;
    f32 vec_00[4] __attribute__((aligned(16)));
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
    void* ptr_1;
    void* ptr_2;
    f32 float_1;
    void* ptr_3;
    s32 int_1;
    void* ptr_4;
    s32 int_2;
    s32 int_3;
    void* ptr_5;
    s32 int_4;
    void* ptr_6;
    s32 lim;
    s32 lim2;
    s32 lim3;
    s32 sel1F;
    f32 k02;
    s32 cntA40;

    f32 float_2;
    f32 float_3;
    f32 float_4;
    f32 float_5;
    f32 float_6;
    f32 float_7;
    f32 float_8;
    s32 int_5;
    f32 float_9;
    s32 int_6;
    f32 float_10;
    f32 float_11;
    f32 float_12;
    s32 int_7;
    s32 int_8;
    s32 int_9;
    f32 float_13;
    f32 float_14;
    f32 float_15;
    f32 float_16;
    f32 float_17;
    f32 float_18;
    f32 float_19;
    f32 float_20;
    f32 float_21;
    f32 float_22;
    f32 float_23;
    f32 float_24;
    f32 float_25;
    f32 float_26;
    f32 float_27;
    f32 float_28;
    f32 float_29;
    f32 float_30;
    f32 float_31;
    f32 float_32;
    f32 float_33;
    f32 float_34;
    f32 float_35;
    f32 float_36;
    f32 float_37;
    f32 float_38;
    f32 float_39;
    f32 float_40;
    f32 float_41;
    f32 float_42;
    f32 float_43;
    f32 float_44;
    f32 float_45;
    f32 float_46;
    f32 float_47;
    f32 float_48;
    f32 float_49;
    f32 float_50;
    f32 float_51;
    f32 float_52;
    f32 float_53;
    f32 float_54;
    f32 float_55;
    f32 float_56;
    f32 float_57;
    f32 float_58;
    f32 float_59;
    f32 float_60;
    f32 float_61;
    f32 float_62;
    f32 float_63;
    f32 float_64;
    f32 float_65;
    f32 float_66;
    f32 float_67;
    f32 float_68;
    f32 float_69;
    f32 float_70;
    f32 float_71;
    f32 float_72;
    f32 float_73;
    f32 float_74;
    f32 float_75;
    f32 float_76;
    f32 float_77;
    f32 float_78;
    f32 float_79;
    f32 float_80;
    f32 float_81;
    f32 float_82;
    f32 float_83;
    f32 float_84;
    f32 float_85;
    f32 float_86;
    f32 float_87;
    f32 float_88;
    f32 float_89;
    f32 float_90;
    f32 float_91;
    f32 float_92;
    f32 float_93;
    f32 float_94;
    f32 float_95;
    f32 float_96;
    f32 float_97;
    f32 float_98;
    f32 float_99;
    f32 float_100;
    f32 float_101;
    f32 float_102;
    f32 float_103;
    f32 float_104;
    f32 float_105;
    f32 float_106;
    f32 float_107;
    f32 float_108;
    f32 float_109;
    f32 float_110;
    f32 float_111;
    f32 float_112;
    f32 float_113;
    f32 float_114;
    f32 float_115;
    f32 float_116;
    f32 float_117;
    f32 float_118;
    f32 float_119;
    f32 float_120;
    f32 float_121;
    f32 float_122;
    f32 float_123;
    f32 float_124;
    f32 float_125;
    f32 float_126;
    f32 float_127;
    f32 float_128;
    f32 float_129;
    f32 float_130;
    f32 float_131;
    f32 float_132;
    f32 float_133;
    f32 float_134;
    f32 float_135;
    f32 float_136;
    f32 float_137;
    f32 float_138;
    f32 float_139;
    f32 float_140;
    f32 float_141;
    f32 float_142;
    f32 float_143;
    f32 float_144;
    f32 float_145;
    f32 float_146;
    f32 float_147;
    f32 float_148;
    f32 float_149;
    f32 float_150;
    f32 float_151;
    f32 float_152;
    f32 float_153;
    f32 float_154;
    f32 float_155;
    f32 float_156;
    f32 float_157;
    f32 float_158;
    f32 float_159;
    f32 float_160;
    f32 float_161;
    f32 float_162;
    f32 float_163;
    f32 float_164;
    f32 float_165;
    f32 float_166;
    f32 float_167;
    f32 float_168;
    f32 float_169;
    s16 short_1;
    s32 int_10;
    s16 short_2;
    s32 int_11;
    s32 int_12;
    s32 int_13;
    s32 int_14;
    s32 int_15;
    s32 int_16;
    s32 int_17;
    s32 int_18;
    s32 int_19;
    s32 int_20;
    s32 int_21;
    s32 int_22;
    s32 int_23;
    s32 int_24;
    s32 int_25;
    s32 int_26;
    s32 int_27;
    s32 int_28;
    s32 int_29;
    s32 int_30;
    s32 int_31;
    s32 int_32;
    s32 int_33;
    s32 int_34;
    s32 int_35;
    s32 int_36;
    s32 int_37;
    s32 int_38;
    s32 int_39;
    s32 int_40;
    s32 int_41;
    s32 int_42;
    s32 int_43;
    s32 int_44;
    s32 int_45;
    s32 int_46;
    s32 int_47;
    s32 int_48;
    s32 int_49;
    s32 int_50;
    s32 int_51;
    s32 int_52;
    s32 int_53;
    s32 int_54;
    s32 int_55;
    s32 int_56;
    s32 int_57;
    s32 int_58;
    s32 int_59;
    s32 int_60;
    s32 int_61;
    s32 int_62;
    s32 int_63;
    s32 int_64;
    s32 int_65;
    s32 int_66;
    s32 int_67;
    s32 int_68;
    s32 int_69;
    s32 int_70;
    s32 int_71;
    s32 int_72;
    s32 int_73;
    s32 int_74;
    s32 int_75;
    s32 int_76;
    s32 int_77;
    s32 int_78;
    s32 int_79;
    s32 int_80;
    s32 int_81;
    s32 int_82;
    s32 int_83;
    s32* ptr_7;
    s32* ptr_8;
    u16 short_3;
    u16 short_4;
    u16 short_5;
    u32 int_84;
    u32 int_85;
    u32 int_86;
    u32 int_87;
    u32 int_88;
    u32 int_89;
    u32 int_90;
    u32 int_91;
    u32 int_92;
    u32 int_93;
    u32 int_94;
    u32 int_95;
    u8 byte_1;
    u8 byte_2;
    u8 byte_3;
    u8 byte_4;
    void* ptr_9;
    void* ptr_10;
    void* ptr_11;
    void* ptr_12;
    void* ptr_13;
    VoicePoolRow *ptr_14;
    VoicePoolRow *ptr_15;
    Moby *ptr_16;
    VoicePoolRow *ptr_17;
    void* ptr_18;
    void* ptr_19;
    void* ptr_20;
    Moby *ptr_21;
    Hero *hero7C;
    f32 turn24;
    f32 ang82;
    f32 min2B;
    Hero *heroA30;
    void* ptr_22;
    void* ptr_23;
    void* ptr_24;
    void* ptr_25;
    void* ptr_26;
    void* ptr_27;
    void* ptr_28;
    void* ptr_29;
    void* ptr_30;
    void* ptr_31;
    void* ptr_32;
    void* ptr_33;
    void* ptr_34;
    void* ptr_35;
    void* ptr_36;
    void* ptr_37;
    void* ptr_38;
    void* ptr_39;
    void* ptr_40;
    void* ptr_41;
    void* ptr_42;
    void* ptr_43;
    void* ptr_44;
    Moby *ptr_45;
    void* ptr_46;
    void* ptr_47;
    void* ptr_48;
    Moby *ptr_49;
    Moby *ptr_50;
    Moby *ptr_51;
    void* ptr_52;
    void* ptr_53;
    void* ptr_54;
    void* ptr_55;
    void* ptr_56;
    void* ptr_57;
    void* ptr_58;
    void* ptr_59;
    void* ptr_60;
    void* ptr_61;

    int_7 = g_hero.state.step;
    ptr_21 = g_hero.moby;
    int_8 = (s32) (ptr_21->next_seq);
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
            hero_build_move_impulse(0.5f, 0.033333335f);
        }
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        hero_resolve_stick_direction(1.0f, 0);
        int_85 = g_hero.state.current;
        if ((int_85 == HERO_STATE_LOOK) || (int_85 == HERO_STATE_LOOK_WITH_WEAPON)) {
            if (g_hero.hide_hero != 0) {
                (*(VecQuad*)vec_00) = 0;
                vec_00[0] = 1.0f;
                matrix_mul_vec3((s32) g_hero.motion.move_dir, (s32)((VecQuad*)vec_00), (s32)&g_hero_l08_matrix_block[0x218]);
                g_hero.motion.move_yaw = ((HeroView *)g_hero_l08_matrix_block)->f[0];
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
            if ((g_hero.stick_magnitude > 0.2f) || (byte_2 = (*(u8*)((s8 *)((char *)g_hero.moby) + 0x43)), (byte_2 == 0xE)) || (byte_2 == 0xF)) {
                if (g_hero.state.current == HERO_STATE_CROUCH) {
                    hero_steer_heading(0, 0.002f, 0.07f, 0.1163553f);
                }
                if (math_fabs(g_hero.motion.yaw_rate) > 0.0058177654f) {
                    int_14 = g_hero.motion.yaw_rate < 0.0f;
                    int_14 += 0xE;
                    if ((*(u8*)((s8 *)((char *)g_hero.moby) + 0x43)) != int_14) {
                        set_hero_animation(int_14, 0, 5.0f);
                    }
                    float_13 = math_fabs(g_hero.motion.yaw_rate) * 18.093401f;
                    g_hero.anim_speed = float_13;
                    if (float_13 < 0.55f) {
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
            int_94 = g_hero.state.current;
            g_hero.target_speed = 0.0f;
            if (int_94 == HERO_STATE_STOP) {
                float_116 = g_hero.motion.move_slope + 1.0f;
                if (float_116 > 1.0f) {
                    float_116 = 1.0f;
                }
                ptr_16 = g_hero.moby;
                float_142 = float_116 * 0.0075000003f;
                g_hero.stop_decel = float_142;
                if ((ptr_16->seq) == (ptr_16->next_seq)) {
                    float_137 = g_hero.motion.flat_speed / float_142;
                    if ((float_137 > 5.0f) && ((f32) (ptr_16->next_frame) < 5.5f)) {
                        AdjustHeroAnimationSpeedForTargetFrame(13.0f, float_137, 0.5f, -1.0f);
                        if (g_hero.anim_speed > 1.1f) {
                            g_hero.anim_speed = 1.1f;
                        }
                    } else if ((f32) (*(u8*)((s8 *)((char *)g_hero.moby) + 0x41)) > 6.5f) {
                        g_hero.anim_speed = 1.0f;
                    }
                }
            } else if (int_94 == HERO_STATE_CROUCH) {
                float_142 = 0.0075000003f;
                if (g_hero.on_ice_ground != 0) {
                    float_142 = 0.00047222225f;
                }
            } else {
                float_142 = 0.004916667f;
            }
            hero_approach_speed(0.0f, float_142);
            vec_clear_128((s32)g_hero.motion.velocity);
            hero_shrink_vector_by_amount(float_142);
            if ((g_hero.on_magnet_ground != 0) && (g_status_flag_b[3] != 0)) {
                int_60 = (s32)g_hero.motion.velocity;
                if (g_hero.ground_distance > 0.2f) {
                    hero_apply_mode_transform(int_60, int_60 + 0x30, 0.0061111115f);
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
    case HERO_STATE_FREEZE_IN_WATER:
        hero7C = &g_hero;
        if (*(s32 *)((char *)(u8 *)hero7C + 0x7A4) == 0) {
            int_31 = CreateMoby(0x52A);
            *(s32 *)((char *)(u8 *)hero7C + 0x7A4) = int_31;
            if (*(s32 *)((char *)(u8 *)hero7C + 0x7A4) != 0) {
            qcopy((u8 *)int_31 + 0x10, hero7C->motion.pos);
            qcopy((u8 *)int_31 + 0xF0, hero7C->motion.rot);
            (*(s16*)((s8 *)(int_31) + 0x32)) = 0x40;
            (*(s8*)((s8 *)(*(s32 *)((char *)(u8 *)hero7C + 0x7A4)) + 0x31)) = 1;
            (*(s8*)((s8 *)(*(s32 *)((char *)(u8 *)hero7C + 0x7A4)) + 0x30)) = 0;
            (*(u8*)((s8 *)(*(s32 *)((char *)(u8 *)hero7C + 0x7A4)) + 0x23)) = 0U;
            int_51 = *(s32 *)((char *)(u8 *)hero7C + 0x7A4);
            (*(u16*)((s8 *)(int_51) + 0x34)) = (u16) ((*(u16*)((s8 *)(int_51) + 0x34)) | 0x800);
            func_002A0F48(*(s32 *)((char *)(u8 *)hero7C + 0x7A4));
            PlayMobySound(0, 0, *(s32 *)((char *)(u8 *)hero7C + 0x7A4));
            }
        }
        if (*(s32 *)((char *)(u8 *)hero7C + 0x7A4) != 0) {
        (*(u8*)((s8 *)(*(s32 *)((char *)(u8 *)hero7C + 0x7A4)) + 0x23)) += FloatToInt(5.0f);
        int_53 = *(s32 *)((char *)(u8 *)hero7C + 0x7A4);
        if ((u8) (*(u8*)((s8 *)(int_53) + 0x23)) >= 0x81U) {
            (*(u8*)((s8 *)(int_53) + 0x23)) = 0x80U;
        }
        int_15 = *(s32 *)((char *)(u8 *)hero7C + 0x7A4);
        ptr_18 = hero7C->moby;
        qcopy((u8 *)int_15 + 0x10, (u8 *)ptr_18 + 0x10);
        qcopy((u8 *)int_15 + 0xF0, (u8 *)ptr_18 + 0xF0);
        func_002A0F48(int_15);
        }
        g_hero.motion.velocity[2] = 0.0f;
        func_L00_002EE4D8((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, vec_length_xy((s32)g_hero.motion.velocity) * 0.92f);
        hero_update_height_offset();
        break;
    case HERO_STATE_SWIM:
    case HERO_STATE_SWIM_IDLE:
    case HERO_STATE_HYDRO_PACK_DASH:
        if (g_hero.state.current == HERO_STATE_HYDRO_PACK_DASH) {
            if (g_hero.state_timer >= 0x47) {
                (*(u16*)&g_hero_state_machine_word) = 0xFFFF;
            }
            snd_update_slot_object(5, (s32) g_hero.moby, 0xF);
            actuator_play_pattern(0x16);
        } else {
            int_24 = g_hero.sound_slots[5];
            if (int_24 != -1) {
                ptr_17 = VOICE_ROW(int_24);
                if (((s32)ptr_17->voice.moby) == g_hero.moby) {
                    if ((ptr_17->voice.state) != VOICE_FREE) {
                        snd_stop_voice(int_24);
                    }
                }
            }
            g_hero.sound_slots[5] = -1;
        }
        if (g_hero.splash_effect_timer != 0) {
            FastDecTimer((s32) &g_hero.splash_effect_timer);
            int_16 = (s32) ((u16) g_hero.splash_effect_timer << 0x10) >> 0x12;
            EmitHeroRandomizedMotionEffects((int_16 >= 9) ? 8 : int_16, 0, 0);
        }
        if ((g_hero.state.current == HERO_STATE_SWIM) && (g_hero.anim_changing == 0)) {
            float_59 = g_hero.anim_frame;
            if (float_59 > 0.0f) {
                if (float_59 < 10.0f) {
                    EmitHeroRandomizedMotionEffects(4, 1, 0);
                }
            }
        }
        if (g_hero.state.current == HERO_STATE_SWIM_IDLE) {
            if (g_hero.state.prev == HERO_STATE_HYDRO_PACK_DASH) {
                int_54 = g_hero.state_timer;
                if (int_54 < 0xF) {
                    EmitHeroRandomizedMotionEffects(((s32) (0x14 - int_54) / 3) + 1, 1, 0);
                }
            }
        }
        int_55 = g_hero.state.step;
        if (int_55 == 1) {
            if (g_hero.state_timer == int_55) {
                part_emit_hero_dust_and_debris(3, 0x10, 0);
                if (g_ripple_water_id != 0) {
                    RippleDisturb(g_ripple_water_id, g_ripple_water_param, 0, g_hero.motion.pos[0], g_hero.motion.pos[1], 0.4f, -0.3f);
                }
                g_hero.splash_effect_timer = 0x46;
            }
            int_38 = g_hero.swim_enter_frames + 1;
            g_hero.swim_enter_frames = int_38;
            if (int_38 >= 0x29) {
                g_hero.state.step = 0;
            }
        }
        stick_turn = 0.011635531f;
        stick_turn += (g_pad_state.analog[11] > g_pad_state.analog[10] ? g_pad_state.analog[11] : g_pad_state.analog[10]) * 0.008726647f;
        float_129 = 0.0f;
        k02 = 0.2f;
        if ((((((PadDwords *)&g_pad_state)->held_pressed.l & (PAD_CROSS | PAD_SQUARE)) == 0x80)) || (g_hero.state.step == 1)) {
            float_131 = g_pad_state.analog[11] * 1.5f;
            if (float_131 > 1.0f) {
                float_131 = 1.0f;
            }
            if (float_131 < k02) {
                float_131 = k02;
            }
            if (g_pad_state.model != 0x79) {
                int_12 = g_hero.swim_square_hold_frames + 1;
                g_hero.swim_cross_hold_frames = 0U;
                float_131 = ((f32) (s16) int_12 * 0.025f) + 0.5f;
                g_hero.swim_square_hold_frames = (u16) int_12;
                if (float_131 > 1.0f) {
                    float_131 = 1.0f;
                }
            }
            if ((g_hero.state.step == 1) && (float_131 < 0.35f)) {
                float_131 = 0.35f;
            }
            float_129 = float_131 * 1.361357f;
        } else if ((s32) ((PadDwords *)&g_pad_state)->held_pressed.l & PAD_CROSS) {
            float_130 = g_pad_state.analog[10] * 1.5f;
            if (float_130 > 1.0f) {
                float_130 = 1.0f;
            }
            if (float_130 < k02) {
                float_130 = k02;
            }
            if (g_pad_state.model != 0x79) {
                cntA40 = g_hero.swim_cross_hold_frames + 1;
                g_hero.swim_square_hold_frames = 0U;
                g_hero.swim_cross_hold_frames = cntA40;
                float_130 = ((f32) (s16) cntA40 * 0.025f) + 0.5f;
                if (float_130 > 1.0f) {
                    float_130 = 1.0f;
                }
            }
            if ((f32) g_hero.underwater_air < 1500.0f) {
                float_130 = 1.0f;
            }
            float_129 = float_130 * -1.361357f;
        } else {
            g_hero.swim_cross_hold_frames = 0U;
            g_hero.swim_square_hold_frames = 0U;
        }
        if ((s32) ((PadDwords *)&g_pad_state)->held_pressed.l & PAD_CROSS) {
            g_hero.jump_button_frames = (u16) (g_hero.jump_button_frames + 1);
            if (g_pad_state.analog[10] > 0.75f) {
                int_11 = g_hero.swim_hard_press_frames + 1;
                g_hero.swim_hard_press_frames = int_11;
                if ((s16) int_11 >= 0x5B) {
                    short_4 = ((HeroView *)g_progress_statistics)->uh[0x84/2];
                    if (short_4 <= 0xFFFEU) {
                        ((HeroView *)g_progress_statistics)->uh[0x84/2] = (u16) (short_4 + 1);
                    }
                }
                int_39 = (*(s32*)&g_frame_counter);
                if ((u32) ((HeroView *)g_progress_statistics)->u[0x88/4] < (u32) int_39) {
                    ((HeroView *)g_progress_statistics)->u[0x88/4] = (u32) int_39;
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
            if ((g_frame_l08_counter - *(s32 *)((char *)(u8 *)hp32 + 0xA54)) < 0x46) {
                (hp32->swim_cross_tap_count)++;
            }
            *(s32 *)((char *)(u8 *)hp32 + 0xA54) = g_frame_l08_counter;
        }
        if ((s16) g_hero.jump_button_frames >= 0x47) {
            g_hero.swim_cross_tap_count = 0;
        }
        if ((s32) ((PadDwords *)&g_pad_state)->held_pressed.l & PAD_SQUARE) {
            g_hero.swim_cross_tap_count = 0;
        }
        if (g_hero.state.current == HERO_STATE_SWIM_IDLE) {
            float_129 = 0.0f;
        }
        float_67 = g_hero.motion.rot[1];
        math_approach_with_velocity((s32) &g_hero.motion.rot[1], float_129, (s32) ((char *)&g_hero + 0xA28), 0.015f, 0.2f, stick_turn, 0);
        float_89 = fast_subtract_rotations(g_hero.motion.rot[1], float_67);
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
        float_165 = g_hero.stick_magnitude;
        if (((s32) ((PadDwords *)&g_pad_state)->held_pressed.l & (PAD_CROSS | PAD_SQUARE)) || (g_hero.state.step == 1)) {
            if (float_165 < 1.0f) {
                float_165 = 1.0f;
            }
        }
        if (g_hero.stick_magnitude > 0.15f) {
            float_108 = 0.35f;
            if (g_hero.state.current == HERO_STATE_HYDRO_PACK_DASH) {
                float_108 = 0.4f;
            }
            if (float_165 < float_108) {
                float_165 = float_108;
            }
        }
        if ((g_hero.state.current != HERO_STATE_HYDRO_PACK_DASH) || !((s32) ((PadDwords *)&g_pad_state)->held_pressed.l & (PAD_R2 | PAD_R1))) {
            g_hero.target_speed = (f32) (g_hero.target_speed * float_165);
        }
        if (fast_dec_word_timer((s32)&g_hero.puff_timer) != 0) {
            heroA30 = &g_hero;
            moby_transform_joint_to_world((s32) g_hero.moby, 4, (s32)((VecQuad*)vec_00));
            (*(VecQuad*)vec_20) = 0;
            vec_20[0] = 0.4f;
            matrix_mul_vec3((s32) ((VecQuad*)vec_20), (s32) ((VecQuad*)vec_20), (s32) g_hero.moby->rot_rows);
            FastVecAdd((s32)((VecQuad*)vec_00), (s32)((VecQuad*)vec_00), (s32) ((VecQuad*)vec_20));
            qcopy(vec_10, g_hero.motion.displacement);
            vec_scale_to_length((s32) ((VecQuad*)vec_20), (s32) ((VecQuad*)vec_20), 0.025000002f);
            FastVecAdd((s32) ((VecQuad*)vec_10), (s32) ((VecQuad*)vec_10), (s32) ((VecQuad*)vec_20));
            vec_10[2] += 0.033333335f;
            part_spawn_bubble((s32)((VecQuad*)vec_00), (s32) ((VecQuad*)vec_10), 25200.0f, -1.0f);
            if ((f32) math_random_int_below(0x64) < 40.0f) {
                int_61 = 4;
                int_65 = 0xB;
            } else {
                int_61 = 0x28;
                int_65 = 0x5A;
            }
            heroA30->puff_timer = math_random_int_range(int_61, int_65);
        }
        if (g_hero.state.current == HERO_STATE_HYDRO_PACK_DASH) {
            if (FastDecTimer((s32) &g_hero.pack_particle_timer) != 0) {
                ptr_42 = g_hero.items[3].moby;
                if (ptr_42 != 0) {
                    if ((*(s16*)((s8 *)(ptr_42) + 0xAA)) == 0x261) {
                        for (int_69 = 0; int_69 < 4; int_69++) {
                            moby_transform_joint_to_world((s32) ptr_42, int_69 % 2, (s32)((VecQuad*)vec_00));
                            (*(VecQuad*)vec_20) = 0;
                            vec_20[0] = -0.15f;
                            matrix_mul_vec3((s32) ((VecQuad*)vec_20), (s32) ((VecQuad*)vec_20), (s32) g_hero.moby->rot_rows);
                            FastVecAdd((s32)((VecQuad*)vec_00), (s32)((VecQuad*)vec_00), (s32) ((VecQuad*)vec_20));
                            vec_00[0] += math_random_float_range(0.0f, 0.03f);
                            vec_00[1] += math_random_float_range(0.0f, 0.03f);
                            vec_00[2] += math_random_float_range(0.0f, 0.03f);
                            qcopy(vec_10, g_hero.motion.displacement);
                            vec_add_offset((s32) ((VecQuad*)vec_10), (s32) ((VecQuad*)vec_10), -0.012500001f, g_hero.motion.rot[2], g_hero.motion.rot[1]);
                            g_hero.pack_particle_timer = FloatToInt((0.116666675f - g_hero.ground_speed) * 42.85714f);
                            part_spawn_bubble((s32)((VecQuad*)vec_00), (s32) ((VecQuad*)vec_10), math_random_float_range(6300.0f, 9450.0f), -1.0f);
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
        float_86 = FastAddRotations(-g_hero.motion.rot[1], 0.0f);
        int_86 = g_hero.state.current;
        if (int_86 == HERO_STATE_HYDRO_PACK_DASH) {
            vec_build_spherical_offset((s32) g_hero.motion.velocity, g_hero.ground_speed, g_hero.motion.rot[2], float_86);
        } else if (int_86 == HERO_STATE_SWIM) {
            float_132 = g_hero.ground_speed * math_blend_table_entries_by_clock((s32)g_hero_l08_blend_table, 0x1E) * 5.0f;
            if ((g_hero.state.prev == HERO_STATE_HYDRO_PACK_DASH) && (g_hero.state_timer < 0xF) && (float_132 < 0.075f)) {
                float_132 = 0.075f;
            }
            vec_build_spherical_offset((s32)g_hero.motion.velocity, float_132, g_hero.motion.rot[2], float_86);
        } else if (int_86 == HERO_STATE_SWIM_IDLE) {
            float_2 = FastVecLength((s32) g_hero.motion.momentum);
            if (g_hero.state.prev == HERO_STATE_HYDRO_PACK_DASH) {
                ApproachValue((s32) &float_2, 0.0f, 0.0022222223f);
            } else {
                ApproachValue((s32) &float_2, 0.0f, 0.0011111111f);
            }
            vec_scale_to_length((s32)g_hero.motion.momentum, (s32)g_hero.motion.momentum, float_2);
            qcopy(g_hero.motion.velocity, g_hero.motion.momentum);
        }
        ClipHeroVelocityAgainstWall(0);
        float_87 = g_hero.swim_yaw_rate * FastCos(float_86) * -7.0f;
        math_approach_with_velocity((s32) g_hero.motion.rot, float_87, (s32) ((char *)&g_hero + 0xA24), 0.007f, 0.17f, 0.020362178f, 0);
        cam_set_limits_second(0.009f, 0.22f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        float_93 = float_89 * 47.0f;
        ((HeroView *)g_hero_l08_state_copy)->f[0x114/4] = float_93;
        ((HeroView *)g_hero_l08_state_copy)->f[0x118/4] = (f32) (float_87 * 1.5f);
        ((HeroView *)g_hero_l08_state_copy)->f[0x110/4] = (f32) (float_87 * 1.4f);
        if (float_93 > 0.8726647f) {
            ((HeroView *)g_hero_l08_state_copy)->f[0x114/4] = 0.8726647f;
        } else if (float_93 < -0.8726647f) {
            ((HeroView *)g_hero_l08_state_copy)->f[0x114/4] = -0.8726647f;
        }
        float_60 = float_89 * 40.0f;
        float_34 = float_87 * 1.1f;
        ((HeroView *)g_hero_l08_state_copy)->f[0x364/4] = 0.03f;
        ((HeroView *)g_hero_l08_state_copy)->f[0x368/4] = 0.22f;
        ((HeroView *)g_hero_l08_state_copy)->f[0x324/4] = float_60;
        ((HeroView *)g_hero_l08_state_copy)->f[0x328/4] = float_34;
        ((HeroView *)g_hero_l08_state_copy)->f[0x414/4] = 0.03f;
        ((HeroView *)g_hero_l08_state_copy)->f[0x418/4] = 0.22f;
        ((HeroView *)g_hero_l08_state_copy)->f[0x3D4/4] = float_60;
        ((HeroView *)g_hero_l08_state_copy)->f[0x3D8/4] = float_34;
        break;
    case HERO_STATE_SWIM_HURT:
        int_17 = 0xA - ((s32) g_hero.state_timer / 3);
        ptr_29 = g_hero.motion.velocity;
        EmitHeroRandomizedMotionEffects((int_17 >= 9) ? 8 : int_17, 0, 0);
        g_hero.motion.velocity[2] = 0.0f;
        func_L00_002EE4D8((s32) ptr_29, (s32) ptr_29, vec_length_xy((s32) ptr_29) * 0.92f);
        ClipHeroVelocityAgainstWall(0);
        break;
    case HERO_STATE_WATER_SURFACE_HURT:
        part_spawn_jittered_after_delay(0xF, 0x1E);
        g_hero.motion.velocity[2] = 0.0f;
        func_L00_002EE4D8((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, vec_length_xy((s32)g_hero.motion.velocity) * 0.92f);
        ClipHeroVelocityAgainstWall(0);
        hero_update_height_offset();
        break;
    case HERO_STATE_DROWN:
    case HERO_STATE_DYING_UNDERWATER:
        float_3 = FastVecLength((s32)g_hero.motion.momentum);
        ApproachValue((s32) &float_3, 0.0f, 0.0011111111f);
        vec_scale_to_length((s32)g_hero.motion.momentum, (s32)g_hero.motion.momentum, float_3);
        qcopy(g_hero.motion.velocity, g_hero.motion.momentum);
        if (fast_dec_word_timer((s32) (((void*)((char *)&g_hero + 0x160)) + 0x8D0)) == 2) {
            ptr_37 = ((void*)((char *)&g_hero + 0x160)) - 0x160;
            moby_transform_joint_to_world((*(s32*)((s8 *)(ptr_37) + 0x2290)), 4, (s32)((VecQuad*)vec_00));
            (*(VecQuad*)vec_20) = 0;
            vec_20[0] = 0.4f;
            matrix_mul_vec3((s32) ((VecQuad*)vec_20), (s32) ((VecQuad*)vec_20), (*(s32*)((s8 *)(ptr_37) + 0x2290)) + 0xC0);
            FastVecAdd((s32)((VecQuad*)vec_00), (s32)((VecQuad*)vec_00), (s32) ((VecQuad*)vec_20));
            qcopy(vec_10, g_hero.motion.displacement);
            vec_scale_to_length((s32) ((VecQuad*)vec_20), (s32) ((VecQuad*)vec_20), 0.025000002f);
            FastVecAdd((s32) ((VecQuad*)vec_10), (s32) ((VecQuad*)vec_10), (s32) ((VecQuad*)vec_20));
            vec_10[2] += 0.033333335f;
            part_spawn_bubble((s32)((VecQuad*)vec_00), (s32) ((VecQuad*)vec_10), 25200.0f, -1.0f);
            int_40 = (*(s32*)((s8 *)(ptr_37) + 0x1B8));
            if (int_40 < 0x28) {
                lim67 = 5;
                int_74 = math_random_int_range(2, lim67) + ((s32) (*(s32*)((s8 *)(ptr_37) + 0x1B8)) / lim67);
                goto block_224;
            }
            if (int_40 >= 0x47) {
                int_74 = math_random_int_range(0xA, 0x14);
block_224:
                (*(s32*)((s8 *)(ptr_37) + 0xA30)) = int_74;
            }
        }
        if (g_hero.water_spring_vel > 0.0f) {
            g_hero.water_spring_vel = 0.0f;
        }
        ApproachValue((s32) &g_hero.water_spring_vel, -0.025000002f, 0.00041666668f);
        g_hero.motion.velocity[2] = (f32) g_hero.water_spring_vel;
        break;
    case HERO_STATE_WATER_SURFACE_MOVE:
    case HERO_STATE_WATER_SURFACE_ENTRY:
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
            int_18 = g_hero.splash_effect_timer >> 3;
            EmitHeroRandomizedMotionEffects((int_18 >= 7) ? 6 : int_18, 0, 0);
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
            float_78 = g_hero.ground_speed * math_blend_table_entries_by_clock((s32)g_hero_l08_blend_table, 0x1E) * 5.5f;
            g_hero.motion.velocity[0] = (f32) (FastCos(g_hero.motion.rot[2]) * float_78);
            float_36 = FastSin(g_hero.motion.rot[2]) * float_78;
            g_hero.motion.velocity[2] = 0.0f;
            g_hero.motion.velocity[1] = float_36;
        } else {
            g_hero.ground_speed = 0.0f;
            vec_clear_128((s32)g_hero.motion.velocity);
        }
        if ((g_hero.state.current == HERO_STATE_WATER_SURFACE_MOVE) && (g_hero.anim_changing == 0)) {
            float_61 = g_hero.anim_frame;
            if ((float_61 > 0.0f) && (float_61 < 10.0f)) {
                EmitHeroRandomizedMotionEffects(4, 1, 0);
            }
        }
        hero_shrink_vector_by_amount(0.0011666666f);
        ClipHeroVelocityAgainstWall(0);
        hero_update_height_offset();
        break;
    case HERO_STATE_BIKE_85:
        ptr_19 = g_hero.ship_moby;
        qcopy(g_hero.motion.pos, (u8 *)ptr_19 + 0x10);
        qcopy(g_hero.motion.rot, (u8 *)ptr_19 + 0xF0);
        break;
    case HERO_STATE_WAIT_FOR_ITEM_RELEASE_THEN_IDLE:
        anim2F = -1;
        blend2F = 0;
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
        if ((anim2F != -1) && ((*(u8*)((s8 *)((char *)g_hero.moby) + 0x42)) != 0x36)) {
            set_hero_animation(anim2F, 0, (f32) blend2F);
        } else {
            ptr_50 = g_hero.moby;
            if (((ptr_50->anim_flags) & 2) && ((ptr_50->seq) == 0x36)) {
                set_hero_animation(hero_get_weapon_animation_id(0), 0, 5.0f);
            }
        }
        break;
    case HERO_STATE_PULL_SHOOT:
    case HERO_STATE_PULL:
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
        ptr_61 = g_hero.pull_target;
        if (ptr_61 != 0) {
            g_hero.motion.move_yaw = fast_arc_tan((*(f32*)((s8 *)(ptr_61) + 0x10)) - (ptr_21->position[0]), (*(f32*)((s8 *)(ptr_61) + 0x14)) - (ptr_21->position[1]));
            hero_steer_heading(0, 0.02f, 0.15f, 0.10471977f);
        }
        break;
    case HERO_STATE_GRAPPLE_SHOOT:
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
        ptr_1 = g_hero.grapple_target;
        if (ptr_1 != 0) {
            g_hero.motion.move_yaw = fast_arc_tan((*(f32*)((s8 *)(ptr_1) + 0x10)) - (ptr_21->position[0]), (*(f32*)((s8 *)(ptr_1) + 0x14)) - (ptr_21->position[1]));
            hero_steer_heading(0, 0.02f, 0.15f, 0.10471977f);
        }
        break;
    case HERO_STATE_GRAPPLE_PULL:
        qcopy(vec_00, g_hero.grapple_target->position);
        float_37 = fast_vec_dist((s32) g_hero.motion.pos, (s32)((VecQuad*)vec_00));
        g_hero.grapple_distance = float_37;
        g_hero.target_arrival_frames = 60.0f;
        if (g_hero.grapple_pull_speed > 0.0f) {
            g_hero.target_arrival_frames = (f32) (float_37 / g_hero.motion.full_speed);
        }
        int_41 = g_hero.state.step;
        if (int_41 == 0) {
            ApproachValue((s32) &g_hero.grapple_pull_speed, 0.45000002f, 0.022222223f);
            ptr_46 = g_hero.grapple_target;
            float_147 = fast_arc_tan((*(f32*)((s8 *)(ptr_46) + 0x10)) - (ptr_21->position[0]), (*(f32*)((s8 *)(ptr_46) + 0x14)) - (ptr_21->position[1]));
            if (g_hero.platform_moby != 0) {
                if (FastDiffRots(g_hero.motion.rot[2], float_147) > 1.5707964f) {
                    float_147 = FastAddRotations(float_147, 3.1415927f);
                }
            }
            g_hero.motion.move_yaw = float_147;
            hero_steer_heading(0, 0.03f, 0.15f, 0.12217307f);
        } else if (int_41 == 1) {
            ApproachValue((s32) &g_hero.grapple_pull_speed, 0.0f, 0.011666667f);
        }
        if ((math_solve_quadratic((s32) &float_4, (s32) &float_5, -0.0058333334f, g_hero.grapple_pull_speed, 1.9f - g_hero.grapple_distance) > 0) && (float_4 > 0.0f)) {
            g_hero.target_arrival_frames = float_4;
            g_hero.state.step = 1;
        }
        g_hero.unk_226 = 3;
        if (g_hero.target_arrival_frames < 20.0f) {
            g_hero.grapple_pull_ending = 1;
        }
        if (g_hero.grapple_pull_ending != 0) {
            StepAngleTowardTarget((s32) &g_hero.motion.rot[1], 0, 0.0f, 0.06399541f);
        } else {
            turn24 = FastAddRotations(-fast_arc_tan(vec_distance_xy((s32) g_hero.motion.pos, (s32)((VecQuad*)vec_00)), vec_00[2] - g_hero.motion.pos[2]), 1.5707965f);
            StepAngleTowardTarget((s32) &g_hero.motion.rot[1], 0, turn24, 0.10762865f);
        }
        vec_20[0] = FastCos(FastAddRotations(g_hero.motion.rot[2], -1.5707965f)) * -0.57f;
        float_38 = FastSin(FastAddRotations(g_hero.motion.rot[2], -1.5707965f)) * -0.57f;
        vec_20[2] = 0;
        vec_20[1] = float_38;
        FastVecAdd((s32) ((VecQuad*)vec_20), (s32) ((VecQuad*)vec_20), (s32) g_hero.motion.pos);
        FastVecSub((s32) ((VecQuad*)vec_10), (s32) g_hero.grapple_target->position, (s32) ((VecQuad*)vec_20));
        vec_scale_to_length((s32) g_hero.motion.velocity, (s32) ((VecQuad*)vec_10), g_hero.grapple_pull_speed);
        float_39 = g_hero.target_arrival_frames;
        if (float_39 < 30.0f) {
            g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - ((30.0f - float_39) * 0.008055556f));
        }
        break;
    case HERO_STATE_GRAPPLE_HANG:
        ApproachValue((s32)&g_hero.tether_radius, g_hero.grapple_target_radius, 0.16666667f);
        qcopy(g_hero.motion.velocity, g_hero.motion.displacement);
        FastVecScale((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.9f);
        g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - 0.004166667f);
        qcopy(vec_00, g_hero.grapple_target->position);
        g_hero.grapple_distance = fast_vec_dist((s32)g_hero.motion.pos, (s32)((VecQuad*)vec_00));
        FastVecAdd((s32) ((VecQuad*)vec_10), (s32)g_hero.motion.pos, (s32)g_hero.motion.velocity);
        FastVecSub((s32) ((VecQuad*)vec_30), (s32) ((VecQuad*)vec_10), (s32)((VecQuad*)vec_00));
        vec_scale_to_length((s32) ((VecQuad*)vec_30), (s32) ((VecQuad*)vec_30), g_hero.tether_radius);
        FastVecAdd((s32) ((VecQuad*)vec_20), (s32)((VecQuad*)vec_00), (s32) ((VecQuad*)vec_30));
        FastVecSub((s32)g_hero.motion.velocity, (s32) ((VecQuad*)vec_20), (s32)g_hero.motion.pos);
        break;
    case HERO_STATE_GRAPPLE_SWING:
        if ((g_hero.anim_flags & 2) && ((ptr_21->next_seq) == 0x34)) {
            set_hero_animation(0x35, 0xA, 12.0f);
            g_hero.anim_speed = 0.3f;
        }
        ptr_51 = g_hero.swing_target_moby;
        float_92 = g_hero.motion.velocity[2];
        if (ptr_51 != 0) {
            ptr_47 = (ptr_51->pvars);
            if ((ptr_47 != 0) && ((*(s32*)((s8 *)(ptr_47) + 0x34)) != 0)) {
                float_148 = (ptr_51->rot[2]);
                if (FastDiffRots(float_148, g_hero.motion.rot[2]) > 90.0f) {
                    float_148 = FastAddRotations(float_148, 3.1415927f);
                }
                math_approach_with_velocity((s32) &g_hero.swing_yaw, float_148, (s32) &g_hero.swing_yaw_vel, 0.02f, 0.3f, 0.0f, 0);
            }
        }
        g_hero.motion.move_yaw = (f32) g_hero.swing_yaw;
        hero_steer_heading(0, 0.02f, 0.3f, 0.078539826f);
        FastVecSub((s32)((VecQuad*)vec_00), (s32) g_hero.swing_target_moby->position, (s32) g_hero.motion.pos);
        vec_scale_to_length((s32)((VecQuad*)vec_00), (s32)((VecQuad*)vec_00), 1.0f);
        if (vec_00[2] < 0.23f) {
            vec_00[2] = 0.23f;
        }
        vec_clear_128((s32) ((VecQuad*)vec_20));
        vec_20[2] = g_hero.motion.rot[2];
        euler_to_matrix((s32) ((VecQuad*)vec_40), (s32) ((VecQuad*)vec_20));
        matrix_from_basis_rows((s32) ((VecQuad*)mat_80), (s32) ((VecQuad*)vec_40));
        transform_vector((s32)((VecQuad*)vec_00), (s32)((VecQuad*)vec_00), (s32) ((VecQuad*)mat_80));
        vec_10[0] = -fast_arc_tan(square_root((vec_00[0] * vec_00[0]) + (vec_00[2] * vec_00[2])), vec_00[1]);
        float_40 = fast_arc_tan(vec_00[2], vec_00[0]);
        vec_10[1] = float_40;
        math_approach_with_velocity((s32) &g_hero.motion.rot[1], float_40, (s32) &g_hero.motion.rot_spring_vel[1], 0.04f, 0.2f, 0.15998854f, 0);
        math_approach_with_velocity((s32) g_hero.motion.rot, vec_10[0], (s32) g_hero.motion.rot_spring_vel, 0.04f, 0.2f, 0.15998854f, 0);
        int_72 = g_hero.motion.pos[2] < (*(f32*)((s8 *)((char *)g_hero.swing_target_moby) + 0x18));
        if (g_hero.swing_hooked != 0) {
            if ((int_72 != 0) && (g_hero.state_timer >= 0x29) && (g_hero.stick_magnitude > 0.25f)) {
                hero_resolve_stick_direction(1.0f, 0);
                float_149 = g_hero.stick_magnitude * 0.0035f;
                if (float_149 > 0.083333336f) {
                    float_149 = 0.083333336f;
                }
                vec_30[0] = FastCos(g_hero.motion.move_yaw) * float_149;
                float_41 = FastSin(g_hero.motion.move_yaw) * float_149;
                ptr_9 = g_hero.motion.velocity;
                (*(s32*)&vec_30[2]) = 0;
                vec_30[1] = float_41;
                FastVecAdd((s32) ptr_9, (s32) ptr_9, (s32) ((VecQuad*)vec_30));
            }
            if (g_hero.swing_hooked != 0) {
                ptr_38 = &g_hero.motion;
                if ((vec_distance_xy((s32) ptr_38, (s32) g_hero.swing_target_moby->position) < (g_hero.swing_rest_length * 1.57f)) || (g_hero.ground_distance > 1.5f)) {
                    ptr_30 = g_hero.motion.velocity;
                    hero_apply_mode_transform((s32) ptr_30, (s32) g_hero.motion.displacement, 0.011111111f);
                    if ((g_hero.swing_entry_push != 0) && (cam_get_view_space_height((s32) ptr_30) > 0.0f)) {
                        FastVecSub((s32) ((VecQuad*)vec_30), (s32) ptr_38, (s32) g_hero.swing_target_moby->position);
                        hero_apply_mode_transform((s32) ptr_30, (s32) ptr_30, 0.015833333f);
                    }
                }
                float_79 = FastVecLength((s32)g_hero.motion.velocity) * 0.00025f;
                FastVecScale((s32) ((VecQuad*)vec_30), (s32)g_hero.motion.velocity, -1.0f);
                vec_scale_to_length((s32) ((VecQuad*)vec_30), (s32) ((VecQuad*)vec_30), float_79);
                FastVecAdd((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, (s32) ((VecQuad*)vec_30));
            }
        }
        ptr_48 = g_hero.swing_target_moby;
        if (ptr_48 != 0) {
            ptr_22 = (*(void**)((s8 *)(ptr_48) + 0x68));
            ptr_31 = g_hero.motion.velocity;
            if (ptr_22 != 0) {
                float_42 = FastVecLength((s32) ptr_31);
                float_43 = (*(f32*)((s8 *)(ptr_22) + 0xC));
                float_6 = float_42;
                if (float_43 < float_42) {
                    ApproachValue((s32) &float_6, float_43, 0.004166667f);
                    vec_scale_to_length((s32) ptr_31, (s32) ptr_31, float_6);
                }
            }
        }
        float_14 = FastAddRotations(g_hero.motion.rot[2], -1.5707965f);
        ptr_44 = &g_hero.motion;
        ptr_43 = g_hero.motion.velocity;
        vec_d0[0] = FastCos(float_14) * 0.15f;
        float_15 = FastSin(float_14) * 0.15f;
        (*(s32*)&vec_d0[2]) = 0;
        vec_d0[1] = float_15;
        FastVecAdd((s32) vec_d0, (s32) vec_d0, (s32) ptr_44);
        FastVecAdd((s32) ((VecQuad*)vec_30), (s32) vec_d0, (s32) ptr_43);
        FastVecSub((s32) ((VecQuad*)vec_c0), (s32) ((VecQuad*)vec_30), (s32) g_hero.swing_target_moby->position);
        vec_scale_to_length((s32) ((VecQuad*)vec_c0), (s32) ((VecQuad*)vec_c0), g_hero.swing_length);
        FastVecAdd((s32) ((VecQuad*)vec_30), (s32) g_hero.swing_target_moby->position, (s32) ((VecQuad*)vec_c0));
        FastVecSub((s32) ptr_43, (s32) ((VecQuad*)vec_30), (s32) vec_d0);
        float_80 = g_hero.swing_length;
        math_spring_float_to_goal((s32) &g_hero.swing_length, (s32) &g_hero.swing_length_vel, g_hero.swing_rest_length, g_hero.swing_rope_spring_k, g_hero.swing_rope_damping, g_hero.swing_rope_max_speed);
        float_81 = g_hero.swing_length - float_80;
        if (g_hero.swing_length < FastVecLength((s32) ((VecQuad*)vec_c0))) {
            vec_scale_to_length((s32) ((VecQuad*)vec_c0), (s32) ((VecQuad*)vec_c0), float_81);
            FastVecAdd((s32) ptr_44, (s32) ptr_44, (s32) ((VecQuad*)vec_c0));
        }
        if ((g_hero.swing_entry_push != 0) && (int_72 != 0)) {
            min2B = 0.23333335f;
            float_16 = vec_length_xy((s32) ptr_43);
            float_7 = float_16;
            if (float_16 < min2B) {
                math_spring_float_to_goal((s32) &float_7, (s32) &g_hero.swing_push_speed, min2B, 0.047f, 0.3f, 0.0f);
                vec_30[0] = FastCos(g_hero.swing_yaw) * g_hero.swing_push_speed;
                float_17 = FastSin(g_hero.swing_yaw);
                vec_30[2] = 0.0f;
                vec_30[1] = float_17 * g_hero.swing_push_speed;
                FastVecAdd((s32) ptr_43, (s32) ptr_43, (s32) ((VecQuad*)vec_30));
            }
        }
        if ((g_hero.swing_hooked != 0) && (g_hero.air_frames != 0) && (((float_92 < 0.0f) && (g_hero.motion.velocity[2] > 0.0f)) || (g_hero.swing_anim_dir != 0))) {
            g_hero.swing_entry_push = 0;
            float_82 = square_root(g_hero.swing_rest_length / g_hero.swing_gravity) * 3.1415927f;
            short_2 = g_hero.swing_anim_dir;
            if (short_2 != 0) {
                int_75 = short_2 == 1;
            } else {
                (*(VecQuad*)vec_30) = *(VecQuad *)g_hero.motion.displacement;
                int_75 = hero_get_speed_along_forward((s32) ((VecQuad*)vec_30)) > 0.0f;
            }
            if (int_75 != 0) {
                if ((ptr_21->next_seq) != 0x35) {
                    set_hero_animation(0x35, 6, 17.0f);
                    g_hero.swing_anim_dir = 1;
                } else {
                    ptr_49 = g_hero.moby;
                    if ((ptr_49->seq) == (ptr_49->next_seq)) {
                        AdjustHeroAnimationSpeedForTargetFrame(42.0f, float_82, 0.5f, -1.0f);
                        g_hero.swing_anim_dir = 0;
                    }
                }
            } else if ((ptr_21->next_seq) != 0x35) {
                set_hero_animation(0x35, 0x15, 9.0f);
                g_hero.swing_anim_dir = 2;
            } else {
                ptr_45 = g_hero.moby;
                if ((ptr_45->seq) == (ptr_45->next_seq)) {
                    AdjustHeroAnimationSpeedForTargetFrame(12.0f, float_82, 0.5f, -1.0f);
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
            int_19 = (s32)g_hero.melee_target;
            if (int_19 != 0) {
                float_62 = vec_distance_xy((s32) g_hero.motion.pos, int_19 + 0x10);
                int_81 = 0;
                if ((g_hero.on_quicksand != 0) || (g_hero.on_deadly_ground != 0) || (g_hero.on_burning_ground != 0)) {
                    int_81 = 1;
                }
                if (((float_62 > 2.0f) && (float_62 < 5.0f)) || (int_81 != 0)) {
                    g_hero.target_speed = 0.075f;
                }
                hero_approach_speed(0.0011111111f, 0.0011111111f);
                g_hero.motion.velocity[0] = (f32) (FastCos(g_hero.motion.rot[2]) * g_hero.ground_speed);
                g_hero.motion.velocity[1] = (f32) (FastSin(g_hero.motion.rot[2]) * g_hero.ground_speed);
            } else {
                hero_approach_speed(0.00055555557f, 0.00055555557f);
                ptr_10 = g_hero.motion.velocity;
                cam_set_view_space_vector_length((s32) ptr_10, (s32) ptr_10, g_hero.ground_speed);
            }
        } else {
            int_70 = 0;
            if ((*(s64 *)&g_hero.ground_type & (0xFFFFULL << 40)) || (g_hero.on_deadly_ground != 0) || (g_hero.ground_distance > 4.0f)) {
                int_70 = 1;
            }
            int_20 = (s32)g_hero.melee_target;
            if (int_20 != 0) {
                FastVecSub((s32)((VecQuad*)vec_00), int_20 + 0x10, (s32) g_hero.motion.pos);
                float_18 = cam_get_view_space_vector_length((s32)((VecQuad*)vec_00));
                if (((float_18 > 2.0f) && (float_18 < 5.0f)) || (int_70 != 0)) {
                    g_hero.target_speed = 0.075f;
                }
                hero_approach_speed(0.0069444445f, 0.0069444445f);
                vec_scale_to_length((s32) ((VecQuad*)vec_10), (s32)((u8 *)&g_hero), g_hero.ground_speed);
                cam_set_view_space_vector_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0f);
                FastVecAdd((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, (s32) ((VecQuad*)vec_10));
            } else {
                if ((int_70 != 0) && (g_hero.state_timer < 0x46)) {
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
        float_63 = g_hero.ground_distance;
        float_155 = 0.12833333f;
        if (float_63 > 2.25f) {
            float_155 = 0.064166665f;
        } else if (float_63 > 1.8f) {
            float_155 = 0.08983333f;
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
            g_hero.item_hold_up_timer = 0x32;
            if (g_hero_override_flag != 0) {
                ((HeroView *)g_hero_l08_extra_state)->f[0x180/4] = 0.1f;
                ((HeroView *)g_hero_l08_extra_state)->i[0x188/4] = 0x1E;
                g_hero.charge_hit_timer = 0x23;
                ((HeroView *)g_hero_l08_extra_state)->i[0x16C/4] = 0;
            }
        }
        int_42 = g_hero.state_timer;
        lim3 = 0xE;
        if (int_42 < 9) {
            ptr_23 = g_hero.motion.velocity;
            float_8 = cam_get_view_space_height((s32) ptr_23);
            ApproachValue((s32) &float_8, float_155, 0.041666668f);
            cam_set_view_space_height((s32) ptr_23, (s32) ptr_23, float_8);
        } else if (int_42 > lim3) {
            ptr_32 = g_hero.motion.velocity;
            hero_apply_mode_transform((s32) ptr_32, (s32) ptr_32, 0.036111113f);
            if (cam_get_view_space_height((s32) ptr_32) < 0.0f) {
                g_hero.slam_descending = 1.0f;
            }
            float_150 = -0.6166667f;
            if (g_hero_l08_input_blocked != 0) {
                float_150 = -1.1666667f;
            }
            if (cam_get_view_space_height((s32) ptr_32) < float_150) {
                cam_set_view_space_height((s32) ptr_32, (s32) ptr_32, float_150);
            }
        }
        break;
    case HERO_STATE_WRENCH_THROW:
    case HERO_STATE_AIMED_ATTACK:
        g_hero.target_speed = 0.0f;
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_l08_state_table[g_hero.attack_record].w[0x18/4])) {
            *(s8 *)((char *)&g_hero + 0x1239) = 2;
        }
        int_63 = (g_hero.state.prev == HERO_STATE_LOOK) && (g_hero.state.prev_timer >= 0x15);
        if (int_63 == 0) {
            if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
                int_71 = 0;
                if (g_hero.gravity_mode != HERO_GRAVITY_WORLD_DOWN) {
                    ptr_24 = g_hero.melee_target_dir;
                    float_151 = hero_get_direction_angle_delta((s32) ptr_24, 0);
                    float_109 = hero_get_direction_angle_delta((s32) ptr_24, 1);
                } else {
                    float_151 = fast_subtract_rotations(g_hero.attack_target_yaw, g_hero.motion.rot[2]);
                    float_109 = math_shortest_angle_delta(1, g_hero.attack_target_yaw, g_hero.motion.rot[2]);
                }
                if (float_109 < 4.3633237f) {
                    int_71 = 1;
                }
                if (float_151 > 0.0f) {
                    g_hero.anim_speed = (f32) (1.0f / (float_109 + 1.0f));
                }
                g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
                qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
                if (int_71 != 0) {
                    hero_steer_heading(1, 0.057f, 0.2f, 0.2821616f);
                } else {
                    hero_steer_heading(0, 0.057f, 0.2f, 0.2821616f);
                }
            } else {
                    int_64 = 1;
                    if ((g_hero.state.current == HERO_STATE_AIMED_ATTACK) && (g_hero.state_timer >= 0xC)) {
                        int_64 = 0;
                    } else if ((g_hero.anim_changing == 0) && (g_hero.anim_frame > 6.0f)) {
                        int_64 = 0;
                    }
                    if (int_64 != 0) {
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
                float_156 = 0.041666668f;
                float_83 = FastAddRotations(g_hero.motion.rot[2], 3.1415927f);
                if ((*(s32*)&g_pad_pressed_flags) & 8) {
                    float_156 = 0.050000004f;
                }
                g_hero.motion.velocity[0] = (f32) (g_hero.motion.velocity[0] + (FastCos(float_83) * float_156));
                g_hero.motion.velocity[1] = (f32) (g_hero.motion.velocity[1] + (FastSin(float_83) * float_156));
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
    case HERO_STATE_WRENCH_COMBO:
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_l08_state_table[g_hero.attack_record].w[0x20/4])) {
            *(s8 *)((char *)&g_hero + 0x1239) = 2;
        }
        if (g_hero.on_ice_ground != 0) {
            hero_steer_reference_point();
            break;
        }
        int_21 = (s32)g_hero.melee_target;
        g_hero.target_speed = 0.0f;
        ptr_39 = (g_hero.attack_record * 0x2C) + (s32)g_hero_l08_state_table;
        if ((int_21 != 0) && (g_hero.state_timer < 4)) {
            ptr_33 = &g_hero.motion;
            float_119 = vec_distance_xy(int_21 + 0x10, (s32) ptr_33);
            if ((*(s32*)&g_hero_l08_input_blocked) != 0) {
                float_119 = fast_vec_dist((s32)g_hero.melee_target + 0x10, (s32) ptr_33);
            }
            float_119 = float_119 - 0.5f;
            if (float_119 < 0.0f) {
                float_119 = 0.0f;
            }
            int_43 = (*(s32*)((s8 *)(ptr_39) + 4));
            if (int_43 == 0) {
                float_110 = 0.75f;
                float_157 = 0.8f;
                float_162 = 4.0f;
            } else if (int_43 == 1) {
                float_110 = 0.6f;
                float_157 = 1.7f;
                float_162 = 4.0f;
            } else {
                float_110 = 1.3f;
                float_157 = 1.7f;
                float_162 = 1.9f;
            }
            float_84 = float_119 - float_110;
            if (math_fabs(float_84) < (float_157 + 3.0f)) {
                float_121 = float_84 * 1.1111112f;
                if (float_162 < float_121) {
                    float_121 = float_162;
                }
                if (float_121 > 1.0f) {
                    g_hero.speed_scale = float_121;
                }
            }
        }
        int_44 = (*(s32*)((s8 *)(ptr_39) + 4));
        switch (int_44) {
        case 0:
            if (g_hero.anim_frame < 18.0f) {
                g_hero.target_speed = g_hero.speed_scale * 0.07333334f;
            }
            break;
        case 1:
            float_64 = g_hero.anim_frame;
            if ((g_hero.anim_changing != 0) || (float_64 < 9.0f)) {
                if (float_64 > 8.0f) {
                    g_hero.target_speed = g_hero.speed_scale * 0.050000004f;
                } else if (float_64 > 7.0f) {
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
            float_111 = hero_get_direction_angle_delta((s32)g_hero.melee_target_dir, 0);
        } else {
            float_111 = fast_subtract_rotations(g_hero.attack_target_yaw, g_hero.motion.rot[2]);
        }
        float_65 = math_fabs(float_111);
        if (((*(s32*)((s8 *)(ptr_39) + 4)) == 1) && (float_111 > 0.0f)) {
            g_hero.anim_speed = (f32) (1.0f / (float_65 + 1.0f));
        }
        g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
        qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
        hero_steer_heading(0, 0.05f, 0.2f, 0.2821616f);
    } else {
        int_82 = 1;
        if (((*(s32*)((s8 *)(ptr_39) + 4)) == 1) && (g_hero.anim_changing == 0) && (g_hero.anim_frame > 7.0f)) {
            int_82 = 0;
        }
        if (int_82 != 0) {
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
            ptr_11 = g_hero.motion.velocity;
            hero_apply_mode_transform((s32) ptr_11, (s32) ptr_11, 0.015000001f);
        }
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
            break;
    case HERO_STATE_WALL_BONK:
        ApproachValue((s32)&g_hero.ground_speed, 0.0f, 0.006666667f);
        if ((*(s32*)&g_hero_l08_input_blocked) != 0) {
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
    case HERO_STATE_WALLOPER_ATTACK:
        if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
            g_hero.motion.move_yaw = g_hero.attack_target_yaw;
            hero_steer_heading(0, 0.05f, 0.2f, 0.2821616f);
        } else if (g_hero.state_timer < 4) {
            hero_l00_select_aim_target(11.0f, 0.8726647f, -1.0f);
        }
        lim = 0xA;
        lim2 = 0x12;
        int_45 = g_hero.state_timer;
        g_hero.target_speed = 0.0f;
        if (int_45 > lim) {
            if (int_45 < 0x12) {
                g_hero.target_speed = 0.3f;
            }
        }
        if ((g_hero.state_timer == 8) && (g_hero.motion.platform_speed < 0.33333334f)) {
            ptr_25 = (char *)&g_hero + 0x18E0;
            level_init_pending_slot((s32) g_hero.moby, (s32) ptr_25);
            level_append_record_to_table((s32) ptr_25, 0x30, 2, 0.0f);
            level_append_record_to_table((s32) ptr_25, 0x17, 4, 0.0f);
            level_append_record_to_table((s32) ptr_25, 0xC, 6, 0.0f);
        }
        sel1F = (g_hero.state_timer > lim2) ? 5 : 0;
        moby_update_transform_history_followers((s32) ((char *)&g_hero + 0x18E0), sel1F);
        if (g_hero.on_ice_ground != 0) {
            int_46 = g_hero.state_timer;
            if ((int_46 > lim) && (int_46 < 0x11) && (g_hero.motion.forward_speed < 0.14166668f)) {
                g_hero.motion.velocity[0] = (f32) (g_hero.motion.velocity[0] + (FastCos(g_hero.motion.rot[2]) * 0.020000001f));
                g_hero.motion.velocity[1] = (f32) (g_hero.motion.velocity[1] + (FastSin(g_hero.motion.rot[2]) * 0.020000001f));
                qcopy(g_hero.motion.resolved_velocity_xy, g_hero.motion.velocity);
            }
            hero_steer_reference_point();
        } else {
            if (g_hero.state_timer > lim) {
                hero_approach_speed(0.05277778f, 0.025f);
            }
            if (g_hero.heading_locked != 0) {
                hero_compute_push_direction(g_hero.attack_target_yaw);
            } else {
                hero_compute_push_direction(99999.0f);
            }
        }
        if (g_hero.state.current == HERO_STATE_WALLOPER_ATTACK) {
            int_47 = g_hero.state_timer;
            if ((int_47 > lim) && (int_47 < 0x16)) {
                ptr_40 = g_hero.items[0].moby;
                if (ptr_40 != 0) {
                    ptr_34 = &g_hero.motion;
                    vec_30[0] = 2.0f * FastCos(g_hero.motion.rot[2]);
                    vec_30[1] = 2.0f * FastSin(g_hero.motion.rot[2]);
                    vec_30[2] = 1.3f;
                    make_hit_descriptor((s32)((VecQuad*)vec_00), (s32) g_hero.moby, 0x30000, 3.0f, (s32) ((VecQuad*)vec_30));
                    (*(u8*)((u8*)vec_10+9)) = 3;
                    vec_00[3] = HIT_PUSH_MARK;
                    (*(u8*)((u8*)vec_10+8)) = 0;
                    float_90 = g_hero.motion.rot[2];
                    (*(u16*)((u8*)vec_10+10)) = (*(u16*)((s8 *)(ptr_40) + 0xAA));
                    vec_40[0] = FastCos(float_90) * 0.8f;
                    float_19 = FastSin(float_90) * 0.8f;
                    vec_40[2] = 0.55f;
                    vec_40[1] = float_19;
                    FastVecAdd((s32) vec_40, (s32) vec_40, (s32) ptr_34);
                    part_emit_effects_at_nearby_mobys((s32) ptr_40, coll_process_hit(0.8f, (s32) vec_40, 0, (s32) ptr_40, (s32)((VecQuad*)vec_00)));
                    float_90 = FastAddRotations(g_hero.motion.rot[2], -0.8726647f);
                    vec_40[0] = FastCos(float_90) * 0.8f;
                    float_21 = FastSin(float_90) * 0.8f;
                    vec_40[2] = 0.55f;
                    vec_40[1] = float_21;
                    FastVecAdd((s32) vec_40, (s32) vec_40, (s32) ptr_34);
                    part_emit_effects_at_nearby_mobys((s32) ptr_40, coll_process_hit(0.8f, (s32) vec_40, 0, (s32) g_hero.moby, (s32)((VecQuad*)vec_00)));
                    float_90 = FastAddRotations(g_hero.motion.rot[2], 0.8726647f);
                    vec_40[0] = FastCos(float_90) * 0.8f;
                    float_23 = FastSin(float_90) * 0.8f;
                    vec_40[2] = 0.55f;
                    vec_40[1] = float_23;
                    FastVecAdd((s32) vec_40, (s32) vec_40, (s32) ptr_34);
                    part_emit_effects_at_nearby_mobys((s32) ptr_40, coll_process_hit(0.8f, (s32) vec_40, 0, (s32) ptr_40, (s32)((VecQuad*)vec_00)));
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
    case HERO_STATE_GLOVE_THROW:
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
    case HERO_STATE_RUN:
    case HERO_STATE_WADE:
        int_58 = 0;
        if ((g_hero.in_water != 0) && (g_hero.water_depth < 0.25f)) {
            int_58 = 1;
        }
        if ((g_hero.wading != 0) || (int_58 != 0)) {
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
            float_85 = ReadPadFloatHistory(1);
            if ((FastDiffRots(float_85, ReadPadFloatHistory(7)) > 1.9198624f) && (math_fabs(g_hero.motion.yaw_error) > 1.2217306f) && (g_hero.stick_magnitude == 1.0f)) {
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
            pA60 = g_hero.move_impulse;
            hero_build_move_impulse(0.7f, 0.0f);
            (*(VecQuad*)vec_00) = *(VecQuad *)g_hero.move_impulse;
            float_66 = g_hero.target_speed + hero_get_speed_along_forward((s32)((VecQuad*)vec_00));
            g_hero.target_speed = float_66;
            if (float_66 < 0.011666667f) {
                g_hero.target_speed = 0.011666667f;
            }
            vec_clear_128((s32) pA60);
        }
        float_152 = 1.0f;
        if (g_hero.locked_on != 0) {
            hero_update_turn_from_anim();
        } else {
            g_hero.lock_yaw = (f32) g_hero.motion.rot[2];
            qcopy(g_hero.items[6].lock_dir, g_hero.rot_matrix);
            if ((g_hero.state.step == 1) && (g_hero.run_quick_turn == 0) && (g_hero.item_anim_held == 0)) {
                hero_steer_heading(0, 0.02f, 0.17f, 0.16580631f);
            } else {
                float_94 = math_fabs(g_hero.motion.yaw_error);
                if (((g_hero.stick_magnitude < 0.9f) || ((g_hero.item_anim_held != 0) && (g_hero.run_quick_turn == 0))) && (float_94 > 0.78539824f)) {
                    float_152 = 0.0f;
                }
                hero_set_turn_rates();
            }
        }
        hero_apply_mode_pose_offsets();
        UpdateHeroLeanAndSwayParameters();
        if (g_hero.run_quick_turn != 0) {
            float_166 = 0.09916667f - (math_fabs(g_hero.motion.yaw_error) * 0.029178405f);
            if (float_166 < 0.0f) {
                float_166 = 0.0f;
            }
            if (float_166 < g_hero.target_speed) {
                g_hero.target_speed = float_166;
            }
        }
        k005 = float_152 * 0.005f;
        float_153 = 0.0055555557f;
        if (g_hero.run_quick_turn != 0) {
            float_138 = 2.617994f - g_hero.motion.yaw_error;
            if (float_138 > 1.0f) {
                float_138 = 1.0f;
            }
            if (float_138 < 0.2f) {
                float_138 = 0.2f;
            }
            float_153 = 0.004722222f;
            g_hero.target_speed = (f32) (g_hero.target_speed * float_138);
        }
        float_95 = math_fabs(g_hero.motion.yaw_error);
        if ((g_hero.stick_magnitude < 0.75f) && (float_95 > 0.6108653f)) {
            float_139 = 1.0f - (float_95 * 0.4f);
            if (float_139 < 0.0f) {
                float_139 = 0.0f;
            }
            g_hero.target_speed = (f32) (g_hero.target_speed * float_139);
        }
        hero_approach_speed(k005, float_153);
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
    case HERO_STATE_CHARGE_BOOTS:
        snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        hero_resolve_stick_direction(1.0f, 0);
        g_hero.target_speed = 0.19166668f;
        pad_clamp_stick_to_unit_range((s32)((VecQuad*)vec_00), (s32) ((char *)&g_hero + 0x9F0), 0.17f);
        float_158 = (g_hero.stick_magnitude * 0.020362178f) * vec_00[0];
        if ((*(s32*)&g_hero_l08_input_blocked) == 0) {
            if (g_hero.state_timer < 0x3C) {
                float_158 *= 0.1f;
                g_hero.target_speed = 0.5f;
            }
        }
        if (g_hero.stick_magnitude > 0.2f) {
            hero_rotate_matrix(0.0f, 0.0f, float_158);
        }
        hero_approach_speed(0.027777778f, 0.004166667f);
        hero_compute_push_direction(99999.0f);
        if ((*(s32*)&g_hero_l08_input_blocked) != 0) {
            qcopy(vec_10, g_hero.ground_point);
            hero_apply_mode_transform_reversed((s32) ((VecQuad*)vec_10), (s32) ((VecQuad*)vec_10), 0.17f);
            vec_spring_to_target((s32) g_hero.motion.pos, (s32) ((VecQuad*)vec_10), (s32) ((char *)&g_hero + 0xA00), 0.04f, 0.3f, 0.125f);
        } else {
            math_spring_float_to_goal((s32) &g_hero.motion.pos[2], (s32) ((char *)&g_hero + 0xA00), g_hero.ground_z + 0.17f, 0.04f, 0.3f, 0.125f);
        }
        FastVecScale((s32) ((VecQuad*)vec_10), (s32)g_hero.motion.displacement, 3.0f);
        FastVecAdd((s32) ((VecQuad*)vec_10), (s32) ((VecQuad*)vec_10), (s32)g_hero.motion.body_center);
        int_32 = coll_process_hit(0.57f, (s32) ((VecQuad*)vec_10), 0, (s32) g_hero.moby, 0);
        if (int_32 != 0) {
            FastVecScale((s32) ((VecQuad*)vec_20), (s32)g_hero.motion.displacement, 7.0f);
            for (int_67 = 0; int_67 < int_32; int_67++) {
                if (moby_is_in_special_class_range(((s32 *)g_impact_l08_moby_list)[int_67]) != 0) {
                    moby_queue_hit(((s32 *)g_impact_l08_moby_list)[int_67], (s32) g_hero.moby, 0x10000, (s32) &g_hero.motion, (s32) ((VecQuad*)vec_20), 1.0f);
                }
            }
        }
        cam_set_limits_first(0.017f, 0.3f);
        cam_set_limits_third(0.025f, 0.3f);
        cam_set_limits_fourth(0.03f, 0.27f);
        float_167 = float_158 * 27.0f;
        if (float_167 > 1.7f) {
            float_167 = 1.7f;
        } else if (float_167 < -1.7f) {
            float_167 = -1.7f;
        }
        float_24 = float_167 * 0.5f;
        ((HeroView *)g_hero_l08_state_copy)->f[0x60/4] = (f32) -float_167;
        ((HeroView *)g_hero_l08_state_copy)->f[0x278/4] = float_24;
        ((HeroView *)g_hero_l08_state_copy)->f[0x1C8/4] = float_24;
        break;
    case HERO_STATE_ICE_RUN:
        hero_steer_reference_point();
        cam_set_limits_first(0.04f, 0.2f);
        cam_set_limits_second(0.04f, 0.2f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        byte_3 = (ptr_21->next_seq);
        if (byte_3 == 0x37) {
            float_112 = 1.4f;
            float_154 = g_hero.motion.yaw_error;
            if ((float_154 > 1.4f) || (float_112 = -1.4f, (float_154 < -1.4f))) {
                float_154 = float_112;
            }
            ((HeroView *)g_hero_l08_state_copy)->f[0x60/4] = (f32) (float_154 * -0.14f);
            ((HeroView *)g_hero_l08_state_copy)->f[0x118/4] = (f32) (float_154 * 0.3f);
            ((HeroView *)g_hero_l08_state_copy)->f[0x1C0/4] = (f32) (float_154 * -0.22f);
            ((HeroView *)g_hero_l08_state_copy)->f[0x278/4] = (f32) (float_154 * 0.4f);
            ((HeroView *)g_hero_l08_state_copy)->f[0x274/4] = (f32) (math_fabs(float_154) * -0.09f);
            ((HeroView *)g_hero_l08_state_copy)->f[0x270/4] = (f32) (math_fabs(float_154) * 0.08f);
        } else if (byte_3 == 0x66) {
            float_91 = FastAddRotations(fast_subtract_rotations(fast_arc_tan(g_hero.motion.displacement[0], g_hero.motion.displacement[1]), g_hero.motion.rot[2]), 3.1415927f);
            float_159 = g_hero.motion.flat_speed * 6.9813175f;
            if (float_159 > 0.43633235f) {
                float_159 = 0.43633235f;
            }
            float_68 = FastCos(float_91) * float_159;
            float_25 = -FastSin(float_91);
            ((HeroView *)g_hero_l08_state_copy)->f[0x114/4] = float_68;
            ((HeroView *)g_hero_l08_state_copy)->f[0x110/4] = (f32) (float_25 * float_159);
        }
        if (g_hero.air_frames != 0) {
            float_122 = 0.0069444445f;
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32) g_hero.motion.displacement, float_122);
        } else {
            g_hero.motion.velocity[2] = 0.0f;
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.041666668f);
            break;
        }
        break;
    case HERO_STATE_LEDGE_HANG_ENTRY:
    case HERO_STATE_LEDGE_HANG:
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
    case HERO_STATE_LEDGE_SHIMMY_POSITIVE_YAW:
    case HERO_STATE_LEDGE_SHIMMY_NEGATIVE_YAW:
        FastVecSub((s32)g_hero.motion.move_dir, (s32)g_hero.ledge_hang_pos, (s32)g_hero.unk_550);
        g_hero.motion.move_yaw = fast_arc_tan(g_hero.motion.move_dir[0], g_hero.motion.move_dir[1]);
        hero_steer_heading(0, 0.02f, 0.2f, 0.078539826f);
        FastVecSub((s32) ((VecQuad*)vec_60), (s32)g_hero.ledge_hang_pos, (s32)g_hero.unk_550);
        vec_clear_128((s32)g_hero.motion.velocity);
        if (g_hero.state.current == HERO_STATE_LEDGE_SHIMMY_POSITIVE_YAW) {
            FastVecCross((s32) vec_40, (s32)g_hero.gravity_dir, (s32) ((VecQuad*)vec_60));
        } else {
            FastVecCross((s32) vec_40, (s32) ((VecQuad*)vec_60), (s32)g_hero.gravity_dir);
        }
        vec_scale_to_length((s32) vec_40, (s32) vec_40, 0.2f);
        FastVecAdd((s32) vec_50, (s32)g_hero.motion.pos, (s32) vec_40);
        if ((ProbeLedgeGrab((s32)&g_hero.motion, (s32)g_hero.motion.rot, 0) != 0) && (ProbeLedgeGrab((s32) vec_50, (s32)g_hero.motion.rot, (s32)((VecQuad*)vec_00)) != 0)) {
            FastVecSub((s32)g_hero.motion.velocity, (s32)((VecQuad*)vec_00), (s32)g_hero.motion.pos);
            int_79 = FloatToInt(g_hero.anim_frame) * 4;
            int_83 = (s32)g_hero_state_table_b;
            vec_scale_to_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, *(f32*)(int_79 + int_83) * 0.5f);
        }
        break;
    case HERO_STATE_SLIP:
        g_hero.motion.move_yaw = g_hero.downhill_yaw;
        g_hero.target_speed = 0.09166667f;
        ApproachHeroVelocity(0.0069444445f);
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.005f);
        break;
    case HERO_STATE_FALL:
    case HERO_STATE_GRAPPLE_SWING_FALL:
        if (g_hero.state.current == HERO_STATE_GRAPPLE_SWING_FALL) {
            float_124 = 0.0f;
            if (g_hero.ground_distance > 4.0f) {
                float_124 = 0.43633235f;
            }
            qcopy(vec_00, g_hero.motion.rot);
            math_approach_with_velocity((s32) &vec_00[1], float_124, (s32) &g_hero.motion.rot_spring_vel[1], 0.02f, 0.3f, 0.043633237f, 0);
            math_approach_with_velocity((s32)((VecQuad*)vec_00), 0.0f, (s32) g_hero.motion.rot_spring_vel, 0.02f, 0.3f, 0.043633237f, 0);
            hero_start_pose_offset(g_hero.motion.rot_spring_vel[0], g_hero.motion.rot_spring_vel[1], 0.0f);
            if (g_hero.ground_distance > 1.0f) {
                g_hero.state.step = 1;
            }
        }
        hero_update_target_speed();
        if (g_hero.move_lock_timer == 0) {
            hero_steer_airborne_by_state();
        }
        ptr_60 = g_hero.motion.velocity;
        hero_apply_mode_pose_offsets();
        hero_build_move_impulse(0.7f, 0.0f);
        hero_apply_mode_transform((s32) ptr_60, (s32) ptr_60, g_hero.fall_state_gravity);
        if (cam_get_view_space_height((s32) ptr_60) < -0.8333334f) {
            cam_set_view_space_height((s32) ptr_60, (s32) ptr_60, -0.8333334f);
        }
        break;
    case HERO_STATE_FATAL_FALL:
        g_hero.item_use_locked = 1;
        ptr_2 = g_hero.motion.velocity;
        ApproachValue((s32) &g_hero.fatal_fall_roll_rate, g_hero.pivot_rot_x_target, 0.0024240687f);
        ApproachValue((s32) &g_hero.fixed_pivot_rot_y, g_hero.fatal_fall_tumble_target_y, 0.0024240687f);
        hero_start_pose_offset(g_hero.fatal_fall_roll_rate, g_hero.fixed_pivot_rot_y, 0.0f);
        func_L00_002EE4D8((s32) ptr_2, (s32) ptr_2, vec_length_xy((s32) ptr_2) * 0.9f);
        hero_apply_mode_transform((s32) ptr_2, (s32) ptr_2, g_hero.fall_state_gravity);
        if (cam_get_view_space_height((s32) ptr_2) < -0.8333334f) {
            cam_set_view_space_height((s32) ptr_2, (s32) ptr_2, -0.8333334f);
        }
        break;
    case HERO_STATE_LEVITATOR:
        snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        ang82 = (f32) math_lerp_int(0x2D0, 0xB4, g_hero.levitator_power * 0.02f) * 0.00029088825f;
        gauge_popup_show(2, math_update_angle_and_blend((s32) ((char *)&g_hero + 0x5A0), 0x60FFFFFF, 0x40FFC0A0, ang82), 0, 1.0f - (g_hero.levitator_power * 0.02f));
        int_59 = (s32) ((PadDwords *)&g_pad_state)->held_pressed.l & PAD_CROSS;
        if (g_hero.levitator_power == 0.0f) {
            int_59 = 0;
        }
        if (int_59 != 0) {
            ApproachValue((s32) &g_hero.levitator_power, 0.0f, 0.1f);
            ptr_13 = g_hero.motion.velocity;
            cam_offset_point_in_view_space((s32) ptr_13, (s32) ptr_13, 0.025f);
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
        float_46 = cam_get_view_space_height((s32)g_hero.motion.velocity);
        if ((g_hero.levitator_power > 25.0f) && (g_hero.levitator_low_frames < 0x5A) && (float_46 < 0.0f) && (float_98 = g_hero.ground_distance, (float_98 < 1.2f))) {
            float_102 = (float_98 - 0.25f) * 1.0526315f;
            g_hero.levitator_low_frames = (s16) ((u16) g_hero.levitator_low_frames + 1);
            if (float_102 < 0.0f) {
                float_102 = 0.0f;
            }
            cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, float_46 * float_102);
            if (g_hero.ground_distance < 0.25f) {
                math_spring_float_to_goal((s32)&g_hero.motion.pos[2], (s32)&g_hero.levitator_power_vel, g_hero.ground_z + 0.25f, 0.027f, 0.3f, 0.083333336f);
            }
        } else if (float_46 > 0.0f) {
            g_hero.levitator_low_frames = 0;
        }
        (*(f32*)&g_view_l08_space_height) = cam_get_view_space_height((s32)g_hero.motion.velocity);
        hero_apply_mode_pose_offsets();
        hero_resolve_stick_direction(g_hero.stick_magnitude * 0.20000002f, 0);
        if (g_hero.stick_magnitude < 0.2f) {
            g_hero.motion.move_yaw = (f32) g_hero.motion.rot[2];
        }
        hero_steer_heading(0, 0.027f, 0.3f, g_hero.stick_magnitude * 0.087266475f);
        float_125 = 0.0013888889f;
        if (g_hero.stick_magnitude < 0.2f) {
            float_125 = 0.00055555557f;
        }
        ApproachHeroVelocity(float_125);
        break;
    case HERO_STATE_PACK_GLIDE:
        if (hero_slot_item_id(3) == ITEM_HELI_PACK) {
            int_26 = g_hero.sound_slots[4];
            if (int_26 != -1) {
                ptr_14 = VOICE_ROW(int_26);
                if ((((s32)ptr_14->voice.moby) == g_hero.moby) && ((ptr_14->voice.state) != VOICE_FREE)) {
                    snd_stop_voice(int_26);
                }
            }
            g_hero.sound_slots[4] = -1;
            snd_update_slot_object(3, (s32) g_hero.moby, 2);
        } else {
            int_27 = g_hero.sound_slots[3];
            if (int_27 != -1) {
                ptr_15 = VOICE_ROW(int_27);
                if ((((s32)ptr_15->voice.moby) == g_hero.moby) && ((ptr_15->voice.state) != VOICE_FREE)) {
                    snd_stop_voice(int_27);
                }
            }
            g_hero.sound_slots[3] = -1;
            snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        }
        float_163 = 0.050000004f;
        if (g_hero.items[3].item_id == ITEM_THRUSTER_PACK) {
            float_163 = 0.083333336f;
        }
        float_164 = 0.72f;
        float_53 = g_hero.glide_boost;
        if (g_hero.hover_active != 0) {
            float_163 = 0.12833333f;
            float_164 = 0.98640007f;
        }
        if (float_53 != 0.0f) {
            float_164 = float_53;
        }
        ptr_27 = g_hero.motion.velocity;
        float_12 = cam_get_view_space_height((s32) ptr_27);
        hero_resolve_stick_direction(float_163, 0);
        hero_steer_heading(0, 0.025f, 0.3f, 0.20943955f);
        hero_approach_speed(0.004166667f, 0.0019444445f);
        hero_compute_push_direction(99999.0f);
        hero_apply_mode_pose_offsets();
        cam_project_vector_onto_view_plane((s32) ptr_27, (s32) ptr_27);
        math_spring_float_to_goal((s32) &float_12, (s32) ((char *)&g_hero + 0xA98), -float_163 * float_164, 0.025f, 0.3f, 0.28333336f);
        hero_apply_mode_transform((s32) ptr_27, (s32) ptr_27, -float_12);
        float_47 = g_hero.motion.pos[2];
        if (float_47 < g_hero.smoothed_ground_z) {
            ApproachValue((s32) &g_hero.smoothed_ground_z, float_47, 0.06666667f);
        }
        ProbeHeroAirborneWallContact();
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
                hero_resolve_stick_direction(0.09916667f, 0);
            }
            hero_resolve_stick_direction(g_hero.air_stick_speed, 0);
        }
        if (g_hero.state.current == HERO_STATE_WATER_JUMP) {
            if (g_hero.state_timer == 0x14) {
                part_emit_hero_dust_and_debris(3, 0x10, 1);
                if (g_ripple_water_id != 0) {
                    RippleDisturb(g_ripple_water_id, g_ripple_water_param, 0, g_hero.motion.pos[0], g_hero.motion.pos[1], 0.4f, 0.35f);
                }
            }
            float_54 = g_hero.anim_frame;
            if ((float_54 >= 4.0f) && (float_54 <= 7.0f)) {
                EmitHeroRandomizedMotionEffects(7, 0, 0);
            }
        }
        short_1 = g_hero.takeoff_frame;
        int_23 = g_hero.state_timer;
        if (int_23 == short_1) {
            qcopy(g_hero.fall_look_point, g_hero.motion.pos);
        }
        if ((g_hero.frames_since_landing != 0) || ((int_23 < short_1) && (int_92 = g_hero.state.current, (int_92 != HERO_STATE_HIGH_JUMP)) && (int_92 != HERO_STATE_PACK_LONG_JUMP) && (int_92 != HERO_STATE_JUMP_12) && (int_92 != HERO_STATE_WALL_JUMP) && (int_92 != HERO_STATE_LEDGE_JUMP) && (int_92 != HERO_STATE_JUMP_137) && (int_92 != HERO_STATE_CLANK_LEDGE_JUMP))) {
            if (g_hero.jump_from_ice != 0) {
                hero_steer_reference_point();
                if ((g_hero.state.current == HERO_STATE_PACK_JUMP) && (g_hero.state_timer < 0xA) && (g_hero.motion.forward_speed < 0.116666675f)) {
                    g_hero.motion.velocity[0] = (f32) (g_hero.motion.velocity[0] + (FastCos(g_hero.motion.rot[2]) * 0.011666667f));
                    g_hero.motion.velocity[1] = (f32) (g_hero.motion.velocity[1] + (FastSin(g_hero.motion.rot[2]) * 0.011666667f));
                    qcopy(g_hero.motion.resolved_velocity_xy, g_hero.motion.velocity);
                }
            } else {
                hero_steer_heading(0, 0.015f, 0.2f, 0.2501639f);
                float_74 = g_hero.ground_speed;
                if ((u8) g_hero.frames_since_landing >= 2U) {
                    g_hero.ground_speed = (f32) (float_74 * 0.4f);
                }
                if (g_hero.locked_on != 0) {
                    hero_compute_push_direction(g_hero.lock_yaw);
                } else {
                    hero_compute_push_direction(99999.0f);
                }
                g_hero.ground_speed = float_74;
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
                    int_49 = g_hero.state_timer;
                    if (int_49 < (g_hero.takeoff_frame + 4)) {
                        cam_offset_point_by_side_direction((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, (f32) int_49 * 0.0044444446f);
                    }
                }
                if (g_hero.state.current == HERO_STATE_PACK_JUMP) {
                    int_50 = g_hero.state_timer;
                    if (int_50 < 0x22) {
                        cam_offset_point_by_side_direction((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, (f32) int_50 * 0.014722222f);
                    }
                }
                if ((g_hero.state_timer < 0xA) && (g_hero.stick_magnitude > 0.2f)) {
                    qcopy(vec_00, g_hero.motion.pos);
                    cam_offset_point_in_view_space((s32)((VecQuad*)vec_00), (s32)((VecQuad*)vec_00), 0.5f);
                    cam_offset_point_by_side_direction((s32) ((VecQuad*)vec_10), (s32)((VecQuad*)vec_00), 0.95f);
                    if (CollLine((s32)((VecQuad*)vec_00), (s32) ((VecQuad*)vec_10), 4, (s32) g_hero.moby, 0) != 0) {
                        g_hero.jump_blocked_ahead = 1;
                    }
                }
            }
        } else {
            hero_steer_airborne_by_state();
            if (g_hero.state.current == HERO_STATE_WATER_JUMP) {
                ptr_28 = g_hero.motion.velocity;
                float_103 = vec_length_xy((s32) ptr_28);
                if (float_103 > 0.06166667f) {
                    float_103 = 0.06166667f;
                }
                vec_set_length_xy((s32) ptr_28, (s32) ptr_28, float_103);
            }
        }
        float_55 = g_hero.ground_z;
        float_99 = g_hero.smoothed_ground_z;
        if (float_99 < float_55) {
            float_33 = float_99 + 0.10000001f;
            g_hero.smoothed_ground_z = float_33;
            if (float_55 < float_33) {
                g_hero.smoothed_ground_z = float_55;
            }
        }
        float_56 = g_hero.motion.pos[2];
        if (float_56 < g_hero.smoothed_ground_z) {
            g_hero.smoothed_ground_z = float_56;
        }
        if ((g_hero.takeoff_frame < g_hero.state_timer) && (cam_get_view_space_height((s32) g_hero.motion.velocity) < 0.001f) && ((g_hero.velocity_keys_active == 0) || (g_hero.state_timer > g_hero.velocity_keys_end_frame)) && ((g_hero.state.current != HERO_STATE_DOUBLE_JUMP) || (g_hero.state_timer >= 0x12))) {
            float_57 = g_hero.fall_gravity;
            g_hero.past_jump_apex = 1U;
            if (float_57 != 0.0f) {
                g_hero.jump_gravity = float_57;
            }
        }
        if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            hero_apply_mode_pose_offsets();
        }
        int_93 = g_hero.state.current;
        if ((int_93 == HERO_STATE_PACK_LONG_JUMP) || (int_93 == HERO_STATE_THRUSTER_JUMP)) {
            moby_update_transform_history_followers((s32) ((char *)&g_hero + 0x18E0), (g_hero.state_timer < 0xD) ? 0 : 2);
        }
        if (g_hero.state.current == HERO_STATE_BOUNCE_JUMP) {
            moby_update_transform_history_followers((s32) ((char *)&g_hero + 0x18E0), (g_hero.state_timer < 0xE) ? 0 : 2);
        }
        if (g_hero.state.current == HERO_STATE_PACK_LONG_JUMP) {
            if (g_hero.state_timer >= 9) {
                if (g_hero.anim_frame < 28.0f) {
                    hero_build_relative_point((s32)((VecQuad*)vec_00), 1, 0.8f, 0.0f, 0.3f);
                    int_37 = coll_process_hit(0.9f, (s32)((VecQuad*)vec_00), 0, (s32) g_hero.moby, 0);
                    if (int_37 != 0) {
                        FastVecScale((s32) ((VecQuad*)vec_10), (s32) g_hero.motion.displacement, 7.0f);
                        for (int_68 = 0; int_68 < int_37; int_68++) {
                            if (moby_is_in_special_class_range(((s32 *)g_impact_l08_moby_list)[int_68]) != 0) {
                                moby_queue_hit(((s32 *)g_impact_l08_moby_list)[int_68], (s32) g_hero.moby, 0x10000, (s32) &g_hero.motion, (s32) ((VecQuad*)vec_10), 1.0f);
                            }
                        }
                    }
                }
            }
        }
        ApplyHeroGravityAndJumpMotion();
        ProbeHeroAirborneWallContact();
        break;
    case HERO_STATE_HURT:
        float_146 = cam_get_view_space_vector_length((s32)g_hero.motion.velocity);
        float_104 = 0.0011111111f;
        if ((g_hero.air_frames == 0) && (g_hero.state_timer >= 0xB)) {
            float_104 = 0.0027777778f;
        }
        float_146 = float_146 - float_104;
        if (float_146 < 0.0f) {
            float_146 = 0.0f;
        }
        if (g_hero.on_magnet_ground != 0) {
            hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        }
        ptr_59 = g_hero.motion.velocity;
        cam_set_view_space_vector_length((s32) ptr_59, (s32) ptr_59, float_146);
        hero_apply_mode_transform((s32) ptr_59, (s32) ptr_59, 0.004f);
        break;
    case HERO_STATE_SURFACE_HURT:
        qzero(g_drive_velocity_view);
        g_hero.motion.velocity[2] = -0.38333336f;
        break;
    case HERO_STATE_APPROACH_TARGET_POSE:
        FastVecSub((s32)((VecQuad*)vec_00), (s32)g_hero.target_pose, (s32)g_hero.motion.pos);
        g_hero.motion.move_yaw = fast_arc_tan(vec_00[0], vec_00[1]);
        float_35 = vec_length_xy((s32)((VecQuad*)vec_00));
        if (float_35 > 0.2f) {
            hp32 = &g_hero;
            hp32->stick_magnitude = 1.0f;
            g_hero.motion.move_yaw = fast_arc_tan(vec_00[0], vec_00[1]);
            g_hero.target_speed = float_35;
            if (float_35 < g_hero_l08_speed_params[0][2]) {
                g_hero.target_speed = g_hero_l08_speed_params[0][1] * 0.016666668f;
            } else {
                g_hero.target_speed = g_hero_l08_speed_params[1][1] * 0.016666668f;
            }
            if (g_hero.vehicle_mode == HERO_AS_CLANK) {
                g_hero.target_speed = 0.015000001f;
            }
        } else {
            g_hero.stick_magnitude = 1.0f;
            g_hero.motion.move_yaw = (f32) g_hero.target_pose[3];
            g_hero.target_speed = 0.0f;
        }
        speed62 = 1.0f;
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
        hero_approach_speed(speed62 * 0.005f, 0.0055555557f);
        hero_compute_push_direction(99999.0f);
        if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            ClipHeroVelocityAgainstWall(1);
        }
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.displacement, 0.0069444445f);
            hero_cancel_velocity_into_wall();
        } else {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.015000001f);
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
    case HERO_STATE_BRAKE_AT_TARGET_POSITION:
        FastVecSub((s32)((VecQuad*)vec_00), (s32)g_hero.target_pose, (s32)g_hero.motion.pos);
        if (FastVecDot((s32)((VecQuad*)vec_00), (s32)g_hero.motion.momentum) < 0.0f) {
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
    case HERO_STATE_FIDGET:
    case HERO_STATE_AT_TARGET_POSE:
        vec_clear_128((s32)g_hero.motion.velocity);
        break;
    case HERO_STATE_QUICKSAND_STUCK:
        vec_clear_128((s32)g_hero.motion.velocity);
        if (((f32) g_hero.sink_jump_count * 0.5f) < (g_hero.sink_surface_z - g_hero.motion.pos[2])) {
            g_hero.motion.velocity[2] = -0.004166667f;
        } else {
            g_hero.motion.velocity[2] = -0.016666668f;
        }
        break;
    case HERO_STATE_DEADLY_GROUND_SINK:
        vec_clear_128((s32)g_hero.motion.velocity);
        (*(f32*)((s8 *)((g_hero.motion.velocity)) + 8)) = -0.016666668f;
        break;
    case 0x60:
    case HERO_STATE_CUTSCENE:
        vec_clear_128((s32)g_hero.motion.velocity);
        break;
    }
    if (int_7 != g_hero.state.step) {
        g_hero.step_frames = 0;
    }
    if (int_8 != (ptr_21->next_seq)) {
        g_hero.anim_seq_frames = 0;
    }
}
