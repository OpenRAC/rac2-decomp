#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/camera.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/particles.h"
#include "game/ui.h"
#include "enums/hero_state.h"
#include "structs/camera.h"
#include "enums/hero_anim.h"
#include "structs/usage_stat.h"
#include "structs/voice.h"
#include "structs/pad.h"
#include "structs/vector.h"
#include "structs/moby.h"
#include "enums/item_id.h"
#include "structs/hero_attack.h"
#include "structs/hero.h"
#include "structs/hit_info.h"

extern int moby_is_in_special_class_range(struct Moby *moby);
extern void moby_trail_start(void *target, struct MobyTrail *object);
extern void moby_trail_update(int, int);

extern char g_drive_velocity_view[];
extern UsageStat g_progress_statistics[];
extern u8 g_hero_state_machine_word[];
extern u32 g_frame_counter MACRO_ADDR;
extern s32 g_current_map_index MACRO_ADDR;
extern u8 g_status_flag_b[0x40] MACRO_ADDR;
extern u8 g_hero_override_flag MACRO_ADDR;
extern f32 g_hero_speed_limits[][4] MACRO_ADDR;
extern s32 g_hero_l19_lock_flag MACRO_ADDR;
extern u8 g_hero_state_value_data[];
extern s32 g_hero_l19_busy_flag MACRO_ADDR;
extern s32 g_frame_l19_counter MACRO_ADDR;
extern s32 g_water_l19_ripple_surface MACRO_ADDR;
extern s32 g_water_l19_ripple_param MACRO_ADDR;
extern CameraSystem g_camera_l19_state;
extern u8 g_camera_l19_yaw[];
extern u8 g_camera_l19_view_height[];
extern u8 g_impact_l19_moby_table[];
extern HeroEase g_hero_joint_eases_l19[];
extern HeroAttack g_hero_l19_state_table[];
extern u8 g_hero_l19_blend_table[];
extern s32 coll_process_hit(f32, s32, s32, s32, s32);
extern void refresh_moby_spatial_bounds(s32);
extern void make_hit_descriptor(s32, s32, s32, f32, s32);
extern void moby_queue_hit(s32, s32, s32, s32, s32, f32);
extern void *part_spawn_bubble_pal(s32, s32, f32, f32);
extern void pad_clamp_stick_to_unit_range(s32, s32, f32);
extern float AdjustHeroAnimationSpeedForTargetFrame(f32, f32, f32, f32);
extern void hero_start_pose_offset(f32, f32, f32);
extern void part_emit_hero_side_particles_pal(s32, s32);
extern void part_emit_hero_trail_spark_pal(s32, s32);
extern void EmitHeroRandomizedMotionEffects_pal(s32, s32, s32);
extern void part_emit_hero_dust_and_debris_pal(s32, s32, s32);
extern void EmitHeroTimedEffects_pal(void);
extern void ProbeHeroAirborneWallContact_pal(void);
extern s32 ProbeLedgeGrab_pal(s32, s32, s32);
extern s32 hero_slot_item_id(s32);
extern void hero_update_turn_from_anim_pal(void);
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
extern void hero_approach_velocity_pal(f32);
extern void ApplyHeroGravityAndJumpMotion_pal(void);
extern void UpdateHeroVelocityForStateWithYawSpring_pal(void);
extern void hero_l00_select_aim_target(f32, f32, f32);
extern void hero_apply_mode_pose_offsets_pal(void);
extern void UpdateHeroLeanAndSwayParameters(void);
extern void hero_apply_reference_tilt_rotation(s32, s32, s32, f32, f32, f32);
extern void hero_shrink_vector_by_amount(f32);
extern f32 hero_get_direction_angle_delta(s32, s32);
extern s32 hero_play_sound(s32, s32);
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
extern void moby_trail_add_copy(s32, s32, s32, f32);
extern void UpdateHeroAimTarget(f32, f32, f32);
extern void hero_update_held_grab_pal(void);
extern s32 shooter_update_ranged_attack_pal(s32);
extern s32 hero_get_anim_id(s32);
extern void hero_detach_from_object_pal(s32);
extern void ClipHeroVelocityAtWall_pal(s32);
extern s32 hero_l19_set_move_state_pal(s32, s32);
extern char g_impact_effect_data[] MACRO_ADDR;
extern void moby_l00_raise_state_to_8();
extern void moby_raise_state_to_eight_copy();

