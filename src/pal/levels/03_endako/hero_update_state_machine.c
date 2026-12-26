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
extern void part_spawn_white_flash_pal(s32, s32, s32, f32);
extern void *part_spawn_bubble(s32, s32, f32, f32);
extern void snd_stop_voice(s32);
extern s32 PlayMobySound(s32, s32, s32);
extern void pad_clamp_stick_to_unit_range(s32, s32, f32);
extern float AdjustHeroAnimationSpeedForTargetFrame(f32, f32, f32, f32);
extern f32 math_blend_table_entries_by_clock(s32, s32);
extern void hero_start_pose_offset(f32, f32, f32);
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
extern void hero_refresh_speed_from_timer_pal(void);
extern void hero_rotate_matrix(f32, f32, f32);
extern void hero_steer_heading(s32, f32, f32, f32);
extern void hero_set_turn_rates_pal(void);
extern void hero_approach_speed(f32, f32);
extern void hero_compute_push_direction(f32);
extern void hero_set_push_direction(s32);
extern void hero_cancel_velocity_into_wall_pal(void);
extern void hero_build_move_impulse(f32, f32);
extern f32 hero_get_speed_along_forward(s32);
extern void hero_approach_velocity_pal(f32);
extern void ApplyHeroGravityAndJumpMotion_pal(void);
extern void hero_update_hop_velocity_pal(void);
extern void hero_l00_select_aim_target(f32, f32, f32);
extern void hero_apply_mode_pose_offsets_pal(void);
extern void UpdateHeroMotionResponseParameters_pal(void);
extern void UpdateHeroLeanAndSwayParameters(void);
extern void hero_shrink_vector_by_amount(f32);
extern f32 hero_get_direction_angle_delta(s32, s32);
extern s32 hero_play_sound(s32, s32);
extern void snd_update_slot_object(s32, s32, s32);
extern void hero_try_surface_push_response(f32, f32, f32);
extern void part_emit_effects_at_nearby_mobys_pal(s32, s32);
extern void part_emit_hero_radial_particles_pal(void);
extern void hero_setup_attached_object_transform_pal(void);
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
extern s32 math_update_angle_and_blend(s32, s32, s32, f32);
extern f32 ReadPadFloatHistory(s32);
extern void *part_spawn_two_point_effect(s32, s32, f32);
extern s32 path_advance_index(s32, s32, s32, s32);
extern s32 Spline_AdvanceByDistance(s32, s32, s32, s32, s32, f32);
extern s32 find_nearest_path_point(s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void UpdateHeroAimTarget(f32, f32, f32);
extern s32 shooter_update_ranged_attack(s32);
extern s32 hero_get_gadget_value(s32);
extern void DeflectHeroOffSteepSurface_pal(s32);
extern char g_impact_effect_data[] MACRO_ADDR;
extern void moby_l00_raise_state_to_8();
extern void moby_raise_state_to_eight_copy();

/* Runs the hero's current move state each frame: movement, aiming, camera limits and animation. (PAL: 50 Hz timings) */
void hero_l03_update_state_machine_pal(void) {
    f32 speed_scale;
    s32 frame_limit;
    s32 *counter_ptr;
    Hero *hero_view;
    f32 tmp_vec_00[4] __attribute__((aligned(16)));
    f32 tmp_vec_10[4] __attribute__((aligned(16)));
    f32 tmp_vec_20[4] __attribute__((aligned(16)));
    f32 tmp_vec_30[4] __attribute__((aligned(16)));
    f32 tmp_vec_40[4] __attribute__((aligned(16)));
    f32 tmp_vec_50[4] __attribute__((aligned(16)));
    f32 tmp_vec_60[8] __attribute__((aligned(16)));
    f32 tmp_matrix_70[16] __attribute__((aligned(16)));
    f32 tmp_vec_c0[4] __attribute__((aligned(16)));
    f32 tmp_vec_d0[4] __attribute__((aligned(16)));
    f32 stick_turn;
    f32 cam_limit;
    f32 ratio;
    s32 anim_id;
    s32 anim_blend;
    f32 approach_speed;
    void *vec_ptr;
    void* ptr_1;
    void* ptr_2;
    f32 fval_1;
    void* ptr_3;
    s32 val_1;
    void* ptr_4;
    s32 val_2;
    s32 val_3;
    void* ptr_5;
    s32 val_4;
    void* ptr_6;
    s32 limit_a;
    s32 limit_b;
    s32 limit_c;
    s32 follower_count;
    f32 ratio_b;
    s32 counter;

    f32 local_e0;
    f32 local_e4;
    f32 local_e8;
    f32 local_ec;
    f32 local_f0;
    f32 local_f4;
    f32 local_f8;
    s32 local_fc;
    f32 local_100;
    s32 local_104;
    f32 local_108;
    f32 local_10c;
    f32 local_110;
    s32 local_114;
    s32 local_118;
    s32 local_11c;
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
    s16 val_10;
    s32 val_11;
    s16 val_12;
    s32 val_13;
    s32 val_14;
    s32 val_15;
    s32 val_16;
    s32 val_17;
    s32 val_18;
    s32 val_19;
    s32 val_20;
    s32 val_21;
    s32 val_22;
    s32 val_23;
    s32 val_24;
    s32 val_25;
    s32 val_26;
    s32 val_27;
    s32 val_28;
    s32 val_29;
    s32 val_30;
    s32 val_31;
    s32 val_32;
    s32 val_33;
    s32 val_34;
    s32 val_35;
    s32 val_36;
    s32 val_37;
    s32 val_38;
    s32 val_39;
    s32 val_40;
    s32 val_41;
    s32 val_42;
    s32 val_43;
    s32 val_44;
    s32 val_45;
    s32 val_46;
    s32 val_47;
    s32 val_48;
    s32 val_49;
    s32 val_50;
    s32 val_51;
    s32 val_52;
    s32 val_53;
    s32 val_54;
    s32 val_55;
    s32 val_56;
    s32 val_57;
    s32 val_58;
    s32 val_59;
    s32 val_60;
    s32 val_61;
    s32 val_62;
    s32 val_63;
    s32 val_64;
    s32 val_65;
    s32 val_66;
    s32 val_67;
    s32 val_68;
    s32 val_69;
    s32 val_70;
    s32 val_71;
    s32 val_72;
    s32 val_73;
    s32 val_74;
    s32 val_75;
    s32 val_76;
    s32 val_77;
    s32 val_78;
    s32 val_79;
    s32 val_80;
    s32 val_81;
    s32 val_82;
    s32 val_83;
    s32 val_84;
    s32 val_85;
    s32* ptr_7;
    s32* ptr_8;
    u16 val_86;
    u16 val_87;
    u16 val_88;
    u32 val_89;
    u32 val_90;
    u32 val_91;
    u32 val_92;
    u32 val_93;
    u32 val_94;
    u32 val_95;
    u32 val_96;
    u32 val_97;
    u32 val_98;
    u32 val_99;
    u32 val_100;
    u8 val_101;
    u8 val_102;
    u8 val_103;
    u8 val_104;
    void* ptr_9;
    void* ptr_10;
    void* ptr_11;
    VoicePoolRow *ptr_12;
    void* ptr_13;
    VoicePoolRow *ptr_14;
    VoicePoolRow *ptr_15;
    Moby *ptr_16;
    void* ptr_17;
    void* ptr_18;
    void* ptr_19;
    void* ptr_20;
    Moby *ptr_21;
    void* hero_moby;
    f32 turn_target;
    f32 lerp_angle;
    f32 min_value;
    void* heroA30;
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

    local_114 = g_hero.state.step;
    ptr_21 = g_hero.moby;
    local_118 = (s32) (ptr_21->next_seq);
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
        hero_build_move_impulse(0.5f, 0.040000003f);
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        hero_resolve_stick_direction(1.0f, 0);
        val_90 = g_hero.state.current;
        if ((val_90 == HERO_STATE_LOOK) || (val_90 == HERO_STATE_LOOK_WITH_WEAPON)) {
            if (g_hero.hide_hero != 0) {
                (*(VecQuad*)tmp_vec_00) = 0;
                tmp_vec_00[0] = 1.0f;
                matrix_mul_vec3((s32) g_hero.motion.move_dir, (s32)((VecQuad*)tmp_vec_00), (s32)&g_hero_l03_aux_state[0x218]);
                g_hero.motion.move_yaw = ((HeroView *)g_hero_l03_aux_state)->f[0];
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
            if ((g_hero.stick_magnitude > 0.2f) || (val_102 = (*(u8*)((s8 *)((char *)g_hero.moby) + 0x43)), (val_102 == 0xE)) || (val_102 == 0xF)) {
                if (g_hero.state.current == HERO_STATE_CROUCH) {
                    hero_steer_heading(0, 0.0028800003f, 0.10080001f, 0.13962635f);
                }
                if (math_fabs(g_hero.motion.yaw_rate) > 0.0069813184f) {
                    val_16 = g_hero.motion.yaw_rate < 0.0f;
                    val_16 += 0xE;
                    if ((*(u8*)((s8 *)((char *)g_hero.moby) + 0x43)) != val_16) {
                        set_hero_animation_pal(val_16, 0, 4.0f);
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
            val_99 = g_hero.state.current;
            g_hero.target_speed = 0.0f;
            if (val_99 == HERO_STATE_STOP) {
                fval_116 = g_hero.motion.move_slope + 1.0f;
                if (fval_116 > 1.0f) {
                    fval_116 = 1.0f;
                }
                ptr_16 = g_hero.moby;
                fval_142 = fval_116 * 0.0108f;
                g_hero.stop_decel = fval_142;
                if ((ptr_16->seq) == (ptr_16->next_seq)) {
                    fval_137 = g_hero.motion.flat_speed / fval_142;
                    if ((fval_137 > 4.0f) && ((f32) (ptr_16->next_frame) < 5.5f)) {
                        AdjustHeroAnimationSpeedForTargetFrame(13.0f, fval_137, 0.5f, -1.0f);
                        if (g_hero.anim_speed > 1.1f) {
                            g_hero.anim_speed = 1.1f;
                        }
                    } else if ((f32) (*(u8*)((s8 *)((char *)g_hero.moby) + 0x41)) > 6.5f) {
                        g_hero.anim_speed = 1.0f;
                    }
                }
            } else if (val_99 == HERO_STATE_CROUCH) {
                fval_142 = 0.0108f;
            } else {
                fval_142 = 0.007080001f;
            }
            hero_approach_speed(0.0f, fval_142);
            vec_clear_128((s32)g_hero.motion.velocity);
            hero_shrink_vector_by_amount(fval_142);
            if ((g_hero.on_magnet_ground != 0) && (g_status_flag_b[3] != 0)) {
                val_62 = (s32)g_hero.motion.velocity;
                if (g_hero.ground_distance > 0.2f) {
                    hero_apply_mode_transform(val_62, val_62 + 0x30, 0.0088f);
                } else {
                    hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0216f);
                    if (g_hero.ground_moby != 0) {
                        qcopy(g_hero.motion.pos, g_hero.ground_point);
                        g_hero.ground_distance = 0.0f;
                        g_hero.air_frames = 0;
                    }
                }
            } else {
                DeflectHeroOffSteepSurface_pal(0);
                if (g_hero.air_frames == 0) {
                    hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0216f);
                } else {
                    hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.010000001f);
                    hero_cancel_velocity_into_wall_pal();
                }
            }
        break;
    case HERO_STATE_BIKE_85:                                      /* switch 1 */
        ptr_19 = g_hero.ship_moby;
        qcopy(g_hero.motion.pos, (u8 *)ptr_19 + 0x10);
        qcopy(g_hero.motion.rot, (u8 *)ptr_19 + 0xF0);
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
            ptr_50 = g_hero.moby;
            if (((ptr_50->anim_flags) & 2) && ((ptr_50->seq) == 0x36)) {
                set_hero_animation_pal(hero_get_gadget_value(0), 0, 4.0f);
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
        ptr_61 = g_hero.pull_target;
        if (ptr_61 != 0) {
            g_hero.motion.move_yaw = fast_arc_tan((*(f32*)((s8 *)(ptr_61) + 0x10)) - (ptr_21->position[0]), (*(f32*)((s8 *)(ptr_61) + 0x14)) - (ptr_21->position[1]));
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
        ptr_1 = g_hero.grapple_target;
        if (ptr_1 != 0) {
            g_hero.motion.move_yaw = fast_arc_tan((*(f32*)((s8 *)(ptr_1) + 0x10)) - (ptr_21->position[0]), (*(f32*)((s8 *)(ptr_1) + 0x14)) - (ptr_21->position[1]));
            hero_steer_heading(0, 0.028800001f, 0.21600002f, 0.12566373f);
        }
        break;
    case HERO_STATE_GRAPPLE_PULL:                                      /* switch 1 */
        qcopy(tmp_vec_00, g_hero.grapple_target->position);
        fval_37 = fast_vec_dist((s32) g_hero.motion.pos, (s32)((VecQuad*)tmp_vec_00));
        g_hero.grapple_distance = fval_37;
        g_hero.target_arrival_frames = 5e1f;
        if (g_hero.grapple_pull_speed > 0.0f) {
            g_hero.target_arrival_frames = (f32) (fval_37 / g_hero.motion.full_speed);
        }
        val_43 = g_hero.state.step;
        if (val_43 == 0) {
            ApproachValue((s32) &g_hero.grapple_pull_speed, 0.54f, 0.032f);
            ptr_46 = g_hero.grapple_target;
            fval_147 = fast_arc_tan((*(f32*)((s8 *)(ptr_46) + 0x10)) - (ptr_21->position[0]), (*(f32*)((s8 *)(ptr_46) + 0x14)) - (ptr_21->position[1]));
            if (g_hero.platform_moby != 0) {
                if (FastDiffRots(g_hero.motion.rot[2], fval_147) > 1.5707964f) {
                    fval_147 = FastAddRotations(fval_147, 3.1415927f);
                }
            }
            g_hero.motion.move_yaw = fval_147;
            hero_steer_heading(0, 0.0432f, 0.21600002f, 0.14660768f);
        } else if (val_43 == 1) {
            ApproachValue((s32) &g_hero.grapple_pull_speed, 0.0f, 0.016800001f);
        }
        if ((math_solve_quadratic((s32) &local_e8, (s32) &local_ec, -0.008400001f, g_hero.grapple_pull_speed, 1.9f - g_hero.grapple_distance) > 0) && (local_e8 > 0.0f)) {
            g_hero.target_arrival_frames = local_e8;
            g_hero.state.step = 1;
        }
        g_hero.unk_226 = 3;
        if (g_hero.target_arrival_frames < 17.0f) {
            g_hero.grapple_pull_ending = 1;
        }
        if (g_hero.grapple_pull_ending != 0) {
            StepAngleTowardTarget((s32) &g_hero.motion.rot[1], 0, 0.0f, 0.0767945f);
        } else {
            turn_target = FastAddRotations(-fast_arc_tan(vec_distance_xy((s32) g_hero.motion.pos, (s32)((VecQuad*)tmp_vec_00)), tmp_vec_00[2] - g_hero.motion.pos[2]), 1.5707965f);
            StepAngleTowardTarget((s32) &g_hero.motion.rot[1], 0, turn_target, 0.12915438f);
        }
        tmp_vec_20[0] = FastCos(FastAddRotations(g_hero.motion.rot[2], -1.5707965f)) * -0.57f;
        fval_38 = FastSin(FastAddRotations(g_hero.motion.rot[2], -1.5707965f)) * -0.57f;
        tmp_vec_20[2] = 0;
        tmp_vec_20[1] = fval_38;
        FastVecAdd((s32) ((VecQuad*)tmp_vec_20), (s32) ((VecQuad*)tmp_vec_20), (s32) g_hero.motion.pos);
        FastVecSub((s32) ((VecQuad*)tmp_vec_10), (s32) g_hero.grapple_target->position, (s32) ((VecQuad*)tmp_vec_20));
        vec_scale_to_length((s32) g_hero.motion.velocity, (s32) ((VecQuad*)tmp_vec_10), g_hero.grapple_pull_speed);
        fval_39 = g_hero.target_arrival_frames;
        if (fval_39 < 25.0f) {
            g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - ((25.0f - fval_39) * 0.011600001f));
        }
        break;
    case HERO_STATE_GRAPPLE_HANG:                                      /* switch 1 */
        ApproachValue((s32)&g_hero.tether_radius, g_hero.grapple_target_radius, 0.20000002f);
        qcopy(g_hero.motion.velocity, g_hero.motion.displacement);
        FastVecScale((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.9f);
        g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - 0.006f);
        qcopy(tmp_vec_00, g_hero.grapple_target->position);
        g_hero.grapple_distance = fast_vec_dist((s32)g_hero.motion.pos, (s32)((VecQuad*)tmp_vec_00));
        FastVecAdd((s32) ((VecQuad*)tmp_vec_10), (s32)g_hero.motion.pos, (s32)g_hero.motion.velocity);
        FastVecSub((s32) ((VecQuad*)tmp_vec_30), (s32) ((VecQuad*)tmp_vec_10), (s32)((VecQuad*)tmp_vec_00));
        vec_scale_to_length((s32) ((VecQuad*)tmp_vec_30), (s32) ((VecQuad*)tmp_vec_30), g_hero.tether_radius);
        FastVecAdd((s32) ((VecQuad*)tmp_vec_20), (s32)((VecQuad*)tmp_vec_00), (s32) ((VecQuad*)tmp_vec_30));
        FastVecSub((s32)g_hero.motion.velocity, (s32) ((VecQuad*)tmp_vec_20), (s32)g_hero.motion.pos);
        break;
    case HERO_STATE_GRAPPLE_SWING:                                      /* switch 1 */
        if ((g_hero.anim_flags & 2) && ((ptr_21->next_seq) == 0x34)) {
            set_hero_animation_pal(0x35, 0xA, 1e1f);
            g_hero.anim_speed = 0.3f;
        }
        ptr_51 = g_hero.swing_target_moby;
        fval_92 = g_hero.motion.velocity[2];
        if (ptr_51 != 0) {
            ptr_47 = (ptr_51->pvars);
            if ((ptr_47 != 0) && ((*(s32*)((s8 *)(ptr_47) + 0x34)) != 0)) {
                fval_148 = (ptr_51->rot[2]);
                if (FastDiffRots(fval_148, g_hero.motion.rot[2]) > 90.0f) {
                    fval_148 = FastAddRotations(fval_148, 3.1415927f);
                }
                math_approach_with_velocity((s32) &g_hero.swing_yaw, fval_148, (s32) &g_hero.swing_yaw_vel, 0.028800001f, 0.43200004f, 0.0f, 0);
            }
        }
        g_hero.motion.move_yaw = (f32) g_hero.swing_yaw;
        hero_steer_heading(0, 0.028800001f, 0.43200004f, 0.094247796f);
        FastVecSub((s32)((VecQuad*)tmp_vec_00), (s32) g_hero.swing_target_moby->position, (s32) g_hero.motion.pos);
        vec_scale_to_length((s32)((VecQuad*)tmp_vec_00), (s32)((VecQuad*)tmp_vec_00), 1.0f);
        if (tmp_vec_00[2] < 0.23f) {
            tmp_vec_00[2] = 0.23f;
        }
        vec_clear_128((s32) ((VecQuad*)tmp_vec_20));
        tmp_vec_20[2] = g_hero.motion.rot[2];
        euler_to_matrix((s32) ((VecQuad*)tmp_vec_40), (s32) ((VecQuad*)tmp_vec_20));
        matrix_from_basis_rows((s32) ((VecQuad*)tmp_matrix_70), (s32) ((VecQuad*)tmp_vec_40));
        transform_vector((s32)((VecQuad*)tmp_vec_00), (s32)((VecQuad*)tmp_vec_00), (s32) ((VecQuad*)tmp_matrix_70));
        tmp_vec_10[0] = -fast_arc_tan(square_root((tmp_vec_00[0] * tmp_vec_00[0]) + (tmp_vec_00[2] * tmp_vec_00[2])), tmp_vec_00[1]);
        fval_40 = fast_arc_tan(tmp_vec_00[2], tmp_vec_00[0]);
        tmp_vec_10[1] = fval_40;
        math_approach_with_velocity((s32) &g_hero.motion.rot[1], fval_40, (s32) &g_hero.motion.rot_spring_vel[1], 0.057600003f, 0.28800002f, 0.19198625f, 0);
        math_approach_with_velocity((s32) g_hero.motion.rot, tmp_vec_10[0], (s32) g_hero.motion.rot_spring_vel, 0.057600003f, 0.28800002f, 0.19198625f, 0);
        val_74 = g_hero.motion.pos[2] < (*(f32*)((s8 *)((char *)g_hero.swing_target_moby) + 0x18));
        if (g_hero.swing_hooked != 0) {
            if ((val_74 != 0) && (g_hero.state_timer >= 0x22) && (g_hero.stick_magnitude > 0.25f)) {
                hero_resolve_stick_direction(1.0f, 0);
                fval_149 = g_hero.stick_magnitude * 0.0042000003f;
                if (fval_149 > 0.10000001f) {
                    fval_149 = 0.10000001f;
                }
                tmp_vec_30[0] = FastCos(g_hero.motion.move_yaw) * fval_149;
                fval_41 = FastSin(g_hero.motion.move_yaw) * fval_149;
                ptr_9 = g_hero.motion.velocity;
                (*(s32*)&tmp_vec_30[2]) = 0;
                tmp_vec_30[1] = fval_41;
                FastVecAdd((s32) ptr_9, (s32) ptr_9, (s32) ((VecQuad*)tmp_vec_30));
            }
            if (g_hero.swing_hooked != 0) {
                ptr_38 = &g_hero.motion;
                if ((vec_distance_xy((s32) ptr_38, (s32) g_hero.swing_target_moby->position) < (g_hero.swing_rest_length * 1.57f)) || (g_hero.ground_distance > 1.5f)) {
                    ptr_30 = g_hero.motion.velocity;
                    hero_apply_mode_transform((s32) ptr_30, (s32) g_hero.motion.displacement, 0.016f);
                    if ((g_hero.swing_entry_push != 0) && (cam_get_view_space_height((s32) ptr_30) > 0.0f)) {
                        FastVecSub((s32) ((VecQuad*)tmp_vec_30), (s32) ptr_38, (s32) g_hero.swing_target_moby->position);
                        hero_apply_mode_transform((s32) ptr_30, (s32) ptr_30, 0.0228f);
                    }
                }
                fval_79 = FastVecLength((s32)g_hero.motion.velocity) * 0.0003f;
                FastVecScale((s32) ((VecQuad*)tmp_vec_30), (s32)g_hero.motion.velocity, -1.0f);
                vec_scale_to_length((s32) ((VecQuad*)tmp_vec_30), (s32) ((VecQuad*)tmp_vec_30), fval_79);
                FastVecAdd((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, (s32) ((VecQuad*)tmp_vec_30));
            }
        }
        ptr_48 = g_hero.swing_target_moby;
        if (ptr_48 != 0) {
            ptr_22 = (*(void**)((s8 *)(ptr_48) + 0x68));
            ptr_31 = g_hero.motion.velocity;
            if (ptr_22 != 0) {
                fval_42 = FastVecLength((s32) ptr_31);
                fval_43 = (*(f32*)((s8 *)(ptr_22) + 0xC));
                local_f0 = fval_42;
                if (fval_43 < fval_42) {
                    ApproachValue((s32) &local_f0, fval_43, 0.006f);
                    vec_scale_to_length((s32) ptr_31, (s32) ptr_31, local_f0);
                }
            }
        }
        fval_14 = FastAddRotations(g_hero.motion.rot[2], -1.5707965f);
        ptr_44 = &g_hero.motion;
        ptr_43 = g_hero.motion.velocity;
        tmp_vec_d0[0] = FastCos(fval_14) * 0.15f;
        fval_15 = FastSin(fval_14) * 0.15f;
        (*(s32*)&tmp_vec_d0[2]) = 0;
        tmp_vec_d0[1] = fval_15;
        FastVecAdd((s32) tmp_vec_d0, (s32) tmp_vec_d0, (s32) ptr_44);
        FastVecAdd((s32) ((VecQuad*)tmp_vec_30), (s32) tmp_vec_d0, (s32) ptr_43);
        FastVecSub((s32) ((VecQuad*)tmp_vec_c0), (s32) ((VecQuad*)tmp_vec_30), (s32) g_hero.swing_target_moby->position);
        vec_scale_to_length((s32) ((VecQuad*)tmp_vec_c0), (s32) ((VecQuad*)tmp_vec_c0), g_hero.swing_length);
        FastVecAdd((s32) ((VecQuad*)tmp_vec_30), (s32) g_hero.swing_target_moby->position, (s32) ((VecQuad*)tmp_vec_c0));
        FastVecSub((s32) ptr_43, (s32) ((VecQuad*)tmp_vec_30), (s32) tmp_vec_d0);
        fval_80 = g_hero.swing_length;
        math_spring_float_to_goal((s32) &g_hero.swing_length, (s32) &g_hero.swing_length_vel, g_hero.swing_rest_length, g_hero.swing_rope_spring_k, g_hero.swing_rope_damping, g_hero.swing_rope_max_speed);
        fval_81 = g_hero.swing_length - fval_80;
        if (g_hero.swing_length < FastVecLength((s32) ((VecQuad*)tmp_vec_c0))) {
            vec_scale_to_length((s32) ((VecQuad*)tmp_vec_c0), (s32) ((VecQuad*)tmp_vec_c0), fval_81);
            FastVecAdd((s32) ptr_44, (s32) ptr_44, (s32) ((VecQuad*)tmp_vec_c0));
        }
        if ((g_hero.swing_entry_push != 0) && (val_74 != 0)) {
            min_value = 0.28000003f;
            fval_16 = vec_length_xy((s32) ptr_43);
            local_f4 = fval_16;
            if (fval_16 < min_value) {
                math_spring_float_to_goal((s32) &local_f4, (s32) &g_hero.swing_push_speed, min_value, 0.06768f, 0.43200004f, 0.0f);
                tmp_vec_30[0] = FastCos(g_hero.swing_yaw) * g_hero.swing_push_speed;
                fval_17 = FastSin(g_hero.swing_yaw);
                tmp_vec_30[2] = 0.0f;
                tmp_vec_30[1] = fval_17 * g_hero.swing_push_speed;
                FastVecAdd((s32) ptr_43, (s32) ptr_43, (s32) ((VecQuad*)tmp_vec_30));
            }
        }
        if ((g_hero.swing_hooked != 0) && (g_hero.air_frames != 0) && (((fval_92 < 0.0f) && (g_hero.motion.velocity[2] > 0.0f)) || (g_hero.swing_anim_dir != 0))) {
            g_hero.swing_entry_push = 0;
            fval_82 = square_root(g_hero.swing_rest_length / g_hero.swing_gravity) * 3.1415927f;
            val_12 = g_hero.swing_anim_dir;
            if (val_12 != 0) {
                val_77 = val_12 == 1;
            } else {
                (*(VecQuad*)tmp_vec_30) = *(VecQuad *)g_hero.motion.displacement;
                val_77 = hero_get_speed_along_forward((s32) ((VecQuad*)tmp_vec_30)) > 0.0f;
            }
            if (val_77 != 0) {
                if ((ptr_21->next_seq) != 0x35) {
                    set_hero_animation_pal(0x35, 6, 14.0f);
                    g_hero.swing_anim_dir = 1;
                } else {
                    ptr_49 = g_hero.moby;
                    if ((ptr_49->seq) == (ptr_49->next_seq)) {
                        AdjustHeroAnimationSpeedForTargetFrame(42.0f, fval_82, 0.5f, -1.0f);
                        g_hero.swing_anim_dir = 0;
                    }
                }
            } else if ((ptr_21->next_seq) != 0x35) {
                set_hero_animation_pal(0x35, 0x15, 7.0f);
                g_hero.swing_anim_dir = 2;
            } else {
                ptr_45 = g_hero.moby;
                if ((ptr_45->seq) == (ptr_45->next_seq)) {
                    AdjustHeroAnimationSpeedForTargetFrame(12.0f, fval_82, 0.5f, -1.0f);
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
        val_72 = 0;
        if ((*(s64 *)&g_hero.ground_type & (0xFFFFULL << 40)) || (g_hero.on_deadly_ground != 0) || (g_hero.ground_distance > 4.0f)) {
            val_72 = 1;
        }
        val_22 = (s32)g_hero.melee_target;
        if (val_22 != 0) {
            FastVecSub((s32)((VecQuad*)tmp_vec_00), val_22 + 0x10, (s32) g_hero.motion.pos);
            fval_18 = cam_get_view_space_vector_length((s32)((VecQuad*)tmp_vec_00));
            if (((fval_18 > 2.0f) && (fval_18 < 5.0f)) || (val_72 != 0)) {
                g_hero.target_speed = 0.09f;
            }
            hero_approach_speed(0.010000001f, 0.010000001f);
            vec_scale_to_length((s32) ((VecQuad*)tmp_vec_10), (s32)((u8 *)&g_hero), g_hero.ground_speed);
            cam_set_view_space_vector_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0f);
            FastVecAdd((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, (s32) ((VecQuad*)tmp_vec_10));
        } else {
            if ((val_72 != 0) && (g_hero.state_timer < 0x3a)) {
                g_hero.target_speed = 0.09f;
            }
            hero_approach_speed(0.006f, 0.006f);
            cam_set_view_space_vector_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, g_hero.ground_speed);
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
            qcopy(tmp_vec_00, g_hero.motion.pos);
            hero_apply_mode_transform_reversed((s32)((VecQuad*)tmp_vec_00), (s32)((VecQuad*)tmp_vec_00), -0.5f);
            vec_scale_to_length((s32) tmp_vec_40, (s32)((u8 *)&g_hero), 2.0f);
            make_hit_descriptor((s32) ((VecQuad*)tmp_vec_10), (s32) g_hero.moby, 0x10000, 2.0f, (s32) tmp_vec_40);
            tmp_vec_10[3] = HIT_PUSH_MARK;
            (*(u8*)((u8*)tmp_vec_20+9)) = 1;
            (*(u16*)((u8*)tmp_vec_20+10)) = 0x47;
            (*(u8*)((u8*)tmp_vec_20+8)) = 0;
            coll_process_hit(0.4f, (s32)((VecQuad*)tmp_vec_00), 0x10, (s32) g_hero.moby, (s32) ((VecQuad*)tmp_vec_10));
        }
        if (math_is_below_plane_within_depth(25.7f) != 0) {
            actuator_play_pattern(0x19);
            g_hero.item_hold_up_timer = 0x2a;
            if (g_hero_override_flag != 0) {
                ((HeroView *)g_hero_l03_state_alias)->f[0x180/4] = 0.1f;
                ((HeroView *)g_hero_l03_state_alias)->i[0x188/4] = 0x19;
                g_hero.charge_hit_timer = 0x1d;
                ((HeroView *)g_hero_l03_state_alias)->i[0x16C/4] = 0;
            }
        }
        val_44 = g_hero.state_timer;
        limit_c = 0xc;
        if (val_44 < 7) {
            ptr_23 = g_hero.motion.velocity;
            local_f8 = cam_get_view_space_height((s32) ptr_23);
            ApproachValue((s32) &local_f8, fval_155, 0.060000002f);
            cam_set_view_space_height((s32) ptr_23, (s32) ptr_23, local_f8);
        } else if (val_44 > limit_c) {
            ptr_32 = g_hero.motion.velocity;
            hero_apply_mode_transform((s32) ptr_32, (s32) ptr_32, 0.052f);
            if (cam_get_view_space_height((s32) ptr_32) < 0.0f) {
                g_hero.slam_descending = 1.0f;
            }
            fval_150 = -0.74000007f;
            if (g_hero_l03_block_flag != 0) {
                fval_150 = -1.4000001f;
            }
            if (cam_get_view_space_height((s32) ptr_32) < fval_150) {
                cam_set_view_space_height((s32) ptr_32, (s32) ptr_32, fval_150);
            }
        }
        break;
    case HERO_STATE_WRENCH_THROW:                                      /* switch 1 */
    case HERO_STATE_AIMED_ATTACK:                                      /* switch 1 */
        g_hero.target_speed = 0.0f;
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_state_params[g_hero.attack_record].w[0x18/4])) {
            *(s8 *)((char *)&g_hero + 0x1239) = 2;
        }
        val_65 = (g_hero.state.prev == HERO_STATE_LOOK) && (g_hero.state.prev_timer >= 0x12);
        if (val_65 == 0) {
            if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
                val_73 = 0;
                if (g_hero.gravity_mode != HERO_GRAVITY_WORLD_DOWN) {
                    ptr_24 = g_hero.melee_target_dir;
                    fval_151 = hero_get_direction_angle_delta((s32) ptr_24, 0);
                    fval_109 = hero_get_direction_angle_delta((s32) ptr_24, 1);
                } else {
                    fval_151 = fast_subtract_rotations(g_hero.attack_target_yaw, g_hero.motion.rot[2]);
                    fval_109 = math_shortest_angle_delta(1, g_hero.attack_target_yaw, g_hero.motion.rot[2]);
                }
                if (fval_109 < 4.3633237f) {
                    val_73 = 1;
                }
                if (fval_151 > 0.0f) {
                    g_hero.anim_speed = (f32) (1.0f / (fval_109 + 1.0f));
                }
                g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
                qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
                if (val_73 != 0) {
                    hero_steer_heading(1, 0.08208001f, 0.28800002f, 0.33859393f);
                } else {
                    hero_steer_heading(0, 0.08208001f, 0.28800002f, 0.33859393f);
                }
            } else {
                    val_66 = 1;
                    if ((g_hero.state.current == HERO_STATE_AIMED_ATTACK) && (g_hero.state_timer >= 0xa)) {
                        val_66 = 0;
                    } else if ((g_hero.anim_changing == 0) && (g_hero.anim_frame > 6.0f)) {
                        val_66 = 0;
                    }
                    if (val_66 != 0) {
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
                hero_setup_attached_object_transform_pal();
            }
        }
        hero_approach_speed(0.014800001f, 0.0112000005f);
        hero_compute_push_direction(99999.0f);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.010000001f);
        } else {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0216f);
            break;
        }
        break;
    case HERO_STATE_WRENCH_COMBO:                                      /* switch 1 */
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_state_params[g_hero.attack_record].w[0x20/4])) {
            *(s8 *)((char *)&g_hero + 0x1239) = 2;
        }
        val_23 = (s32)g_hero.melee_target;
        g_hero.target_speed = 0.0f;
        ptr_39 = (g_hero.attack_record * 0x2C) + (s32)g_hero_state_params;
        if ((val_23 != 0) && (g_hero.state_timer < 3)) {
            ptr_33 = &g_hero.motion;
            fval_119 = vec_distance_xy(val_23 + 0x10, (s32) ptr_33);
            if ((*(s32*)&g_hero_l03_block_flag) != 0) {
                fval_119 = fast_vec_dist((s32)g_hero.melee_target + 0x10, (s32) ptr_33);
            }
            fval_119 = fval_119 - 0.5f;
            if (fval_119 < 0.0f) {
                fval_119 = 0.0f;
            }
            val_45 = (*(s32*)((s8 *)(ptr_39) + 4));
            if (val_45 == 0) {
                fval_110 = 0.75f;
                fval_157 = 0.8f;
                fval_162 = 4.0f;
            } else if (val_45 == 1) {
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
        val_46 = (*(s32*)((s8 *)(ptr_39) + 4));
        switch (val_46) {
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
        if (((*(s32*)((s8 *)(ptr_39) + 4)) == 1) && (fval_111 > 0.0f)) {
            g_hero.anim_speed = (f32) (1.0f / (fval_65 + 1.0f));
        }
        g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
        qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
        hero_steer_heading(0, 0.072000004f, 0.28800002f, 0.33859393f);
    } else {
        val_84 = 1;
        if (((*(s32*)((s8 *)(ptr_39) + 4)) == 1) && (g_hero.anim_changing == 0) && (g_hero.anim_frame > 7.0f)) {
            val_84 = 0;
        }
        if (val_84 != 0) {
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
            ptr_11 = g_hero.motion.velocity;
            hero_apply_mode_transform((s32) ptr_11, (s32) ptr_11, 0.0216f);
        }
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
            break;
    case HERO_STATE_WALL_BONK:                                      /* switch 1 */
        ApproachValue((s32)&g_hero.ground_speed, 0.0f, 0.0096f);
        if ((*(s32*)&g_hero_l03_block_flag) != 0) {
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
        limit_a = 0x8;
        limit_b = 0xF;
        val_47 = g_hero.state_timer;
        g_hero.target_speed = 0.0f;
        if (val_47 > limit_a) {
            if (val_47 < 0xf) {
                g_hero.target_speed = 0.36f;
            }
        }
        if ((g_hero.state_timer == 7) && (g_hero.motion.platform_speed < 0.40000004f)) {
            ptr_25 = (char *)&g_hero + 0x18E0;
            level_init_pending_slot((s32) g_hero.moby, (s32) ptr_25);
            level_append_record_to_table((s32) ptr_25, 0x30, 2, 0.0f);
            level_append_record_to_table((s32) ptr_25, 0x17, 4, 0.0f);
            level_append_record_to_table((s32) ptr_25, 0xC, 6, 0.0f);
        }
        follower_count = (g_hero.state_timer > limit_b) ? 5 : 0;
        moby_update_transform_history_followers((s32) ((char *)&g_hero + 0x18E0), follower_count);
        if (g_hero.state_timer > limit_a) {
            hero_approach_speed(0.076000005f, 0.036000002f);
        }
        if (g_hero.heading_locked != 0) {
            hero_compute_push_direction(g_hero.attack_target_yaw);
        } else {
            hero_compute_push_direction(99999.0f);
        }
        if (g_hero.state.current == HERO_STATE_WALLOPER_ATTACK) {
            val_49 = g_hero.state_timer;
            if ((val_49 > limit_a) && (val_49 < 0x12)) {
                ptr_40 = g_hero.items[0].moby;
                if (ptr_40 != 0) {
                    ptr_34 = &g_hero.motion;
                    tmp_vec_30[0] = 2.0f * FastCos(g_hero.motion.rot[2]);
                    tmp_vec_30[1] = 2.0f * FastSin(g_hero.motion.rot[2]);
                    tmp_vec_30[2] = 1.3f;
                    make_hit_descriptor((s32)((VecQuad*)tmp_vec_00), (s32) g_hero.moby, 0x30000, 3.0f, (s32) ((VecQuad*)tmp_vec_30));
                    (*(u8*)((u8*)tmp_vec_10+9)) = 3;
                    tmp_vec_00[3] = HIT_PUSH_MARK;
                    (*(u8*)((u8*)tmp_vec_10+8)) = 0;
                    fval_90 = g_hero.motion.rot[2];
                    (*(u16*)((u8*)tmp_vec_10+10)) = (*(u16*)((s8 *)(ptr_40) + 0xAA));
                    tmp_vec_40[0] = FastCos(fval_90) * 0.8f;
                    fval_19 = FastSin(fval_90) * 0.8f;
                    tmp_vec_40[2] = 0.55f;
                    tmp_vec_40[1] = fval_19;
                    FastVecAdd((s32) tmp_vec_40, (s32) tmp_vec_40, (s32) ptr_34);
                    part_emit_effects_at_nearby_mobys_pal((s32) ptr_40, coll_process_hit(0.8f, (s32) tmp_vec_40, 0, (s32) ptr_40, (s32)((VecQuad*)tmp_vec_00)));
                    fval_90 = FastAddRotations(g_hero.motion.rot[2], -0.8726647f);
                    tmp_vec_40[0] = FastCos(fval_90) * 0.8f;
                    fval_21 = FastSin(fval_90) * 0.8f;
                    tmp_vec_40[2] = 0.55f;
                    tmp_vec_40[1] = fval_21;
                    FastVecAdd((s32) tmp_vec_40, (s32) tmp_vec_40, (s32) ptr_34);
                    part_emit_effects_at_nearby_mobys_pal((s32) ptr_40, coll_process_hit(0.8f, (s32) tmp_vec_40, 0, (s32) g_hero.moby, (s32)((VecQuad*)tmp_vec_00)));
                    fval_90 = FastAddRotations(g_hero.motion.rot[2], 0.8726647f);
                    tmp_vec_40[0] = FastCos(fval_90) * 0.8f;
                    fval_23 = FastSin(fval_90) * 0.8f;
                    tmp_vec_40[2] = 0.55f;
                    tmp_vec_40[1] = fval_23;
                    FastVecAdd((s32) tmp_vec_40, (s32) tmp_vec_40, (s32) ptr_34);
                    part_emit_effects_at_nearby_mobys_pal((s32) ptr_40, coll_process_hit(0.8f, (s32) tmp_vec_40, 0, (s32) ptr_40, (s32)((VecQuad*)tmp_vec_00)));
                }
            }
        }
        if (g_hero.state_timer >= 0x9) {
            hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        }
        DeflectHeroOffSteepSurface_pal(1);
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
            hero_refresh_speed_from_timer_pal();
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
            vec_ptr = g_hero.move_impulse;
            hero_build_move_impulse(0.7f, 0.0f);
            (*(VecQuad*)tmp_vec_00) = *(VecQuad *)g_hero.move_impulse;
            fval_66 = g_hero.target_speed + hero_get_speed_along_forward((s32)((VecQuad*)tmp_vec_00));
            g_hero.target_speed = fval_66;
            if (fval_66 < 0.014f) {
                g_hero.target_speed = 0.014f;
            }
            vec_clear_128((s32) vec_ptr);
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
        approach_speed = fval_152 * 0.0072000003f;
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
        hero_approach_speed(approach_speed, fval_153);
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
        DeflectHeroOffSteepSurface_pal(1);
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
        pad_clamp_stick_to_unit_range((s32)((VecQuad*)tmp_vec_00), (s32) ((char *)&g_hero + 0x9F0), 0.24480002f);
        fval_158 = (g_hero.stick_magnitude * 0.024434613f) * tmp_vec_00[0];
        if ((*(s32*)&g_hero_l03_block_flag) == 0) {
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
        if ((*(s32*)&g_hero_l03_block_flag) != 0) {
            qcopy(tmp_vec_10, g_hero.ground_point);
            hero_apply_mode_transform_reversed((s32) ((VecQuad*)tmp_vec_10), (s32) ((VecQuad*)tmp_vec_10), 0.17f);
            vec_spring_to_target((s32) g_hero.motion.pos, (s32) ((VecQuad*)tmp_vec_10), (s32) ((char *)&g_hero + 0xA00), 0.057600003f, 0.43200004f, 0.15f);
        } else {
            math_spring_float_to_goal((s32) &g_hero.motion.pos[2], (s32) ((char *)&g_hero + 0xA00), g_hero.ground_z + 0.17f, 0.057600003f, 0.43200004f, 0.15f);
        }
        FastVecScale((s32) ((VecQuad*)tmp_vec_10), (s32)g_hero.motion.displacement, 3.0f);
        FastVecAdd((s32) ((VecQuad*)tmp_vec_10), (s32) ((VecQuad*)tmp_vec_10), (s32)g_hero.motion.body_center);
        val_34 = coll_process_hit(0.57f, (s32) ((VecQuad*)tmp_vec_10), 0, (s32) g_hero.moby, 0);
        if (val_34 != 0) {
            FastVecScale((s32) ((VecQuad*)tmp_vec_20), (s32)g_hero.motion.displacement, 7.0f);
            for (val_69 = 0; val_69 < val_34; val_69++) {
                if (moby_is_in_special_class_range(((s32 *)g_nearby_l03_moby_list)[val_69]) != 0) {
                    moby_queue_hit(((s32 *)g_nearby_l03_moby_list)[val_69], (s32) g_hero.moby, 0x10000, (s32) &g_hero.motion, (s32) ((VecQuad*)tmp_vec_20), 1.0f);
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
        ((HeroView *)g_hero_l03_motion_params)->f[0x60/4] = (f32) -fval_167;
        ((HeroView *)g_hero_l03_motion_params)->f[0x278/4] = fval_24;
        ((HeroView *)g_hero_l03_motion_params)->f[0x1C8/4] = fval_24;
        break;
    case HERO_STATE_GRIND:                                      /* switch 1 */
    case HERO_STATE_GRIND_JUMP:                                      /* switch 1 */
    case HERO_STATE_GRIND_RAIL_TRANSFER:                                      /* switch 1 */
    case HERO_STATE_GRIND_ATTACK:                                      /* switch 1 */
    case HERO_STATE_GRIND_HURT:                                      /* switch 1 */
        val_92 = g_hero.state.current;
        if (((u32) (val_92 - 0x28) >= 2U) && (val_92 != HERO_STATE_GRIND_HURT)) {
            snd_update_slot_object(0, (s32) g_hero.moby, 0);
        } else {
            val_27 = g_hero.sound_slots[0];
            if (val_27 != -1) {
                ptr_12 = VOICE_ROW(val_27);
                if (((s32)ptr_12->voice.moby) == g_hero.moby) {
                    if ((ptr_12->voice.state) != VOICE_FREE) {
                        snd_stop_voice(val_27);
                    }
                }
            }
            g_hero.sound_slots[0] = -1;
        }
        val_93 = g_hero.state.current;
        if ((val_93 == HERO_STATE_GRIND) || (val_93 == HERO_STATE_GRIND_ATTACK)) {
            qcopy(tmp_vec_00, g_hero.motion.pos);
            fval_71 = FastAddRotations(g_hero.rail_dir_yaw, math_random_signed_float_range(0.0f, 0.52359885f));
            fval_88 = math_random_float_range(0.080000006f, 0.14000002f);
            tmp_vec_10[0] = FastCos(fval_71) * fval_88;
            fval_27 = FastSin(fval_71) * fval_88;
            tmp_vec_10[2] = 0.0f;
            tmp_vec_10[1] = fval_27;
            tmp_vec_10[2] = math_random_float_range(0.060000002f, 0.10000001f);
            tmp_vec_10[3] = -0.012f;
            part_spawn_white_flash_pal((s32)((VecQuad*)tmp_vec_00), (s32) ((VecQuad*)tmp_vec_10), 0, -1.0f);
        }
        ptr_20 = (void *)g_hero.items[0].item_id;
        local_11c = 0;
        val_32 = ((&g_item_l03_record_table[g_item_slot_to_record[(s32)ptr_20]])->hold_type != 0);
        if ((s32)ptr_20 == 0xD) {
            val_32 = 0;
        }
        if (val_32 != 0) {
            local_11c = g_hero.item_anim_held != 0;
        }
        ptr_35 = &g_hero.motion;
        find_nearest_path_point((s32)g_hero.rail_spline, (s32) ptr_35, (s32) g_hero.rail_point, (s32) &g_hero.rail_segment, (s32) &g_hero.rail_seg_frac, g_hero.rail_spline_loops, 999.0f, 2.0f, 2.5f);
        if (g_hero.rail_switching != 0) {
            find_nearest_path_point((s32)g_hero.transfer_from_spline, (s32) ptr_35, (s32) g_hero.prev_rail_point, (s32) &g_hero.prev_rail_segment, (s32) &g_hero.prev_rail_seg_frac, g_hero.transfer_from_loops, 999.0f, 2.0f, 2.5f);
        }
        val_68 = 0;
        if (g_hero.ground_distance > 1.0699999f) {
            val_94 = g_hero.state.current;
            if ((val_94 != HERO_STATE_GRIND_JUMP) && (val_94 != HERO_STATE_GRIND_HURT) && (g_hero.rail_switching == 0)) {
                val_68 = g_hero.control_mode_timer >= 0x1a;
            }
        }
        if (val_68 != 0) {
            g_hero.unk_6C8 = (s32) (g_hero.unk_6C8 + 1);
        } else {
            g_hero.unk_6C8 = 0;
        }
        val_35 = g_hero.rail_off_frames;
        if (((val_35 != 0) && ((g_hero.rail_off_frames = val_35 + 1) != 0)) || (val_68 != 0)) {
            qcopy(g_hero.motion.velocity, g_hero.motion.resolved_velocity);
            ptr_52 = ((void*)((char *)&g_hero + 0xF0)) - 0xF0;
            if ((u32) ((*(s32*)((s8 *)(ptr_52) + 0x2294)) - 0x28) < 2U) {
                ApplyHeroGravityAndJumpMotion_pal();
            } else {
                if (vec_length_xy((s32)g_hero.motion.velocity) < 0.050000004f) {
                    ApproachValue((s32)((char *)&g_hero + 0xF0) + 0xC4, 0.080000006f, 0.016f);
                    (*(f32*)((s8 *)(ptr_52) + 0xF0)) = FastCos((*(f32*)((s8 *)(ptr_52) + 0x64C))) * (*(f32*)((s8 *)(ptr_52) + 0x1B4));
                    (*(f32*)((s8 *)(ptr_52) + 0xF4)) = FastSin((*(f32*)((s8 *)(ptr_52) + 0x64C))) * (*(f32*)((s8 *)(ptr_52) + 0x1B4));
                }
                (*(f32*)((s8 *)(ptr_52) + 0xF8)) = (f32) ((*(f32*)((s8 *)(ptr_52) + 0xF8)) - 0.0088f);
            }
        } else {
            fval_51 = (f32) g_hero.grind_direction;
            fval_143 = g_hero.grind_speed * fval_51;
            if (g_hero.state.current == HERO_STATE_GRIND_HURT) {
                fval_143 = g_hero.grind_recoil_speed * fval_51;
            }
            Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32)((VecQuad*)tmp_vec_00), (s32) &g_hero.rail_segment, (s32) &g_hero.rail_seg_frac, g_hero.rail_spline_loops, fval_143);
            if (g_hero.rail_switching != 0) {
                Spline_AdvanceByDistance((s32)g_hero.transfer_from_spline, (s32) ((VecQuad*)tmp_vec_10), (s32) &g_hero.prev_rail_segment, (s32) &g_hero.prev_rail_seg_frac, g_hero.transfer_from_loops, fval_143);
            }
            if (g_hero.control_mode_timer >= 0x4c) {
                fval_72 = g_hero.motion.full_speed * 25.333334f;
                qcopy(tmp_vec_20, g_hero.motion.pos);
                local_fc = g_hero.rail_segment;
                local_100 = g_hero.rail_seg_frac;
                val_30 = Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32) ((VecQuad*)tmp_vec_20), (s32) &local_fc, (s32) &local_100, g_hero.rail_spline_loops, fval_72);
                qcopy(tmp_vec_30, g_hero.motion.pos);
                local_fc = g_hero.rail_segment;
                local_100 = g_hero.rail_seg_frac;
                if ((((val_30 | Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32) ((VecQuad*)tmp_vec_30), (s32) &local_fc, (s32) &local_100, g_hero.rail_spline_loops, fval_72 + 0.1f)) == 0) || (g_hero.rail_spline_loops != 0)) && (g_hero.state.current == HERO_STATE_GRIND)) {
                    fval_144 = fast_subtract_rotations(g_hero.rail_dir_yaw, fast_arc_tan(tmp_vec_30[0] - tmp_vec_20[0], tmp_vec_30[1] - tmp_vec_20[1])) * 0.47f;
                    if (fval_144 > 0.78539824f) {
                        fval_144 = 0.78539824f;
                    }
                    if (fval_144 < -0.78539824f) {
                        fval_144 = -0.78539824f;
                    }
                    cam_set_limits_first(0.03f, 0.2f);
                    if (g_hero.grind_anim_variant != 0) {
                        (*(f32*)&g_hero_l03_signed_scalar) = -fval_144;
                    } else {
                        (*(f32*)&g_hero_l03_signed_scalar) = fval_144;
                    }
                }
            }
            val_95 = g_hero.state.current;
            if ((val_95 != HERO_STATE_GRIND_JUMP) && (val_95 != HERO_STATE_GRIND_HURT) && (val_95 != HERO_STATE_GRIND_RAIL_TRANSFER)) {
                (*(f32*)&g_hero_l03_speed_value) = fast_arc_tan(vec_length_xy((s32) g_hero.motion.displacement), g_hero.motion.displacement[2]);
            }
            if (val_32 != 0) {
                cam_limit = 0.43200004f;
                cam_set_limits_fourth(0.024480002f, cam_limit);
                cam_set_limits_second(0.03888f, cam_limit);
                cam_set_limits_third(0.03888f, cam_limit);
                val_24 = (s32)g_hero.grind_look_moby;
                if (val_24 != 0) {
                    FastVecSub((s32) ((VecQuad*)tmp_vec_20), val_24 + 0x10, (s32) g_hero.motion.pos);
                    matrix_mul_vec3((s32) ((VecQuad*)tmp_vec_20), (s32) ((VecQuad*)tmp_vec_20), (s32) g_hero.inv_rot_matrix);
                    fval_44 = fast_arc_tan(tmp_vec_20[0], tmp_vec_20[1]);
                    if ((*(u8*)((s8 *)((char *)g_hero.moby) + 0x42)) == 0x31) {
                        fval_44 = fast_subtract_rotations(fval_44, 1.5707965f);
                        ((HeroView *)g_hero_l03_motion_params)->f[0x278/4] = (f32) (fval_44 * 0.3f);
                        ((HeroView *)g_hero_l03_motion_params)->f[0x1C8/4] = (f32) (fval_44 * 0.2f);
                    } else {
                        fval_44 = fast_subtract_rotations(fval_44, -1.5707965f);
                        ((HeroView *)g_hero_l03_motion_params)->f[0x278/4] = (f32) (fval_44 * 0.3f);
                        ((HeroView *)g_hero_l03_motion_params)->f[0x1C8/4] = (f32) (fval_44 * 0.5f);
                    }
                } else {
                    val_101 = (*(u8*)((s8 *)((char *)g_hero.moby) + 0x43));
                    if (val_101 == 0x31) {
                        fval_161 = 0.58823526f;
                        fval_114 = FastAddRotations(-0.8203048f, g_hero.rail_lean);
                        fval_145 = 0.73303837f;
                        ((HeroView *)g_hero_l03_motion_params)->f[0x278/4] = fval_114;
                        ((HeroView *)g_hero_l03_motion_params)->f[0x118/4] = FastAddRotations(fval_145, g_hero.rail_lean * fval_161);
                        ((HeroView *)g_hero_l03_motion_params)->f[0x1C8/4] = FastAddRotations(fval_145, g_hero.rail_lean * fval_161);
                    } else if (val_101 == 0x48) {
                        fval_161 = 0.5f;
                        fval_114 = FastAddRotations(0.13962635f, g_hero.rail_lean);
                        fval_145 = -0.06981318f;
                        ((HeroView *)g_hero_l03_motion_params)->f[0x278/4] = fval_114;
                        ((HeroView *)g_hero_l03_motion_params)->f[0x118/4] = FastAddRotations(fval_145, g_hero.rail_lean * fval_161);
                        ((HeroView *)g_hero_l03_motion_params)->f[0x1C8/4] = FastAddRotations(fval_145, g_hero.rail_lean * fval_161);
                    } else if (val_101 == 0x47) {
                        fval_161 = 0.58823526f;
                        fval_114 = FastAddRotations(-0.8203048f, g_hero.rail_lean);
                        fval_145 = 0.73303837f;
                        ((HeroView *)g_hero_l03_motion_params)->f[0x278/4] = fval_114;
                        ((HeroView *)g_hero_l03_motion_params)->f[0x118/4] = FastAddRotations(fval_145, g_hero.rail_lean * fval_161);
                        ((HeroView *)g_hero_l03_motion_params)->f[0x1C8/4] = FastAddRotations(fval_145, g_hero.rail_lean * fval_161);
                    }
                }
            }
            val_37 = path_advance_index((s32)g_hero.rail_spline, g_hero.rail_segment, g_hero.grind_direction, g_hero.rail_spline_loops);
            FastVecSub((s32) ((VecQuad*)tmp_vec_20), (s32) &((VecQuad *)g_hero.rail_spline)[val_37 + 1], (s32)((VecQuad*)tmp_vec_00));
            if (FastVecLength((s32) ((VecQuad*)tmp_vec_20)) < 0.001f) {
                if (g_hero.rail_segment == val_37) {
                    g_hero.rail_off_frames = 1;
                } else {
                    goto block_807;
                }
            } else {
                g_hero.rail_dir_yaw = fast_arc_tan(tmp_vec_20[0], tmp_vec_20[1]);
                g_hero.rail_pitch = fast_arc_tan(vec_length_xy((s32) ((VecQuad*)tmp_vec_20)), M2C_BITWISE(f32, tmp_vec_20[2]));
block_807:
                g_hero.motion.move_yaw = FastAddRotations(g_hero.rail_dir_yaw, g_hero.grind_yaw_offset);
                hero_steer_heading(0, 0.0216f, 0.21600002f, 0.12566373f);
                val_96 = g_hero.state.current;
                if ((((u32) (val_96 - 0x28) < 2U) && (g_hero.frames_since_landing == 0)) || (val_96 == HERO_STATE_GRIND_HURT)) {
                    if (g_hero.rail_gap_jump != 0) {
                        fval_31 = fast_arc_tan(g_hero.jump_target_pos[0] - g_hero.motion.pos[0], g_hero.jump_target_pos[1] - g_hero.motion.pos[1]);
                        if (FastDiffRots(g_hero.motion.rot[2], fval_31) < 1.5707965f) {
                            g_hero.motion.move_yaw = fval_31;
                            hero_steer_heading(0, 0.057600003f, 0.28800002f, 0.12566373f);
                        }
                    }
                    if ((g_hero.rail_switching != 0) && (g_hero.rail_transfer_frames < 0x29)) {
                        FastVecSub((s32) ((VecQuad*)tmp_vec_20), (s32)((VecQuad*)tmp_vec_00), (s32) ((VecQuad*)tmp_vec_10));
                        val_38 = g_hero.rail_transfer_frames + 1;
                        g_hero.rail_transfer_frames = val_38;
                        FastVecScale((s32) ((VecQuad*)tmp_vec_20), (s32) ((VecQuad*)tmp_vec_20), (f32) val_38 * 0.025f);
                        fval_73 = (f32) (g_hero.rail_transfer_frames - 1) * 0.025f;
                        FastVecSub((s32) ((VecQuad*)tmp_vec_30), (s32)((VecQuad*)tmp_vec_00), (s32) ((VecQuad*)tmp_vec_10));
                        FastVecScale((s32) ((VecQuad*)tmp_vec_30), (s32) ((VecQuad*)tmp_vec_30), fval_73);
                        g_hero.motion.pos[2] = (f32) (g_hero.motion.pos[2] + (M2C_BITWISE(f32, tmp_vec_20[2]) - tmp_vec_30[2]));
                        FastVecAdd((s32) ((VecQuad*)tmp_vec_30), (s32) ((VecQuad*)tmp_vec_10), (s32) ((VecQuad*)tmp_vec_20));
                        FastVecSub((s32) ((VecQuad*)tmp_vec_20), (s32) ((VecQuad*)tmp_vec_30), (s32) g_hero.motion.pos);
                        g_hero.motion.velocity[0] = tmp_vec_20[0];
                        g_hero.motion.velocity[1] = tmp_vec_20[1];
                        FastVecSub((s32) ((VecQuad*)tmp_vec_20), (s32)((VecQuad*)tmp_vec_00), (s32) g_hero.rail_point);
                        fval_97 = g_hero.rail_point[2];
                        fval_52 = g_hero.motion.pos[2] + M2C_BITWISE(f32, tmp_vec_20[2]);
                        g_hero.motion.pos[2] = fval_52;
                        if (fval_52 < fval_97) {
                            if (g_hero.rail_transfer_frames < 0x29) {
                                if (fval_52 < fval_97) {
                                    g_hero.motion.pos[2] = fval_97;
                                }
                            }
                        }
                    } else {
                        FastVecSub((s32) ((VecQuad*)tmp_vec_20), (s32)((VecQuad*)tmp_vec_00), (s32)g_hero.rail_point);
                        g_hero.motion.velocity[0] = tmp_vec_20[0];
                        g_hero.motion.velocity[1] = tmp_vec_20[1];
                        g_hero.motion.pos[2] = (f32) (g_hero.motion.pos[2] + M2C_BITWISE(f32, tmp_vec_20[2]));
                        FastVecSub((s32) ((VecQuad*)tmp_vec_30), (s32)g_hero.rail_point, (s32)g_hero.motion.pos);
                        tmp_vec_30[2] = 0.0f;
                        if (FastVecLength((s32) ((VecQuad*)tmp_vec_30)) > 0.020000001f) {
                            vec_scale_to_length((s32) ((VecQuad*)tmp_vec_30), (s32) ((VecQuad*)tmp_vec_30), 0.020000001f);
                        }
                        g_hero.motion.pos[0] = (f32) (g_hero.motion.pos[0] + tmp_vec_30[0]);
                        g_hero.motion.pos[1] = (f32) (g_hero.motion.pos[1] + tmp_vec_30[1]);
                    }
                    if (g_hero.state.current == HERO_STATE_GRIND_HURT) {
                        g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - 0.0092f);
                    } else {
                        ApplyHeroGravityAndJumpMotion_pal();
                    }
                } else {
                    g_hero.rail_switching = 0;
                    fval_115 = 0.0f;
                    if ((g_hero.stick_magnitude > 0.2f) && (local_11c != 0)) {
                        hero_resolve_stick_direction(1.0f, 0);
                        fval_115 = fast_subtract_rotations(g_hero.motion.move_yaw, g_hero.rail_dir_yaw);
                        if (fval_115 > 0.78539824f) {
                            fval_115 = 0.78539824f;
                        } else if (fval_115 < -0.78539824f) {
                            fval_115 = -0.78539824f;
                        }
                    }
                    math_approach_with_velocity((s32)&g_hero.rail_lean, fval_115, (s32)&g_hero.grind_lean_vel, 0.0216f, 0.43200004f, 0.0f, 0);
                    ApproachValue((s32)&g_hero.grind_base_speed, 0.24000001f, 0.006f);
                    local_104 = g_hero.rail_segment;
                    local_108 = g_hero.rail_seg_frac;
                    ratio = 0.3f;
                    qcopy(tmp_vec_20, g_hero.motion.pos);
                    Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32) ((VecQuad*)tmp_vec_20), (s32) &local_104, (s32) &local_108, g_hero.rail_spline_loops, ratio);
                    fval_28 = fast_arc_tan(vec_distance_xy((s32)g_hero.rail_point, (s32) ((VecQuad*)tmp_vec_20)), M2C_BITWISE(f32, tmp_vec_20[2]) - g_hero.rail_point[2]);
                    if (fval_28 > 0.0f) {
                        fval_123 = fval_28 * -0.09549296f;
                        if (fval_28 > 0.26179942f) {
                            g_hero.grind_pose = 0;
                        } else if ((fval_28 < 0.13962635f) && (g_hero.grind_pose == 0)) {
                            g_hero.grind_pose = -1;
                        }
                    } else {
                        fval_123 = -fval_28 * 0.4583662f;
                        if (fval_28 < -0.19198623f) {
                            g_hero.grind_pose = 1;
                        } else if ((fval_28 > -0.122173056f) && (g_hero.grind_pose == 1)) {
                            g_hero.grind_pose = -1;
                        }
                    }
                    if (g_hero.grind_slope_speed < fval_123) {
                        ApproachValue((s32) &g_hero.grind_slope_speed, fval_123, 0.0032000002f);
                    } else {
                        ApproachValue((s32) &g_hero.grind_slope_speed, fval_123, 0.00080000004f);
                    }
                    if (g_hero.grind_slope_speed > 0.24000001f) {
                        g_hero.grind_slope_speed = 0.24000001f;
                    }
                    if (g_hero.grind_slope_speed < -0.050000004f) {
                        g_hero.grind_slope_speed = -0.050000004f;
                    }
                    fval_29 = g_hero.grind_base_speed + g_hero.grind_slope_speed;
                    g_hero.grind_speed = fval_29;
                    if (fval_29 < 0.0f) {
                        g_hero.grind_speed = 0.0f;
                    }
                    ptr_26 = g_hero.rail_point;
                    FastVecSub((s32) g_hero.motion.velocity, (s32)((VecQuad*)tmp_vec_00), (s32) ptr_26);
                    ptr_41 = &g_hero.motion;
                    FastVecSub((s32) ((VecQuad*)tmp_vec_20), (s32) ptr_26, (s32) ptr_41);
                    local_10c = -FastVecLength((s32) ((VecQuad*)tmp_vec_20));
                    math_spring_float_to_goal((s32) &local_10c, (s32) &g_hero.rail_pull_speed, 0.0f, 0.0432f, 0.43200004f, 0.14000002f);
                    fval_30 = FastVecLength((s32) ((VecQuad*)tmp_vec_20));
                    if (fval_30 < g_hero.rail_pull_speed) {
                        g_hero.rail_pull_speed = fval_30;
                    }
                    fval_45 = g_hero.rail_pull_speed;
                    if (fval_45 < fval_30) {
                        vec_scale_to_length((s32) ((VecQuad*)tmp_vec_20), (s32) ((VecQuad*)tmp_vec_20), fval_45);
                    }
                    FastVecAdd((s32) ptr_41, (s32) ptr_41, (s32) ((VecQuad*)tmp_vec_20));
                    fval_100 = g_hero.motion.pos[2];
                    fval_96 = g_hero.rail_point[2];
                    if (fval_100 < fval_96) {
                        if (g_hero.ground_distance < 1.0f) {
                            if (fval_100 < fval_96) {
                                g_hero.motion.pos[2] = fval_96;
                            }
                        }
                    }
                }
                if (g_hero.state.current == HERO_STATE_GRIND_ATTACK) {
                    if (g_hero.state_timer < 0x11) {
                        fval_32 = FastAddRotations(g_hero.rail_dir_yaw, math_random_signed_float_range(0.3490659f, 0.6108653f));
                        tmp_vec_50[0] = FastCos(fval_32);
                        tmp_vec_50[1] = FastSin(fval_32);
                        tmp_vec_50[2] = 0.0f;
                        make_hit_descriptor((s32) ((VecQuad*)tmp_vec_20), (s32) g_hero.moby, 0x10000, 1.0f, (s32) tmp_vec_50);
                        qcopy(tmp_vec_60, g_hero.motion.pos);
                        tmp_vec_60[2] += 0.6f;
                        coll_process_hit(1.0f, (s32) ((VecQuad*)tmp_vec_60), 0x10, (s32) g_hero.moby, (s32) ((VecQuad*)tmp_vec_20));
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
        FastVecSub((s32) ((VecQuad*)tmp_vec_60), (s32)g_hero.ledge_hang_pos, (s32)g_hero.unk_550);
        vec_clear_128((s32)g_hero.motion.velocity);
        if (g_hero.state.current == HERO_STATE_LEDGE_SHIMMY_POSITIVE_YAW) {
            FastVecCross((s32) tmp_vec_40, (s32)g_hero.gravity_dir, (s32) ((VecQuad*)tmp_vec_60));
        } else {
            FastVecCross((s32) tmp_vec_40, (s32) ((VecQuad*)tmp_vec_60), (s32)g_hero.gravity_dir);
        }
        vec_scale_to_length((s32) tmp_vec_40, (s32) tmp_vec_40, 0.2f);
        FastVecAdd((s32) tmp_vec_50, (s32)g_hero.motion.pos, (s32) tmp_vec_40);
        if ((hero_find_ledge_grab_pal((s32)&g_hero.motion, (s32)g_hero.motion.rot, 0) != 0) && (hero_find_ledge_grab_pal((s32) tmp_vec_50, (s32)g_hero.motion.rot, (s32)((VecQuad*)tmp_vec_00)) != 0)) {
            FastVecSub((s32)g_hero.motion.velocity, (s32)((VecQuad*)tmp_vec_00), (s32)g_hero.motion.pos);
            val_81 = FloatToInt(g_hero.anim_frame) * 4;
            val_85 = (s32)g_hero_state_buffer;
            vec_scale_to_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, *(f32*)(val_81 + val_85) * 0.5f);
        }
        break;
    case HERO_STATE_SLIP:                                      /* switch 1 */
        g_hero.motion.move_yaw = g_hero.downhill_yaw;
        g_hero.target_speed = 0.11000001f;
        hero_approach_velocity_pal(0.010000001f);
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.0072000003f);
        break;
    case HERO_STATE_FALL:                                       /* switch 1 */
    case HERO_STATE_GRAPPLE_SWING_FALL:                                      /* switch 1 */
        if (g_hero.state.current == HERO_STATE_GRAPPLE_SWING_FALL) {
            fval_124 = 0.0f;
            if (g_hero.ground_distance > 4.0f) {
                fval_124 = 0.43633235f;
            }
            qcopy(tmp_vec_00, g_hero.motion.rot);
            math_approach_with_velocity((s32) &tmp_vec_00[1], fval_124, (s32) &g_hero.motion.rot_spring_vel[1], 0.028800001f, 0.43200004f, 0.052359886f, 0);
            math_approach_with_velocity((s32)((VecQuad*)tmp_vec_00), 0.0f, (s32) g_hero.motion.rot_spring_vel, 0.028800001f, 0.43200004f, 0.052359886f, 0);
            hero_start_pose_offset(g_hero.motion.rot_spring_vel[0], g_hero.motion.rot_spring_vel[1], 0.0f);
            if (g_hero.ground_distance > 1.0f) {
                g_hero.state.step = 1;
            }
        }
        hero_refresh_speed_from_timer_pal();
        if (g_hero.move_lock_timer == 0) {
            hero_update_hop_velocity_pal();
        }
        ptr_60 = g_hero.motion.velocity;
        hero_apply_mode_pose_offsets_pal();
        hero_build_move_impulse(0.7f, 0.0f);
        hero_apply_mode_transform((s32) ptr_60, (s32) ptr_60, g_hero.fall_state_gravity);
        if (cam_get_view_space_height((s32) ptr_60) < -1.0000001f) {
            cam_set_view_space_height((s32) ptr_60, (s32) ptr_60, -1.0000001f);
        }
        break;
    case HERO_STATE_FATAL_FALL:                                      /* switch 1 */
        g_hero.item_use_locked = 1;
        ptr_2 = g_hero.motion.velocity;
        ApproachValue((s32) &g_hero.fatal_fall_roll_rate, g_hero.pivot_rot_x_target, 0.0034906592f);
        ApproachValue((s32) &g_hero.fixed_pivot_rot_y, g_hero.fatal_fall_tumble_target_y, 0.0034906592f);
        hero_start_pose_offset(g_hero.fatal_fall_roll_rate, g_hero.fixed_pivot_rot_y, 0.0f);
        func_L00_002EE4D8((s32) ptr_2, (s32) ptr_2, vec_length_xy((s32) ptr_2) * 0.88f);
        hero_apply_mode_transform((s32) ptr_2, (s32) ptr_2, g_hero.fall_state_gravity);
        if (cam_get_view_space_height((s32) ptr_2) < -1.0000001f) {
            cam_set_view_space_height((s32) ptr_2, (s32) ptr_2, -1.0000001f);
        }
        break;
    case HERO_STATE_LEVITATOR:                                      /* switch 1 */
        snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        lerp_angle = (f32) math_lerp_int(0x2D0, 0xB4, g_hero.levitator_power * 0.02f) * 0.0003490659f;
        gauge_popup_show(2, math_update_angle_and_blend((s32) ((char *)&g_hero + 0x5A0), 0x60FFFFFF, 0x40FFC0A0, lerp_angle), 0, 1.0f - (g_hero.levitator_power * 0.02f));
        val_61 = (s32) ((PadDwords *)&g_pad_state)->held_pressed.l & PAD_CROSS;
        if (g_hero.levitator_power == 0.0f) {
            val_61 = 0;
        }
        if (val_61 != 0) {
            ApproachValue((s32) &g_hero.levitator_power, 0.0f, 0.120000005f);
            ptr_13 = g_hero.motion.velocity;
            cam_offset_point_in_view_space((s32) ptr_13, (s32) ptr_13, 0.036000002f);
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
        (*(f32*)&g_hero_l03_view_space_height) = cam_get_view_space_height((s32)g_hero.motion.velocity);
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
        hero_approach_velocity_pal(fval_125);
        break;
    case HERO_STATE_PACK_GLIDE:                                       /* switch 1 */
        if (hero_slot_item_id(3) == ITEM_HELI_PACK) {
            val_28 = g_hero.sound_slots[4];
            if (val_28 != -1) {
                ptr_14 = VOICE_ROW(val_28);
                if ((((s32)ptr_14->voice.moby) == g_hero.moby) && ((ptr_14->voice.state) != VOICE_FREE)) {
                    snd_stop_voice(val_28);
                }
            }
            g_hero.sound_slots[4] = -1;
            snd_update_slot_object(3, (s32) g_hero.moby, 2);
        } else {
            val_29 = g_hero.sound_slots[3];
            if (val_29 != -1) {
                ptr_15 = VOICE_ROW(val_29);
                if ((((s32)ptr_15->voice.moby) == g_hero.moby) && ((ptr_15->voice.state) != VOICE_FREE)) {
                    snd_stop_voice(val_29);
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
        ptr_27 = g_hero.motion.velocity;
        local_110 = cam_get_view_space_height((s32) ptr_27);
        hero_resolve_stick_direction(fval_163, 0);
        hero_steer_heading(0, 0.036000002f, 0.43200004f, 0.25132746f);
        hero_approach_speed(0.006f, 0.0028000001f);
        hero_compute_push_direction(99999.0f);
        hero_apply_mode_pose_offsets_pal();
        cam_project_vector_onto_view_plane((s32) ptr_27, (s32) ptr_27);
        math_spring_float_to_goal((s32) &local_110, (s32) ((char *)&g_hero + 0xA98), -fval_163 * fval_164, 0.036000002f, 0.43200004f, 0.34000003f);
        hero_apply_mode_transform((s32) ptr_27, (s32) ptr_27, -local_110);
        fval_47 = g_hero.motion.pos[2];
        if (fval_47 < g_hero.smoothed_ground_z) {
            ApproachValue((s32) &g_hero.smoothed_ground_z, fval_47, 0.080000006f);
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
        val_10 = g_hero.takeoff_frame;
        val_25 = g_hero.state_timer;
        if (val_25 == val_10) {
            qcopy(g_hero.fall_look_point, g_hero.motion.pos);
        }
        if ((g_hero.frames_since_landing != 0) || ((val_25 < val_10) && (val_97 = g_hero.state.current, (val_97 != HERO_STATE_HIGH_JUMP)) && (val_97 != HERO_STATE_PACK_LONG_JUMP) && (val_97 != HERO_STATE_JUMP_12) && (val_97 != HERO_STATE_WALL_JUMP) && (val_97 != HERO_STATE_LEDGE_JUMP) && (val_97 != HERO_STATE_JUMP_137) && (val_97 != HERO_STATE_CLANK_LEDGE_JUMP))) {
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
                val_51 = g_hero.state_timer;
                if (val_51 < (g_hero.takeoff_frame + 3)) {
                    cam_offset_point_by_side_direction((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, (f32) val_51 * 0.0064000003f);
                }
            }
            if (g_hero.state.current == HERO_STATE_PACK_JUMP) {
                val_52 = g_hero.state_timer;
                if (val_52 < 0x1c) {
                    cam_offset_point_by_side_direction((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, (f32) val_52 * 0.021200001f);
                }
            }
            if ((g_hero.state_timer < 0x8) && (g_hero.stick_magnitude > 0.2f)) {
                qcopy(tmp_vec_00, g_hero.motion.pos);
                cam_offset_point_in_view_space((s32)((VecQuad*)tmp_vec_00), (s32)((VecQuad*)tmp_vec_00), 0.5f);
                cam_offset_point_by_side_direction((s32) ((VecQuad*)tmp_vec_10), (s32)((VecQuad*)tmp_vec_00), 0.95f);
                if (CollLine((s32)((VecQuad*)tmp_vec_00), (s32) ((VecQuad*)tmp_vec_10), 4, (s32) g_hero.moby, 0) != 0) {
                    g_hero.jump_blocked_ahead = 1;
                }
            }
        } else {
            hero_update_hop_velocity_pal();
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
        if (g_hero.vehicle_mode == HERO_AS_CLANK) {
            UpdateHeroMotionResponseParameters_pal();
        }
        val_98 = g_hero.state.current;
        if ((val_98 == HERO_STATE_PACK_LONG_JUMP) || (val_98 == HERO_STATE_THRUSTER_JUMP)) {
            moby_update_transform_history_followers((s32) ((char *)&g_hero + 0x18E0), (g_hero.state_timer < 0xb) ? 0 : 2);
        }
        if (g_hero.state.current == HERO_STATE_BOUNCE_JUMP) {
            moby_update_transform_history_followers((s32) ((char *)&g_hero + 0x18E0), (g_hero.state_timer < 0xc) ? 0 : 2);
        }
        if (g_hero.state.current == HERO_STATE_PACK_LONG_JUMP) {
            if (g_hero.state_timer >= 8) {
                if (g_hero.anim_frame < 28.0f) {
                    hero_build_relative_point((s32)((VecQuad*)tmp_vec_00), 1, 0.8f, 0.0f, 0.3f);
                    val_39 = coll_process_hit(0.9f, (s32)((VecQuad*)tmp_vec_00), 0, (s32) g_hero.moby, 0);
                    if (val_39 != 0) {
                        FastVecScale((s32) ((VecQuad*)tmp_vec_10), (s32) g_hero.motion.displacement, 7.0f);
                        for (val_70 = 0; val_70 < val_39; val_70++) {
                            if (moby_is_in_special_class_range(((s32 *)g_nearby_l03_moby_list)[val_70]) != 0) {
                                moby_queue_hit(((s32 *)g_nearby_l03_moby_list)[val_70], (s32) g_hero.moby, 0x10000, (s32) &g_hero.motion, (s32) ((VecQuad*)tmp_vec_10), 1.0f);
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
        ptr_59 = g_hero.motion.velocity;
        cam_set_view_space_vector_length((s32) ptr_59, (s32) ptr_59, fval_146);
        hero_apply_mode_transform((s32) ptr_59, (s32) ptr_59, 0.004f);
        break;
    case HERO_STATE_SURFACE_HURT:                                      /* switch 1 */
        qzero(g_drive_velocity_view);
        g_hero.motion.velocity[2] = -0.46000004f;
        break;
    case HERO_STATE_APPROACH_TARGET_POSE:                                      /* switch 1 */
        FastVecSub((s32)((VecQuad*)tmp_vec_00), (s32)g_hero.target_pose, (s32)g_hero.motion.pos);
        g_hero.motion.move_yaw = fast_arc_tan(tmp_vec_00[0], tmp_vec_00[1]);
        fval_35 = vec_length_xy((s32)((VecQuad*)tmp_vec_00));
        if (fval_35 > 0.2f) {
            hero_view = &g_hero;
            hero_view->stick_magnitude = 1.0f;
            g_hero.motion.move_yaw = fast_arc_tan(tmp_vec_00[0], tmp_vec_00[1]);
            g_hero.target_speed = fval_35;
            if (fval_35 < g_hero_l03_speed_params[0][2]) {
                g_hero.target_speed = g_hero_l03_speed_params[0][1] * 0.020000001f;
            } else {
                g_hero.target_speed = g_hero_l03_speed_params[1][1] * 0.020000001f;
            }
            if (g_hero.vehicle_mode == HERO_AS_CLANK) {
                g_hero.target_speed = 0.018000001f;
            }
        } else {
            g_hero.stick_magnitude = 1.0f;
            g_hero.motion.move_yaw = (f32) g_hero.target_pose[3];
            g_hero.target_speed = 0.0f;
        }
        speed_scale = 1.0f;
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
        hero_approach_speed(speed_scale * 0.0072000003f, 0.008f);
        hero_compute_push_direction(99999.0f);
        if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            DeflectHeroOffSteepSurface_pal(1);
        }
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.displacement, 0.010000001f);
            hero_cancel_velocity_into_wall_pal();
        } else {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0216f);
        }
        {
            s32 found, k, m;
            qcopy(tmp_vec_10, g_hero.motion.body_center);
            found = coll_process_hit(g_hero.capsule_radius + 0.2f, (s32)((VecQuad*)tmp_vec_10), 0, (s32) g_hero.moby, 0);
            for (k = 0; k < found; k++) {
                m = ((s32 *)g_nearby_l03_moby_list)[k];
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
        FastVecSub((s32)((VecQuad*)tmp_vec_00), (s32)g_hero.target_pose, (s32)g_hero.motion.pos);
        if (FastVecDot((s32)((VecQuad*)tmp_vec_00), (s32)g_hero.motion.momentum) < 0.0f) {
            vec_clear_128((s32)g_hero.motion.momentum);
        }
        vec_clear_128((s32)g_hero.motion.velocity);
        hero_shrink_vector_by_amount(0.0108f);
        DeflectHeroOffSteepSurface_pal(0);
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
    case HERO_STATE_BURN_DEATH:                                      /* switch 1 */
        part_emit_hero_radial_particles_pal();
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
        DeflectHeroOffSteepSurface_pal(0);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) (g_hero.motion.velocity), (s32) g_hero.motion.resolved_velocity_z, 0.010000001f);
            hero_cancel_velocity_into_wall_pal();
            break;
        }
        hero_apply_mode_transform((s32) (g_hero.motion.velocity), (s32) (g_hero.motion.velocity), 0.0216f);
        break;
    case HERO_STATE_CLANK_ATTACK:                                      /* switch 1 */
        g_hero.target_speed = 0.0f;
        ptr_53 = (s32) &g_hero_state_params[g_hero.attack_record];
        val_15 = (*(s32*)((s8 *)(ptr_53) + 4));
        switch (val_15) {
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
            fval_58 = g_hero.anim_frame;
            if ((f32) (*(s32*)((s8 *)(ptr_53) + 0x1C)) <= fval_58) {
                if (fval_58 <= (f32) (*(s32*)((s8 *)(ptr_53) + 0x20))) {
                    val_31 = (((*(s32*)((s8 *)(ptr_53) + 4)) ^ 1) == 0) ? 0 : 2;
                    moby_transform_joint_to_world((s32) g_hero.moby, val_31, (s32) ((VecQuad*)tmp_vec_10));
                    moby_transform_joint_to_world((s32) g_hero.moby, val_31 | 1, (s32) ((VecQuad*)tmp_vec_20));
                    FastVecAdd((s32)((VecQuad*)tmp_vec_00), (s32) ((VecQuad*)tmp_vec_10), (s32) ((VecQuad*)tmp_vec_20));
                    FastVecScale((s32)((VecQuad*)tmp_vec_00), (s32)((VecQuad*)tmp_vec_00), 0.5f);
                    coll_sweep_from_object((s32) g_hero.moby, (s32)((VecQuad*)tmp_vec_00), 0x10000, 0.25f, 1.0f, 1.0f, 0, 1, 0);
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
        hero_approach_velocity_pal(0.010000001f);
        fval_1 = 0.0072000003f;
        ptr_3 = g_hero.motion.resolved_velocity_z;
        hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32) ptr_3, fval_1);
        break;
    case HERO_STATE_CLANK_FALL:                                      /* switch 1 */
        hero_resolve_stick_direction(0.060000002f, 0);
        if (g_hero.move_lock_timer == 0) {
            hero_update_hop_velocity_pal();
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
        fval_135 = 0.19896756f;
        fval_127 = 0.04752f;
        if (g_hero.run_quick_turn != 0) {
            fval_135 = 0.23387417f;
            fval_127 = 0.053280003f;
        }
        hero_steer_heading(0, fval_127, 0.21600002f, fval_135);
        hero_approach_speed(0.0072000003f, 0.008f);
        if (g_hero.motion.flat_speed < 0.014f) {
            g_hero.run_turning = 1U;
            if ((math_fabs(g_hero.motion.yaw_error) > 1.7453294f) && (g_hero.stick_magnitude > 0.8f)) {
                g_hero.run_quick_turn = 1U;
            }
        }
        fval_76 = ReadPadFloatHistory(0);
        if ((FastDiffRots(fval_76, ReadPadFloatHistory(2)) > 2.617994f) && (math_fabs(g_hero.motion.yaw_error) > 1.2217306f) && (g_hero.stick_magnitude > 0.8f)) {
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
                fval_168 = 0.060000002f - (math_fabs(g_hero.motion.yaw_error) * 0.025464792f);
                if (fval_168 < 0.0f) {
                    fval_168 = 0.0f;
                }
                if (fval_168 < g_hero.target_speed) {
                    g_hero.target_speed = fval_168;
                }
            }
        }
        if (g_hero.run_turning != 0) {
            hero_compute_push_direction(g_hero.motion.move_yaw);
        } else {
            hero_compute_push_direction(99999.0f);
        }
        DeflectHeroOffSteepSurface_pal(1);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.010000001f);
            hero_cancel_velocity_into_wall_pal();
        } else {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0216f);
        }
        break;
    case HERO_STATE_CLANK_HURT:                                      /* switch 1 */
        fval_48 = vec_length_xy((s32)g_hero.motion.velocity);
        if (g_hero.air_frames != 0) {
            fval_48 = fval_48 * 0.98800004f;
        } else {
            fval_48 = fval_48 * 0.90400004f;
        }
        func_L00_002EE4D8((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, fval_48);
        ptr_54 = ((void*)((char *)&g_hero + 0xF0)) - 0xF0;
        (*(s32*)((s8 *)(ptr_54) + 0xF8)) = 0;
        if ((*(s16*)((s8 *)(ptr_54) + 0x34E)) != 0) {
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
        FastVecSub((s32) ((VecQuad*)tmp_vec_60), (s32)g_hero.ledge_hang_pos, (s32)g_hero.unk_550);
        vec_clear_128((s32) g_hero.motion.velocity);
        if (g_hero.state.current == HERO_STATE_CLANK_LEDGE_SHIMMY_YAW_PLUS_90) {
            FastVecCross((s32) tmp_vec_40, (s32) g_hero.gravity_dir, (s32) ((VecQuad*)tmp_vec_60));
        } else {
            FastVecCross((s32) tmp_vec_40, (s32) ((VecQuad*)tmp_vec_60), (s32) g_hero.gravity_dir);
        }
        vec_scale_to_length((s32) tmp_vec_40, (s32) tmp_vec_40, 0.2f);
        FastVecAdd((s32) tmp_vec_50, (s32)g_hero.motion.pos, (s32) tmp_vec_40);
        if ((hero_find_ledge_grab_pal((s32)&g_hero.motion, (s32)g_hero.motion.rot, 0) != 0) && (hero_find_ledge_grab_pal((s32) tmp_vec_50, (s32)g_hero.motion.rot, (s32)((VecQuad*)tmp_vec_00)) != 0)) {
            FastVecSub((s32)g_hero.motion.velocity, (s32)((VecQuad*)tmp_vec_00), (s32)g_hero.motion.pos);
            vec_scale_to_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, g_hero_scale_table[FloatToInt(g_hero.anim_frame)] * 0.5f);
            break;
        }
        break;
    case 0x60:                                      /* switch 1 */
    case HERO_STATE_CUTSCENE:                                      /* switch 1 */
        vec_clear_128((s32)g_hero.motion.velocity);
        break;
    }
    if (local_114 != g_hero.state.step) {
        g_hero.step_frames = 0;
    }
    if (local_118 != (ptr_21->next_seq)) {
        g_hero.anim_seq_frames = 0;
    }
}