/* Per-frame update of the hero state machine on Grelbin: reads the pad and runs the current movement state (PAL: 50 Hz speeds). */
void hero_l19_update_state_machine_pal(void) {
    f32 speed62;
    s32 lim67;
    s32 *cnt32;
    f32 v0[4] __attribute__((aligned(16)));
    f32 v10[4] __attribute__((aligned(16)));
    f32 v20[4] __attribute__((aligned(16)));
    f32 v30[4] __attribute__((aligned(16)));
    f32 v40[4] __attribute__((aligned(16)));
    f32 v50[4] __attribute__((aligned(16)));
    f32 v60[4] __attribute__((aligned(16)));
    f32 m70[16] __attribute__((aligned(16)));
    f32 vB0[4] __attribute__((aligned(16)));
    f32 vC0[4] __attribute__((aligned(16)));
    f32 vD0[4] __attribute__((aligned(16)));
    f32 stick_turn;
    f32 k03;
    s32 anim2F;
    s32 blend2F;
    f32 k005;
    void *pA60;
    Moby *ptr_val_1;
    void* ptr_val_2;
    f32 float_val_1;
    void* ptr_val_3;
    s32 int_val_1;
    void* ptr_val_4;
    s32 int_val_2;
    s32 int_val_3;
    void* ptr_val_5;
    s32 int_val_4;
    void* ptr_val_6;
    s32 lim;
    s32 lim2;
    s32 lim3;
    s32 sel1F;
    f32 k02;
    s32 cntA40;

    f32 stack_e0;
    f32 stack_e4;
    f32 stack_e8;
    f32 stack_ec;
    f32 stack_f0;
    f32 stack_f4;
    f32 stack_f8;
    s32 stack_fc;
    f32 stack_100;
    s32 stack_104;
    f32 stack_108;
    f32 stack_10c;
    f32 stack_110;
    s32 stack_114;
    s32 stack_118;
    s32 stack_11c;
    f32 float_val_2;
    f32 float_val_3;
    f32 float_val_4;
    f32 float_val_5;
    f32 float_val_6;
    f32 float_val_7;
    f32 float_val_8;
    f32 float_val_9;
    f32 float_val_10;
    f32 float_val_11;
    f32 float_val_12;
    f32 float_val_13;
    f32 float_val_14;
    f32 float_val_15;
    f32 float_val_16;
    f32 float_val_17;
    f32 float_val_18;
    f32 float_val_19;
    f32 float_val_20;
    f32 float_val_21;
    f32 float_val_22;
    f32 float_val_23;
    f32 float_val_24;
    f32 float_val_25;
    f32 float_val_26;
    f32 float_val_27;
    f32 float_val_28;
    f32 float_val_29;
    f32 float_val_30;
    f32 float_val_31;
    f32 float_val_32;
    f32 float_val_33;
    f32 float_val_34;
    f32 float_val_35;
    f32 float_val_36;
    f32 float_val_37;
    f32 float_val_38;
    f32 float_val_39;
    f32 float_val_40;
    f32 float_val_41;
    f32 float_val_42;
    f32 float_val_43;
    f32 float_val_44;
    f32 float_val_45;
    f32 float_val_46;
    f32 float_val_47;
    f32 float_val_48;
    f32 float_val_49;
    f32 float_val_50;
    f32 float_val_51;
    f32 float_val_52;
    f32 float_val_53;
    f32 float_val_54;
    f32 float_val_55;
    f32 float_val_56;
    f32 float_val_57;
    f32 float_val_58;
    f32 float_val_59;
    f32 float_val_60;
    f32 float_val_61;
    f32 float_val_62;
    f32 float_val_63;
    f32 float_val_64;
    f32 float_val_65;
    f32 float_val_66;
    f32 float_val_67;
    f32 float_val_68;
    f32 float_val_69;
    f32 float_val_70;
    f32 float_val_71;
    f32 float_val_72;
    f32 float_val_73;
    f32 float_val_74;
    f32 float_val_75;
    f32 float_val_76;
    f32 float_val_77;
    f32 float_val_78;
    f32 float_val_79;
    f32 float_val_80;
    f32 float_val_81;
    f32 float_val_82;
    f32 float_val_83;
    f32 float_val_84;
    f32 float_val_85;
    f32 float_val_86;
    f32 float_val_87;
    f32 float_val_88;
    f32 float_val_89;
    f32 float_val_90;
    f32 float_val_91;
    f32 float_val_92;
    f32 float_val_93;
    f32 float_val_94;
    f32 float_val_95;
    f32 float_val_96;
    f32 float_val_97;
    f32 float_val_98;
    f32 float_val_99;
    f32 float_val_100;
    f32 float_val_101;
    f32 float_val_102;
    f32 float_val_103;
    f32 float_val_104;
    f32 float_val_105;
    f32 float_val_106;
    f32 float_val_107;
    f32 float_val_108;
    f32 float_val_109;
    f32 float_val_110;
    f32 float_val_111;
    f32 float_val_112;
    f32 float_val_113;
    f32 float_val_114;
    f32 float_val_115;
    f32 float_val_116;
    f32 float_val_117;
    f32 float_val_118;
    f32 float_val_119;
    f32 float_val_120;
    f32 float_val_121;
    f32 float_val_122;
    f32 float_val_123;
    f32 float_val_124;
    f32 float_val_125;
    f32 float_val_126;
    f32 float_val_127;
    f32 float_val_128;
    f32 float_val_129;
    f32 float_val_130;
    f32 float_val_131;
    f32 float_val_132;
    f32 float_val_133;
    f32 float_val_134;
    f32 float_val_135;
    f32 float_val_136;
    f32 float_val_137;
    f32 float_val_138;
    f32 float_val_139;
    f32 float_val_140;
    f32 float_val_141;
    f32 float_val_142;
    f32 float_val_143;
    f32 float_val_144;
    f32 float_val_145;
    f32 float_val_146;
    f32 float_val_147;
    f32 float_val_148;
    f32 float_val_149;
    f32 float_val_150;
    f32 float_val_151;
    f32 float_val_152;
    f32 float_val_153;
    f32 float_val_154;
    f32 float_val_155;
    f32 float_val_156;
    f32 float_val_157;
    f32 float_val_158;
    s16 int_val_5;
    s32 int_val_6;
    s16 int_val_7;
    s32 int_val_8;
    s32 int_val_9;
    s32 int_val_10;
    s32 int_val_11;
    s32 int_val_12;
    s32 int_val_13;
    s32 int_val_14;
    s32 int_val_15;
    s32 int_val_16;
    s32 int_val_17;
    s32 int_val_18;
    s32 int_val_19;
    s32 int_val_20;
    s32 int_val_21;
    s32 int_val_22;
    s32 int_val_23;
    s32 int_val_24;
    s32 int_val_25;
    s32 int_val_26;
    s32 int_val_27;
    Moby *int_val_28;
    s32 int_val_29;
    s32 int_val_30;
    s32 int_val_31;
    s32 int_val_32;
    s32 int_val_33;
    s32 int_val_34;
    s32 int_val_35;
    s32 int_val_36;
    s32 int_val_37;
    s32 int_val_38;
    s32 int_val_39;
    s32 int_val_40;
    s32 int_val_41;
    s32 int_val_42;
    s32 int_val_43;
    s32 int_val_44;
    s32 int_val_45;
    s32 int_val_46;
    s32 int_val_47;
    s32 int_val_48;
    s32 int_val_49;
    s32 int_val_50;
    s32 int_val_51;
    s32 int_val_52;
    s32 int_val_53;
    s32 int_val_54;
    s32 int_val_55;
    s32 int_val_56;
    s32 int_val_57;
    s32 int_val_58;
    s32 int_val_59;
    s32 int_val_60;
    s32 int_val_61;
    s32 int_val_62;
    s32 int_val_63;
    s32 int_val_64;
    s32 int_val_65;
    s32 int_val_66;
    s32 int_val_67;
    s32 int_val_68;
    s32 int_val_69;
    s32 int_val_70;
    s32 int_val_71;
    s32 int_val_72;
    s32 int_val_73;
    s32 int_val_74;
    s32 int_val_75;
    s32 int_val_76;
    s32 int_val_77;
    s32 int_val_78;
    s32 int_val_79;
    s32 int_val_80;
    s32* ptr_val_7;
    s32* ptr_val_8;
    u16 int_val_81;
    u16 int_val_82;
    u16 int_val_83;
    u32 int_val_84;
    u32 int_val_85;
    u32 int_val_86;
    u32 int_val_87;
    u32 int_val_88;
    u32 int_val_89;
    u32 int_val_90;
    u32 int_val_91;
    u32 int_val_92;
    u32 int_val_93;
    u32 int_val_94;
    u32 int_val_95;
    u8 int_val_96;
    u8 int_val_97;
    u8 int_val_98;
    u8 int_val_99;
    void* ptr_val_9;
    void* ptr_val_10;
    void* ptr_val_11;
    void* ptr_val_12;
    void* ptr_val_13;
    VoicePoolRow *ptr_val_14;
    VoicePoolRow *ptr_val_15;
    Moby *ptr_val_16;
    VoicePoolRow *ptr_val_17;
    void* ptr_val_18;
    void* ptr_val_19;
    void* ptr_val_20;
    Moby *ptr_val_21;
    f32 turn24;
    f32 ang82;
    f32 min2B;
    Hero *heroA30;
    void* ptr_val_22;
    void* ptr_val_23;
    void* ptr_val_24;
    void* ptr_val_25;
    void* ptr_val_26;
    void* ptr_val_27;
    void* ptr_val_28;
    void* ptr_val_29;
    void* ptr_val_30;
    void* ptr_val_31;
    void* ptr_val_32;
    void* ptr_val_33;
    void* ptr_val_34;
    void* ptr_val_35;
    void* ptr_val_36;
    void* ptr_val_37;
    void* ptr_val_38;
    void* ptr_val_39;
    Moby *ptr_val_40;
    void* ptr_val_41;
    Moby *ptr_val_42;
    void* ptr_val_43;
    void* ptr_val_44;
    Moby *ptr_val_45;
    Moby *ptr_val_46;
    void* ptr_val_47;
    Moby *ptr_val_48;
    Moby *ptr_val_49;
    Moby *ptr_val_50;
    Moby *ptr_val_51;
    void* ptr_val_52;
    void* ptr_val_53;
    void* ptr_val_54;
    void* ptr_val_55;
    void* ptr_val_56;
    void* ptr_val_57;
    void* ptr_val_58;
    void* ptr_val_59;
    void* ptr_val_60;
    Moby *ptr_val_61;

    stack_114 = g_hero.state.step;
    ptr_val_21 = g_hero.moby;
    stack_118 = (s32) ptr_val_21->next_seq;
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
        hero_build_move_impulse(0.5f, PAL_SPEED(PER_SEC(2)));
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        hero_resolve_stick_direction(1.0f, 0);
        int_val_85 = g_hero.state.current;
        if ((int_val_85 == HERO_STATE_LOOK) || (int_val_85 == HERO_STATE_LOOK_WITH_WEAPON)) {
            if (g_hero.hide_hero != 0) {
                (*(VecQuad*)v0) = 0;
                v0[0] = 1.0f;
                matrix_mul_vec3((s32) g_hero.motion.move_dir, (s32)((VecQuad*)v0), (s32)&g_camera_l19_yaw[0x218]);
                g_hero.motion.move_yaw = *(f32 *)g_camera_l19_yaw;
                hero_steer_heading(0, PAL_ACCEL(1.0f), 0.0f, PAL_SPEED(PER_SEC(DEG(10000))));
                if ((g_hero.item_hands != 0) && (g_hero.state_timer == 0x64)) {
                    if (g_progress_statistics[18].count < 0xFFFF) {
                        g_progress_statistics[18].count++;
                    }
                    if (PAL_FRAMES(g_frame_counter) > g_progress_statistics[18].last_time) {
                        g_progress_statistics[18].last_time = PAL_FRAMES(g_frame_counter);
                    }
                    g_progress_statistics[18].level_mask = g_progress_statistics[18].level_mask | (1 << g_current_map_index) | 0x80000000;
                }
            }
        }
        if (g_hero.state.current == HERO_STATE_STOP) {
            if (hero_try_start_grab_pal() != 0) {
                break;
            }
        }
        if (g_hero.state.current == HERO_STATE_CROUCH) {
            if ((g_hero.stick_magnitude > 0.2f) || (int_val_97 = g_hero.moby->next_seq, (int_val_97 == 0xE)) || (int_val_97 == 0xF)) {
                if (g_hero.state.current == HERO_STATE_CROUCH) {
                    hero_steer_heading(0, PAL_ACCEL(0.002f), PAL_ACCEL(0.07f), 0.13962635f);
                }
                if (math_fabs(g_hero.motion.yaw_rate) > 0.0069813184f) {
                    int_val_11 = g_hero.motion.yaw_rate < 0.0f;
                    int_val_11 += 0xE;
                    if (g_hero.moby->next_seq != int_val_11) {
                        set_hero_animation_pal(int_val_11, 0, 4.0f);
                    }
                    float_val_2 = math_fabs(g_hero.motion.yaw_rate) * 12.564863f;
                    g_hero.anim_speed = float_val_2;
                    if (float_val_2 < 0.55f) {
                        g_hero.anim_speed = 0.55f;
                    }
                    if (g_hero.anim_speed > 2.5f) {
                        g_hero.anim_speed = 2.5f;
                    }
                } else if (g_hero.motion.yaw_rate == 0.0f) {
                    if (g_hero.moby->next_seq != HERO_ANIM_CROUCH) {
                        set_hero_animation_pal(HERO_ANIM_CROUCH, 0, 6.0f);
                    }
                }
            }
        }
            int_val_94 = g_hero.state.current;
            g_hero.target_speed = 0.0f;
            if (int_val_94 == HERO_STATE_STOP) {
                float_val_105 = g_hero.motion.move_slope + 1.0f;
                if (float_val_105 > 1.0f) {
                    float_val_105 = 1.0f;
                }
                ptr_val_16 = g_hero.moby;
                float_val_131 = float_val_105 * 0.0108f;
                g_hero.stop_decel = float_val_131;
                if (ptr_val_16->seq == ptr_val_16->next_seq) {
                    float_val_126 = g_hero.motion.flat_speed / float_val_131;
                    if ((float_val_126 > 4.0f) && ((f32) ptr_val_16->next_frame < 5.5f)) {
                        AdjustHeroAnimationSpeedForTargetFrame(13.0f, float_val_126, 0.5f, -1.0f);
                        if (g_hero.anim_speed > 1.1f) {
                            g_hero.anim_speed = 1.1f;
                        }
                    } else if ((f32) g_hero.moby->next_frame > 6.5f) {
                        g_hero.anim_speed = 1.0f;
                    }
                }
            } else if (int_val_94 == HERO_STATE_CROUCH) {
                float_val_131 = 0.0108f;
            } else {
                float_val_131 = PAL_ACCEL(PER_SEC_SQ(17.7f));
            }
            hero_approach_speed(0.0f, float_val_131);
            vec_clear_128((s32)g_hero.motion.velocity);
            hero_shrink_vector_by_amount(float_val_131);
            if ((g_hero.on_magnet_ground != 0) && (g_status_flag_b[3] != 0)) {
                int_val_57 = (s32)g_hero.motion.velocity;
                if (g_hero.ground_distance > 0.2f) {
                    hero_apply_mode_transform(int_val_57, int_val_57 + 0x30, 0.0088f);
                } else {
                    hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0216f);
                    if (g_hero.ground_moby != 0) {
                        qcopy(g_hero.motion.pos, g_hero.ground_point);
                        g_hero.ground_distance = 0.0f;
                        g_hero.air_frames = 0;
                    }
                }
            } else {
                ClipHeroVelocityAtWall_pal(0);
                if (g_hero.air_frames == 0) {
                    hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0216f);
                } else {
                    hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, PAL_ACCEL(PER_SEC_SQ(25)));
                    hero_cancel_velocity_into_wall_pal();
                }
            }
        break;
    case HERO_STATE_FREEZE_IN_WATER:                                      /* switch 1 */
        if (((s32)g_hero.freeze_moby) == 0) {
            int_val_28 = CreateMoby(0x52A);
            g_hero.freeze_moby = int_val_28;
            if (((s32)g_hero.freeze_moby) != 0) {
            qcopy(int_val_28->position, g_hero.motion.pos);
            qcopy(int_val_28->rot, g_hero.motion.rot);
            int_val_28->draw_dist = 0x40;
            g_hero.freeze_moby->in_view = 1;
            g_hero.freeze_moby->update_dist = 0;
            g_hero.freeze_moby->alpha = 0U;
            int_val_48 = ((s32)g_hero.freeze_moby);
            (*(u16*)((s8 *)int_val_48 + 0x34)) = (u16) ((*(u16*)((s8 *)int_val_48 + 0x34)) | 0x800);
            refresh_moby_spatial_bounds(((s32)g_hero.freeze_moby));
            PlayMobySound(0, 0, ((s32)g_hero.freeze_moby));
            }
        }
        if (((s32)g_hero.freeze_moby) != 0) {
        g_hero.freeze_moby->alpha += FloatToInt(PAL_SPEED(5.0f));
        int_val_50 = ((s32)g_hero.freeze_moby);
        if ((u8) (*(u8*)((s8 *)int_val_50 + 0x23)) >= 0x81U) {
            (*(u8*)((s8 *)int_val_50 + 0x23)) = 0x80U;
        }
        int_val_12 = ((s32)g_hero.freeze_moby);
        ptr_val_18 = g_hero.moby;
        qcopy((u8 *)int_val_12 + 0x10, (u8 *)ptr_val_18 + 0x10);
        qcopy((u8 *)int_val_12 + 0xF0, (u8 *)ptr_val_18 + 0xF0);
        refresh_moby_spatial_bounds(int_val_12);
        }
        g_hero.motion.velocity[2] = 0.0f;
        clamp_vec_length_xy((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, vec_length_xy((s32)g_hero.motion.velocity) * 0.90400004f);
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
            int_val_21 = g_hero.sound_slots[5];
            if (int_val_21 != -1) {
                ptr_val_17 = VOICE_ROW(int_val_21);
                if (((s32)ptr_val_17->voice.moby) == g_hero.moby) {
                    if (ptr_val_17->voice.state != VOICE_FREE) {
                        snd_stop_voice(int_val_21);
                    }
                }
            }
            g_hero.sound_slots[5] = -1;
        }
        if (g_hero.splash_effect_timer != 0) {
            FastDecTimer((s32) &g_hero.splash_effect_timer);
            int_val_13 = (s32) ((u16) g_hero.splash_effect_timer << 0x10) >> 0x12;
            EmitHeroRandomizedMotionEffects_pal((int_val_13 >= 9) ? 8 : int_val_13, 0, 0);
        }
        if ((g_hero.state.current == HERO_STATE_SWIM) && (g_hero.anim_changing == 0)) {
            float_val_48 = g_hero.anim_frame;
            if (float_val_48 > 0.0f) {
                if (float_val_48 < 10.0f) {
                    EmitHeroRandomizedMotionEffects_pal(4, 1, 0);
                }
            }
        }
        if (g_hero.state.current == HERO_STATE_SWIM_IDLE) {
            if (g_hero.state.prev == HERO_STATE_HYDRO_PACK_DASH) {
                int_val_51 = g_hero.state_timer;
                if (int_val_51 < 0xc) {
                    EmitHeroRandomizedMotionEffects_pal(((s32) (0x11 - int_val_51) / 3) + 1, 1, 0);
                }
            }
        }
        int_val_52 = g_hero.state.step;
        if (int_val_52 == 1) {
            if (g_hero.state_timer == int_val_52) {
                part_emit_hero_dust_and_debris_pal(3, 0x10, 0);
                if (g_water_l19_ripple_surface != 0) {
                    RippleDisturb(g_water_l19_ripple_surface, g_water_l19_ripple_param, 0, g_hero.motion.pos[0], g_hero.motion.pos[1], 0.4f, -0.3f);
                }
                g_hero.splash_effect_timer = 0x3a;
            }
            int_val_35 = g_hero.swim_enter_frames + 1;
            g_hero.swim_enter_frames = int_val_35;
            if (int_val_35 >= 0x22) {
                g_hero.state.step = 0;
            }
        }
        stick_turn = 0.013962637f;
        stick_turn += (g_pad_state.analog[11] > g_pad_state.analog[10] ? g_pad_state.analog[11] : g_pad_state.analog[10]) * 0.010471976f;
        float_val_118 = 0.0f;
        
        if ((((((PadDwords *)&g_pad_state)->held_pressed.l & (PAD_CROSS | PAD_SQUARE)) == 0x80)) || (g_hero.state.step == 1)) {
            float_val_120 = g_pad_state.analog[11] * 1.5f;
            if (float_val_120 > 1.0f) {
                float_val_120 = 1.0f;
            }
            if (float_val_120 < 0.2f) {
                float_val_120 = 0.2f;
            }
            if (g_pad_state.model != 0x79) {
                int_val_9 = g_hero.swim_square_hold_frames + 1;
                g_hero.swim_cross_hold_frames = 0U;
                float_val_120 = ((f32) (s16) int_val_9 * 0.029411765f) + 0.5f;
                g_hero.swim_square_hold_frames = (u16) int_val_9;
                if (float_val_120 > 1.0f) {
                    float_val_120 = 1.0f;
                }
            }
            if ((g_hero.state.step == 1) && (float_val_120 < 0.35f)) {
                float_val_120 = 0.35f;
            }
            float_val_118 = float_val_120 * DEG(78);
        } else if (g_pad_state.held & PAD_CROSS) {
            float_val_119 = g_pad_state.analog[10] * 1.5f;
            if (float_val_119 > 1.0f) {
                float_val_119 = 1.0f;
            }
            if (float_val_119 < 0.2f) {
                float_val_119 = 0.2f;
            }
            if (g_pad_state.model != 0x79) {
                cntA40 = g_hero.swim_cross_hold_frames + 1;
                g_hero.swim_square_hold_frames = 0U;
                g_hero.swim_cross_hold_frames = cntA40;
                float_val_119 = ((f32) (s16) cntA40 * 0.029411765f) + 0.5f;
                if (float_val_119 > 1.0f) {
                    float_val_119 = 1.0f;
                }
            }
            if ((f32) g_hero.underwater_air < 1500.0f) {
                float_val_119 = 1.0f;
            }
            float_val_118 = float_val_119 * -DEG(78);
        } else {
            g_hero.swim_cross_hold_frames = 0U;
            g_hero.swim_square_hold_frames = 0U;
        }
        if (g_pad_state.held & PAD_CROSS) {
            g_hero.jump_button_frames = (u16) (g_hero.jump_button_frames + 1);
            if (g_pad_state.analog[10] > 0.75f) {
                int_val_8 = g_hero.swim_hard_press_frames + 1;
                g_hero.swim_hard_press_frames = int_val_8;
                if ((s16) int_val_8 >= 0x4c) {
                    int_val_82 = g_progress_statistics[11].count;
                    if (int_val_82 <= 0xFFFEU) {
                        g_progress_statistics[11].count = (u16) (int_val_82 + 1);
                    }
                }
                int_val_36 = g_frame_counter;
                if ((u32) g_progress_statistics[11].last_time < (u32) PAL_FRAMES(int_val_36)) {
                    g_progress_statistics[11].last_time = (u32) PAL_FRAMES(int_val_36);
                }
                g_progress_statistics[11].level_mask = (s32) (g_progress_statistics[11].level_mask | (1 << g_current_map_index) | 0x80000000);
            } else {
                g_hero.swim_hard_press_frames = 0U;
            }
        } else {
            g_hero.jump_button_frames = 0U;
            g_hero.swim_hard_press_frames = 0U;
        }
        if (g_pad_state.pressed & PAD_CROSS) {
            if ((g_frame_l19_counter - g_hero.swim_last_tap_frame) < 0x3a) {
                g_hero.swim_cross_tap_count++;
            }
            g_hero.swim_last_tap_frame = g_frame_l19_counter;
        }
        if ((s16) g_hero.jump_button_frames >= 0x3b) {
            g_hero.swim_cross_tap_count = 0;
        }
        if (g_pad_state.held & PAD_SQUARE) {
            g_hero.swim_cross_tap_count = 0;
        }
        if (g_hero.state.current == HERO_STATE_SWIM_IDLE) {
            float_val_118 = 0.0f;
        }
        float_val_56 = g_hero.motion.rot[1];
        math_approach_with_velocity((s32) &g_hero.motion.rot[1], float_val_118, (s32) (&g_hero.swim_pitch_vel), 0.0216f, PAL_ACCEL(0.2f), stick_turn, 0);
        float_val_78 = fast_subtract_rotations(g_hero.motion.rot[1], float_val_56);
        hero_resolve_stick_direction(1.0f, 0);
        hero_steer_heading(0, PAL_ACCEL(0.007f), PAL_ACCEL(0.08f), PAL_SPEED(DEG(5)));
        g_hero.swim_yaw_rate = (f32) g_hero.motion.yaw_rate;
        fast_dec_word_timer((s32) &g_hero.swim_enter_timer);
        if (g_hero.state.step == 1) {
            g_hero.target_speed = 0.120000005f;
        } else if (g_hero.state.current == HERO_STATE_HYDRO_PACK_DASH) {
            if (g_pad_state.held & (PAD_R2 | PAD_R1)) {
                g_hero.target_speed = PAL_SPEED(PER_SEC(7));
            } else {
                g_hero.target_speed = PAL_SPEED(0.04666667f);
            }
        } else {
            g_hero.target_speed = 0.060000002f;
        }
        float_val_154 = g_hero.stick_magnitude;
        if ((g_pad_state.held & (PAD_CROSS | PAD_SQUARE)) || (g_hero.state.step == 1)) {
            if (float_val_154 < 1.0f) {
                float_val_154 = 1.0f;
            }
        }
        if (g_hero.stick_magnitude > 0.15f) {
            float_val_97 = 0.35f;
            if (g_hero.state.current == HERO_STATE_HYDRO_PACK_DASH) {
                float_val_97 = 0.4f;
            }
            if (float_val_154 < float_val_97) {
                float_val_154 = float_val_97;
            }
        }
        if ((g_hero.state.current != HERO_STATE_HYDRO_PACK_DASH) || !(g_pad_state.held & (PAD_R2 | PAD_R1))) {
            g_hero.target_speed = (f32) (g_hero.target_speed * float_val_154);
        }
        if (fast_dec_word_timer((s32)&g_hero.puff_timer) != 0) {
            heroA30 = &g_hero;
            moby_transform_joint_to_world((s32) g_hero.moby, 4, (s32)((VecQuad*)v0));
            (*(VecQuad*)v20) = 0;
            v20[0] = 0.4f;
            matrix_mul_vec3((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), (s32) g_hero.moby->rot_rows);
            FastVecAdd((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), (s32) ((VecQuad*)v20));
            qcopy(v10, g_hero.motion.displacement);
            vec_scale_to_length((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), PAL_SPEED(0.025f));
            FastVecAdd((s32) ((VecQuad*)v10), (s32) ((VecQuad*)v10), (s32) ((VecQuad*)v20));
            v10[2] += PAL_SPEED(PER_SEC(2));
            part_spawn_bubble_pal((s32)((VecQuad*)v0), (s32) ((VecQuad*)v10), 25200.0f, -1.0f);
            if ((f32) math_random_int_below(0x64) < 40.0f) {
                int_val_58 = 3;
                int_val_62 = 0x9;
            } else {
                int_val_58 = 0x21;
                int_val_62 = 0x4b;
            }
            heroA30->puff_timer = math_random_int_range(int_val_58, int_val_62);
        }
        if (g_hero.state.current == HERO_STATE_HYDRO_PACK_DASH) {
            if (FastDecTimer((s32) &g_hero.pack_particle_timer) != 0) {
                ptr_val_42 = g_hero.items[3].moby;
                if (ptr_val_42 != 0) {
                    if (ptr_val_42->oclass == 0x261) {
                        for (int_val_66 = 0; int_val_66 < 4; int_val_66++) {
                            moby_transform_joint_to_world((s32) ptr_val_42, int_val_66 % 2, (s32)((VecQuad*)v0));
                            (*(VecQuad*)v20) = 0;
                            v20[0] = -0.15f;
                            matrix_mul_vec3((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), (s32) g_hero.moby->rot_rows);
                            FastVecAdd((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), (s32) ((VecQuad*)v20));
                            v0[0] += math_random_float_range(0.0f, 0.03f);
                            v0[1] += math_random_float_range(0.0f, 0.03f);
                            v0[2] += math_random_float_range(0.0f, 0.03f);
                            qcopy(v10, g_hero.motion.displacement);
                            vec_add_offset((s32) ((VecQuad*)v10), (s32) ((VecQuad*)v10), -PER_SEC(0.9f), g_hero.motion.rot[2], g_hero.motion.rot[1]);
                            g_hero.pack_particle_timer = FloatToInt((PAL_SPEED(PER_SEC(7)) - g_hero.ground_speed) * 28.571424f);
                            part_spawn_bubble_pal((s32)((VecQuad*)v0), (s32) ((VecQuad*)v10), math_random_float_range(6300.0f, 9450.0f), -1.0f);
                        }
                    }
                }
            }
            if (g_hero.state.current == HERO_STATE_HYDRO_PACK_DASH) {
                hero_approach_speed(0.0052000005f, PAL_ACCEL(PER_SEC_SQ(8)));
            } else {
                goto block_198;
            }
        } else {
block_198:
            hero_approach_speed(PAL_ACCEL(PER_SEC_SQ(7)), PAL_ACCEL(PER_SEC_SQ(4)));
        }
        float_val_75 = FastAddRotations(-g_hero.motion.rot[1], 0.0f);
        int_val_86 = g_hero.state.current;
        if (int_val_86 == HERO_STATE_HYDRO_PACK_DASH) {
            vec_build_spherical_offset((s32) g_hero.motion.velocity, g_hero.ground_speed, g_hero.motion.rot[2], float_val_75);
        } else if (int_val_86 == HERO_STATE_SWIM) {
            float_val_121 = g_hero.ground_speed * math_blend_table_entries_by_clock((s32)g_hero_l19_blend_table, 0x1E) * 5.0f;
            if ((g_hero.state.prev == HERO_STATE_HYDRO_PACK_DASH) && (g_hero.state_timer < 0xc) && (float_val_121 < 0.09f)) {
                float_val_121 = 0.09f;
            }
            vec_build_spherical_offset((s32)g_hero.motion.velocity, float_val_121, g_hero.motion.rot[2], float_val_75);
        } else if (int_val_86 == HERO_STATE_SWIM_IDLE) {
            stack_e0 = FastVecLength((s32) g_hero.motion.momentum);
            if (g_hero.state.prev == HERO_STATE_HYDRO_PACK_DASH) {
                ApproachValue((s32) &stack_e0, 0.0f, PAL_ACCEL(PER_SEC_SQ(8)));
            } else {
                ApproachValue((s32) &stack_e0, 0.0f, PAL_ACCEL(PER_SEC_SQ(4)));
            }
            vec_scale_to_length((s32)g_hero.motion.momentum, (s32)g_hero.motion.momentum, stack_e0);
            qcopy(g_hero.motion.velocity, g_hero.motion.momentum);
        }
        ClipHeroVelocityAtWall_pal(0);
        float_val_76 = g_hero.swim_yaw_rate * FastCos(float_val_75) * -7.0f;
        math_approach_with_velocity((s32) g_hero.motion.rot, float_val_76, (s32) (&g_hero.swim_roll_vel), 0.007f, 0.17f, 0.024434613f, 0);
        cam_set_limits_second(0.009f, 0.22f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        float_val_82 = float_val_78 * 47.0f;
        g_hero_joint_eases_l19[HERO_JOINT_NECK].rot_target.f[1] = float_val_82;
        g_hero_joint_eases_l19[HERO_JOINT_NECK].rot_target.f[2] = (f32) (float_val_76 * 1.5f);
        g_hero_joint_eases_l19[HERO_JOINT_NECK].rot_target.f[0] = (f32) (float_val_76 * 1.4f);
        if (float_val_82 > DEG(50)) {
            g_hero_joint_eases_l19[HERO_JOINT_NECK].rot_target.f[1] = DEG(50);
        } else if (float_val_82 < -DEG(50)) {
            g_hero_joint_eases_l19[HERO_JOINT_NECK].rot_target.f[1] = -DEG(50);
        }
        float_val_49 = float_val_78 * 40.0f;
        float_val_23 = float_val_76 * 1.1f;
        g_hero_joint_eases_l19[HERO_JOINT_FOOT_1].accel = 0.03f;
        g_hero_joint_eases_l19[HERO_JOINT_FOOT_1].max_speed = 0.22f;
        g_hero_joint_eases_l19[HERO_JOINT_FOOT_1].rot_target.f[1] = float_val_49;
        g_hero_joint_eases_l19[HERO_JOINT_FOOT_1].rot_target.f[2] = float_val_23;
        g_hero_joint_eases_l19[HERO_JOINT_FOOT_2].accel = 0.03f;
        g_hero_joint_eases_l19[HERO_JOINT_FOOT_2].max_speed = 0.22f;
        g_hero_joint_eases_l19[HERO_JOINT_FOOT_2].rot_target.f[1] = float_val_49;
        g_hero_joint_eases_l19[HERO_JOINT_FOOT_2].rot_target.f[2] = float_val_23;
        break;
    case HERO_STATE_SWIM_HURT:                                      /* switch 1 */
        int_val_14 = 0xA - ((s32) g_hero.state_timer / 3);
        ptr_val_29 = g_hero.motion.velocity;
        EmitHeroRandomizedMotionEffects_pal((int_val_14 >= 9) ? 8 : int_val_14, 0, 0);
        g_hero.motion.velocity[2] = 0.0f;
        clamp_vec_length_xy((s32) ptr_val_29, (s32) ptr_val_29, vec_length_xy((s32) ptr_val_29) * 0.90400004f);
        ClipHeroVelocityAtWall_pal(0);
        break;
    case HERO_STATE_WATER_SURFACE_HURT:                                      /* switch 1 */
        part_spawn_jittered_after_delay(0xF, 0x1E);
        g_hero.motion.velocity[2] = 0.0f;
        clamp_vec_length_xy((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, vec_length_xy((s32)g_hero.motion.velocity) * 0.90400004f);
        ClipHeroVelocityAtWall_pal(0);
        hero_update_height_offset_pal();
        break;
    case HERO_STATE_DROWN:                                      /* switch 1 */
    case HERO_STATE_DYING_UNDERWATER:                                      /* switch 1 */
        stack_e4 = FastVecLength((s32)g_hero.motion.momentum);
        ApproachValue((s32) &stack_e4, 0.0f, PAL_ACCEL(PER_SEC_SQ(4)));
        vec_scale_to_length((s32)g_hero.motion.momentum, (s32)g_hero.motion.momentum, stack_e4);
        qcopy(g_hero.motion.velocity, g_hero.motion.momentum);
        if (fast_dec_word_timer((s32) (&g_hero.puff_timer)) == 2) {
            ptr_val_37 = ((void*)g_hero.motion.momentum) - 0x160;
            moby_transform_joint_to_world((*(s32*)((s8 *)ptr_val_37 + 0x2290)), 4, (s32)((VecQuad*)v0));
            (*(VecQuad*)v20) = 0;
            v20[0] = 0.4f;
            matrix_mul_vec3((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), (*(s32*)((s8 *)ptr_val_37 + 0x2290)) + 0xC0);
            FastVecAdd((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), (s32) ((VecQuad*)v20));
            qcopy(v10, g_hero.motion.displacement);
            vec_scale_to_length((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), PAL_SPEED(0.025f));
            FastVecAdd((s32) ((VecQuad*)v10), (s32) ((VecQuad*)v10), (s32) ((VecQuad*)v20));
            v10[2] += PAL_SPEED(PER_SEC(2));
            part_spawn_bubble_pal((s32)((VecQuad*)v0), (s32) ((VecQuad*)v10), 25200.0f, -1.0f);
            int_val_37 = (*(s32*)((s8 *)ptr_val_37 + 0x1B8));
            if (int_val_37 < 0x21) {
                lim67 = 5;
                int_val_71 = math_random_int_range(2, 4) + ((s32) (*(s32*)((s8 *)ptr_val_37 + 0x1B8)) / lim67);
                goto block_224;
            }
            if (int_val_37 >= 0x3b) {
                int_val_71 = math_random_int_range(0x8, 0x11);
block_224:
                (*(s32*)((s8 *)ptr_val_37 + 0xA30)) = int_val_71;
            }
        }
        if (g_hero.water_spring_vel > 0.0f) {
            g_hero.water_spring_vel = 0.0f;
        }
        ApproachValue((s32) &g_hero.water_spring_vel, -0.030000001f, PAL_ACCEL(PER_SEC_SQ(1.5f)));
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
        if ((g_hero.state.current == HERO_STATE_WATER_SURFACE_MOVE) && (g_hero.motion.flat_speed > PAL_SPEED(PER_SEC(1)))) {
            part_emit_hero_side_particles_pal(0, 1);
        }
        if (g_hero.splash_effect_timer != 0) {
            g_hero.splash_effect_timer -= 1;
            int_val_15 = g_hero.splash_effect_timer >> 3;
            EmitHeroRandomizedMotionEffects_pal((int_val_15 >= 7) ? 6 : int_val_15, 0, 0);
        }
        g_hero.anim_speed = 0.6f;
        hero_resolve_stick_direction(0.060000002f, 0);
        if ((g_pad_state.no_direction == 0) && (g_hero.target_speed < 0.030000001f)) {
            g_hero.target_speed = 0.030000001f;
        }
        hero_steer_heading(0, PAL_ACCEL(0.007f), PAL_ACCEL(0.08f), PAL_SPEED(DEG(5)));
        fast_dec_word_timer((s32)&g_hero.surface_still_timer);
        if (g_hero.state.current == HERO_STATE_WATER_SURFACE_MOVE) {
            if ((g_pad_state.no_direction != 0) && (g_hero.surface_still_timer != 0)) {
                g_hero.target_speed = 0.060000002f;
            }
            if (math_fabs(g_hero.motion.yaw_error) > DEG(45)) {
                g_hero.target_speed = 0.0f;
            }
            hero_approach_speed(PAL_ACCEL(PER_SEC_SQ(4)), PAL_ACCEL(PER_SEC_SQ(5)));
            float_val_67 = g_hero.ground_speed * math_blend_table_entries_by_clock((s32)g_hero_l19_blend_table, 0x1E) * 5.5f;
            g_hero.motion.velocity[0] = (f32) (FastCos(g_hero.motion.rot[2]) * float_val_67);
            float_val_25 = FastSin(g_hero.motion.rot[2]) * float_val_67;
            g_hero.motion.velocity[2] = 0.0f;
            g_hero.motion.velocity[1] = float_val_25;
        } else {
            g_hero.ground_speed = 0.0f;
            vec_clear_128((s32)g_hero.motion.velocity);
        }
        if ((g_hero.state.current == HERO_STATE_WATER_SURFACE_MOVE) && (g_hero.anim_changing == 0)) {
            float_val_50 = g_hero.anim_frame;
            if ((float_val_50 > 0.0f) && (float_val_50 < 10.0f)) {
                EmitHeroRandomizedMotionEffects_pal(4, 1, 0);
            }
        }
        hero_shrink_vector_by_amount(PAL_ACCEL(0.0011666666f));
        ClipHeroVelocityAtWall_pal(0);
        hero_update_height_offset_pal();
        break;
    case HERO_STATE_BIKE_85:                                      /* switch 1 */
        ptr_val_19 = g_hero.ship_moby;
        qcopy(g_hero.motion.pos, (u8 *)ptr_val_19 + 0x10);
        qcopy(g_hero.motion.rot, (u8 *)ptr_val_19 + 0xF0);
        break;
    case HERO_STATE_BIKE_RACE:                                      /* switch 1 */
        FastVecScale((s32)((VecQuad*)v0), (s32)g_hero.gravity_dir, -1.0f);
        float_val_122 = 0.0f;
        if (g_hero.stick_magnitude > 0.2f) {
            float_val_122 = -g_hero.stick_y * 0.75f;
        }
        math_spring_float_to_goal((s32)&g_hero.slip_lean, (s32)&g_hero.slip_lean_vel, float_val_122, 0.01008f, PAL_ACCEL(0.3f), PAL_ACCEL(0.025f));
        FastVecScale((s32) ((VecQuad*)v10), (s32)((u8 *)&g_hero), g_hero.slip_lean);
        FastVecAdd((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), (s32) ((VecQuad*)v10));
        vec_scale_to_length((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), 1.0f);
        hero_apply_reference_tilt_rotation((s32)((VecQuad*)v0), (s32) ((VecQuad*)v30), 0, PAL_ACCEL(0.025f), PAL_ACCEL(0.4f), 0.0f);
        g_hero.ground_speed = PAL_SPEED(PER_SEC(13));
        vec_scale_to_length((s32)g_hero.motion.velocity, (s32)((u8 *)&g_hero), PAL_SPEED(PER_SEC(13)));
        cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0f);
        vec_clear_128((s32)((VecQuad*)v0));
        v0[1] = -g_hero.stick_x;
        matrix_mul_vec3((s32)g_hero.motion.move_dir, (s32)((VecQuad*)v0), (s32)&g_camera_l19_yaw[0x218]);
        hero_steer_heading(0, PAL_ACCEL(0.02f), PAL_ACCEL(0.3f), 0.04188791f);
        break;
    case HERO_STATE_WAIT_FOR_ITEM_RELEASE_THEN_IDLE:                                      /* switch 1 */
        anim2F = -1;
        blend2F = 0;
        if (g_hero.on_ice_ground != 0) {
            hero_build_move_impulse(0.7f, 0.0f);
        } else {
            hero_build_move_impulse(0.5f, PAL_SPEED(PER_SEC(2)));
        }
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        hero_resolve_stick_direction(1.0f, 0);
        hero_approach_speed(PAL_ACCEL(PER_SEC_SQ(17.7f)), PAL_ACCEL(PER_SEC_SQ(17.7f)));
        vec_clear_128((s32)g_hero.motion.velocity);
        hero_shrink_vector_by_amount(PAL_ACCEL(PER_SEC_SQ(17.7f)));
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32) g_hero.motion.displacement, PAL_ACCEL(PER_SEC_SQ(25)));
            hero_cancel_velocity_into_wall_pal();
        } else {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0216f);
        }
        if ((anim2F != -1) && (g_hero.moby->seq != HERO_ANIM_ITEM_RELEASE)) {
            set_hero_animation_pal(anim2F, 0, (f32) blend2F);
        } else {
            ptr_val_50 = g_hero.moby;
            if ((ptr_val_50->anim_flags & 2) && (ptr_val_50->seq == 0x36)) {
                set_hero_animation_pal(hero_get_anim_id(0), 0, 4.0f);
            }
        }
        break;
    case HERO_STATE_PULL_SHOOT:                                      /* switch 1 */
    case HERO_STATE_PULL:                                      /* switch 1 */
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        g_hero.target_speed = 0.0f;
        hero_approach_speed(PAL_ACCEL(PER_SEC_SQ(17.7f)), PAL_ACCEL(PER_SEC_SQ(17.7f)));
        vec_clear_128((s32)g_hero.motion.velocity);
        hero_shrink_vector_by_amount(PAL_ACCEL(PER_SEC_SQ(17.7f)));
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity, 0.0088f);
            hero_cancel_velocity_into_wall_pal();
        } else {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0216f);
        }
        ptr_val_61 = g_hero.pull_target;
        if (ptr_val_61 != 0) {
            g_hero.motion.move_yaw = fast_arc_tan(ptr_val_61->position[0] - ptr_val_21->position[0], ptr_val_61->position[1] - ptr_val_21->position[1]);
            hero_steer_heading(0, PAL_ACCEL(0.02f), PAL_ACCEL(0.15f), PAL_SPEED(PER_SEC(DEG(360))));
        }
        break;
    case HERO_STATE_GRAPPLE_SHOOT:                                      /* switch 1 */
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        g_hero.target_speed = 0.0f;
        hero_approach_speed(PAL_ACCEL(PER_SEC_SQ(17.7f)), PAL_ACCEL(PER_SEC_SQ(17.7f)));
        vec_clear_128((s32)g_hero.motion.velocity);
        hero_shrink_vector_by_amount(PAL_ACCEL(PER_SEC_SQ(17.7f)));
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity, 0.0088f);
            hero_cancel_velocity_into_wall_pal();
        } else {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0216f);
        }
        ptr_val_1 = g_hero.grapple_target;
        if (ptr_val_1 != 0) {
            g_hero.motion.move_yaw = fast_arc_tan(ptr_val_1->position[0] - ptr_val_21->position[0], ptr_val_1->position[1] - ptr_val_21->position[1]);
            hero_steer_heading(0, PAL_ACCEL(0.02f), PAL_ACCEL(0.15f), PAL_SPEED(PER_SEC(DEG(360))));
        }
        break;
    case HERO_STATE_GRAPPLE_PULL:                                      /* switch 1 */
        qcopy(v0, g_hero.grapple_target->position);
        float_val_26 = fast_vec_dist((s32) g_hero.motion.pos, (s32)((VecQuad*)v0));
        g_hero.grapple_distance = float_val_26;
        g_hero.target_arrival_frames = 50.0f;
        if (g_hero.grapple_pull_speed > 0.0f) {
            g_hero.target_arrival_frames = (f32) (float_val_26 / g_hero.motion.full_speed);
        }
        int_val_38 = g_hero.state.step;
        if (int_val_38 == 0) {
            ApproachValue((s32) &g_hero.grapple_pull_speed, PAL_SPEED(PER_SEC(27)), PAL_ACCEL(PER_SEC_SQ(80)));
            ptr_val_46 = g_hero.grapple_target;
            float_val_136 = fast_arc_tan(ptr_val_46->position[0] - ptr_val_21->position[0], ptr_val_46->position[1] - ptr_val_21->position[1]);
            if (g_hero.platform_moby != 0) {
                if (FastDiffRots(g_hero.motion.rot[2], float_val_136) > (PI / 2)) {
                    float_val_136 = FastAddRotations(float_val_136, PI);
                }
            }
            g_hero.motion.move_yaw = float_val_136;
            hero_steer_heading(0, PAL_ACCEL(0.03f), PAL_ACCEL(0.15f), 0.14660768f);
        } else if (int_val_38 == 1) {
            ApproachValue((s32) &g_hero.grapple_pull_speed, 0.0f, PAL_ACCEL(PER_SEC_SQ(42)));
        }
        if ((math_solve_quadratic((s32) &stack_e8, (s32) &stack_ec, -PAL_SPEED(0.007f), g_hero.grapple_pull_speed, 1.9f - g_hero.grapple_distance) > 0) && (stack_e8 > 0.0f)) {
            g_hero.target_arrival_frames = stack_e8;
            g_hero.state.step = 1;
        }
        g_hero.grapple_pull_timer = 3;
        if (g_hero.target_arrival_frames < 17.0f) {
            g_hero.grapple_pull_ending = 1;
        }
        if (g_hero.grapple_pull_ending != 0) {
            StepAngleTowardTarget((s32) &g_hero.motion.rot[1], 0, 0.0f, PAL_SPEED(DEG_PER_SEC(220)));
        } else {
            turn24 = FastAddRotations(-fast_arc_tan(vec_distance_xy((s32) g_hero.motion.pos, (s32)((VecQuad*)v0)), v0[2] - g_hero.motion.pos[2]), DEG(90));
            StepAngleTowardTarget((s32) &g_hero.motion.rot[1], 0, turn24, PAL_SPEED(DEG_PER_SEC(370)));
        }
        v20[0] = FastCos(FastAddRotations(g_hero.motion.rot[2], -DEG(90))) * -0.57f;
        float_val_27 = FastSin(FastAddRotations(g_hero.motion.rot[2], -DEG(90))) * -0.57f;
        v20[2] = 0;
        v20[1] = float_val_27;
        FastVecAdd((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), (s32) g_hero.motion.pos);
        FastVecSub((s32) ((VecQuad*)v10), (s32) g_hero.grapple_target->position, (s32) ((VecQuad*)v20));
        vec_scale_to_length((s32) g_hero.motion.velocity, (s32) ((VecQuad*)v10), g_hero.grapple_pull_speed);
        float_val_28 = g_hero.target_arrival_frames;
        if (float_val_28 < 25.0f) {
            g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - ((25.0f - float_val_28) * PAL_ACCEL(PER_SEC_SQ(29))));
        }
        break;
    case HERO_STATE_GRAPPLE_HANG:                                      /* switch 1 */
        ApproachValue((s32)&g_hero.tether_radius, g_hero.grapple_target_radius, PAL_SPEED(PER_SEC(10)));
        qcopy(g_hero.motion.velocity, g_hero.motion.displacement);
        FastVecScale((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.9f);
        g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - 0.006f);
        qcopy(v0, g_hero.grapple_target->position);
        g_hero.grapple_distance = fast_vec_dist((s32)g_hero.motion.pos, (s32)((VecQuad*)v0));
        FastVecAdd((s32) ((VecQuad*)v10), (s32)g_hero.motion.pos, (s32)g_hero.motion.velocity);
        FastVecSub((s32) ((VecQuad*)v30), (s32) ((VecQuad*)v10), (s32)((VecQuad*)v0));
        vec_scale_to_length((s32) ((VecQuad*)v30), (s32) ((VecQuad*)v30), g_hero.tether_radius);
        FastVecAdd((s32) ((VecQuad*)v20), (s32)((VecQuad*)v0), (s32) ((VecQuad*)v30));
        FastVecSub((s32)g_hero.motion.velocity, (s32) ((VecQuad*)v20), (s32)g_hero.motion.pos);
        break;
    case HERO_STATE_GRAPPLE_SWING:                                      /* switch 1 */
        if ((g_hero.anim_flags & 2) && (ptr_val_21->next_seq == 0x34)) {
            set_hero_animation_pal(HERO_ANIM_SWING_ON, 0xA, PAL_TO_USA_SPEED(12.0f));
            g_hero.anim_speed = 0.3f;
        }
        ptr_val_51 = g_hero.swing_target_moby;
        float_val_81 = g_hero.motion.velocity[2];
        if (ptr_val_51 != 0) {
            ptr_val_47 = ptr_val_51->pvars;
            if ((ptr_val_47 != 0) && ((*(s32*)((s8 *)ptr_val_47 + 0x34)) != 0)) {
                float_val_137 = ptr_val_51->rot[2];
                if (FastDiffRots(float_val_137, g_hero.motion.rot[2]) > 90.0f) {
                    float_val_137 = FastAddRotations(float_val_137, PI);
                }
                math_approach_with_velocity((s32) &g_hero.swing_yaw, float_val_137, (s32) &g_hero.swing_yaw_vel, PAL_ACCEL(0.02f), PAL_ACCEL(0.3f), 0.0f, 0);
            }
        }
        g_hero.motion.move_yaw = (f32) g_hero.swing_yaw;
        hero_steer_heading(0, PAL_ACCEL(0.02f), PAL_ACCEL(0.3f), PAL_SPEED(DEG_PER_SEC(270)));
        FastVecSub((s32)((VecQuad*)v0), (s32) g_hero.swing_target_moby->position, (s32) g_hero.motion.pos);
        vec_scale_to_length((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), 1.0f);
        if (v0[2] < 0.23f) {
            v0[2] = 0.23f;
        }
        vec_clear_128((s32) ((VecQuad*)v60));
        v60[2] = g_hero.motion.rot[2];
        euler_to_matrix((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v60));
        matrix_from_basis_rows((s32) ((VecQuad*)m70), (s32) ((VecQuad*)v20));
        transform_vector((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), (s32) ((VecQuad*)m70));
        v10[0] = -fast_arc_tan(square_root((v0[0] * v0[0]) + (v0[2] * v0[2])), v0[1]);
        float_val_29 = fast_arc_tan(v0[2], v0[0]);
        v10[1] = float_val_29;
        math_approach_with_velocity((s32) &g_hero.motion.rot[1], float_val_29, (s32) &g_hero.motion.rot_spring_vel[1], PAL_ACCEL(0.04f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(550)), 0);
        math_approach_with_velocity((s32) g_hero.motion.rot, v10[0], (s32) g_hero.motion.rot_spring_vel, PAL_ACCEL(0.04f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(550)), 0);
        int_val_69 = g_hero.motion.pos[2] < g_hero.swing_target_moby->position[2];
        if (g_hero.swing_hooked != 0) {
            if ((int_val_69 != 0) && (g_hero.state_timer >= 0x22) && (g_hero.stick_magnitude > 0.25f)) {
                hero_resolve_stick_direction(1.0f, 0);
                float_val_138 = g_hero.stick_magnitude * PAL_SPEED(0.0035f);
                if (float_val_138 > PER_SEC(6)) {
                    float_val_138 = PER_SEC(6);
                }
                vB0[0] = FastCos(g_hero.motion.move_yaw) * float_val_138;
                float_val_30 = FastSin(g_hero.motion.move_yaw) * float_val_138;
                ptr_val_9 = g_hero.motion.velocity;
                vB0[2] = 0;
                vB0[1] = float_val_30;
                FastVecAdd((s32) ptr_val_9, (s32) ptr_val_9, (s32) ((VecQuad*)vB0));
            }
            if (g_hero.swing_hooked != 0) {
                ptr_val_38 = &g_hero.motion;
                if ((vec_distance_xy((s32) ptr_val_38, (s32) g_hero.swing_target_moby->position) < (g_hero.swing_rest_length * 1.57f)) || (g_hero.ground_distance > 1.5f)) {
                    ptr_val_30 = g_hero.motion.velocity;
                    hero_apply_mode_transform((s32) ptr_val_30, (s32) g_hero.motion.displacement, 0.016f);
                    if ((g_hero.swing_entry_push != 0) && (cam_get_view_space_height((s32) ptr_val_30) > 0.0f)) {
                        FastVecSub((s32) ((VecQuad*)vB0), (s32) ptr_val_38, (s32) g_hero.swing_target_moby->position);
                        hero_apply_mode_transform((s32) ptr_val_30, (s32) ptr_val_30, 0.0228f);
                    }
                }
                float_val_68 = FastVecLength((s32)g_hero.motion.velocity) * 0.0003f;
                FastVecScale((s32) ((VecQuad*)vB0), (s32)g_hero.motion.velocity, -1.0f);
                vec_scale_to_length((s32) ((VecQuad*)vB0), (s32) ((VecQuad*)vB0), float_val_68);
                FastVecAdd((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, (s32) ((VecQuad*)vB0));
            }
        }
        ptr_val_48 = g_hero.swing_target_moby;
        if (ptr_val_48 != 0) {
            ptr_val_22 = ptr_val_48->pvars;
            ptr_val_31 = g_hero.motion.velocity;
            if (ptr_val_22 != 0) {
                float_val_31 = FastVecLength((s32) ptr_val_31);
                float_val_32 = (*(f32*)((s8 *)ptr_val_22 + 0xC));
                stack_f0 = float_val_31;
                if (float_val_32 < float_val_31) {
                    ApproachValue((s32) &stack_f0, float_val_32, 0.006f);
                    vec_scale_to_length((s32) ptr_val_31, (s32) ptr_val_31, stack_f0);
                }
            }
        }
        float_val_3 = FastAddRotations(g_hero.motion.rot[2], -DEG(90));
        ptr_val_44 = &g_hero.motion;
        ptr_val_43 = g_hero.motion.velocity;
        vD0[0] = FastCos(float_val_3) * 0.15f;
        float_val_4 = FastSin(float_val_3) * 0.15f;
        vD0[2] = 0;
        vD0[1] = float_val_4;
        FastVecAdd((s32) vD0, (s32) vD0, (s32) ptr_val_44);
        FastVecAdd((s32) ((VecQuad*)vB0), (s32) vD0, (s32) ptr_val_43);
        FastVecSub((s32) ((VecQuad*)vC0), (s32) ((VecQuad*)vB0), (s32) g_hero.swing_target_moby->position);
        vec_scale_to_length((s32) ((VecQuad*)vC0), (s32) ((VecQuad*)vC0), g_hero.swing_length);
        FastVecAdd((s32) ((VecQuad*)vB0), (s32) g_hero.swing_target_moby->position, (s32) ((VecQuad*)vC0));
        FastVecSub((s32) ptr_val_43, (s32) ((VecQuad*)vB0), (s32) vD0);
        float_val_69 = g_hero.swing_length;
        math_spring_float_to_goal((s32) &g_hero.swing_length, (s32) &g_hero.swing_length_vel, g_hero.swing_rest_length, g_hero.swing_rope_spring_k, g_hero.swing_rope_damping, g_hero.swing_rope_max_speed);
        float_val_70 = g_hero.swing_length - float_val_69;
        if (g_hero.swing_length < FastVecLength((s32) ((VecQuad*)vC0))) {
            vec_scale_to_length((s32) ((VecQuad*)vC0), (s32) ((VecQuad*)vC0), float_val_70);
            FastVecAdd((s32) ptr_val_44, (s32) ptr_val_44, (s32) ((VecQuad*)vC0));
        }
        if ((g_hero.swing_entry_push != 0) && (int_val_69 != 0)) {
            min2B = PAL_SPEED(PER_SEC(14));
            float_val_5 = vec_length_xy((s32) ptr_val_43);
            stack_f4 = float_val_5;
            if (float_val_5 < min2B) {
                math_spring_float_to_goal((s32) &stack_f4, (s32) &g_hero.swing_push_speed, min2B, 0.06768f, PAL_ACCEL(0.3f), 0.0f);
                vB0[0] = FastCos(g_hero.swing_yaw) * g_hero.swing_push_speed;
                float_val_6 = FastSin(g_hero.swing_yaw);
                vB0[2] = 0.0f;
                vB0[1] = float_val_6 * g_hero.swing_push_speed;
                FastVecAdd((s32) ptr_val_43, (s32) ptr_val_43, (s32) ((VecQuad*)vB0));
            }
        }
        if ((g_hero.swing_hooked != 0) && (g_hero.air_frames != 0) && (((float_val_81 < 0.0f) && (g_hero.motion.velocity[2] > 0.0f)) || (g_hero.swing_anim_dir != 0))) {
            g_hero.swing_entry_push = 0;
            float_val_71 = square_root(g_hero.swing_rest_length / g_hero.swing_gravity) * PI;
            int_val_7 = g_hero.swing_anim_dir;
            if (int_val_7 != 0) {
                int_val_72 = int_val_7 == 1;
            } else {
                (*(VecQuad*)vB0) = *(VecQuad *)g_hero.motion.displacement;
                int_val_72 = hero_get_speed_along_forward((s32) ((VecQuad*)vB0)) > 0.0f;
            }
            if (int_val_72 != 0) {
                if (ptr_val_21->next_seq != 0x35) {
                    set_hero_animation_pal(HERO_ANIM_SWING_ON, 6, 14.0f);
                    g_hero.swing_anim_dir = 1;
                } else {
                    ptr_val_49 = g_hero.moby;
                    if (ptr_val_49->seq == ptr_val_49->next_seq) {
                        AdjustHeroAnimationSpeedForTargetFrame(42.0f, float_val_71, 0.5f, -1.0f);
                        g_hero.swing_anim_dir = 0;
                    }
                }
            } else if (ptr_val_21->next_seq != 0x35) {
                set_hero_animation_pal(HERO_ANIM_SWING_ON, 0x15, 7.0f);
                g_hero.swing_anim_dir = 2;
            } else {
                ptr_val_45 = g_hero.moby;
                if (ptr_val_45->seq == ptr_val_45->next_seq) {
                    AdjustHeroAnimationSpeedForTargetFrame(12.0f, float_val_71, 0.5f, -1.0f);
                    g_hero.swing_anim_dir = 0;
                }
            }
        }
        break;
    case HERO_STATE_WRENCH_SLAM:                                      /* switch 1 */
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_l19_state_table[g_hero.attack_record].end_frame)) {
            g_hero.items[0].timer = 2;
        }
        g_hero.target_speed = 0.0f;
        int_val_67 = 0;
        if ((*(s64 *)&g_hero.ground_type & (0xFFFFULL << 40)) || (g_hero.on_deadly_ground != 0) || (g_hero.ground_distance > 4.0f)) {
            int_val_67 = 1;
        }
        int_val_17 = (s32)g_hero.melee_target;
        if (int_val_17 != 0) {
            FastVecSub((s32)((VecQuad*)v0), int_val_17 + 0x10, (s32) g_hero.motion.pos);
            float_val_7 = cam_get_view_space_vector_length((s32)((VecQuad*)v0));
            if (((float_val_7 > 2.0f) && (float_val_7 < 5.0f)) || (int_val_67 != 0)) {
                g_hero.target_speed = PAL_SPEED(0.075f);
            }
            hero_approach_speed(PAL_ACCEL(PER_SEC_SQ(25)), PAL_ACCEL(PER_SEC_SQ(25)));
            vec_scale_to_length((s32) ((VecQuad*)v10), (s32)((u8 *)&g_hero), g_hero.ground_speed);
            cam_set_view_space_vector_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0f);
            FastVecAdd((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, (s32) ((VecQuad*)v10));
        } else {
            if ((int_val_67 != 0) && (g_hero.state_timer < 0x3a)) {
                g_hero.target_speed = PAL_SPEED(0.075f);
            }
            hero_approach_speed(0.006f, 0.006f);
            cam_set_view_space_vector_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, g_hero.ground_speed);
        }
        if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
            g_hero.motion.move_yaw = g_hero.attack_target_yaw;
            qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
            hero_steer_heading(0, PAL_ACCEL(0.05f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(970)));
        } else if (g_hero.anim_frame < 25.0f) {
            hero_l00_select_aim_target(8.0f, DEG(60), DEG(60));
        }
        float_val_52 = g_hero.ground_distance;
        float_val_144 = 0.15400001f;
        if (float_val_52 > 2.25f) {
            float_val_144 = 0.07700001f;
        } else if (float_val_52 > 1.8f) {
            float_val_144 = 0.10780001f;
        }
        if ((g_hero.anim_changing == 0) && (g_hero.anim_frame > 23.5f) && (g_hero.motion.displacement[2] < 0.0f) && (g_hero.air_frames != 0)) {
            qcopy(v0, g_hero.motion.pos);
            hero_apply_mode_transform_reversed((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), -0.5f);
            vec_scale_to_length((s32) v40, (s32)((u8 *)&g_hero), 2.0f);
            make_hit_descriptor((s32) ((VecQuad*)v10), (s32) g_hero.moby, 0x10000, 2.0f, (s32) v40);
            v10[3] = HIT_PUSH_MARK;
            (*(u8*)((u8*)v20+9)) = 1;
            (*(u16*)((u8*)v20+0xA)) = 0x47;
            (*(u8*)((u8*)v20+8)) = 0;
            coll_process_hit(0.4f, (s32)((VecQuad*)v0), 0x10, (s32) g_hero.moby, (s32) ((VecQuad*)v10));
        }
        if (math_is_below_plane_within_depth(25.7f) != 0) {
            actuator_play_pattern(0x19);
            g_hero.item_hold_up_timer = 0x2a;
            if (g_hero_override_flag != 0) {
                g_camera_l19_state.shake[2].amplitude = 0.1f;
                g_camera_l19_state.shake[2].frames = 0x19;
                g_hero.charge_hit_timer = 0x1d;
                g_camera_l19_state.shake[0].frames_max = 0;
            }
        }
        int_val_39 = g_hero.state_timer;
        lim3 = 0xc;
        if (int_val_39 < 7) {
            ptr_val_23 = g_hero.motion.velocity;
            stack_f8 = cam_get_view_space_height((s32) ptr_val_23);
            ApproachValue((s32) &stack_f8, float_val_144, PAL_SPEED(0.05f));
            cam_set_view_space_height((s32) ptr_val_23, (s32) ptr_val_23, stack_f8);
        } else if (int_val_39 > lim3) {
            ptr_val_32 = g_hero.motion.velocity;
            hero_apply_mode_transform((s32) ptr_val_32, (s32) ptr_val_32, 0.052f);
            if (cam_get_view_space_height((s32) ptr_val_32) < 0.0f) {
                g_hero.slam_descending = 1.0f;
            }
            float_val_139 = -0.74000007f;
            if (g_hero_l19_lock_flag != 0) {
                float_val_139 = -PAL_SPEED(PER_SEC(70));
            }
            if (cam_get_view_space_height((s32) ptr_val_32) < float_val_139) {
                cam_set_view_space_height((s32) ptr_val_32, (s32) ptr_val_32, float_val_139);
            }
        }
        break;
    case HERO_STATE_WRENCH_THROW:                                      /* switch 1 */
    case HERO_STATE_AIMED_ATTACK:                                      /* switch 1 */
        g_hero.target_speed = 0.0f;
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_l19_state_table[g_hero.attack_record].end_frame)) {
            g_hero.items[0].timer = 2;
        }
        int_val_60 = (g_hero.state.prev == HERO_STATE_LOOK) && (g_hero.state.prev_timer >= 0x12);
        if (int_val_60 == 0) {
            if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
                int_val_68 = 0;
                if (g_hero.gravity_mode != HERO_GRAVITY_WORLD_DOWN) {
                    ptr_val_24 = g_hero.melee_target_dir;
                    float_val_140 = hero_get_direction_angle_delta((s32) ptr_val_24, 0);
                    float_val_98 = hero_get_direction_angle_delta((s32) ptr_val_24, 1);
                } else {
                    float_val_140 = fast_subtract_rotations(g_hero.attack_target_yaw, g_hero.motion.rot[2]);
                    float_val_98 = math_shortest_angle_delta(1, g_hero.attack_target_yaw, g_hero.motion.rot[2]);
                }
                if (float_val_98 < DEG(250)) {
                    int_val_68 = 1;
                }
                if (float_val_140 > 0.0f) {
                    g_hero.anim_speed = (f32) (1.0f / (float_val_98 + 1.0f));
                }
                g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
                qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
                if (int_val_68 != 0) {
                    hero_steer_heading(1, PAL_ACCEL(0.057f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(970)));
                } else {
                    hero_steer_heading(0, PAL_ACCEL(0.057f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(970)));
                }
            } else {
                    int_val_61 = 1;
                    if ((g_hero.state.current == HERO_STATE_AIMED_ATTACK) && (g_hero.state_timer >= 0xa)) {
                        int_val_61 = 0;
                    } else if ((g_hero.anim_changing == 0) && (g_hero.anim_frame > 6.0f)) {
                        int_val_61 = 0;
                    }
                    if (int_val_61 != 0) {
                        if (g_hero.state.current == HERO_STATE_WRENCH_THROW) {
                            hero_l00_select_aim_target(14.0f, DEG(30), DEG(45));
                        } else {
                            UpdateHeroAimTarget(64.0f, DEG(10), DEG(20));
                        }
                    }
                }
        }
        if ((g_hero.anim_changing == 0) && (g_hero.moby->next_seq == HERO_ANIM_WRENCH_THROW) && (math_is_below_plane_within_depth(33.0f) != 0)) {
            if (g_hero.state.current == HERO_STATE_WRENCH_THROW) {
                hero_setup_attached_object_transform_pal();
            }
        }
        hero_approach_speed(PAL_ACCEL(PER_SEC_SQ(37)), PAL_ACCEL(PER_SEC_SQ(28)));
        hero_compute_push_direction(99999.0f);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, PAL_ACCEL(PER_SEC_SQ(25)));
        } else {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0216f);
            break;
        }
        break;
    case HERO_STATE_WRENCH_COMBO:                                      /* switch 1 */
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_l19_state_table[g_hero.attack_record].hit_end_frame)) {
            g_hero.items[0].timer = 2;
        }
        int_val_18 = (s32)g_hero.melee_target;
        g_hero.target_speed = 0.0f;
        ptr_val_39 = (g_hero.attack_record * 0x2C) + (s32)g_hero_l19_state_table;
        if ((int_val_18 != 0) && (g_hero.state_timer < 3)) {
            ptr_val_33 = &g_hero.motion;
            float_val_108 = vec_distance_xy(int_val_18 + 0x10, (s32) ptr_val_33);
            if (g_hero_l19_lock_flag != 0) {
                float_val_108 = fast_vec_dist((s32)g_hero.melee_target + 0x10, (s32) ptr_val_33);
            }
            float_val_108 = float_val_108 - 0.5f;
            if (float_val_108 < 0.0f) {
                float_val_108 = 0.0f;
            }
            int_val_40 = (*(s32*)((s8 *)ptr_val_39 + 4));
            if (int_val_40 == 0) {
                float_val_99 = 0.75f;
                float_val_146 = 0.8f;
                float_val_151 = 4.0f;
            } else if (int_val_40 == 1) {
                float_val_99 = 0.6f;
                float_val_146 = 1.7f;
                float_val_151 = 4.0f;
            } else {
                float_val_99 = 1.3f;
                float_val_146 = 1.7f;
                float_val_151 = 1.9f;
            }
            float_val_73 = float_val_108 - float_val_99;
            if (math_fabs(float_val_73) < (float_val_146 + 3.0f)) {
                float_val_110 = float_val_73 * PER_SEC_SQ(4000);
                if (float_val_151 < float_val_110) {
                    float_val_110 = float_val_151;
                }
                if (float_val_110 > 1.0f) {
                    g_hero.speed_scale = float_val_110;
                }
            }
        }
        int_val_41 = (*(s32*)((s8 *)ptr_val_39 + 4));
        switch (int_val_41) {
        case 0:
            if (g_hero.anim_frame < 18.0f) {
                g_hero.target_speed = g_hero.speed_scale * PAL_SPEED(PER_SEC(4.4f));
            }
            break;
        case 1:
            float_val_53 = g_hero.anim_frame;
            if ((g_hero.anim_changing != 0) || (float_val_53 < 9.0f)) {
                if (float_val_53 > 8.0f) {
                    g_hero.target_speed = g_hero.speed_scale * 0.060000002f;
                } else if (float_val_53 > 7.0f) {
                    g_hero.target_speed = g_hero.speed_scale * PAL_SPEED(0.075f);
                } else {
                    g_hero.target_speed = g_hero.speed_scale * 0.11400001f;
                }
            }
            break;
        case 2:
            if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < 12.0f)) {
                g_hero.target_speed = g_hero.speed_scale * PAL_SPEED(PER_SEC(3.7f));
            }
            break;
        }
        ApproachValue((s32)&g_hero.anim_speed, 1.0f, 0.2f);
        if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
        if (g_hero.gravity_mode != HERO_GRAVITY_WORLD_DOWN) {
            float_val_100 = hero_get_direction_angle_delta((s32)g_hero.melee_target_dir, 0);
        } else {
            float_val_100 = fast_subtract_rotations(g_hero.attack_target_yaw, g_hero.motion.rot[2]);
        }
        float_val_54 = math_fabs(float_val_100);
        if (((*(s32*)((s8 *)ptr_val_39 + 4)) == 1) && (float_val_100 > 0.0f)) {
            g_hero.anim_speed = (f32) (1.0f / (float_val_54 + 1.0f));
        }
        g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
        qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
        hero_steer_heading(0, PAL_ACCEL(0.05f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(970)));
    } else {
        int_val_79 = 1;
        if (((*(s32*)((s8 *)ptr_val_39 + 4)) == 1) && (g_hero.anim_changing == 0) && (g_hero.anim_frame > 7.0f)) {
            int_val_79 = 0;
        }
        if (int_val_79 != 0) {
            hero_l00_select_aim_target(5.0f, DEG(45), DEG(45));
        }
    }
        hero_approach_speed(PAL_ACCEL(PER_SEC_SQ(37)), PAL_ACCEL(PER_SEC_SQ(28)));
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
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, PAL_ACCEL(PER_SEC_SQ(25)));
        } else {
            ptr_val_11 = g_hero.motion.velocity;
            hero_apply_mode_transform((s32) ptr_val_11, (s32) ptr_val_11, 0.0216f);
        }
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
            break;
    case HERO_STATE_WALL_BONK:                                      /* switch 1 */
        ApproachValue((s32)&g_hero.ground_speed, 0.0f, PAL_ACCEL(0.006666667f));
        if (g_hero_l19_lock_flag != 0) {
            vec_scale_to_length((s32)g_hero.motion.velocity, (s32)g_hero.pushback_dir, g_hero.ground_speed);
            if (g_hero.ground_distance > 0.0f) {
                hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.resolved_velocity_z, PAL_ACCEL(PER_SEC_SQ(25)));
            } else {
                cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0f);
            }
            FastVecScale((s32)g_hero.motion.move_dir, (s32)g_hero.pushback_dir, -1.0f);
        } else {
            g_hero.motion.velocity[0] = (f32) (FastCos(g_hero.pushback_yaw) * g_hero.ground_speed);
            g_hero.motion.velocity[1] = (f32) (FastSin(g_hero.pushback_yaw) * g_hero.ground_speed);
            if (g_hero.ground_distance > 0.0f) {
                g_hero.motion.velocity[2] = (f32) (g_hero.motion.resolved_velocity[2] - PAL_ACCEL(PER_SEC_SQ(25)));
            } else {
                g_hero.motion.velocity[2] = 0.0f;
            }
            g_hero.motion.move_yaw = FastAddRotations(g_hero.pushback_yaw, PI);
        }
        hero_steer_heading(0, PAL_ACCEL(0.05f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(970)));
        break;
    case HERO_STATE_WALLOPER_ATTACK:                                      /* switch 1 */
        if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
            g_hero.motion.move_yaw = g_hero.attack_target_yaw;
            hero_steer_heading(0, PAL_ACCEL(0.05f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(970)));
        } else if (g_hero.state_timer < 3) {
            hero_l00_select_aim_target(11.0f, DEG(50), -1.0f);
        }
        lim = 0x8;
        lim2 = 0xF;
        int_val_42 = g_hero.state_timer;
        g_hero.target_speed = 0.0f;
        if (int_val_42 > lim) {
            if (int_val_42 < 0xf) {
                g_hero.target_speed = PAL_SPEED(0.3f);
            }
        }
        if ((g_hero.state_timer == 7) && (g_hero.motion.platform_speed < PAL_SPEED(PER_SEC(20)))) {
            ptr_val_25 = &g_hero.trail;
            moby_trail_start((s32) g_hero.moby, (s32) ptr_val_25);
            moby_trail_add_copy((s32) ptr_val_25, 0x30, 2, 0.0f);
            moby_trail_add_copy((s32) ptr_val_25, 0x17, 4, 0.0f);
            moby_trail_add_copy((s32) ptr_val_25, 0xC, 6, 0.0f);
        }
        sel1F = (g_hero.state_timer > lim2) ? 5 : 0;
        moby_trail_update((s32) (&g_hero.trail), sel1F);
        if (g_hero.state_timer > lim) {
            hero_approach_speed(PAL_ACCEL(PER_SEC_SQ(190)), PAL_ACCEL(0.025f));
        }
        if (g_hero.heading_locked != 0) {
            hero_compute_push_direction(g_hero.attack_target_yaw);
        } else {
            hero_compute_push_direction(99999.0f);
        }
        if (g_hero.state.current == HERO_STATE_WALLOPER_ATTACK) {
            int_val_44 = g_hero.state_timer;
            if ((int_val_44 > lim) && (int_val_44 < 0x12)) {
                ptr_val_40 = g_hero.items[0].moby;
                if (ptr_val_40 != 0) {
                    ptr_val_34 = &g_hero.motion;
                    v30[0] = 2.0f * FastCos(g_hero.motion.rot[2]);
                    v30[1] = 2.0f * FastSin(g_hero.motion.rot[2]);
                    v30[2] = 1.3f;
                    make_hit_descriptor((s32)((VecQuad*)v0), (s32) g_hero.moby, 0x30000, 3.0f, (s32) ((VecQuad*)v30));
                    (*(u8*)((u8*)v10+9)) = 3;
                    v0[3] = HIT_PUSH_MARK;
                    (*(u8*)((u8*)v10+8)) = 0;
                    float_val_79 = g_hero.motion.rot[2];
                    (*(u16*)((u8*)v10+0xA)) = ((u16)ptr_val_40->oclass);
                    v40[0] = FastCos(float_val_79) * 0.8f;
                    float_val_8 = FastSin(float_val_79) * 0.8f;
                    v40[2] = 0.55f;
                    v40[1] = float_val_8;
                    FastVecAdd((s32) v40, (s32) v40, (s32) ptr_val_34);
                    part_emit_effects_at_nearby_mobys_pal((s32) ptr_val_40, coll_process_hit(0.8f, (s32) v40, 0, (s32) ptr_val_40, (s32)((VecQuad*)v0)));
                    float_val_79 = FastAddRotations(g_hero.motion.rot[2], -DEG(50));
                    v40[0] = FastCos(float_val_79) * 0.8f;
                    float_val_10 = FastSin(float_val_79) * 0.8f;
                    v40[2] = 0.55f;
                    v40[1] = float_val_10;
                    FastVecAdd((s32) v40, (s32) v40, (s32) ptr_val_34);
                    part_emit_effects_at_nearby_mobys_pal((s32) ptr_val_40, coll_process_hit(0.8f, (s32) v40, 0, (s32) g_hero.moby, (s32)((VecQuad*)v0)));
                    float_val_79 = FastAddRotations(g_hero.motion.rot[2], DEG(50));
                    v40[0] = FastCos(float_val_79) * 0.8f;
                    float_val_12 = FastSin(float_val_79) * 0.8f;
                    v40[2] = 0.55f;
                    v40[1] = float_val_12;
                    FastVecAdd((s32) v40, (s32) v40, (s32) ptr_val_34);
                    part_emit_effects_at_nearby_mobys_pal((s32) ptr_val_40, coll_process_hit(0.8f, (s32) v40, 0, (s32) ptr_val_40, (s32)((VecQuad*)v0)));
                }
            }
        }
        if (g_hero.state_timer >= 0x9) {
            hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        }
        ClipHeroVelocityAtWall_pal(1);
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
            hero_steer_heading(0, PAL_ACCEL(0.04f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(970)));
        } else {
            hero_l00_select_aim_target(11.0f, DEG(50), -1.0f);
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
        int_val_55 = 0;
        if ((g_hero.in_water != 0) && (g_hero.water_depth < 0.25f)) {
            int_val_55 = 1;
        }
        if ((g_hero.wading != 0) || (int_val_55 != 0)) {
            if (g_hero.motion.flat_speed > PAL_SPEED(PER_SEC(1))) {
                part_emit_hero_side_particles_pal(0, 2);
            }
            if (g_hero.motion.flat_speed > PAL_SPEED(PER_SEC_SQ(30))) {
                part_emit_hero_trail_spark_pal(2, 4);
            }
            EmitHeroRandomizedMotionEffects_pal(5, 2, 0);
        }
        if (g_hero.locked_on == 0) {
            if (g_hero.motion.flat_speed < 0.034f) {
                g_hero.run_turning = 1U;
                if ((math_fabs(g_hero.motion.yaw_error) > DEG(120)) && (g_hero.stick_magnitude == 1.0f)) {
                    g_hero.run_quick_turn = 1U;
                }
            }
            float_val_74 = ReadPadFloatHistory(1);
            if ((FastDiffRots(float_val_74, ReadPadFloatHistory(7)) > DEG(110)) && (math_fabs(g_hero.motion.yaw_error) > DEG(70)) && (g_hero.stick_magnitude == 1.0f)) {
                g_hero.run_quick_turn = 1U;
                g_hero.run_turning = 1U;
            }
            if (math_fabs(g_hero.motion.yaw_error) < DEG(5)) {
                g_hero.run_turning = 0U;
            }
        }
        if ((g_hero.run_quick_turn != 0) && (math_fabs(g_hero.motion.yaw_error) < DEG(4))) {
            g_hero.run_quick_turn = 0U;
        }
        if (g_hero.stick_magnitude < 0.2f) {
            if (g_hero.run_dir_held != 0) {
                g_hero.run_quick_turn = 1U;
            }
            g_hero.target_speed = 0.0f;
            qcopy(g_hero.motion.move_dir, g_hero.run_start_dir);
            g_hero.motion.move_yaw = (f32) g_hero.run_yaw;
        } else {
            hero_update_target_speed_pal();
            if ((hero_slot_item_id(0) == ITEM_WRENCH) && ((g_hero.raw_stick_magnitude == 1.0f) || (g_hero.run_dir_held != 0)) && (g_hero.item_anim_held == 0)) {
                qcopy(g_hero.run_start_dir, g_hero.motion.move_dir);
                g_hero.run_dir_held = 1;
                g_hero.run_yaw = g_hero.motion.move_yaw;
            } else {
                qcopy(g_hero.run_start_dir, g_hero.rot_matrix);
                g_hero.run_yaw = g_hero.motion.rot[2];
            }
        }
        if (g_hero.impulse_speed > 0.0f) {
            pA60 = g_hero.move_impulse;
            hero_build_move_impulse(0.7f, 0.0f);
            (*(VecQuad*)v0) = *(VecQuad *)g_hero.move_impulse;
            float_val_55 = g_hero.target_speed + hero_get_speed_along_forward((s32)((VecQuad*)v0));
            g_hero.target_speed = float_val_55;
            if (float_val_55 < 0.014f) {
                g_hero.target_speed = PAL_SPEED(PER_SEC_SQ(42));
            }
            vec_clear_128((s32) pA60);
        }
        float_val_141 = 1.0f;
        if (g_hero.locked_on != 0) {
            hero_update_turn_from_anim_pal();
        } else {
            g_hero.lock_yaw = (f32) g_hero.motion.rot[2];
            qcopy(g_hero.lock_dir, g_hero.rot_matrix);
            if ((g_hero.state.step == 1) && (g_hero.run_quick_turn == 0) && (g_hero.item_anim_held == 0)) {
                hero_steer_heading(0, PAL_ACCEL(0.02f), PAL_ACCEL(0.17f), 0.19896756f);
            } else {
                float_val_83 = math_fabs(g_hero.motion.yaw_error);
                if (((g_hero.stick_magnitude < 0.9f) || ((g_hero.item_anim_held != 0) && (g_hero.run_quick_turn == 0))) && (float_val_83 > DEG(45))) {
                    float_val_141 = 0.0f;
                }
                hero_set_turn_rates_pal();
            }
        }
        hero_apply_mode_pose_offsets_pal();
        UpdateHeroLeanAndSwayParameters();
        if (g_hero.run_quick_turn != 0) {
            float_val_155 = 0.119f - (math_fabs(g_hero.motion.yaw_error) * PAL_SPEED(0.029178405f));
            if (float_val_155 < 0.0f) {
                float_val_155 = 0.0f;
            }
            if (float_val_155 < g_hero.target_speed) {
                g_hero.target_speed = float_val_155;
            }
        }
        k005 = float_val_141 * PAL_ACCEL(0.005f);
        float_val_142 = 0.008f;
        if (g_hero.run_quick_turn != 0) {
            float_val_127 = DEG(150) - g_hero.motion.yaw_error;
            if (float_val_127 > 1.0f) {
                float_val_127 = 1.0f;
            }
            if (float_val_127 < 0.2f) {
                float_val_127 = 0.2f;
            }
            float_val_142 = 0.0068000006f;
            g_hero.target_speed = (f32) (g_hero.target_speed * float_val_127);
        }
        float_val_84 = math_fabs(g_hero.motion.yaw_error);
        if ((g_hero.stick_magnitude < 0.75f) && (float_val_84 > DEG(35))) {
            float_val_128 = 1.0f - (float_val_84 * 0.4f);
            if (float_val_128 < 0.0f) {
                float_val_128 = 0.0f;
            }
            g_hero.target_speed = (f32) (g_hero.target_speed * float_val_128);
        }
        hero_approach_speed(k005, float_val_142);
        if ((g_hero.run_turning != 0) || (g_hero.locked_on != 0)) {
            if (g_hero.gravity_mode == HERO_GRAVITY_WORLD_DOWN) {
                if (g_hero.locked_on != 0) {
                    hero_compute_push_direction(g_hero.lock_yaw);
                } else {
                    hero_compute_push_direction(g_hero.motion.move_yaw);
                }
            } else if (g_hero.locked_on != 0) {
                hero_set_push_direction((s32) g_hero.lock_dir);
            } else {
                hero_set_push_direction((s32) g_hero.motion.move_dir);
            }
        } else {
            hero_compute_push_direction(99999.0f);
        }
        ClipHeroVelocityAtWall_pal(1);
        if (g_hero.carried_timer != 0) {
            hero_try_surface_push_response(5.0f, 0.2f, 0.35f);
        }
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, PAL_ACCEL(PER_SEC_SQ(25)));
            hero_cancel_velocity_into_wall_pal();
            break;
        }
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0216f);
        break;
    case HERO_STATE_CHARGE_BOOTS:                                      /* switch 1 */
        snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        hero_resolve_stick_direction(1.0f, 0);
        g_hero.target_speed = PAL_SPEED(PER_SEC(11.5f));
        pad_clamp_stick_to_unit_range((s32)((VecQuad*)v0), (s32) g_hero.swim_stick, PAL_ACCEL(0.17f));
        float_val_147 = (g_hero.stick_magnitude * 0.024434613f) * v0[0];
        if (g_hero_l19_lock_flag == 0) {
            if (g_hero.state_timer < 0x32) {
                float_val_147 *= 0.1f;
                g_hero.target_speed = PAL_SPEED(0.5f);
            }
        }
        if (g_hero.stick_magnitude > 0.2f) {
            hero_rotate_matrix(0.0f, 0.0f, float_val_147);
        }
        hero_approach_speed(PAL_ACCEL(PER_SEC_SQ(100)), 0.006f);
        hero_compute_push_direction(99999.0f);
        if (g_hero_l19_lock_flag != 0) {
            qcopy(v10, g_hero.ground_point);
            hero_apply_mode_transform_reversed((s32) ((VecQuad*)v10), (s32) ((VecQuad*)v10), 0.17f);
            vec_spring_to_target((s32) g_hero.motion.pos, (s32) ((VecQuad*)v10), (s32) g_hero.swim_pos_vel, PAL_ACCEL(0.04f), PAL_ACCEL(0.3f), 0.15f);
        } else {
            math_spring_float_to_goal((s32) &g_hero.motion.pos[2], (s32) g_hero.swim_pos_vel, g_hero.ground_z + 0.17f, PAL_ACCEL(0.04f), PAL_ACCEL(0.3f), PAL_SPEED(0.125f));
        }
        FastVecScale((s32) ((VecQuad*)v10), (s32)g_hero.motion.displacement, 3.0f);
        FastVecAdd((s32) ((VecQuad*)v10), (s32) ((VecQuad*)v10), (s32)g_hero.motion.body_center);
        int_val_29 = coll_process_hit(0.57f, (s32) ((VecQuad*)v10), 0, (s32) g_hero.moby, 0);
        if (int_val_29 != 0) {
            FastVecScale((s32) ((VecQuad*)v20), (s32)g_hero.motion.displacement, 7.0f);
            for (int_val_64 = 0; int_val_64 < int_val_29; int_val_64++) {
                if (moby_is_in_special_class_range(((s32 *)g_impact_l19_moby_table)[int_val_64]) != 0) {
                    moby_queue_hit(((s32 *)g_impact_l19_moby_table)[int_val_64], (s32) g_hero.moby, 0x10000, (s32) g_hero.motion.pos, (s32) ((VecQuad*)v20), 1.0f);
                }
            }
        }
        cam_set_limits_first(PAL_ACCEL(0.017f), PAL_ACCEL(0.3f));
        cam_set_limits_third(PAL_ACCEL(0.025f), PAL_ACCEL(0.3f));
        cam_set_limits_fourth(PAL_ACCEL(0.03f), PAL_ACCEL(0.27f));
        float_val_156 = float_val_147 * 27.0f;
        if (float_val_156 > 1.7f) {
            float_val_156 = 1.7f;
        } else if (float_val_156 < -1.7f) {
            float_val_156 = -1.7f;
        }
        float_val_13 = float_val_156 * 0.5f;
        g_hero_joint_eases_l19[HERO_JOINT_BASE].rot_target.f[0] = (f32) -float_val_156;
        g_hero_joint_eases_l19[HERO_JOINT_HEAD].rot_target.f[2] = float_val_13;
        g_hero_joint_eases_l19[HERO_JOINT_HEAD_BASE].rot_target.f[2] = float_val_13;
        break;
    case HERO_STATE_LEDGE_HANG_ENTRY:                                      /* switch 1 */
    case HERO_STATE_LEDGE_HANG:                                      /* switch 1 */
        FastVecSub((s32)g_hero.motion.move_dir, (s32)g_hero.ledge_hang_pos, (s32)g_hero.ledge_pull_pos);
        g_hero.motion.move_yaw = fast_arc_tan(g_hero.motion.move_dir[0], g_hero.motion.move_dir[1]);
        hero_steer_heading(0, PAL_ACCEL(0.04f), PAL_ACCEL(0.2f), PAL_SPEED(PER_SEC(DEG(360))));
        if (g_hero.gravity_mode != HERO_GRAVITY_TOWARD_REFERENCE_POINT) {
            StepAngleTowardTarget((s32)&g_hero.motion.rot[1], 0, 0.0f, PAL_SPEED(DEG_PER_SEC(270)));
        }
        FastVecSub((s32)g_hero.motion.velocity, (s32)g_hero.ledge_pull_pos, (s32)g_hero.motion.pos);
        vec_clamp_length((s32)g_hero.motion.velocity, PAL_SPEED(PER_SEC(4)));
        ApproachValue((s32)&g_hero.ledge_smoothed_z, g_hero.motion.pos[2], 0.060000002f);
        break;
    case HERO_STATE_LEDGE_SHIMMY_POSITIVE_YAW:                                      /* switch 1 */
    case HERO_STATE_LEDGE_SHIMMY_NEGATIVE_YAW:                                      /* switch 1 */
        FastVecSub((s32)g_hero.motion.move_dir, (s32)g_hero.ledge_hang_pos, (s32)g_hero.ledge_pull_pos);
        g_hero.motion.move_yaw = fast_arc_tan(g_hero.motion.move_dir[0], g_hero.motion.move_dir[1]);
        hero_steer_heading(0, PAL_ACCEL(0.02f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(270)));
        FastVecSub((s32) ((VecQuad*)v60), (s32)g_hero.ledge_hang_pos, (s32)g_hero.ledge_pull_pos);
        vec_clear_128((s32)g_hero.motion.velocity);
        if (g_hero.state.current == HERO_STATE_LEDGE_SHIMMY_POSITIVE_YAW) {
            FastVecCross((s32) v40, (s32)g_hero.gravity_dir, (s32) ((VecQuad*)v60));
        } else {
            FastVecCross((s32) v40, (s32) ((VecQuad*)v60), (s32)g_hero.gravity_dir);
        }
        vec_scale_to_length((s32) v40, (s32) v40, 0.2f);
        FastVecAdd((s32) v50, (s32)g_hero.motion.pos, (s32) v40);
        if ((ProbeLedgeGrab_pal((s32)g_hero.motion.pos, (s32)g_hero.motion.rot, 0) != 0) && (ProbeLedgeGrab_pal((s32) v50, (s32)g_hero.motion.rot, (s32)((VecQuad*)v0)) != 0)) {
            FastVecSub((s32)g_hero.motion.velocity, (s32)((VecQuad*)v0), (s32)g_hero.motion.pos);
            int_val_76 = FloatToInt(g_hero.anim_frame) * 4;
            int_val_80 = (s32)g_hero_state_value_data;
            vec_scale_to_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, *(f32*)(int_val_76 + int_val_80) * 0.5f);
        }
        break;
    case HERO_STATE_SLIP:                                      /* switch 1 */
        g_hero.motion.move_yaw = g_hero.downhill_yaw;
        g_hero.target_speed = PAL_SPEED(PER_SEC(5.5f));
        hero_approach_velocity_pal(PAL_ACCEL(PER_SEC_SQ(25)));
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, PAL_ACCEL(0.005f));
        break;
    case HERO_STATE_FALL:                                       /* switch 1 */
    case HERO_STATE_GRAPPLE_SWING_FALL:                                      /* switch 1 */
        if (g_hero.state.current == HERO_STATE_GRAPPLE_SWING_FALL) {
            float_val_113 = 0.0f;
            if (g_hero.ground_distance > 4.0f) {
                float_val_113 = 0.43633235f;
            }
            qcopy(v0, g_hero.motion.rot);
            math_approach_with_velocity((s32) &v0[1], float_val_113, (s32) &g_hero.motion.rot_spring_vel[1], PAL_ACCEL(0.02f), PAL_ACCEL(0.3f), PAL_SPEED(DEG_PER_SEC(150)), 0);
            math_approach_with_velocity((s32)((VecQuad*)v0), 0.0f, (s32) g_hero.motion.rot_spring_vel, PAL_ACCEL(0.02f), PAL_ACCEL(0.3f), PAL_SPEED(DEG_PER_SEC(150)), 0);
            hero_start_pose_offset(g_hero.motion.rot_spring_vel[0], g_hero.motion.rot_spring_vel[1], 0.0f);
            if (g_hero.ground_distance > 1.0f) {
                g_hero.state.step = 1;
            }
        }
        hero_update_target_speed_pal();
        if (g_hero.move_lock_timer == 0) {
            UpdateHeroVelocityForStateWithYawSpring_pal();
        }
        ptr_val_60 = g_hero.motion.velocity;
        hero_apply_mode_pose_offsets_pal();
        hero_build_move_impulse(0.7f, 0.0f);
        hero_apply_mode_transform((s32) ptr_val_60, (s32) ptr_val_60, g_hero.fall_state_gravity);
        if (cam_get_view_space_height((s32) ptr_val_60) < -PAL_SPEED(PER_SEC(50))) {
            cam_set_view_space_height((s32) ptr_val_60, (s32) ptr_val_60, -PAL_SPEED(PER_SEC(50)));
        }
        break;
    case HERO_STATE_FATAL_FALL:                                      /* switch 1 */
        g_hero.item_use_locked = 1;
        ptr_val_2 = g_hero.motion.velocity;
        ApproachValue((s32) &g_hero.fatal_fall_roll_rate, g_hero.pivot_rot_x_target, PAL_ACCEL(DEG_PER_SEC_SQ(500)));
        ApproachValue((s32) &g_hero.fixed_pivot_rot_y, g_hero.fatal_fall_tumble_target_y, PAL_ACCEL(DEG_PER_SEC_SQ(500)));
        hero_start_pose_offset(g_hero.fatal_fall_roll_rate, g_hero.fixed_pivot_rot_y, 0.0f);
        clamp_vec_length_xy((s32) ptr_val_2, (s32) ptr_val_2, vec_length_xy((s32) ptr_val_2) * 0.88f);
        hero_apply_mode_transform((s32) ptr_val_2, (s32) ptr_val_2, g_hero.fall_state_gravity);
        if (cam_get_view_space_height((s32) ptr_val_2) < -PAL_SPEED(PER_SEC(50))) {
            cam_set_view_space_height((s32) ptr_val_2, (s32) ptr_val_2, -PAL_SPEED(PER_SEC(50)));
        }
        break;
    case HERO_STATE_LEVITATOR:                                      /* switch 1 */
        snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        ang82 = (f32) math_lerp_int(0x2D0, 0xB4, g_hero.levitator_power * 0.02f) * PAL_SPEED(DEG_PER_SEC(1));
        gauge_popup_show(2, math_update_angle_and_blend((s32) (&g_hero.levitator_gauge_angle), 0x60FFFFFF, 0x40FFC0A0, ang82), 0, 1.0f - (g_hero.levitator_power * 0.02f));
        int_val_56 = g_pad_state.held & PAD_CROSS;
        if (g_hero.levitator_power == 0.0f) {
            int_val_56 = 0;
        }
        if (int_val_56 != 0) {
            ApproachValue((s32) &g_hero.levitator_power, 0.0f, PAL_SPEED(0.1f));
            ptr_val_13 = g_hero.motion.velocity;
            cam_offset_point_in_view_space((s32) ptr_val_13, (s32) ptr_val_13, PAL_ACCEL(0.025f));
        } else {
            ApproachValue((s32) &g_hero.levitator_power, 0.0f, PAL_SPEED(0.02f));
        }
        if (g_pad_state.pressed & PAD_CROSS) {
            ApproachValue((s32)&g_hero.levitator_power, 0.0f, PAL_SPEED(0.5f));
        }
        hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0108f);
        if (cam_get_view_space_height((s32)g_hero.motion.velocity) > 0.120000005f) {
            cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.120000005f);
        }
        if (cam_get_view_space_height((s32)g_hero.motion.velocity) < -0.24000001f) {
            cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, -0.24000001f);
        }
        float_val_35 = cam_get_view_space_height((s32)g_hero.motion.velocity);
        if ((g_hero.levitator_power > 25.0f) && (g_hero.levitator_low_frames < 0x4b) && (float_val_35 < 0.0f) && (float_val_87 = g_hero.ground_distance, (float_val_87 < 1.2f))) {
            float_val_91 = (float_val_87 - 0.25f) * 1.0526315f;
            g_hero.levitator_low_frames = (s16) ((u16) g_hero.levitator_low_frames + 1);
            if (float_val_91 < 0.0f) {
                float_val_91 = 0.0f;
            }
            cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, float_val_35 * float_val_91);
            if (g_hero.ground_distance < 0.25f) {
                math_spring_float_to_goal((s32)&g_hero.motion.pos[2], (s32)&g_hero.levitator_power_vel, g_hero.ground_z + 0.25f, PAL_ACCEL(0.027f), PAL_ACCEL(0.3f), PAL_SPEED(PER_SEC(5)));
            }
        } else if (float_val_35 > 0.0f) {
            g_hero.levitator_low_frames = 0;
        }
        (*(f32*)&g_camera_l19_view_height) = cam_get_view_space_height((s32)g_hero.motion.velocity);
        hero_apply_mode_pose_offsets_pal();
        hero_resolve_stick_direction(g_hero.stick_magnitude * 0.24000001f, 0);
        if (g_hero.stick_magnitude < 0.2f) {
            g_hero.motion.move_yaw = (f32) g_hero.motion.rot[2];
        }
        hero_steer_heading(0, PAL_ACCEL(0.027f), PAL_ACCEL(0.3f), g_hero.stick_magnitude * PAL_SPEED(DEG(5)));
        float_val_114 = 0.002f;
        if (g_hero.stick_magnitude < 0.2f) {
            float_val_114 = PAL_ACCEL(PER_SEC_SQ(2));
        }
        hero_approach_velocity_pal(float_val_114);
        break;
    case HERO_STATE_PACK_GLIDE:                                       /* switch 1 */
        if (hero_slot_item_id(3) == ITEM_HELI_PACK) {
            int_val_23 = g_hero.sound_slots[4];
            if (int_val_23 != -1) {
                ptr_val_14 = VOICE_ROW(int_val_23);
                if ((((s32)ptr_val_14->voice.moby) == g_hero.moby) && (ptr_val_14->voice.state != VOICE_FREE)) {
                    snd_stop_voice(int_val_23);
                }
            }
            g_hero.sound_slots[4] = -1;
            snd_update_slot_object(3, (s32) g_hero.moby, 2);
        } else {
            int_val_24 = g_hero.sound_slots[3];
            if (int_val_24 != -1) {
                ptr_val_15 = VOICE_ROW(int_val_24);
                if ((((s32)ptr_val_15->voice.moby) == g_hero.moby) && (ptr_val_15->voice.state != VOICE_FREE)) {
                    snd_stop_voice(int_val_24);
                }
            }
            g_hero.sound_slots[3] = -1;
            snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        }
        float_val_152 = PAL_SPEED(0.05f);
        if (g_hero.items[3].item_id == ITEM_THRUSTER_PACK) {
            float_val_152 = PER_SEC(6);
        }
        float_val_153 = 0.72f;
        float_val_42 = g_hero.glide_boost;
        if (g_hero.hover_active != 0) {
            float_val_152 = 0.15400001f;
            float_val_153 = 0.98640007f;
        }
        if (float_val_42 != 0.0f) {
            float_val_153 = float_val_42;
        }
        ptr_val_27 = g_hero.motion.velocity;
        stack_110 = cam_get_view_space_height((s32) ptr_val_27);
        hero_resolve_stick_direction(float_val_152, 0);
        hero_steer_heading(0, PAL_ACCEL(0.025f), PAL_ACCEL(0.3f), PAL_SPEED(PER_SEC(DEG(720))));
        hero_approach_speed(0.006f, PAL_ACCEL(PER_SEC_SQ(7)));
        hero_compute_push_direction(99999.0f);
        hero_apply_mode_pose_offsets_pal();
        cam_project_vector_onto_view_plane((s32) ptr_val_27, (s32) ptr_val_27);
        math_spring_float_to_goal((s32) &stack_110, (s32) (&g_hero.glide_sink_vel), -float_val_152 * float_val_153, PAL_ACCEL(0.025f), PAL_ACCEL(0.3f), PAL_SPEED(PER_SEC(17)));
        hero_apply_mode_transform((s32) ptr_val_27, (s32) ptr_val_27, -stack_110);
        float_val_36 = g_hero.motion.pos[2];
        if (float_val_36 < g_hero.smoothed_ground_z) {
            ApproachValue((s32) &g_hero.smoothed_ground_z, float_val_36, PAL_SPEED(PER_SEC(4)));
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
                if (g_water_l19_ripple_surface != 0) {
                    RippleDisturb(g_water_l19_ripple_surface, g_water_l19_ripple_param, 0, g_hero.motion.pos[0], g_hero.motion.pos[1], 0.4f, 0.35f);
                }
            }
            float_val_43 = g_hero.anim_frame;
            if ((float_val_43 >= 4.0f) && (float_val_43 <= 7.0f)) {
                EmitHeroRandomizedMotionEffects_pal(7, 0, 0);
            }
        }
        int_val_5 = g_hero.takeoff_frame;
        int_val_20 = g_hero.state_timer;
        if (int_val_20 == int_val_5) {
            qcopy(g_hero.fall_look_point, g_hero.motion.pos);
        }
        if ((g_hero.frames_since_landing != 0) || ((int_val_20 < int_val_5) && (int_val_92 = g_hero.state.current, (int_val_92 != HERO_STATE_HIGH_JUMP)) && (int_val_92 != HERO_STATE_PACK_LONG_JUMP) && (int_val_92 != HERO_STATE_JUMP_12) && (int_val_92 != HERO_STATE_WALL_JUMP) && (int_val_92 != HERO_STATE_LEDGE_JUMP) && (int_val_92 != HERO_STATE_JUMP_137) && (int_val_92 != HERO_STATE_CLANK_LEDGE_JUMP))) {
            hero_steer_heading(0, PAL_ACCEL(0.015f), PAL_ACCEL(0.2f), 0.30019668f);
            float_val_63 = g_hero.ground_speed;
            if ((u8) g_hero.frames_since_landing >= 2U) {
                g_hero.ground_speed = (f32) (float_val_63 * 0.4f);
            }
            if (g_hero.locked_on != 0) {
                hero_compute_push_direction(g_hero.lock_yaw);
            } else {
                hero_compute_push_direction(99999.0f);
            }
            g_hero.ground_speed = float_val_63;
            if (g_hero.frames_since_landing != 1) {
                hero_approach_speed(g_hero.air_speed_step_up, g_hero.jump_decel);
            }
            if (g_hero.frames_since_landing != 0) {
                if (g_pad_state.no_direction != 0) {
                    if (g_hero.on_no_walk_moby != 0) {
                        g_hero.ground_speed = 0.0f;
                    }
                }
                if (g_hero.frames_since_landing != 0) {
                    hero_shrink_vector_by_amount(g_hero.jump_decel);
                }
            }
            hero_build_move_impulse(0.5f, PAL_SPEED(PER_SEC(2)));
            if (g_hero.state.current == HERO_STATE_RUN_JUMP) {
                int_val_46 = g_hero.state_timer;
                if (int_val_46 < (g_hero.takeoff_frame + 3)) {
                    cam_offset_point_by_side_direction((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, (f32) int_val_46 * PAL_ACCEL(PER_SEC_SQ(16)));
                }
            }
            if (g_hero.state.current == HERO_STATE_PACK_JUMP) {
                int_val_47 = g_hero.state_timer;
                if (int_val_47 < 0x1c) {
                    cam_offset_point_by_side_direction((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, (f32) int_val_47 * PAL_ACCEL(PER_SEC_SQ(53)));
                }
            }
            if ((g_hero.state_timer < 0x8) && (g_hero.stick_magnitude > 0.2f)) {
                qcopy(v0, g_hero.motion.pos);
                cam_offset_point_in_view_space((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), 0.5f);
                cam_offset_point_by_side_direction((s32) ((VecQuad*)v10), (s32)((VecQuad*)v0), 0.95f);
                if (CollLine((s32)((VecQuad*)v0), (s32) ((VecQuad*)v10), 4, (s32) g_hero.moby, 0) != 0) {
                    g_hero.jump_blocked_ahead = 1;
                }
            }
        } else {
            UpdateHeroVelocityForStateWithYawSpring_pal();
            if (g_hero.state.current == HERO_STATE_WATER_JUMP) {
                ptr_val_28 = g_hero.motion.velocity;
                float_val_92 = vec_length_xy((s32) ptr_val_28);
                if (float_val_92 > PAL_SPEED(PER_SEC(3.7f))) {
                    float_val_92 = PAL_SPEED(PER_SEC(3.7f));
                }
                vec_set_length_xy((s32) ptr_val_28, (s32) ptr_val_28, float_val_92);
            }
        }
        float_val_44 = g_hero.ground_z;
        float_val_88 = g_hero.smoothed_ground_z;
        if (float_val_88 < float_val_44) {
            float_val_22 = float_val_88 + PAL_ACCEL(PER_SEC(5));
            g_hero.smoothed_ground_z = float_val_22;
            if (float_val_44 < float_val_22) {
                g_hero.smoothed_ground_z = float_val_44;
            }
        }
        float_val_45 = g_hero.motion.pos[2];
        if (float_val_45 < g_hero.smoothed_ground_z) {
            g_hero.smoothed_ground_z = float_val_45;
        }
        if ((g_hero.takeoff_frame < g_hero.state_timer) && (cam_get_view_space_height((s32) g_hero.motion.velocity) < 0.001f) && ((g_hero.velocity_keys_active == 0) || (g_hero.state_timer > g_hero.velocity_keys_end_frame)) && ((g_hero.state.current != HERO_STATE_DOUBLE_JUMP) || (g_hero.state_timer >= 0xf))) {
            float_val_46 = g_hero.fall_gravity;
            g_hero.past_jump_apex = 1U;
            if (float_val_46 != 0.0f) {
                g_hero.jump_gravity = float_val_46;
            }
        }
        if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            hero_apply_mode_pose_offsets_pal();
        }
        int_val_93 = g_hero.state.current;
        if ((int_val_93 == HERO_STATE_PACK_LONG_JUMP) || (int_val_93 == HERO_STATE_THRUSTER_JUMP)) {
            moby_trail_update((s32) (&g_hero.trail), (g_hero.state_timer < 0xb) ? 0 : 2);
        }
        if (g_hero.state.current == HERO_STATE_BOUNCE_JUMP) {
            moby_trail_update((s32) (&g_hero.trail), (g_hero.state_timer < 0xc) ? 0 : 2);
        }
        if (g_hero.state.current == HERO_STATE_PACK_LONG_JUMP) {
            if (g_hero.state_timer >= 8) {
                if (g_hero.anim_frame < 28.0f) {
                    hero_build_relative_point((s32)((VecQuad*)v0), 1, 0.8f, 0.0f, 0.3f);
                    int_val_34 = coll_process_hit(0.9f, (s32)((VecQuad*)v0), 0, (s32) g_hero.moby, 0);
                    if (int_val_34 != 0) {
                        FastVecScale((s32) ((VecQuad*)v10), (s32) g_hero.motion.displacement, 7.0f);
                        for (int_val_65 = 0; int_val_65 < int_val_34; int_val_65++) {
                            if (moby_is_in_special_class_range(((s32 *)g_impact_l19_moby_table)[int_val_65]) != 0) {
                                moby_queue_hit(((s32 *)g_impact_l19_moby_table)[int_val_65], (s32) g_hero.moby, 0x10000, (s32) g_hero.motion.pos, (s32) ((VecQuad*)v10), 1.0f);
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
        float_val_135 = cam_get_view_space_vector_length((s32)g_hero.motion.velocity);
        float_val_93 = PAL_ACCEL(PER_SEC_SQ(4));
        if ((g_hero.air_frames == 0) && (g_hero.state_timer >= 0x9)) {
            float_val_93 = 0.004f;
        }
        float_val_135 = float_val_135 - float_val_93;
        if (float_val_135 < 0.0f) {
            float_val_135 = 0.0f;
        }
        if (g_hero.on_magnet_ground != 0) {
            hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        }
        ptr_val_59 = g_hero.motion.velocity;
        cam_set_view_space_vector_length((s32) ptr_val_59, (s32) ptr_val_59, float_val_135);
        hero_apply_mode_transform((s32) ptr_val_59, (s32) ptr_val_59, 0.004f);
        break;
    case HERO_STATE_SURFACE_HURT:                                      /* switch 1 */
        qzero(g_drive_velocity_view);
        g_hero.motion.velocity[2] = -PAL_SPEED(PER_SEC(23));
        break;
    case HERO_STATE_APPROACH_TARGET_POSE:                                      /* switch 1 */
        FastVecSub((s32)((VecQuad*)v0), (s32)g_hero.target_pose, (s32)g_hero.motion.pos);
        g_hero.motion.move_yaw = fast_arc_tan(v0[0], v0[1]);
        float_val_24 = vec_length_xy((s32)((VecQuad*)v0));
        if (float_val_24 > 0.2f) {
            g_hero.stick_magnitude = 1.0f;
            g_hero.motion.move_yaw = fast_arc_tan(v0[0], v0[1]);
            g_hero.target_speed = float_val_24;
            if (float_val_24 < g_hero_speed_limits[0][2]) {
                g_hero.target_speed = g_hero_speed_limits[0][1] * PAL_SPEED(PER_SEC(1));
            } else {
                g_hero.target_speed = g_hero_speed_limits[1][1] * PAL_SPEED(PER_SEC(1));
            }
            if (g_hero.vehicle_mode == HERO_AS_CLANK) {
                g_hero.target_speed = PAL_SPEED(PER_SEC(0.9f));
            }
        } else {
            g_hero.stick_magnitude = 1.0f;
            g_hero.motion.move_yaw = (f32) g_hero.target_pose[3];
            g_hero.target_speed = 0.0f;
        }
        speed62 = 1.0f;
        if (g_hero.vehicle_mode == HERO_AS_HOLOGUISE) {
            hero_steer_heading(0, PAL_ACCEL(0.03f), PAL_ACCEL(0.3f), 0.11170109f);
        } else if (g_hero.vehicle_mode == HERO_AS_CLANK) {
            hero_steer_heading(0, PAL_ACCEL(0.03f), PAL_ACCEL(0.3f), PAL_SPEED(DEG_PER_SEC(450)));
        } else if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            hero_steer_heading(0, PAL_ACCEL(0.03f), PAL_ACCEL(0.3f), PAL_SPEED(DEG_PER_SEC(450)));
        }
        if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            hero_apply_mode_pose_offsets_pal();
        }
        hero_approach_speed(speed62 * PAL_ACCEL(0.005f), 0.008f);
        hero_compute_push_direction(99999.0f);
        if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            ClipHeroVelocityAtWall_pal(1);
        }
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.displacement, PAL_ACCEL(PER_SEC_SQ(25)));
            hero_cancel_velocity_into_wall_pal();
        } else {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0216f);
        }
        {
            s32 found, k, m;
            qcopy(v10, g_hero.motion.body_center);
            found = coll_process_hit(g_hero.capsule_radius + 0.2f, (s32)((VecQuad*)v10), 0, (s32) g_hero.moby, 0);
            for (k = 0; k < found; k++) {
                m = ((s32 *)g_impact_l19_moby_table)[k];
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
        FastVecSub((s32)((VecQuad*)v0), (s32)g_hero.target_pose, (s32)g_hero.motion.pos);
        if (FastVecDot((s32)((VecQuad*)v0), (s32)g_hero.motion.momentum) < 0.0f) {
            vec_clear_128((s32)g_hero.motion.momentum);
        }
        vec_clear_128((s32)g_hero.motion.velocity);
        hero_shrink_vector_by_amount(0.0108f);
        ClipHeroVelocityAtWall_pal(0);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.target_pose - 0x1790, PAL_ACCEL(PER_SEC_SQ(25)));
            hero_cancel_velocity_into_wall_pal();
            break;
        }
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0216f);
        break;
    case HERO_STATE_FIDGET:                                      /* switch 1 */
    case HERO_STATE_AT_TARGET_POSE:                                      /* switch 1 */
        vec_clear_128((s32)g_hero.motion.velocity);
        break;
    case HERO_STATE_BURN_DEATH:                                      /* switch 1 */
        part_emit_hero_radial_particles_pal();
        vec_clear_128((s32)g_drive_velocity_view);
        ((f32 *)g_drive_velocity_view)[2] = -PAL_SPEED(PER_SEC(1));
        break;
    case HERO_STATE_RECEIVER_BOT_IDLE:                                      /* switch 1 */
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        if ((g_hero_l19_busy_flag == 0) && (g_hero.state.current != HERO_STATE_STAND_STILL)) {
            ptr_val_36 = g_hero.motion.velocity;
            hero_update_held_grab_pal();
            hero_resolve_stick_direction(1.0f, 0);
            g_hero.target_speed = 0.0f;
            hero_approach_speed(0.0f, PAL_ACCEL(0.0035f));
            vec_clear_128((s32) ptr_val_36);
            ClipHeroVelocityAtWall_pal(0);
            if (g_hero.air_frames != 0) {
                hero_apply_mode_transform((s32) ptr_val_36, (s32) g_hero.motion.resolved_velocity_z, PAL_ACCEL(PER_SEC_SQ(25)));
                hero_cancel_velocity_into_wall_pal();
                break;
            }
            hero_apply_mode_transform((s32) ptr_val_36, (s32) ptr_val_36, 0.0216f);
            break;
        }
        break;
    case HERO_STATE_RECEIVER_BOT_DYING:                                      /* switch 1 */
        if (g_hero.move_lock_timer < 0x8) {
            if (g_hero_l19_busy_flag == 0) {
                if (g_hero.state.current != HERO_STATE_STAND_STILL) {
                    g_hero.move_lock_timer = 0x21;
                    g_hero.state.control_mode = HERO_MODE_IDLE;
                    g_hero.camera_id = HERO_CAMERA_FOLLOW;
                    hero_detach_from_object_pal(0);
                    FadeToBlack(0xd);
                    g_hero.fall_fade_pending = 1;
                }
            }
        }
        break;
    case HERO_STATE_ATTACK_147:                                      /* switch 1 */
        if ((g_hero_l19_busy_flag == 0) && (g_hero.state.current != HERO_STATE_STAND_STILL)) {
            g_hero.target_speed = 0.0f;
            hero_approach_speed(PAL_ACCEL(PER_SEC_SQ(37)), PAL_ACCEL(PER_SEC_SQ(28)));
            hero_compute_push_direction(99999.0f);
            if (g_hero.air_frames != 0) {
                g_hero.motion.velocity[2] = (f32) (g_hero.motion.displacement[2] - PAL_ACCEL(PER_SEC_SQ(25)));
                hero_cancel_velocity_into_wall_pal();
            } else {
                g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - 0.0216f);
            }
            hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
            if (shooter_update_ranged_attack_pal((s32) ptr_val_21) != 0) {
                hero_l19_set_move_state_pal(HERO_STATE_RECEIVER_BOT_IDLE, 1);
            }
        }
        break;
    case HERO_STATE_RECEIVER_BOT_SLIP:                                      /* switch 1 */
        if ((g_hero_l19_busy_flag == 0) && (g_hero.state.current != HERO_STATE_STAND_STILL)) {
            g_hero.motion.move_yaw = g_hero.downhill_yaw;
            g_hero.target_speed = PAL_SPEED(PER_SEC(5.5f));
            hero_approach_velocity_pal(PAL_ACCEL(PER_SEC_SQ(25)));
                    hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, PAL_ACCEL(0.005f));
            break;
        }
        break;
    case HERO_STATE_RECEIVER_BOT_FALL:                                      /* switch 1 */
        if ((g_hero_l19_busy_flag == 0) && (g_hero.state.current != HERO_STATE_STAND_STILL)) {
            hero_update_held_grab_pal();
            hero_resolve_stick_direction(PAL_SPEED(PER_SEC(5.75f)), 0);
            if (g_hero.move_lock_timer == 0) {
                UpdateHeroVelocityForStateWithYawSpring_pal();
            }
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, PAL_ACCEL(0.0033333334f));
            if (g_hero.motion.velocity[2] < -PAL_SPEED(PER_SEC(10))) {
                g_hero.motion.velocity[2] = -PAL_SPEED(PER_SEC(10));
            }
        }
        break;
    case HERO_STATE_RECEIVER_BOT_RUN:                                      /* switch 1 */
        if ((g_hero_l19_busy_flag == 0) && (g_hero.state.current != HERO_STATE_STAND_STILL)) {
            hero_resolve_stick_direction(PAL_SPEED(PER_SEC(5.75f)), 0);
            hero_update_held_grab_pal();
            if (g_hero.locked_on != 0) {
                hero_update_turn_from_anim_pal();
            } else {
                g_hero.lock_yaw = (f32) g_hero.motion.rot[2];
                qcopy(g_hero.lock_dir, g_hero.rot_matrix);
                float_val_125 = PAL_SPEED(DEG_PER_SEC(370));
                float_val_117 = 0.04752f;
                if (g_hero.run_quick_turn != 0) {
                    float_val_125 = PAL_SPEED(PER_SEC(DEG(470)));
                    float_val_117 = PAL_ACCEL(0.037f);
                }
                hero_steer_heading(0, float_val_117, PAL_ACCEL(0.15f), float_val_125);
            }
            hero_approach_speed(PAL_ACCEL(0.005f), PAL_ACCEL(PER_SEC_SQ(20)));
            if (g_hero.motion.flat_speed < PAL_SPEED(PER_SEC_SQ(42))) {
                g_hero.run_turning = 1U;
                if ((math_fabs(g_hero.motion.yaw_error) > DEG(100)) && (g_hero.stick_magnitude > 0.8f)) {
                    g_hero.run_quick_turn = 1U;
                }
            }
            float_val_66 = ReadPadFloatHistory(0);
            if ((FastDiffRots(float_val_66, ReadPadFloatHistory(2)) > DEG(150)) && (math_fabs(g_hero.motion.yaw_error) > DEG(70)) && (g_hero.stick_magnitude > 0.8f)) {
                g_hero.run_quick_turn = 1U;
                g_hero.run_turning = 1U;
            }
            if (math_fabs(g_hero.motion.yaw_error) < DEG(5)) {
                g_hero.run_turning = 0U;
            }
            if (g_hero.run_quick_turn != 0) {
                if (math_fabs(g_hero.motion.yaw_error) < DEG(4)) {
                    g_hero.run_quick_turn = 0U;
                }
                if (g_hero.run_quick_turn != 0) {
                    float_val_158 = PAL_SPEED(PER_SEC(5.75f)) - (math_fabs(g_hero.motion.yaw_error) * 0.025464792f);
                    if (float_val_158 < 0.0f) {
                        float_val_158 = 0.0f;
                    }
                    if (float_val_158 < g_hero.target_speed) {
                        g_hero.target_speed = float_val_158;
                    }
                }
            }
            if (g_hero.locked_on != 0) {
                hero_set_push_direction((s32) g_hero.lock_dir);
            } else {
                hero_set_push_direction((s32) g_hero.motion.move_dir);
            }
            ClipHeroVelocityAtWall_pal(1);
            if (g_hero.air_frames != 0) {
                hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, PAL_ACCEL(PER_SEC_SQ(25)));
                hero_cancel_velocity_into_wall_pal();
                break;
            }
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0216f);
            break;
        }
        break;
    case HERO_STATE_RECEIVER_BOT_HURT:                                      /* switch 1 */
        if ((g_hero_l19_busy_flag == 0) && (g_hero.state.current != HERO_STATE_STAND_STILL)) {
            float_val_38 = vec_length_xy((s32)g_hero.motion.velocity);
            if (g_hero.air_frames != 0) {
                float_val_38 = float_val_38 * 0.98800004f;
            } else {
                float_val_38 = float_val_38 * 0.90400004f;
            }
            clamp_vec_length_xy((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, float_val_38);
            ptr_val_55 = ((void*)g_hero.motion.velocity) - 0xF0;
            (*(s32*)((s8 *)ptr_val_55 + 0xF8)) = 0;
            if ((*(s16*)((s8 *)ptr_val_55 + 0x34E)) != 0) {
                hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.resolved_velocity, 0.0088f);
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
    if (stack_114 != g_hero.state.step) {
        g_hero.step_frames = 0;
    }
    if (stack_118 != ptr_val_21->next_seq) {
        g_hero.anim_seq_frames = 0;
    }
}
