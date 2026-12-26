#include "common.h"
#include "units.h"
#include "vector_math.h"
#include "game/camera.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/particles.h"
#include "game/audio.h"
#include "game/ui.h"
#include "enums/hero_state.h"
#include "enums/level.h"
#include "structs/camera.h"
#include "enums/hero_anim.h"
#include "structs/usage_stat.h"
#include "structs/voice.h"
#include "structs/weapon_row.h"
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

#define M2C_BITWISE(type, expr) ((type)(expr))
extern f32 g_hero_l20_speed_scale_table[];
extern char g_drive_velocity_view[];
extern UsageStat g_progress_statistics[];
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
extern CameraSystem g_camera_l20_state;
extern u8 g_camera_l20_yaw[];
extern u8 g_camera_l20_view_height[];
extern u8 g_special_moby_table[];
extern HeroEase g_hero_joint_eases_l20[];
extern u8 g_hero_speed_blend_value[];
extern u8 g_hero_l20_signed_scalar[];
extern HeroAttack g_hero_l20_action_table[];
extern u8 g_hero_l20_blend_table[];
extern WeaponRow g_weapon_l20_table[];
extern s32 coll_process_hit(f32, s32, s32, s32, s32);
extern void refresh_moby_spatial_bounds(s32);
extern void make_hit_descriptor(s32, s32, s32, f32, s32);
extern int coll_sweep_from_object(s32, s32, s32, f32, f32, f32, s32, s32, s32);
extern void moby_queue_hit(s32, s32, s32, s32, s32, f32);
extern void pad_clamp_stick_to_unit_range(s32, s32, f32);
extern float AdjustHeroAnimationSpeedForTargetFrame(f32, f32, f32, f32);
extern void hero_start_pose_offset(f32, f32, f32);
extern void EmitHeroRandomizedMotionEffects(s32, s32, s32);
extern void EmitHeroTimedEffects(void);
extern void ProbeHeroAirborneWallContact(void);
extern s32 hero_find_ledge_grab(s32, s32, s32);
extern s32 hero_slot_item_id(s32);
extern void hero_update_turn_from_anim(void);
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
extern void hero_try_surface_push_response(f32, f32, f32);
extern void hero_setup_attached_object_transform(void);
extern void hero_update_height_offset(void);
extern s32 hero_try_start_grab(void);
extern void set_hero_animation(s32, s32, f32);
extern void hero_apply_mode_transform(s32, s32, f32);
extern void hero_build_relative_point(s32, s32, f32, f32, f32);
extern void hero_apply_mode_transform_reversed(s32, s32, f32);
extern void moby_trail_add_copy(s32, s32, s32, f32);
extern void UpdateHeroAimTarget(f32, f32, f32);
extern void hero_update_held_grab(void);
extern s32 SelectHeroStateAnimation(s32);
extern void hero_exit_vehicle_mode_us2(s32);
extern void hero_slide_along_wall(s32);
extern s32 hero_l20_set_move_state_us2(s32, s32);
extern s32 g_hero_sound_flag_4;
extern char g_impact_effect_data[] MACRO_ADDR;
extern void moby_raise_state_to_eight();
extern void moby_raise_state_to_eight_copy();

/* Runs the hero state machine for one frame: one big switch on the hero state decides movement and animation (USA v2.00). */
void hero_l20_update_state_machine_us2(void) {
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
    Moby *var_v0_3_u2;
    void* var_s1_5_u2;
    f32 var_f12_16_u2;
    void* var_a1_5_u2;
    s32 var_a0_2_u2;
    void* var_s0_3_u2;
    s32 var_v0_8_u2;
    s32 var_v1_4_u2;
    void* var_a0_13_u2;
    s32 var_a0_2_u3;
    void* var_s0_3_u3;
    s32 lim;
    s32 lim2;
    s32 lim3;
    s32 sel1F;
    f32 k02;
    s32 cntA40;

    f32 spE0;
    f32 spE4;
    f32 spE8;
    f32 spEC;
    f32 spF0;
    f32 spF4;
    f32 spF8;
    s32 spFC;
    f32 sp100;
    s32 sp104;
    f32 sp108;
    f32 sp10C;
    f32 sp110;
    s32 sp114;
    s32 sp118;
    s32 sp11C;
    f32 temp_f0;
    f32 temp_f0_10;
    f32 temp_f0_11;
    f32 temp_f0_12;
    f32 temp_f0_13;
    f32 temp_f0_14;
    f32 temp_f0_15;
    f32 temp_f0_16;
    f32 temp_f0_17;
    f32 temp_f0_18;
    f32 temp_f0_19;
    f32 temp_f0_20;
    f32 temp_f0_21;
    f32 temp_f0_22;
    f32 temp_f0_23;
    f32 temp_f0_24;
    f32 temp_f0_25;
    f32 temp_f0_26;
    f32 temp_f0_27;
    f32 temp_f0_28;
    f32 temp_f0_29;
    f32 temp_f0_2;
    f32 temp_f0_30;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f0_7;
    f32 temp_f0_8;
    f32 temp_f0_9;
    f32 temp_f12;
    f32 temp_f12_2;
    f32 temp_f12_3;
    f32 temp_f12_4;
    f32 temp_f12_5;
    f32 temp_f12_6;
    f32 temp_f12_7;
    f32 temp_f1;
    f32 temp_f1_10;
    f32 temp_f1_11;
    f32 temp_f1_12;
    f32 temp_f1_13;
    f32 temp_f1_14;
    f32 temp_f1_15;
    f32 temp_f1_16;
    f32 temp_f1_17;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f1_8;
    f32 temp_f1_9;
    f32 temp_f20;
    f32 temp_f20_10;
    f32 temp_f20_11;
    f32 temp_f20_12;
    f32 temp_f20_13;
    f32 temp_f20_14;
    f32 temp_f20_15;
    f32 temp_f20_16;
    f32 temp_f20_17;
    f32 temp_f20_18;
    f32 temp_f20_19;
    f32 temp_f20_2;
    f32 temp_f20_3;
    f32 temp_f20_4;
    f32 temp_f20_5;
    f32 temp_f20_6;
    f32 temp_f20_7;
    f32 temp_f20_8;
    f32 temp_f20_9;
    f32 temp_f21;
    f32 temp_f21_2;
    f32 temp_f21_3;
    f32 temp_f22;
    f32 temp_f22_2;
    f32 temp_f22_3;
    f32 temp_f24;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f2_6;
    f32 temp_f2_7;
    f32 temp_f3;
    f32 var_f0;
    f32 var_f0_10;
    f32 var_f0_11;
    f32 var_f0_12;
    f32 var_f0_13;
    f32 var_f0_14;
    f32 var_f0_15;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f0_4;
    f32 var_f0_5;
    f32 var_f0_6;
    f32 var_f0_7;
    f32 var_f0_8;
    f32 var_f0_9;
    f32 var_f12;
    f32 var_f12_10;
    f32 var_f12_11;
    f32 var_f12_13;
    f32 var_f12_14;
    f32 var_f12_15;
    f32 var_f12_16;
    f32 var_f12_17;
    f32 var_f12_18;
    f32 var_f12_19;
    f32 var_f12_20;
    f32 var_f12_21;
    f32 var_f12_22;
    f32 var_f12_4;
    f32 var_f12_5;
    f32 var_f12_6;
    f32 var_f12_7;
    f32 var_f12_8;
    f32 var_f12_9;
    f32 var_f14;
    f32 var_f14_2;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    f32 var_f1_4;
    f32 var_f1_5;
    f32 var_f20;
    f32 var_f20_10;
    f32 var_f20_11;
    f32 var_f20_12;
    f32 var_f20_13;
    f32 var_f20_2;
    f32 var_f20_3;
    f32 var_f20_4;
    f32 var_f20_5;
    f32 var_f20_6;
    f32 var_f20_7;
    f32 var_f20_8;
    f32 var_f20_9;
    f32 var_f21;
    f32 var_f21_2;
    f32 var_f21_3;
    f32 var_f21_4;
    f32 var_f21_5;
    f32 var_f21_6;
    f32 var_f21_7;
    f32 var_f22;
    f32 var_f22_2;
    f32 var_f23;
    f32 var_f2;
    f32 var_f2_2;
    f32 var_f2_3;
    f32 var_f2_4;
    f32 var_f2_5;
    s16 temp_a2_5;
    s32 temp_v0_4;
    s16 temp_v0_8;
    s32 temp_v1_10;
    s32 temp_v1_9;
    s32 temp_a0_21;
    s32 temp_a0_3;
    s32 temp_a0_5;
    s32 temp_a0_7;
    s32 temp_a0_8;
    s32 temp_a0_9;
    s32 temp_a1_3;
    s32 temp_a1_4;
    s32 temp_a1_5;
    s32 temp_a1_7;
    s32 temp_a1_8;
    s32 temp_a2;
    s32 temp_a2_2;
    s32 temp_a2_3;
    s32 temp_a2_4;
    s32 temp_s0_5;
    s32 temp_s0_9;
    s32 temp_s7;
    Moby *temp_v0;
    s32 temp_v0_12;
    s32 temp_v0_13;
    s32 temp_v0_14;
    s32 temp_v0_15;
    s32 temp_v0_16;
    s32 temp_v0_17;
    s32 temp_v0_2;
    s32 temp_v1_12;
    s32 temp_v1_14;
    s32 temp_v1_16;
    s32 temp_v1_18;
    s32 temp_v1_20;
    s32 temp_v1_21;
    s32 temp_v1_22;
    s32 temp_v1_23;
    s32 temp_v1_24;
    s32 temp_v1_26;
    s32 temp_v1_34;
    s32 temp_v1_35;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 temp_v1_7;
    s32 temp_v1_8;
    s32 var_a0;
    s32 var_a0_10;
    s32 var_a0_11;
    s32 var_a0_12;
    s32 var_a0_2;
    s32 var_a0_4;
    s32 var_a0_5;
    s32 var_a0_8;
    s32 var_a0_9;
    s32 var_a1_2;
    s32 var_a2;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_s7;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_4;
    s32 var_v0_5;
    s32 var_v0_6;
    s32 var_v0_7;
    s32 var_v0_8;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;
    s32 var_v1_4;
    s32* var_s1_4;
    s32* var_s1_6;
    u16 temp_v0_3;
    u16 temp_v1_11;
    u16 temp_v1_2;
    u32 temp_a0;
    u32 temp_v1;
    u32 temp_v1_13;
    u32 temp_v1_27;
    u32 temp_v1_28;
    u32 temp_v1_29;
    u32 temp_v1_30;
    u32 temp_v1_31;
    u32 temp_v1_33;
    u32 temp_v1_36;
    u32 temp_v1_3;
    u32 var_a1_3;
    u8 temp_a0_14;
    u8 temp_a0_2;
    u8 temp_v1_25;
    u8 var_a0_6;
    void* temp_a0_10;
    void* temp_a0_11;
    void* temp_a0_12;
    VoicePoolRow *temp_a0_13;
    void* temp_a0_15;
    VoicePoolRow *temp_a0_16;
    VoicePoolRow *temp_a0_17;
    Moby *temp_a0_4;
    VoicePoolRow *temp_a0_6;
    void* temp_a1;
    void* temp_a1_2;
    void* temp_a1_6;
    Moby *temp_fp;
    f32 turn24;
    f32 ang82;
    f32 min2B;
    Hero *heroA30;
    void* temp_s0;
    void* temp_s0_2;
    void* temp_s0_3;
    void* temp_s0_4;
    void* temp_s0_6;
    void* temp_s0_7;
    void* temp_s0_8;
    void* temp_s1;
    void* temp_s1_2;
    void* temp_s1_3;
    void* temp_s1_4;
    void* temp_s1_5;
    void* temp_s1_6;
    void* temp_s1_7;
    void* temp_s1_8;
    void* temp_s2;
    void* temp_s2_2;
    void* temp_s2_3;
    Moby *temp_s2_4;
    void* temp_s2_5;
    Moby *temp_s4;
    void* temp_s4_2;
    void* temp_s5;
    Moby *temp_v0_10;
    Moby *temp_v0_5;
    void* temp_v0_6;
    Moby *temp_v0_7;
    Moby *temp_v0_9;
    Moby *temp_v1_15;
    Moby *temp_v1_17;
    void* temp_v1_32;
    void* temp_v1_37;
    void* temp_v1_38;
    void* temp_v1_39;
    void* var_a0_13;
    void* var_a0_7;
    void* var_a1_5;
    void* var_s0_3;
    void* var_s1_5;
    Moby *var_v0_3;

    sp114 = g_hero.state.step;
    temp_fp = g_hero.moby;
    sp118 = (s32) temp_fp->next_seq;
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
            hero_build_move_impulse(0.5f, PER_SEC(2));
        }
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        hero_resolve_stick_direction(1.0f, 0);
        temp_v1 = g_hero.state.current;
        if ((temp_v1 == HERO_STATE_LOOK) || (temp_v1 == HERO_STATE_LOOK_WITH_WEAPON)) {
            if (g_hero.hide_hero != 0) {
                (*(VecQuad*)v0) = 0;
                v0[0] = 1.0f;
                matrix_mul_vec3((s32) g_hero.motion.move_dir, (s32)((VecQuad*)v0), (s32)&g_camera_l20_yaw[0x218]);
                g_hero.motion.move_yaw = *(f32 *)g_camera_l20_yaw;
                hero_steer_heading(0, 1.0f, 0.0f, PER_SEC(DEG(10000)));
                if ((g_hero.item_hands != 0) && (g_hero.state_timer == 0x78)) {
                    if (g_progress_statistics[18].count < 0xFFFF) {
                        g_progress_statistics[18].count++;
                    }
                    if (g_frame_counter > g_progress_statistics[18].last_time) {
                        g_progress_statistics[18].last_time = g_frame_counter;
                    }
                    g_progress_statistics[18].level_mask = g_progress_statistics[18].level_mask | (1 << g_current_map_index) | 0x80000000;
                }
            }
        }
        if (g_hero.state.current == HERO_STATE_STOP) {
            if (hero_try_start_grab() != 0) {
                break;
            }
        }
        if (g_hero.state.current == HERO_STATE_CROUCH) {
            if ((g_hero.stick_magnitude > 0.2f) || (temp_a0_2 = g_hero.moby->next_seq, (temp_a0_2 == 0xE)) || (temp_a0_2 == 0xF)) {
                if (g_hero.state.current == HERO_STATE_CROUCH) {
                    hero_steer_heading(0, 0.002f, 0.07f, DEG_PER_SEC(400));
                }
                if (math_fabs(g_hero.motion.yaw_rate) > PER_SEC(DEG(20))) {
                    temp_a0_3 = g_hero.motion.yaw_rate < 0.0f;
                    temp_a0_3 += 0xE;
                    if (g_hero.moby->next_seq != temp_a0_3) {
                        set_hero_animation(temp_a0_3, 0, 5.0f);
                    }
                    temp_f0 = math_fabs(g_hero.motion.yaw_rate) * 18.093401f;
                    g_hero.anim_speed = temp_f0;
                    if (temp_f0 < 0.55f) {
                        g_hero.anim_speed = 0.55f;
                    }
                    if (g_hero.anim_speed > 2.5f) {
                        g_hero.anim_speed = 2.5f;
                    }
                } else if (g_hero.motion.yaw_rate == 0.0f) {
                    if (g_hero.moby->next_seq != HERO_ANIM_CROUCH) {
                        set_hero_animation(HERO_ANIM_CROUCH, 0, 7.0f);
                    }
                }
            }
        }
            temp_v1_3 = g_hero.state.current;
            g_hero.target_speed = 0.0f;
            if (temp_v1_3 == HERO_STATE_STOP) {
                var_f12 = g_hero.motion.move_slope + 1.0f;
                if (var_f12 > 1.0f) {
                    var_f12 = 1.0f;
                }
                temp_a0_4 = g_hero.moby;
                var_f20 = var_f12 * PER_SEC_SQ(27);
                g_hero.stop_decel = var_f20;
                if (temp_a0_4->seq == temp_a0_4->next_seq) {
                    var_f1 = g_hero.motion.flat_speed / var_f20;
                    if ((var_f1 > 5.0f) && ((f32) temp_a0_4->next_frame < 5.5f)) {
                        AdjustHeroAnimationSpeedForTargetFrame(13.0f, var_f1, 0.5f, -1.0f);
                        if (g_hero.anim_speed > 1.1f) {
                            g_hero.anim_speed = 1.1f;
                        }
                    } else if ((f32) g_hero.moby->next_frame > 6.5f) {
                        g_hero.anim_speed = 1.0f;
                    }
                }
            } else if (temp_v1_3 == HERO_STATE_CROUCH) {
                var_f20 = PER_SEC_SQ(27);
                if (g_hero.on_ice_ground != 0) {
                    var_f20 = 0.00047222225f;
                }
            } else {
                var_f20 = PER_SEC_SQ(17.7f);
            }
            hero_approach_speed(0.0f, var_f20);
            vec_clear_128((s32)g_hero.motion.velocity);
            hero_shrink_vector_by_amount(var_f20);
            if ((g_hero.on_magnet_ground != 0) && (g_status_flag_b[3] != 0)) {
                var_a0_2 = (s32)g_hero.motion.velocity;
                if (g_hero.ground_distance > 0.2f) {
                    hero_apply_mode_transform(var_a0_2, var_a0_2 + 0x30, PER_SEC_SQ(22));
                } else {
                    hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, PER_SEC(0.9f));
                    if (g_hero.ground_moby != 0) {
                        qcopy(g_hero.motion.pos, g_hero.ground_point);
                        g_hero.ground_distance = 0.0f;
                        g_hero.air_frames = 0;
                    }
                }
            } else {
                hero_slide_along_wall(0);
                if (g_hero.air_frames == 0) {
                    hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, PER_SEC(0.9f));
                } else {
                    hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, PER_SEC_SQ(25));
                    hero_cancel_velocity_into_wall();
                }
            }
        break;
    case HERO_STATE_FREEZE_IN_WATER:                                      /* switch 1 */
        if (((s32)g_hero.freeze_moby) == 0) {
            temp_v0 = CreateMoby(0x52A);
            g_hero.freeze_moby = temp_v0;
            if (((s32)g_hero.freeze_moby) != 0) {
            qcopy(temp_v0->position, g_hero.motion.pos);
            qcopy(temp_v0->rot, g_hero.motion.rot);
            temp_v0->draw_dist = 0x40;
            g_hero.freeze_moby->in_view = 1;
            g_hero.freeze_moby->update_dist = 0;
            g_hero.freeze_moby->alpha = 0U;
            temp_v1_4 = ((s32)g_hero.freeze_moby);
            (*(u16*)((s8 *)temp_v1_4 + 0x34)) = (u16) ((*(u16*)((s8 *)temp_v1_4 + 0x34)) | 0x800);
            refresh_moby_spatial_bounds(((s32)g_hero.freeze_moby));
            PlayMobySound(0, 0, ((s32)g_hero.freeze_moby));
            }
        }
        if (((s32)g_hero.freeze_moby) != 0) {
        g_hero.freeze_moby->alpha += FloatToInt(5.0f);
        temp_v1_6 = ((s32)g_hero.freeze_moby);
        if ((u8) (*(u8*)((s8 *)temp_v1_6 + 0x23)) >= 0x81U) {
            (*(u8*)((s8 *)temp_v1_6 + 0x23)) = 0x80U;
        }
        temp_a0_5 = ((s32)g_hero.freeze_moby);
        temp_a1 = g_hero.moby;
        qcopy((u8 *)temp_a0_5 + 0x10, (u8 *)temp_a1 + 0x10);
        qcopy((u8 *)temp_a0_5 + 0xF0, (u8 *)temp_a1 + 0xF0);
        refresh_moby_spatial_bounds(temp_a0_5);
        }
        g_hero.motion.velocity[2] = 0.0f;
        clamp_vec_length_xy((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, vec_length_xy((s32)g_hero.motion.velocity) * 0.92f);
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
            temp_a2 = g_hero.sound_slots[5];
            if (temp_a2 != -1) {
                temp_a0_6 = VOICE_ROW(temp_a2);
                if (((s32)temp_a0_6->voice.moby) == g_hero.moby) {
                    if (temp_a0_6->voice.state != VOICE_FREE) {
                        snd_stop_voice(temp_a2);
                    }
                }
            }
            g_hero.sound_slots[5] = -1;
        }
        if (g_hero.splash_effect_timer != 0) {
            FastDecTimer((s32) &g_hero.splash_effect_timer);
            temp_a0_7 = (s32) ((u16) g_hero.splash_effect_timer << 0x10) >> 0x12;
            EmitHeroRandomizedMotionEffects((temp_a0_7 >= 9) ? 8 : temp_a0_7, 0, 0);
        }
        if ((g_hero.state.current == HERO_STATE_SWIM) && (g_hero.anim_changing == 0)) {
            temp_f1_2 = g_hero.anim_frame;
            if (temp_f1_2 > 0.0f) {
                if (temp_f1_2 < 10.0f) {
                    EmitHeroRandomizedMotionEffects(4, 1, 0);
                }
            }
        }
        if (g_hero.state.current == HERO_STATE_SWIM_IDLE) {
            if (g_hero.state.prev == HERO_STATE_HYDRO_PACK_DASH) {
                temp_v1_7 = g_hero.state_timer;
                if (temp_v1_7 < 0xF) {
                    EmitHeroRandomizedMotionEffects(((s32) (0x14 - temp_v1_7) / 3) + 1, 1, 0);
                }
            }
        }
        temp_v1_8 = g_hero.state.step;
        if (temp_v1_8 == 1) {
            if (g_hero.state_timer == temp_v1_8) {
                part_emit_hero_splash(3, 0x10, 0);
                if (g_ripple_surface != 0) {
                    RippleDisturb(g_ripple_surface, g_ripple_surface_data, 0, g_hero.motion.pos[0], g_hero.motion.pos[1], 0.4f, -0.3f);
                }
                g_hero.splash_effect_timer = 0x46;
            }
            temp_v0_2 = g_hero.swim_enter_frames + 1;
            g_hero.swim_enter_frames = temp_v0_2;
            if (temp_v0_2 >= 0x29) {
                g_hero.state.step = 0;
            }
        }
        stick_turn = PER_SEC(DEG(40));
        stick_turn += (g_pad_state.analog[11] > g_pad_state.analog[10] ? g_pad_state.analog[11] : g_pad_state.analog[10]) * DEG_PER_SEC(30);
        var_f12_4 = 0.0f;
        k02 = 0.2f;
        if ((((((PadDwords *)&g_pad_state)->held_pressed.l & (PAD_CROSS | PAD_SQUARE)) == 0x80)) || (g_hero.state.step == 1)) {
            var_f12_6 = g_pad_state.analog[11] * 1.5f;
            if (var_f12_6 > 1.0f) {
                var_f12_6 = 1.0f;
            }
            if (var_f12_6 < k02) {
                var_f12_6 = k02;
            }
            if (g_pad_state.model != 0x79) {
                temp_v1_9 = g_hero.swim_square_hold_frames + 1;
                g_hero.swim_cross_hold_frames = 0U;
                var_f12_6 = ((f32) (s16) temp_v1_9 * 0.025f) + 0.5f;
                g_hero.swim_square_hold_frames = (u16) temp_v1_9;
                if (var_f12_6 > 1.0f) {
                    var_f12_6 = 1.0f;
                }
            }
            if ((g_hero.state.step == 1) && (var_f12_6 < 0.35f)) {
                var_f12_6 = 0.35f;
            }
            var_f12_4 = var_f12_6 * DEG(78);
        } else if (g_pad_state.held & PAD_CROSS) {
            var_f12_5 = g_pad_state.analog[10] * 1.5f;
            if (var_f12_5 > 1.0f) {
                var_f12_5 = 1.0f;
            }
            if (var_f12_5 < k02) {
                var_f12_5 = k02;
            }
            if (g_pad_state.model != 0x79) {
                cntA40 = g_hero.swim_cross_hold_frames + 1;
                g_hero.swim_square_hold_frames = 0U;
                g_hero.swim_cross_hold_frames = cntA40;
                var_f12_5 = ((f32) (s16) cntA40 * 0.025f) + 0.5f;
                if (var_f12_5 > 1.0f) {
                    var_f12_5 = 1.0f;
                }
            }
            if ((f32) g_hero.underwater_air < 1500.0f) {
                var_f12_5 = 1.0f;
            }
            var_f12_4 = var_f12_5 * -DEG(78);
        } else {
            g_hero.swim_cross_hold_frames = 0U;
            g_hero.swim_square_hold_frames = 0U;
        }
        if (g_pad_state.held & PAD_CROSS) {
            g_hero.jump_button_frames = (u16) (g_hero.jump_button_frames + 1);
            if (g_pad_state.analog[10] > 0.75f) {
                temp_v1_10 = g_hero.swim_hard_press_frames + 1;
                g_hero.swim_hard_press_frames = temp_v1_10;
                if ((s16) temp_v1_10 >= 0x5B) {
                    temp_v1_11 = g_progress_statistics[11].count;
                    if (temp_v1_11 <= 0xFFFEU) {
                        g_progress_statistics[11].count = (u16) (temp_v1_11 + 1);
                    }
                }
                temp_v1_12 = g_frame_counter;
                if ((u32) g_progress_statistics[11].last_time < (u32) temp_v1_12) {
                    g_progress_statistics[11].last_time = (u32) temp_v1_12;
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
            if ((g_frame_l20_counter - g_hero.swim_last_tap_frame) < 0x46) {
                g_hero.swim_cross_tap_count++;
            }
            g_hero.swim_last_tap_frame = g_frame_l20_counter;
        }
        if ((s16) g_hero.jump_button_frames >= 0x47) {
            g_hero.swim_cross_tap_count = 0;
        }
        if (g_pad_state.held & PAD_SQUARE) {
            g_hero.swim_cross_tap_count = 0;
        }
        if (g_hero.state.current == HERO_STATE_SWIM_IDLE) {
            var_f12_4 = 0.0f;
        }
        temp_f20 = g_hero.motion.rot[1];
        math_approach_with_velocity((s32) &g_hero.motion.rot[1], var_f12_4, (s32) (&g_hero.swim_pitch_vel), 0.015f, 0.2f, stick_turn, 0);
        temp_f22 = fast_subtract_rotations(g_hero.motion.rot[1], temp_f20);
        hero_resolve_stick_direction(1.0f, 0);
        hero_steer_heading(0, 0.007f, 0.08f, DEG(5));
        g_hero.swim_yaw_rate = (f32) g_hero.motion.yaw_rate;
        fast_dec_word_timer((s32) &g_hero.swim_enter_timer);
        if (g_hero.state.step == 1) {
            g_hero.target_speed = PER_SEC(6);
        } else if (g_hero.state.current == HERO_STATE_HYDRO_PACK_DASH) {
            if (g_pad_state.held & (PAD_R2 | PAD_R1)) {
                g_hero.target_speed = PER_SEC(7);
            } else {
                g_hero.target_speed = 0.04666667f;
            }
        } else {
            g_hero.target_speed = PER_SEC(3);
        }
        var_f2 = g_hero.stick_magnitude;
        if ((g_pad_state.held & (PAD_CROSS | PAD_SQUARE)) || (g_hero.state.step == 1)) {
            if (var_f2 < 1.0f) {
                var_f2 = 1.0f;
            }
        }
        if (g_hero.stick_magnitude > 0.15f) {
            var_f0_2 = 0.35f;
            if (g_hero.state.current == HERO_STATE_HYDRO_PACK_DASH) {
                var_f0_2 = 0.4f;
            }
            if (var_f2 < var_f0_2) {
                var_f2 = var_f0_2;
            }
        }
        if ((g_hero.state.current != HERO_STATE_HYDRO_PACK_DASH) || !(g_pad_state.held & (PAD_R2 | PAD_R1))) {
            g_hero.target_speed = (f32) (g_hero.target_speed * var_f2);
        }
        if (fast_dec_word_timer((s32)&g_hero.puff_timer) != 0) {
            heroA30 = &g_hero;
            moby_transform_joint_to_world((s32) g_hero.moby, 4, (s32)((VecQuad*)v0));
            (*(VecQuad*)v20) = 0;
            v20[0] = 0.4f;
            matrix_mul_vec3((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), (s32) g_hero.moby->rot_rows);
            FastVecAdd((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), (s32) ((VecQuad*)v20));
            qcopy(v10, g_hero.motion.displacement);
            vec_scale_to_length((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), PER_SEC(1.5f));
            FastVecAdd((s32) ((VecQuad*)v10), (s32) ((VecQuad*)v10), (s32) ((VecQuad*)v20));
            v10[2] += PER_SEC(2);
            part_spawn_bubble((s32)((VecQuad*)v0), (s32) ((VecQuad*)v10), 25200.0f, -1.0f);
            if ((f32) math_random_int_below(0x64) < 40.0f) {
                var_a0_4 = 4;
                var_a1_2 = 0xB;
            } else {
                var_a0_4 = 0x28;
                var_a1_2 = 0x5A;
            }
            heroA30->puff_timer = math_random_int_range(var_a0_4, var_a1_2);
        }
        if (g_hero.state.current == HERO_STATE_HYDRO_PACK_DASH) {
            if (FastDecTimer((s32) &g_hero.pack_particle_timer) != 0) {
                temp_s4 = g_hero.items[3].moby;
                if (temp_s4 != 0) {
                    if (temp_s4->oclass == 0x261) {
                        for (var_s1 = 0; var_s1 < 4; var_s1++) {
                            moby_transform_joint_to_world((s32) temp_s4, var_s1 % 2, (s32)((VecQuad*)v0));
                            (*(VecQuad*)v20) = 0;
                            v20[0] = -0.15f;
                            matrix_mul_vec3((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), (s32) g_hero.moby->rot_rows);
                            FastVecAdd((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), (s32) ((VecQuad*)v20));
                            v0[0] += math_random_float_range(0.0f, 0.03f);
                            v0[1] += math_random_float_range(0.0f, 0.03f);
                            v0[2] += math_random_float_range(0.0f, 0.03f);
                            qcopy(v10, g_hero.motion.displacement);
                            vec_add_offset((s32) ((VecQuad*)v10), (s32) ((VecQuad*)v10), -PER_SEC(0.75f), g_hero.motion.rot[2], g_hero.motion.rot[1]);
                            g_hero.pack_particle_timer = FloatToInt((PER_SEC(7) - g_hero.ground_speed) * 42.85714f);
                            part_spawn_bubble((s32)((VecQuad*)v0), (s32) ((VecQuad*)v10), math_random_float_range(6300.0f, 9450.0f), -1.0f);
                        }
                    }
                }
            }
            if (g_hero.state.current == HERO_STATE_HYDRO_PACK_DASH) {
                hero_approach_speed(PER_SEC_SQ(13), PER_SEC_SQ(8));
            } else {
                goto block_198;
            }
        } else {
block_198:
            hero_approach_speed(PER_SEC_SQ(7), PER_SEC_SQ(4));
        }
        temp_f21 = FastAddRotations(-g_hero.motion.rot[1], 0.0f);
        temp_v1_13 = g_hero.state.current;
        if (temp_v1_13 == HERO_STATE_HYDRO_PACK_DASH) {
            vec_build_spherical_offset((s32) g_hero.motion.velocity, g_hero.ground_speed, g_hero.motion.rot[2], temp_f21);
        } else if (temp_v1_13 == HERO_STATE_SWIM) {
            var_f12_7 = g_hero.ground_speed * math_blend_table_entries_by_clock((s32)g_hero_l20_blend_table, 0x1E) * 5.0f;
            if ((g_hero.state.prev == HERO_STATE_HYDRO_PACK_DASH) && (g_hero.state_timer < 0xF) && (var_f12_7 < 0.075f)) {
                var_f12_7 = 0.075f;
            }
            vec_build_spherical_offset((s32)g_hero.motion.velocity, var_f12_7, g_hero.motion.rot[2], temp_f21);
        } else if (temp_v1_13 == HERO_STATE_SWIM_IDLE) {
            spE0 = FastVecLength((s32) g_hero.motion.momentum);
            if (g_hero.state.prev == HERO_STATE_HYDRO_PACK_DASH) {
                ApproachValue((s32) &spE0, 0.0f, PER_SEC_SQ(8));
            } else {
                ApproachValue((s32) &spE0, 0.0f, PER_SEC_SQ(4));
            }
            vec_scale_to_length((s32)g_hero.motion.momentum, (s32)g_hero.motion.momentum, spE0);
            qcopy(g_hero.motion.velocity, g_hero.motion.momentum);
        }
        hero_slide_along_wall(0);
        temp_f21_2 = g_hero.swim_yaw_rate * FastCos(temp_f21) * -7.0f;
        math_approach_with_velocity((s32) g_hero.motion.rot, temp_f21_2, (s32) (&g_hero.swim_roll_vel), 0.007f, 0.17f, DEG_PER_SEC(70), 0);
        cam_set_limits_second(0.009f, 0.22f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        temp_f2 = temp_f22 * 47.0f;
        g_hero_joint_eases_l20[HERO_JOINT_NECK].rot_target.f[1] = temp_f2;
        g_hero_joint_eases_l20[HERO_JOINT_NECK].rot_target.f[2] = (f32) (temp_f21_2 * 1.5f);
        g_hero_joint_eases_l20[HERO_JOINT_NECK].rot_target.f[0] = (f32) (temp_f21_2 * 1.4f);
        if (temp_f2 > DEG(50)) {
            g_hero_joint_eases_l20[HERO_JOINT_NECK].rot_target.f[1] = DEG(50);
        } else if (temp_f2 < -DEG(50)) {
            g_hero_joint_eases_l20[HERO_JOINT_NECK].rot_target.f[1] = -DEG(50);
        }
        temp_f1_3 = temp_f22 * 40.0f;
        temp_f0_2 = temp_f21_2 * 1.1f;
        g_hero_joint_eases_l20[HERO_JOINT_FOOT_1].accel = 0.03f;
        g_hero_joint_eases_l20[HERO_JOINT_FOOT_1].max_speed = 0.22f;
        g_hero_joint_eases_l20[HERO_JOINT_FOOT_1].rot_target.f[1] = temp_f1_3;
        g_hero_joint_eases_l20[HERO_JOINT_FOOT_1].rot_target.f[2] = temp_f0_2;
        g_hero_joint_eases_l20[HERO_JOINT_FOOT_2].accel = 0.03f;
        g_hero_joint_eases_l20[HERO_JOINT_FOOT_2].max_speed = 0.22f;
        g_hero_joint_eases_l20[HERO_JOINT_FOOT_2].rot_target.f[1] = temp_f1_3;
        g_hero_joint_eases_l20[HERO_JOINT_FOOT_2].rot_target.f[2] = temp_f0_2;
        break;
    case HERO_STATE_SWIM_HURT:                                      /* switch 1 */
        temp_a0_8 = 0xA - ((s32) g_hero.state_timer / 3);
        temp_s1 = g_hero.motion.velocity;
        EmitHeroRandomizedMotionEffects((temp_a0_8 >= 9) ? 8 : temp_a0_8, 0, 0);
        g_hero.motion.velocity[2] = 0.0f;
        clamp_vec_length_xy((s32) temp_s1, (s32) temp_s1, vec_length_xy((s32) temp_s1) * 0.92f);
        hero_slide_along_wall(0);
        break;
    case HERO_STATE_WATER_SURFACE_HURT:                                      /* switch 1 */
        part_spawn_jittered_after_delay(0xF, 0x1E);
        g_hero.motion.velocity[2] = 0.0f;
        clamp_vec_length_xy((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, vec_length_xy((s32)g_hero.motion.velocity) * 0.92f);
        hero_slide_along_wall(0);
        hero_update_height_offset();
        break;
    case HERO_STATE_DROWN:                                      /* switch 1 */
    case HERO_STATE_DYING_UNDERWATER:                                      /* switch 1 */
        spE4 = FastVecLength((s32)g_hero.motion.momentum);
        ApproachValue((s32) &spE4, 0.0f, PER_SEC_SQ(4));
        vec_scale_to_length((s32)g_hero.motion.momentum, (s32)g_hero.motion.momentum, spE4);
        qcopy(g_hero.motion.velocity, g_hero.motion.momentum);
        if (fast_dec_word_timer((s32) (&g_hero.puff_timer)) == 2) {
            temp_s2 = ((void*)g_hero.motion.momentum) - 0x160;
            moby_transform_joint_to_world((*(s32*)((s8 *)temp_s2 + 0x2290)), 4, (s32)((VecQuad*)v0));
            (*(VecQuad*)v20) = 0;
            v20[0] = 0.4f;
            matrix_mul_vec3((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), (*(s32*)((s8 *)temp_s2 + 0x2290)) + 0xC0);
            FastVecAdd((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), (s32) ((VecQuad*)v20));
            qcopy(v10, g_hero.motion.displacement);
            vec_scale_to_length((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), PER_SEC(1.5f));
            FastVecAdd((s32) ((VecQuad*)v10), (s32) ((VecQuad*)v10), (s32) ((VecQuad*)v20));
            v10[2] += PER_SEC(2);
            part_spawn_bubble((s32)((VecQuad*)v0), (s32) ((VecQuad*)v10), 25200.0f, -1.0f);
            temp_v1_14 = (*(s32*)((s8 *)temp_s2 + 0x1B8));
            if (temp_v1_14 < 0x28) {
                lim67 = 5;
                var_v0_2 = math_random_int_range(2, lim67) + ((s32) (*(s32*)((s8 *)temp_s2 + 0x1B8)) / lim67);
                goto block_224;
            }
            if (temp_v1_14 >= 0x47) {
                var_v0_2 = math_random_int_range(0xA, 0x14);
block_224:
                (*(s32*)((s8 *)temp_s2 + 0xA30)) = var_v0_2;
            }
        }
        if (g_hero.water_spring_vel > 0.0f) {
            g_hero.water_spring_vel = 0.0f;
        }
        ApproachValue((s32) &g_hero.water_spring_vel, -PER_SEC(1.5f), PER_SEC_SQ(1.5f));
        g_hero.motion.velocity[2] = (f32) g_hero.water_spring_vel;
        break;
    case HERO_STATE_WATER_SURFACE_MOVE:                                      /* switch 1 */
    case HERO_STATE_WATER_SURFACE_ENTRY:                                      /* switch 1 */
        if (g_hero.state.current == HERO_STATE_WATER_SURFACE_ENTRY) {
            part_spawn_jittered_after_delay(0xF, 0x1E);
        }
        if (g_hero.motion.flat_speed > PER_SEC(1.5f)) {
            part_emit_hero_water_drop(4, 0xC);
        }
        if ((g_hero.state.current == HERO_STATE_WATER_SURFACE_MOVE) && (g_hero.motion.flat_speed > PER_SEC(1))) {
            part_emit_hero_bow_wave(0, 1);
        }
        if (g_hero.splash_effect_timer != 0) {
            g_hero.splash_effect_timer -= 1;
            temp_a0_9 = g_hero.splash_effect_timer >> 3;
            EmitHeroRandomizedMotionEffects((temp_a0_9 >= 7) ? 6 : temp_a0_9, 0, 0);
        }
        g_hero.anim_speed = 0.6f;
        hero_resolve_stick_direction(PER_SEC(3), 0);
        if ((g_pad_state.no_direction == 0) && (g_hero.target_speed < PER_SEC(1.5f))) {
            g_hero.target_speed = PER_SEC(1.5f);
        }
        hero_steer_heading(0, 0.007f, 0.08f, DEG(5));
        fast_dec_word_timer((s32)&g_hero.surface_still_timer);
        if (g_hero.state.current == HERO_STATE_WATER_SURFACE_MOVE) {
            if ((g_pad_state.no_direction != 0) && (g_hero.surface_still_timer != 0)) {
                g_hero.target_speed = PER_SEC(3);
            }
            if (math_fabs(g_hero.motion.yaw_error) > DEG(45)) {
                g_hero.target_speed = 0.0f;
            }
            hero_approach_speed(PER_SEC_SQ(4), PER_SEC_SQ(5));
            temp_f20_2 = g_hero.ground_speed * math_blend_table_entries_by_clock((s32)g_hero_l20_blend_table, 0x1E) * 5.5f;
            g_hero.motion.velocity[0] = (f32) (FastCos(g_hero.motion.rot[2]) * temp_f20_2);
            temp_f0_3 = FastSin(g_hero.motion.rot[2]) * temp_f20_2;
            g_hero.motion.velocity[2] = 0.0f;
            g_hero.motion.velocity[1] = temp_f0_3;
        } else {
            g_hero.ground_speed = 0.0f;
            vec_clear_128((s32)g_hero.motion.velocity);
        }
        if ((g_hero.state.current == HERO_STATE_WATER_SURFACE_MOVE) && (g_hero.anim_changing == 0)) {
            temp_f1_4 = g_hero.anim_frame;
            if ((temp_f1_4 > 0.0f) && (temp_f1_4 < 10.0f)) {
                EmitHeroRandomizedMotionEffects(4, 1, 0);
            }
        }
        hero_shrink_vector_by_amount(0.0011666666f);
        hero_slide_along_wall(0);
        hero_update_height_offset();
        break;
    case HERO_STATE_BIKE_85:                                      /* switch 1 */
        temp_a1_2 = g_hero.ship_moby;
        qcopy(g_hero.motion.pos, (u8 *)temp_a1_2 + 0x10);
        qcopy(g_hero.motion.rot, (u8 *)temp_a1_2 + 0xF0);
        break;
    case HERO_STATE_BIKE_RACE:                                      /* switch 1 */
        FastVecScale((s32)((VecQuad*)v0), (s32)g_hero.gravity_dir, -1.0f);
        var_f12_8 = 0.0f;
        if (g_hero.stick_magnitude > 0.2f) {
            var_f12_8 = -g_hero.stick_y * 0.75f;
        }
        math_spring_float_to_goal((s32)&g_hero.slip_lean, (s32)&g_hero.slip_lean_vel, var_f12_8, 0.007f, 0.3f, 0.03f);
        FastVecScale((s32) ((VecQuad*)v10), (s32)((u8 *)&g_hero), g_hero.slip_lean);
        FastVecAdd((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), (s32) ((VecQuad*)v10));
        vec_scale_to_length((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), 1.0f);
        hero_apply_reference_tilt_rotation((s32)((VecQuad*)v0), (s32) ((VecQuad*)v30), 0, 0.025f, 0.4f, 0.0f);
        g_hero.ground_speed = PER_SEC(13);
        vec_scale_to_length((s32)g_hero.motion.velocity, (s32)((u8 *)&g_hero), PER_SEC(13));
        cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0f);
        vec_clear_128((s32)((VecQuad*)v0));
        v0[1] = -g_hero.stick_x;
        matrix_mul_vec3((s32)g_hero.motion.move_dir, (s32)((VecQuad*)v0), (s32)&g_camera_l20_yaw[0x218]);
        hero_steer_heading(0, 0.02f, 0.3f, PER_SEC(DEG(120)));
        break;
    case HERO_STATE_WAIT_FOR_ITEM_RELEASE_THEN_IDLE:                                      /* switch 1 */
        anim2F = -1;
        blend2F = 0;
        if (g_hero.on_ice_ground != 0) {
            hero_build_move_impulse(0.7f, 0.0f);
        } else {
            hero_build_move_impulse(0.5f, PER_SEC(2));
        }
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        hero_resolve_stick_direction(1.0f, 0);
        hero_approach_speed(PER_SEC_SQ(17.7f), PER_SEC_SQ(17.7f));
        vec_clear_128((s32)g_hero.motion.velocity);
        hero_shrink_vector_by_amount(PER_SEC_SQ(17.7f));
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32) g_hero.motion.displacement, PER_SEC_SQ(25));
            hero_cancel_velocity_into_wall();
        } else {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, PER_SEC(0.9f));
        }
        if ((anim2F != -1) && (g_hero.moby->seq != HERO_ANIM_ITEM_RELEASE)) {
            set_hero_animation(anim2F, 0, (f32) blend2F);
        } else {
            temp_v1_15 = g_hero.moby;
            if ((temp_v1_15->anim_flags & 2) && (temp_v1_15->seq == 0x36)) {
                set_hero_animation(SelectHeroStateAnimation(0), 0, 5.0f);
            }
        }
        break;
    case HERO_STATE_PULL_SHOOT:                                      /* switch 1 */
    case HERO_STATE_PULL:                                      /* switch 1 */
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        g_hero.target_speed = 0.0f;
        hero_approach_speed(PER_SEC_SQ(17.7f), PER_SEC_SQ(17.7f));
        vec_clear_128((s32)g_hero.motion.velocity);
        hero_shrink_vector_by_amount(PER_SEC_SQ(17.7f));
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity, PER_SEC_SQ(22));
            hero_cancel_velocity_into_wall();
        } else {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, PER_SEC(0.9f));
        }
        var_v0_3 = g_hero.pull_target;
        if (var_v0_3 != 0) {
            g_hero.motion.move_yaw = fast_arc_tan(var_v0_3->position[0] - temp_fp->position[0], var_v0_3->position[1] - temp_fp->position[1]);
            hero_steer_heading(0, 0.02f, 0.15f, PER_SEC(DEG(360)));
        }
        break;
    case HERO_STATE_GRAPPLE_SHOOT:                                      /* switch 1 */
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        g_hero.target_speed = 0.0f;
        hero_approach_speed(PER_SEC_SQ(17.7f), PER_SEC_SQ(17.7f));
        vec_clear_128((s32)g_hero.motion.velocity);
        hero_shrink_vector_by_amount(PER_SEC_SQ(17.7f));
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity, PER_SEC_SQ(22));
            hero_cancel_velocity_into_wall();
        } else {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, PER_SEC(0.9f));
        }
        var_v0_3_u2 = g_hero.grapple_target;
        if (var_v0_3_u2 != 0) {
            g_hero.motion.move_yaw = fast_arc_tan(var_v0_3_u2->position[0] - temp_fp->position[0], var_v0_3_u2->position[1] - temp_fp->position[1]);
            hero_steer_heading(0, 0.02f, 0.15f, PER_SEC(DEG(360)));
        }
        break;
    case HERO_STATE_GRAPPLE_PULL:                                      /* switch 1 */
        qcopy(v0, g_hero.grapple_target->position);
        temp_f0_4 = fast_vec_dist((s32) g_hero.motion.pos, (s32)((VecQuad*)v0));
        g_hero.grapple_distance = temp_f0_4;
        g_hero.target_arrival_frames = 60.0f;
        if (g_hero.grapple_pull_speed > 0.0f) {
            g_hero.target_arrival_frames = (f32) (temp_f0_4 / g_hero.motion.full_speed);
        }
        temp_v1_16 = g_hero.state.step;
        if (temp_v1_16 == 0) {
            ApproachValue((s32) &g_hero.grapple_pull_speed, PER_SEC(27), PER_SEC_SQ(80));
            temp_v0_5 = g_hero.grapple_target;
            var_f20_2 = fast_arc_tan(temp_v0_5->position[0] - temp_fp->position[0], temp_v0_5->position[1] - temp_fp->position[1]);
            if (g_hero.platform_moby != 0) {
                if (FastDiffRots(g_hero.motion.rot[2], var_f20_2) > (PI / 2)) {
                    var_f20_2 = FastAddRotations(var_f20_2, PI);
                }
            }
            g_hero.motion.move_yaw = var_f20_2;
            hero_steer_heading(0, 0.03f, 0.15f, PER_SEC(DEG(420)));
        } else if (temp_v1_16 == 1) {
            ApproachValue((s32) &g_hero.grapple_pull_speed, 0.0f, PER_SEC_SQ(42));
        }
        if ((math_solve_quadratic((s32) &spE8, (s32) &spEC, -PER_SEC_SQ(21), g_hero.grapple_pull_speed, 1.9f - g_hero.grapple_distance) > 0) && (spE8 > 0.0f)) {
            g_hero.target_arrival_frames = spE8;
            g_hero.state.step = 1;
        }
        g_hero.grapple_pull_timer = 3;
        if (g_hero.target_arrival_frames < 20.0f) {
            g_hero.grapple_pull_ending = 1;
        }
        if (g_hero.grapple_pull_ending != 0) {
            StepAngleTowardTarget((s32) &g_hero.motion.rot[1], 0, 0.0f, DEG_PER_SEC(220));
        } else {
            turn24 = FastAddRotations(-fast_arc_tan(vec_distance_xy((s32) g_hero.motion.pos, (s32)((VecQuad*)v0)), v0[2] - g_hero.motion.pos[2]), DEG(90));
            StepAngleTowardTarget((s32) &g_hero.motion.rot[1], 0, turn24, DEG_PER_SEC(370));
        }
        v20[0] = FastCos(FastAddRotations(g_hero.motion.rot[2], -DEG(90))) * -0.57f;
        temp_f0_5 = FastSin(FastAddRotations(g_hero.motion.rot[2], -DEG(90))) * -0.57f;
        v20[2] = 0;
        v20[1] = temp_f0_5;
        FastVecAdd((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), (s32) g_hero.motion.pos);
        FastVecSub((s32) ((VecQuad*)v10), (s32) g_hero.grapple_target->position, (s32) ((VecQuad*)v20));
        vec_scale_to_length((s32) g_hero.motion.velocity, (s32) ((VecQuad*)v10), g_hero.grapple_pull_speed);
        temp_f0_6 = g_hero.target_arrival_frames;
        if (temp_f0_6 < 30.0f) {
            g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - ((30.0f - temp_f0_6) * PER_SEC_SQ(29)));
        }
        break;
    case HERO_STATE_GRAPPLE_HANG:                                      /* switch 1 */
        ApproachValue((s32)&g_hero.tether_radius, g_hero.grapple_target_radius, PER_SEC(10));
        qcopy(g_hero.motion.velocity, g_hero.motion.displacement);
        FastVecScale((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.9f);
        g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - PER_SEC_SQ(15));
        qcopy(v0, g_hero.grapple_target->position);
        g_hero.grapple_distance = fast_vec_dist((s32)g_hero.motion.pos, (s32)((VecQuad*)v0));
        FastVecAdd((s32) ((VecQuad*)v10), (s32)g_hero.motion.pos, (s32)g_hero.motion.velocity);
        FastVecSub((s32) ((VecQuad*)v30), (s32) ((VecQuad*)v10), (s32)((VecQuad*)v0));
        vec_scale_to_length((s32) ((VecQuad*)v30), (s32) ((VecQuad*)v30), g_hero.tether_radius);
        FastVecAdd((s32) ((VecQuad*)v20), (s32)((VecQuad*)v0), (s32) ((VecQuad*)v30));
        FastVecSub((s32)g_hero.motion.velocity, (s32) ((VecQuad*)v20), (s32)g_hero.motion.pos);
        break;
    case HERO_STATE_GRAPPLE_SWING:                                      /* switch 1 */
        if ((g_hero.anim_flags & 2) && (temp_fp->next_seq == 0x34)) {
            set_hero_animation(HERO_ANIM_SWING_ON, 0xA, 12.0f);
            g_hero.anim_speed = 0.3f;
        }
        temp_v1_17 = g_hero.swing_target_moby;
        temp_f24 = g_hero.motion.velocity[2];
        if (temp_v1_17 != 0) {
            temp_v0_6 = temp_v1_17->pvars;
            if ((temp_v0_6 != 0) && ((*(s32*)((s8 *)temp_v0_6 + 0x34)) != 0)) {
                var_f20_3 = temp_v1_17->rot[2];
                if (FastDiffRots(var_f20_3, g_hero.motion.rot[2]) > 90.0f) {
                    var_f20_3 = FastAddRotations(var_f20_3, PI);
                }
                math_approach_with_velocity((s32) &g_hero.swing_yaw, var_f20_3, (s32) &g_hero.swing_yaw_vel, 0.02f, 0.3f, 0.0f, 0);
            }
        }
        g_hero.motion.move_yaw = (f32) g_hero.swing_yaw;
        hero_steer_heading(0, 0.02f, 0.3f, DEG_PER_SEC(270));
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
        temp_f0_7 = fast_arc_tan(v0[2], v0[0]);
        v10[1] = temp_f0_7;
        math_approach_with_velocity((s32) &g_hero.motion.rot[1], temp_f0_7, (s32) &g_hero.motion.rot_spring_vel[1], 0.04f, 0.2f, DEG_PER_SEC(550), 0);
        math_approach_with_velocity((s32) g_hero.motion.rot, v10[0], (s32) g_hero.motion.rot_spring_vel, 0.04f, 0.2f, DEG_PER_SEC(550), 0);
        var_s7 = g_hero.motion.pos[2] < g_hero.swing_target_moby->position[2];
        if (g_hero.swing_hooked != 0) {
            if ((var_s7 != 0) && (g_hero.state_timer >= 0x29) && (g_hero.stick_magnitude > 0.25f)) {
                hero_resolve_stick_direction(1.0f, 0);
                var_f20_4 = g_hero.stick_magnitude * 0.0035f;
                if (var_f20_4 > PER_SEC(5)) {
                    var_f20_4 = PER_SEC(5);
                }
                vB0[0] = FastCos(g_hero.motion.move_yaw) * var_f20_4;
                temp_f0_8 = FastSin(g_hero.motion.move_yaw) * var_f20_4;
                temp_a0_10 = g_hero.motion.velocity;
                vB0[2] = 0;
                vB0[1] = temp_f0_8;
                FastVecAdd((s32) temp_a0_10, (s32) temp_a0_10, (s32) ((VecQuad*)vB0));
            }
            if (g_hero.swing_hooked != 0) {
                temp_s2_2 = &g_hero.motion;
                if ((vec_distance_xy((s32) temp_s2_2, (s32) g_hero.swing_target_moby->position) < (g_hero.swing_rest_length * 1.57f)) || (g_hero.ground_distance > 1.5f)) {
                    temp_s1_2 = g_hero.motion.velocity;
                    hero_apply_mode_transform((s32) temp_s1_2, (s32) g_hero.motion.displacement, PER_SEC_SQ(40));
                    if ((g_hero.swing_entry_push != 0) && (cam_get_view_space_height((s32) temp_s1_2) > 0.0f)) {
                        FastVecSub((s32) ((VecQuad*)vB0), (s32) temp_s2_2, (s32) g_hero.swing_target_moby->position);
                        hero_apply_mode_transform((s32) temp_s1_2, (s32) temp_s1_2, PER_SEC_SQ(57));
                    }
                }
                temp_f20_3 = FastVecLength((s32)g_hero.motion.velocity) * 0.00025f;
                FastVecScale((s32) ((VecQuad*)vB0), (s32)g_hero.motion.velocity, -1.0f);
                vec_scale_to_length((s32) ((VecQuad*)vB0), (s32) ((VecQuad*)vB0), temp_f20_3);
                FastVecAdd((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, (s32) ((VecQuad*)vB0));
            }
        }
        temp_v0_7 = g_hero.swing_target_moby;
        if (temp_v0_7 != 0) {
            temp_s0 = temp_v0_7->pvars;
            temp_s1_3 = g_hero.motion.velocity;
            if (temp_s0 != 0) {
                temp_f0_9 = FastVecLength((s32) temp_s1_3);
                temp_f12 = (*(f32*)((s8 *)temp_s0 + 0xC));
                spF0 = temp_f0_9;
                if (temp_f12 < temp_f0_9) {
                    ApproachValue((s32) &spF0, temp_f12, PER_SEC_SQ(15));
                    vec_scale_to_length((s32) temp_s1_3, (s32) temp_s1_3, spF0);
                }
            }
        }
        temp_f0_10 = FastAddRotations(g_hero.motion.rot[2], -DEG(90));
        temp_s5 = &g_hero.motion;
        temp_s4_2 = g_hero.motion.velocity;
        vD0[0] = FastCos(temp_f0_10) * 0.15f;
        temp_f0_11 = FastSin(temp_f0_10) * 0.15f;
        vD0[2] = 0;
        vD0[1] = temp_f0_11;
        FastVecAdd((s32) vD0, (s32) vD0, (s32) temp_s5);
        FastVecAdd((s32) ((VecQuad*)vB0), (s32) vD0, (s32) temp_s4_2);
        FastVecSub((s32) ((VecQuad*)vC0), (s32) ((VecQuad*)vB0), (s32) g_hero.swing_target_moby->position);
        vec_scale_to_length((s32) ((VecQuad*)vC0), (s32) ((VecQuad*)vC0), g_hero.swing_length);
        FastVecAdd((s32) ((VecQuad*)vB0), (s32) g_hero.swing_target_moby->position, (s32) ((VecQuad*)vC0));
        FastVecSub((s32) temp_s4_2, (s32) ((VecQuad*)vB0), (s32) vD0);
        temp_f20_4 = g_hero.swing_length;
        math_spring_float_to_goal((s32) &g_hero.swing_length, (s32) &g_hero.swing_length_vel, g_hero.swing_rest_length, g_hero.swing_rope_spring_k, g_hero.swing_rope_damping, g_hero.swing_rope_max_speed);
        temp_f20_5 = g_hero.swing_length - temp_f20_4;
        if (g_hero.swing_length < FastVecLength((s32) ((VecQuad*)vC0))) {
            vec_scale_to_length((s32) ((VecQuad*)vC0), (s32) ((VecQuad*)vC0), temp_f20_5);
            FastVecAdd((s32) temp_s5, (s32) temp_s5, (s32) ((VecQuad*)vC0));
        }
        if ((g_hero.swing_entry_push != 0) && (var_s7 != 0)) {
            min2B = PER_SEC(14);
            temp_f0_12 = vec_length_xy((s32) temp_s4_2);
            spF4 = temp_f0_12;
            if (temp_f0_12 < min2B) {
                math_spring_float_to_goal((s32) &spF4, (s32) &g_hero.swing_push_speed, min2B, 0.047f, 0.3f, 0.0f);
                vB0[0] = FastCos(g_hero.swing_yaw) * g_hero.swing_push_speed;
                temp_f0_13 = FastSin(g_hero.swing_yaw);
                vB0[2] = 0.0f;
                vB0[1] = temp_f0_13 * g_hero.swing_push_speed;
                FastVecAdd((s32) temp_s4_2, (s32) temp_s4_2, (s32) ((VecQuad*)vB0));
            }
        }
        if ((g_hero.swing_hooked != 0) && (g_hero.air_frames != 0) && (((temp_f24 < 0.0f) && (g_hero.motion.velocity[2] > 0.0f)) || (g_hero.swing_anim_dir != 0))) {
            g_hero.swing_entry_push = 0;
            temp_f20_6 = square_root(g_hero.swing_rest_length / g_hero.swing_gravity) * PI;
            temp_v0_8 = g_hero.swing_anim_dir;
            if (temp_v0_8 != 0) {
                var_v0_4 = temp_v0_8 == 1;
            } else {
                (*(VecQuad*)vB0) = *(VecQuad *)g_hero.motion.displacement;
                var_v0_4 = hero_get_speed_along_forward((s32) ((VecQuad*)vB0)) > 0.0f;
            }
            if (var_v0_4 != 0) {
                if (temp_fp->next_seq != 0x35) {
                    set_hero_animation(HERO_ANIM_SWING_ON, 6, 17.0f);
                    g_hero.swing_anim_dir = 1;
                } else {
                    temp_v0_9 = g_hero.moby;
                    if (temp_v0_9->seq == temp_v0_9->next_seq) {
                        AdjustHeroAnimationSpeedForTargetFrame(42.0f, temp_f20_6, 0.5f, -1.0f);
                        g_hero.swing_anim_dir = 0;
                    }
                }
            } else if (temp_fp->next_seq != 0x35) {
                set_hero_animation(HERO_ANIM_SWING_ON, 0x15, 9.0f);
                g_hero.swing_anim_dir = 2;
            } else {
                temp_v0_10 = g_hero.moby;
                if (temp_v0_10->seq == temp_v0_10->next_seq) {
                    AdjustHeroAnimationSpeedForTargetFrame(12.0f, temp_f20_6, 0.5f, -1.0f);
                    g_hero.swing_anim_dir = 0;
                }
            }
        }
        break;
    case HERO_STATE_WRENCH_SLAM:                                      /* switch 1 */
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_l20_action_table[g_hero.attack_record].end_frame)) {
            g_hero.items[0].timer = 2;
        }
        g_hero.target_speed = 0.0f;
        if (g_hero.on_ice_ground != 0) {
            temp_a1_3 = (s32)g_hero.melee_target;
            if (temp_a1_3 != 0) {
                temp_f1_5 = vec_distance_xy((s32) g_hero.motion.pos, temp_a1_3 + 0x10);
                var_v1_2 = 0;
                if ((g_hero.on_quicksand != 0) || (g_hero.on_deadly_ground != 0) || (g_hero.on_burning_ground != 0)) {
                    var_v1_2 = 1;
                }
                if (((temp_f1_5 > 2.0f) && (temp_f1_5 < 5.0f)) || (var_v1_2 != 0)) {
                    g_hero.target_speed = 0.075f;
                }
                hero_approach_speed(PER_SEC_SQ(4), PER_SEC_SQ(4));
                g_hero.motion.velocity[0] = (f32) (FastCos(g_hero.motion.rot[2]) * g_hero.ground_speed);
                g_hero.motion.velocity[1] = (f32) (FastSin(g_hero.motion.rot[2]) * g_hero.ground_speed);
            } else {
                hero_approach_speed(PER_SEC_SQ(2), PER_SEC_SQ(2));
                temp_a0_11 = g_hero.motion.velocity;
                cam_set_view_space_vector_length((s32) temp_a0_11, (s32) temp_a0_11, g_hero.ground_speed);
            }
        } else {
            var_s1_2 = 0;
            if ((*(s64 *)&g_hero.ground_type & (0xFFFFULL << 40)) || (g_hero.on_deadly_ground != 0) || (g_hero.ground_distance > 4.0f)) {
                var_s1_2 = 1;
            }
            temp_a1_4 = (s32)g_hero.melee_target;
            if (temp_a1_4 != 0) {
                FastVecSub((s32)((VecQuad*)v0), temp_a1_4 + 0x10, (s32) g_hero.motion.pos);
                temp_f0_14 = cam_get_view_space_vector_length((s32)((VecQuad*)v0));
                if (((temp_f0_14 > 2.0f) && (temp_f0_14 < 5.0f)) || (var_s1_2 != 0)) {
                    g_hero.target_speed = 0.075f;
                }
                hero_approach_speed(PER_SEC_SQ(25), PER_SEC_SQ(25));
                vec_scale_to_length((s32) ((VecQuad*)v10), (s32)((u8 *)&g_hero), g_hero.ground_speed);
                cam_set_view_space_vector_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0f);
                FastVecAdd((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, (s32) ((VecQuad*)v10));
            } else {
                if ((var_s1_2 != 0) && (g_hero.state_timer < 0x46)) {
                    g_hero.target_speed = 0.075f;
                }
                hero_approach_speed(PER_SEC_SQ(15), PER_SEC_SQ(15));
                cam_set_view_space_vector_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, g_hero.ground_speed);
            }
        }
        if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
            g_hero.motion.move_yaw = g_hero.attack_target_yaw;
            qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
            hero_steer_heading(0, 0.05f, 0.2f, DEG_PER_SEC(970));
        } else if (g_hero.anim_frame < 25.0f) {
            hero_l00_select_aim_target(8.0f, DEG(60), DEG(60));
        }
        temp_f1_6 = g_hero.ground_distance;
        var_f21 = PER_SEC_SQ(462);
        if (temp_f1_6 > 2.25f) {
            var_f21 = PER_SEC_SQ(231);
        } else if (temp_f1_6 > 1.8f) {
            var_f21 = 0.08983333f;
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
            g_hero.item_hold_up_timer = 0x32;
            if (g_hero_override_flag != 0) {
                g_camera_l20_state.shake[2].amplitude = 0.1f;
                g_camera_l20_state.shake[2].frames = 0x1E;
                g_hero.charge_hit_timer = 0x23;
                g_camera_l20_state.shake[0].frames_max = 0;
            }
        }
        temp_v1_18 = g_hero.state_timer;
        lim3 = 0xE;
        if (temp_v1_18 < 9) {
            temp_s0_2 = g_hero.motion.velocity;
            spF8 = cam_get_view_space_height((s32) temp_s0_2);
            ApproachValue((s32) &spF8, var_f21, PER_SEC(2.5f));
            cam_set_view_space_height((s32) temp_s0_2, (s32) temp_s0_2, spF8);
        } else if (temp_v1_18 > lim3) {
            temp_s1_4 = g_hero.motion.velocity;
            hero_apply_mode_transform((s32) temp_s1_4, (s32) temp_s1_4, PER_SEC_SQ(130));
            if (cam_get_view_space_height((s32) temp_s1_4) < 0.0f) {
                g_hero.slam_descending = 1.0f;
            }
            var_f20_5 = -PER_SEC(37);
            if (g_hero_l20_lock_flag_a != 0) {
                var_f20_5 = -PER_SEC(70);
            }
            if (cam_get_view_space_height((s32) temp_s1_4) < var_f20_5) {
                cam_set_view_space_height((s32) temp_s1_4, (s32) temp_s1_4, var_f20_5);
            }
        }
        break;
    case HERO_STATE_WRENCH_THROW:                                      /* switch 1 */
    case HERO_STATE_AIMED_ATTACK:                                      /* switch 1 */
        g_hero.target_speed = 0.0f;
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_l20_action_table[g_hero.attack_record].end_frame)) {
            g_hero.items[0].timer = 2;
        }
        var_a0_8 = (g_hero.state.prev == HERO_STATE_LOOK) && (g_hero.state.prev_timer >= 0x15);
        if (var_a0_8 == 0) {
            if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
                var_s1_3 = 0;
                if (g_hero.gravity_mode != HERO_GRAVITY_WORLD_DOWN) {
                    temp_s0_3 = g_hero.melee_target_dir;
                    var_f20_6 = hero_get_direction_angle_delta((s32) temp_s0_3, 0);
                    var_f0_3 = hero_get_direction_angle_delta((s32) temp_s0_3, 1);
                } else {
                    var_f20_6 = fast_subtract_rotations(g_hero.attack_target_yaw, g_hero.motion.rot[2]);
                    var_f0_3 = math_shortest_angle_delta(1, g_hero.attack_target_yaw, g_hero.motion.rot[2]);
                }
                if (var_f0_3 < DEG(250)) {
                    var_s1_3 = 1;
                }
                if (var_f20_6 > 0.0f) {
                    g_hero.anim_speed = (f32) (1.0f / (var_f0_3 + 1.0f));
                }
                g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
                qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
                if (var_s1_3 != 0) {
                    hero_steer_heading(1, 0.057f, 0.2f, DEG_PER_SEC(970));
                } else {
                    hero_steer_heading(0, 0.057f, 0.2f, DEG_PER_SEC(970));
                }
            } else {
                    var_a0_9 = 1;
                    if ((g_hero.state.current == HERO_STATE_AIMED_ATTACK) && (g_hero.state_timer >= 0xC)) {
                        var_a0_9 = 0;
                    } else if ((g_hero.anim_changing == 0) && (g_hero.anim_frame > 6.0f)) {
                        var_a0_9 = 0;
                    }
                    if (var_a0_9 != 0) {
                        if (g_hero.state.current == HERO_STATE_WRENCH_THROW) {
                            hero_l00_select_aim_target(14.0f, DEG(30), DEG(45));
                        } else {
                            UpdateHeroAimTarget(64.0f, DEG(10), DEG(20));
                        }
                    }
                }
        }
        if ((g_hero.anim_changing == 0) && (g_hero.moby->next_seq == HERO_ANIM_WRENCH_THROW) && (math_is_below_plane_within_depth(33.0f) != 0)) {
            if ((g_hero.on_ice_ground != 0) && (g_hero.motion.full_speed < PER_SEC(2))) {
                {
                    g_hero.motion.velocity[0] = (f32) (g_hero.motion.velocity[0] + (FastCos(g_hero.motion.rot[2]) * PER_SEC_SQ(78)));
                    g_hero.motion.velocity[1] = (f32) (g_hero.motion.velocity[1] + (FastSin(g_hero.motion.rot[2]) * PER_SEC_SQ(78)));
                    qcopy(g_hero.motion.resolved_velocity_xy, g_hero.motion.velocity);
                }
            }
            if (g_hero.state.current == HERO_STATE_WRENCH_THROW) {
                hero_setup_attached_object_transform();
            }
        }
        if (g_hero.on_ice_ground != 0) {
            if (math_is_below_plane_within_depth(84.0f) != 0) {
                var_f21_2 = PER_SEC(2.5f);
                temp_f20_7 = FastAddRotations(g_hero.motion.rot[2], PI);
                if (g_pad_state.held & PAD_R1) {
                    var_f21_2 = PER_SEC(3);
                }
                g_hero.motion.velocity[0] = (f32) (g_hero.motion.velocity[0] + (FastCos(temp_f20_7) * var_f21_2));
                g_hero.motion.velocity[1] = (f32) (g_hero.motion.velocity[1] + (FastSin(temp_f20_7) * var_f21_2));
                qcopy(g_hero.motion.resolved_velocity_xy, g_hero.motion.velocity);
            }
            hero_steer_reference_point();
        } else {
            hero_approach_speed(PER_SEC_SQ(37), PER_SEC_SQ(28));
            hero_compute_push_direction(99999.0f);
            if (g_hero.air_frames != 0) {
                hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, PER_SEC_SQ(25));
            } else {
                hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, PER_SEC(0.9f));
                break;
            }
        }
        break;
    case HERO_STATE_WRENCH_COMBO:                                      /* switch 1 */
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_l20_action_table[g_hero.attack_record].hit_end_frame)) {
            g_hero.items[0].timer = 2;
        }
        if (g_hero.on_ice_ground != 0) {
            hero_steer_reference_point();
            break;
        }
        temp_a1_5 = (s32)g_hero.melee_target;
        g_hero.target_speed = 0.0f;
        temp_s2_3 = (g_hero.attack_record * 0x2C) + (s32)g_hero_l20_action_table;
        if ((temp_a1_5 != 0) && (g_hero.state_timer < 4)) {
            temp_s1_5 = &g_hero.motion;
            var_f12_13 = vec_distance_xy(temp_a1_5 + 0x10, (s32) temp_s1_5);
            if (g_hero_l20_lock_flag_a != 0) {
                var_f12_13 = fast_vec_dist((s32)g_hero.melee_target + 0x10, (s32) temp_s1_5);
            }
            var_f12_13 = var_f12_13 - 0.5f;
            if (var_f12_13 < 0.0f) {
                var_f12_13 = 0.0f;
            }
            temp_v1_20 = (*(s32*)((s8 *)temp_s2_3 + 4));
            if (temp_v1_20 == 0) {
                var_f0_4 = 0.75f;
                var_f21_3 = 0.8f;
                var_f22 = 4.0f;
            } else if (temp_v1_20 == 1) {
                var_f0_4 = 0.6f;
                var_f21_3 = 1.7f;
                var_f22 = 4.0f;
            } else {
                var_f0_4 = 1.3f;
                var_f21_3 = 1.7f;
                var_f22 = 1.9f;
            }
            temp_f20_8 = var_f12_13 - var_f0_4;
            if (math_fabs(temp_f20_8) < (var_f21_3 + 3.0f)) {
                var_f12_15 = temp_f20_8 * PER_SEC_SQ(4000);
                if (var_f22 < var_f12_15) {
                    var_f12_15 = var_f22;
                }
                if (var_f12_15 > 1.0f) {
                    g_hero.speed_scale = var_f12_15;
                }
            }
        }
        temp_v1_21 = (*(s32*)((s8 *)temp_s2_3 + 4));
        switch (temp_v1_21) {
        case 0:
            if (g_hero.anim_frame < 18.0f) {
                g_hero.target_speed = g_hero.speed_scale * PER_SEC(4.4f);
            }
            break;
        case 1:
            temp_f1_7 = g_hero.anim_frame;
            if ((g_hero.anim_changing != 0) || (temp_f1_7 < 9.0f)) {
                if (temp_f1_7 > 8.0f) {
                    g_hero.target_speed = g_hero.speed_scale * PER_SEC(3);
                } else if (temp_f1_7 > 7.0f) {
                    g_hero.target_speed = g_hero.speed_scale * 0.075f;
                } else {
                    g_hero.target_speed = g_hero.speed_scale * 0.095f;
                }
            }
            break;
        case 2:
            if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < 12.0f)) {
                g_hero.target_speed = g_hero.speed_scale * PER_SEC(3.7f);
            }
            break;
        }
        ApproachValue((s32)&g_hero.anim_speed, 1.0f, 0.2f);
        if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
        if (g_hero.gravity_mode != HERO_GRAVITY_WORLD_DOWN) {
            var_f0_5 = hero_get_direction_angle_delta((s32)g_hero.melee_target_dir, 0);
        } else {
            var_f0_5 = fast_subtract_rotations(g_hero.attack_target_yaw, g_hero.motion.rot[2]);
        }
        temp_f1_8 = math_fabs(var_f0_5);
        if (((*(s32*)((s8 *)temp_s2_3 + 4)) == 1) && (var_f0_5 > 0.0f)) {
            g_hero.anim_speed = (f32) (1.0f / (temp_f1_8 + 1.0f));
        }
        g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
        qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
        hero_steer_heading(0, 0.05f, 0.2f, DEG_PER_SEC(970));
    } else {
        var_v1_3 = 1;
        if (((*(s32*)((s8 *)temp_s2_3 + 4)) == 1) && (g_hero.anim_changing == 0) && (g_hero.anim_frame > 7.0f)) {
            var_v1_3 = 0;
        }
        if (var_v1_3 != 0) {
            hero_l00_select_aim_target(5.0f, DEG(45), DEG(45));
        }
    }
        hero_approach_speed(PER_SEC_SQ(37), PER_SEC_SQ(28));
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
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, PER_SEC_SQ(25));
        } else {
            temp_a0_12 = g_hero.motion.velocity;
            hero_apply_mode_transform((s32) temp_a0_12, (s32) temp_a0_12, PER_SEC(0.9f));
        }
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
            break;
    case HERO_STATE_WALL_BONK:                                      /* switch 1 */
        ApproachValue((s32)&g_hero.ground_speed, 0.0f, 0.006666667f);
        if (g_hero_l20_lock_flag_a != 0) {
            vec_scale_to_length((s32)g_hero.motion.velocity, (s32)g_hero.pushback_dir, g_hero.ground_speed);
            if (g_hero.ground_distance > 0.0f) {
                hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.resolved_velocity_z, PER_SEC_SQ(25));
            } else {
                cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0f);
            }
            FastVecScale((s32)g_hero.motion.move_dir, (s32)g_hero.pushback_dir, -1.0f);
        } else {
            g_hero.motion.velocity[0] = (f32) (FastCos(g_hero.pushback_yaw) * g_hero.ground_speed);
            g_hero.motion.velocity[1] = (f32) (FastSin(g_hero.pushback_yaw) * g_hero.ground_speed);
            if (g_hero.ground_distance > 0.0f) {
                g_hero.motion.velocity[2] = (f32) (g_hero.motion.resolved_velocity[2] - PER_SEC_SQ(25));
            } else {
                g_hero.motion.velocity[2] = 0.0f;
            }
            g_hero.motion.move_yaw = FastAddRotations(g_hero.pushback_yaw, PI);
        }
        hero_steer_heading(0, 0.05f, 0.2f, DEG_PER_SEC(970));
        break;
    case HERO_STATE_WALLOPER_ATTACK:                                      /* switch 1 */
        if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
            g_hero.motion.move_yaw = g_hero.attack_target_yaw;
            hero_steer_heading(0, 0.05f, 0.2f, DEG_PER_SEC(970));
        } else if (g_hero.state_timer < 4) {
            hero_l00_select_aim_target(11.0f, DEG(50), -1.0f);
        }
        lim = 0xA;
        lim2 = 0x12;
        temp_v1_22 = g_hero.state_timer;
        g_hero.target_speed = 0.0f;
        if (temp_v1_22 > lim) {
            if (temp_v1_22 < 0x12) {
                g_hero.target_speed = 0.3f;
            }
        }
        if ((g_hero.state_timer == 8) && (g_hero.motion.platform_speed < PER_SEC(20))) {
            temp_s0_4 = &g_hero.trail;
            moby_trail_start((s32) g_hero.moby, (s32) temp_s0_4);
            moby_trail_add_copy((s32) temp_s0_4, 0x30, 2, 0.0f);
            moby_trail_add_copy((s32) temp_s0_4, 0x17, 4, 0.0f);
            moby_trail_add_copy((s32) temp_s0_4, 0xC, 6, 0.0f);
        }
        sel1F = (g_hero.state_timer > lim2) ? 5 : 0;
        moby_trail_update((s32) (&g_hero.trail), sel1F);
        if (g_hero.on_ice_ground != 0) {
            temp_v1_23 = g_hero.state_timer;
            if ((temp_v1_23 > lim) && (temp_v1_23 < 0x11) && (g_hero.motion.forward_speed < PER_SEC(8.5f))) {
                g_hero.motion.velocity[0] = (f32) (g_hero.motion.velocity[0] + (FastCos(g_hero.motion.rot[2]) * PER_SEC(1.2f)));
                g_hero.motion.velocity[1] = (f32) (g_hero.motion.velocity[1] + (FastSin(g_hero.motion.rot[2]) * PER_SEC(1.2f)));
                qcopy(g_hero.motion.resolved_velocity_xy, g_hero.motion.velocity);
            }
            hero_steer_reference_point();
        } else {
            if (g_hero.state_timer > lim) {
                hero_approach_speed(PER_SEC_SQ(190), 0.025f);
            }
            if (g_hero.heading_locked != 0) {
                hero_compute_push_direction(g_hero.attack_target_yaw);
            } else {
                hero_compute_push_direction(99999.0f);
            }
        }
        if (g_hero.state.current == HERO_STATE_WALLOPER_ATTACK) {
            temp_v1_24 = g_hero.state_timer;
            if ((temp_v1_24 > lim) && (temp_v1_24 < 0x16)) {
                temp_s2_4 = g_hero.items[0].moby;
                if (temp_s2_4 != 0) {
                    temp_s1_6 = &g_hero.motion;
                    v30[0] = 2.0f * FastCos(g_hero.motion.rot[2]);
                    v30[1] = 2.0f * FastSin(g_hero.motion.rot[2]);
                    v30[2] = 1.3f;
                    make_hit_descriptor((s32)((VecQuad*)v0), (s32) g_hero.moby, 0x30000, 3.0f, (s32) ((VecQuad*)v30));
                    (*(u8*)((u8*)v10+9)) = 3;
                    v0[3] = HIT_PUSH_MARK;
                    (*(u8*)((u8*)v10+8)) = 0;
                    temp_f22_2 = g_hero.motion.rot[2];
                    (*(u16*)((u8*)v10+0xA)) = ((u16)temp_s2_4->oclass);
                    v40[0] = FastCos(temp_f22_2) * 0.8f;
                    temp_f0_15 = FastSin(temp_f22_2) * 0.8f;
                    v40[2] = 0.55f;
                    v40[1] = temp_f0_15;
                    FastVecAdd((s32) v40, (s32) v40, (s32) temp_s1_6);
                    part_emit_effects_at_nearby_mobys((s32) temp_s2_4, coll_process_hit(0.8f, (s32) v40, 0, (s32) temp_s2_4, (s32)((VecQuad*)v0)));
                    temp_f22_2 = FastAddRotations(g_hero.motion.rot[2], -DEG(50));
                    v40[0] = FastCos(temp_f22_2) * 0.8f;
                    temp_f0_17 = FastSin(temp_f22_2) * 0.8f;
                    v40[2] = 0.55f;
                    v40[1] = temp_f0_17;
                    FastVecAdd((s32) v40, (s32) v40, (s32) temp_s1_6);
                    part_emit_effects_at_nearby_mobys((s32) temp_s2_4, coll_process_hit(0.8f, (s32) v40, 0, (s32) g_hero.moby, (s32)((VecQuad*)v0)));
                    temp_f22_2 = FastAddRotations(g_hero.motion.rot[2], DEG(50));
                    v40[0] = FastCos(temp_f22_2) * 0.8f;
                    temp_f0_19 = FastSin(temp_f22_2) * 0.8f;
                    v40[2] = 0.55f;
                    v40[1] = temp_f0_19;
                    FastVecAdd((s32) v40, (s32) v40, (s32) temp_s1_6);
                    part_emit_effects_at_nearby_mobys((s32) temp_s2_4, coll_process_hit(0.8f, (s32) v40, 0, (s32) temp_s2_4, (s32)((VecQuad*)v0)));
                }
            }
        }
        if (g_hero.state_timer >= 0xB) {
            hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        }
        hero_slide_along_wall(1);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity, PER_SEC_SQ(22));
            hero_cancel_velocity_into_wall();
            break;
        }
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, PER_SEC(0.9f));
        break;
    case HERO_STATE_GLOVE_THROW:                                      /* switch 1 */
        g_hero.target_speed = 0.0f;
        if (g_hero.heading_locked != 0) {
            g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
            qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
            hero_steer_heading(0, 0.04f, 0.2f, DEG_PER_SEC(970));
        } else {
            hero_l00_select_aim_target(11.0f, DEG(50), -1.0f);
        }
        hero_approach_speed(PER_SEC_SQ(30), PER_SEC_SQ(35));
        hero_compute_push_direction(99999.0f);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.displacement, PER_SEC(0.9f));
            hero_cancel_velocity_into_wall();
            break;
        }
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, PER_SEC(0.9f));
        break;
    case HERO_STATE_RUN:                                       /* switch 1 */
    case HERO_STATE_WADE:                                      /* switch 1 */
        var_a0_11 = 0;
        if ((g_hero.in_water != 0) && (g_hero.water_depth < 0.25f)) {
            var_a0_11 = 1;
        }
        if ((g_hero.wading != 0) || (var_a0_11 != 0)) {
            if (g_hero.motion.flat_speed > PER_SEC(1)) {
                part_emit_hero_bow_wave(0, 2);
            }
            if (g_hero.motion.flat_speed > PER_SEC_SQ(30)) {
                part_emit_hero_water_drop(2, 4);
            }
            EmitHeroRandomizedMotionEffects(5, 2, 0);
        }
        if (g_hero.locked_on == 0) {
            if (g_hero.motion.flat_speed < 0.028333336f) {
                g_hero.run_turning = 1U;
                if ((math_fabs(g_hero.motion.yaw_error) > DEG(120)) && (g_hero.stick_magnitude == 1.0f)) {
                    g_hero.run_quick_turn = 1U;
                }
            }
            temp_f20_9 = ReadPadFloatHistory(1);
            if ((FastDiffRots(temp_f20_9, ReadPadFloatHistory(7)) > DEG(110)) && (math_fabs(g_hero.motion.yaw_error) > DEG(70)) && (g_hero.stick_magnitude == 1.0f)) {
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
            hero_update_target_speed();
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
            temp_f1_9 = g_hero.target_speed + hero_get_speed_along_forward((s32)((VecQuad*)v0));
            g_hero.target_speed = temp_f1_9;
            if (temp_f1_9 < PER_SEC_SQ(42)) {
                g_hero.target_speed = PER_SEC_SQ(42);
            }
            vec_clear_128((s32) pA60);
        }
        var_f20_7 = 1.0f;
        if (g_hero.locked_on != 0) {
            hero_update_turn_from_anim();
        } else {
            g_hero.lock_yaw = (f32) g_hero.motion.rot[2];
            qcopy(g_hero.lock_dir, g_hero.rot_matrix);
            if ((g_hero.state.step == 1) && (g_hero.run_quick_turn == 0) && (g_hero.item_anim_held == 0)) {
                hero_steer_heading(0, 0.02f, 0.17f, PER_SEC(DEG(570)));
            } else {
                temp_f2_2 = math_fabs(g_hero.motion.yaw_error);
                if (((g_hero.stick_magnitude < 0.9f) || ((g_hero.item_anim_held != 0) && (g_hero.run_quick_turn == 0))) && (temp_f2_2 > DEG(45))) {
                    var_f20_7 = 0.0f;
                }
                hero_set_turn_rates();
            }
        }
        hero_apply_mode_pose_offsets();
        UpdateHeroLeanAndSwayParameters();
        if (g_hero.run_quick_turn != 0) {
            var_f2_2 = PER_SEC_SQ(357) - (math_fabs(g_hero.motion.yaw_error) * 0.029178405f);
            if (var_f2_2 < 0.0f) {
                var_f2_2 = 0.0f;
            }
            if (var_f2_2 < g_hero.target_speed) {
                g_hero.target_speed = var_f2_2;
            }
        }
        k005 = var_f20_7 * 0.005f;
        var_f20_8 = PER_SEC_SQ(20);
        if (g_hero.run_quick_turn != 0) {
            var_f1_2 = DEG(150) - g_hero.motion.yaw_error;
            if (var_f1_2 > 1.0f) {
                var_f1_2 = 1.0f;
            }
            if (var_f1_2 < 0.2f) {
                var_f1_2 = 0.2f;
            }
            var_f20_8 = PER_SEC_SQ(17);
            g_hero.target_speed = (f32) (g_hero.target_speed * var_f1_2);
        }
        temp_f2_3 = math_fabs(g_hero.motion.yaw_error);
        if ((g_hero.stick_magnitude < 0.75f) && (temp_f2_3 > DEG(35))) {
            var_f1_3 = 1.0f - (temp_f2_3 * 0.4f);
            if (var_f1_3 < 0.0f) {
                var_f1_3 = 0.0f;
            }
            g_hero.target_speed = (f32) (g_hero.target_speed * var_f1_3);
        }
        hero_approach_speed(k005, var_f20_8);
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
        hero_slide_along_wall(1);
        if (g_hero.carried_timer != 0) {
            hero_try_surface_push_response(5.0f, 0.2f, 0.35f);
        }
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, PER_SEC_SQ(25));
            hero_cancel_velocity_into_wall();
            break;
        }
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, PER_SEC(0.9f));
        break;
    case HERO_STATE_CHARGE_BOOTS:                                      /* switch 1 */
        snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        hero_resolve_stick_direction(1.0f, 0);
        g_hero.target_speed = PER_SEC(11.5f);
        pad_clamp_stick_to_unit_range((s32)((VecQuad*)v0), (s32) g_hero.swim_stick, 0.17f);
        var_f21_4 = (g_hero.stick_magnitude * DEG_PER_SEC(70)) * v0[0];
        if (g_hero_l20_lock_flag_a == 0) {
            if (g_hero.state_timer < 0x3C) {
                var_f21_4 *= 0.1f;
                g_hero.target_speed = 0.5f;
            }
        }
        if (g_hero.stick_magnitude > 0.2f) {
            hero_rotate_matrix(0.0f, 0.0f, var_f21_4);
        }
        hero_approach_speed(PER_SEC_SQ(100), PER_SEC_SQ(15));
        hero_compute_push_direction(99999.0f);
        if (g_hero_l20_lock_flag_a != 0) {
            qcopy(v10, g_hero.ground_point);
            hero_apply_mode_transform_reversed((s32) ((VecQuad*)v10), (s32) ((VecQuad*)v10), 0.17f);
            vec_spring_to_target((s32) g_hero.motion.pos, (s32) ((VecQuad*)v10), (s32) g_hero.swim_pos_vel, 0.04f, 0.3f, 0.125f);
        } else {
            math_spring_float_to_goal((s32) &g_hero.motion.pos[2], (s32) g_hero.swim_pos_vel, g_hero.ground_z + 0.17f, 0.04f, 0.3f, 0.125f);
        }
        FastVecScale((s32) ((VecQuad*)v10), (s32)g_hero.motion.displacement, 3.0f);
        FastVecAdd((s32) ((VecQuad*)v10), (s32) ((VecQuad*)v10), (s32)g_hero.motion.body_center);
        temp_v0_12 = coll_process_hit(0.57f, (s32) ((VecQuad*)v10), 0, (s32) g_hero.moby, 0);
        if (temp_v0_12 != 0) {
            FastVecScale((s32) ((VecQuad*)v20), (s32)g_hero.motion.displacement, 7.0f);
            for (var_s0 = 0; var_s0 < temp_v0_12; var_s0++) {
                if (moby_is_in_special_class_range(((s32 *)g_special_moby_table)[var_s0]) != 0) {
                    moby_queue_hit(((s32 *)g_special_moby_table)[var_s0], (s32) g_hero.moby, 0x10000, (s32) g_hero.motion.pos, (s32) ((VecQuad*)v20), 1.0f);
                }
            }
        }
        cam_set_limits_first(0.017f, 0.3f);
        cam_set_limits_third(0.025f, 0.3f);
        cam_set_limits_fourth(0.03f, 0.27f);
        var_f2_3 = var_f21_4 * 27.0f;
        if (var_f2_3 > 1.7f) {
            var_f2_3 = 1.7f;
        } else if (var_f2_3 < -1.7f) {
            var_f2_3 = -1.7f;
        }
        temp_f0_20 = var_f2_3 * 0.5f;
        g_hero_joint_eases_l20[HERO_JOINT_BASE].rot_target.f[0] = (f32) -var_f2_3;
        g_hero_joint_eases_l20[HERO_JOINT_HEAD].rot_target.f[2] = temp_f0_20;
        g_hero_joint_eases_l20[HERO_JOINT_HEAD_BASE].rot_target.f[2] = temp_f0_20;
        break;
    case HERO_STATE_ICE_RUN:                                      /* switch 1 */
        hero_steer_reference_point();
        cam_set_limits_first(0.04f, 0.2f);
        cam_set_limits_second(0.04f, 0.2f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        temp_v1_25 = temp_fp->next_seq;
        if (temp_v1_25 == 0x37) {
            var_f0_6 = 1.4f;
            var_f20_9 = g_hero.motion.yaw_error;
            if ((var_f20_9 > 1.4f) || (var_f0_6 = -1.4f, (var_f20_9 < -1.4f))) {
                var_f20_9 = var_f0_6;
            }
            g_hero_joint_eases_l20[HERO_JOINT_BASE].rot_target.f[0] = (f32) (var_f20_9 * -0.14f);
            g_hero_joint_eases_l20[HERO_JOINT_NECK].rot_target.f[2] = (f32) (var_f20_9 * 0.3f);
            g_hero_joint_eases_l20[HERO_JOINT_HEAD_BASE].rot_target.f[0] = (f32) (var_f20_9 * -0.22f);
            g_hero_joint_eases_l20[HERO_JOINT_HEAD].rot_target.f[2] = (f32) (var_f20_9 * 0.4f);
            g_hero_joint_eases_l20[HERO_JOINT_HEAD].rot_target.f[1] = (f32) (math_fabs(var_f20_9) * -0.09f);
            g_hero_joint_eases_l20[HERO_JOINT_HEAD].rot_target.f[0] = (f32) (math_fabs(var_f20_9) * 0.08f);
        } else if (temp_v1_25 == 0x66) {
            temp_f22_3 = FastAddRotations(fast_subtract_rotations(fast_arc_tan(g_hero.motion.displacement[0], g_hero.motion.displacement[1]), g_hero.motion.rot[2]), PI);
            var_f21_5 = g_hero.motion.flat_speed * DEG(400);
            if (var_f21_5 > DEG(25)) {
                var_f21_5 = DEG(25);
            }
            temp_f20_10 = FastCos(temp_f22_3) * var_f21_5;
            temp_f0_21 = -FastSin(temp_f22_3);
            g_hero_joint_eases_l20[HERO_JOINT_NECK].rot_target.f[1] = temp_f20_10;
            g_hero_joint_eases_l20[HERO_JOINT_NECK].rot_target.f[0] = (f32) (temp_f0_21 * var_f21_5);
        }
        if (g_hero.air_frames != 0) {
            var_f12_16 = PER_SEC_SQ(25);
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32) g_hero.motion.displacement, var_f12_16);
        } else {
            g_hero.motion.velocity[2] = 0.0f;
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, PER_SEC(2.5f));
            break;
        }
        break;
    case HERO_STATE_SLIDE:                                      /* switch 1 */
        temp_v1_26 = g_current_map_index;
        if (temp_v1_26 == LEVEL_ARANOS_TUTORIAL || (temp_v1_26 == LEVEL_OOZLA && g_hero_sound_flag_4 == 0)) {
            snd_update_slot_object(2, (s32) g_hero.moby, 0x13);
        }
        var_v0_6 = g_current_map_index;
        if ((u32) var_v0_6 < 2U) {
            EmitHeroRandomizedMotionEffects(4, 2, 1);
        } else {
            EmitHeroRandomizedMotionEffects(4, 2, 0);
            v0[0] = g_hero.motion.pos[0] + math_random_float_range(-0.25f, 0.25f);
            v0[1] = g_hero.motion.pos[1] + math_random_float_range(-0.25f, 0.25f);
            v0[2] = g_hero.motion.pos[2] + math_random_float_range(-0.1f, 0.4f);
            FastVecScale((s32) ((VecQuad*)v10), (s32) g_hero.motion.displacement, 0.9f);
            v10[0] += math_random_float_range(-PER_SEC_SQ(42), PER_SEC_SQ(42));
            v10[1] += math_random_float_range(-PER_SEC_SQ(42), PER_SEC_SQ(42));
            v10[2] = M2C_BITWISE(f32, v10[2]) + math_random_float_range(PER_SEC(1), PER_SEC(2));
            part_spawn_two_point_effect((s32)((VecQuad*)v0), (s32) ((VecQuad*)v10), math_random_float_range(37800.0f, 75600.0f));
        }
        g_hero.motion.move_yaw = (f32) g_hero.slide_yaw;
        temp_f20_11 = g_hero.motion.rot[2];
        hero_steer_heading(0, 0.033f, 0.3f, PER_SEC(DEG(240)));
        var_f21_6 = FastDiffRots(g_hero.motion.rot[2], temp_f20_11);
        vec_clear_128((s32) g_hero.motion.velocity);
        hero_shrink_vector_by_amount(PER_SEC_SQ(7));
        temp_f0_22 = g_hero.motion.displacement[2] - PER_SEC_SQ(50);
        g_hero.motion.velocity[2] = temp_f0_22;
        if (temp_f0_22 > -PER_SEC_SQ(40)) {
            g_hero.motion.velocity[2] = -PER_SEC_SQ(40);
        }
        if (var_f21_6 > PER_SEC(DEG(80))) {
            var_f21_6 = PER_SEC(DEG(80));
        }
        temp_f20_12 = var_f21_6 * 9.0f;
        math_approach_with_velocity((s32) g_hero.motion.rot, temp_f20_12 * 0.5f, (s32) &g_hero.roll_spring_velocity, 0.007f, 0.17f, DEG_PER_SEC(70), 0);
        math_approach_with_velocity((s32) &g_hero.motion.rot[1], -g_hero.slide_pitch, (s32) &g_hero.slide_pitch_vel, 0.035f, 0.3f, DEG_PER_SEC(110), 0);
        cam_set_limits_second(0.009f, 0.22f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        g_hero_joint_eases_l20[HERO_JOINT_NECK].rot_target.f[2] = (f32) (temp_f20_12 * 2.1f);
        g_hero_joint_eases_l20[HERO_JOINT_NECK].rot_target.f[0] = (f32) (temp_f20_12 * 3.5f);
        break;
    case HERO_STATE_GRIND:                                      /* switch 1 */
    case HERO_STATE_GRIND_JUMP:                                      /* switch 1 */
    case HERO_STATE_GRIND_RAIL_TRANSFER:                                      /* switch 1 */
    case HERO_STATE_GRIND_ATTACK:                                      /* switch 1 */
    case HERO_STATE_GRIND_HURT:                                      /* switch 1 */
        temp_v1_27 = g_hero.state.current;
        if (((u32) (temp_v1_27 - 0x28) >= 2U) && (temp_v1_27 != HERO_STATE_GRIND_HURT)) {
            snd_update_slot_object(0, (s32) g_hero.moby, 0);
        } else {
            temp_a2_2 = g_hero.sound_slots[0];
            if (temp_a2_2 != -1) {
                temp_a0_13 = VOICE_ROW(temp_a2_2);
                if (((s32)temp_a0_13->voice.moby) == g_hero.moby) {
                    if (temp_a0_13->voice.state != VOICE_FREE) {
                        snd_stop_voice(temp_a2_2);
                    }
                }
            }
            g_hero.sound_slots[0] = -1;
        }
        temp_v1_28 = g_hero.state.current;
        if ((temp_v1_28 == HERO_STATE_GRIND) || (temp_v1_28 == HERO_STATE_GRIND_ATTACK)) {
            qcopy(v0, g_hero.motion.pos);
            temp_f20_13 = FastAddRotations(g_hero.rail_dir_yaw, math_random_signed_float_range(0.0f, DEG(30)));
            temp_f21_3 = math_random_float_range(PER_SEC(4), PER_SEC(7));
            v10[0] = FastCos(temp_f20_13) * temp_f21_3;
            temp_f0_23 = FastSin(temp_f20_13) * temp_f21_3;
            v10[2] = 0.0f;
            v10[1] = temp_f0_23;
            v10[2] = math_random_float_range(PER_SEC(3), PER_SEC(5));
            v10[3] = -PER_SEC_SQ(30);
            part_spawn_white_flash((s32)((VecQuad*)v0), (s32) ((VecQuad*)v10), 0, -1.0f);
        }
        temp_a1_6 = (void *)g_hero.items[0].item_id;
        sp11C = 0;
        temp_s7 = ((&g_weapon_l20_table[g_item_slot_to_record[(s32)temp_a1_6]])->hold_type != 0);
        if ((s32)temp_a1_6 == 0xD) {
            temp_s7 = 0;
        }
        if (temp_s7 != 0) {
            sp11C = g_hero.item_anim_held != 0;
        }
        temp_s1_7 = &g_hero.motion;
        find_nearest_path_point((s32)g_hero.rail_spline, (s32) temp_s1_7, (s32) g_hero.rail_point, (s32) &g_hero.rail_segment, (s32) &g_hero.rail_seg_frac, g_hero.rail_spline_loops, 999.0f, 2.0f, 2.5f);
        if (g_hero.rail_switching != 0) {
            find_nearest_path_point((s32)g_hero.transfer_from_spline, (s32) temp_s1_7, (s32) g_hero.prev_rail_point, (s32) &g_hero.prev_rail_segment, (s32) &g_hero.prev_rail_seg_frac, g_hero.transfer_from_loops, 999.0f, 2.0f, 2.5f);
        }
        var_a2 = 0;
        if (g_hero.ground_distance > 1.0699999f) {
            temp_v1_29 = g_hero.state.current;
            if ((temp_v1_29 != HERO_STATE_GRIND_JUMP) && (temp_v1_29 != HERO_STATE_GRIND_HURT) && (g_hero.rail_switching == 0)) {
                var_a2 = g_hero.control_mode_timer >= 0x1F;
            }
        }
        if (var_a2 != 0) {
            g_hero.rail_drop_frames = (s32) (g_hero.rail_drop_frames + 1);
        } else {
            g_hero.rail_drop_frames = 0;
        }
        temp_v0_13 = g_hero.rail_off_frames;
        if (((temp_v0_13 != 0) && ((g_hero.rail_off_frames = temp_v0_13 + 1) != 0)) || (var_a2 != 0)) {
            qcopy(g_hero.motion.velocity, g_hero.motion.resolved_velocity);
            temp_v1_32 = ((void*)g_hero.motion.velocity) - 0xF0;
            if ((u32) ((*(s32*)((s8 *)temp_v1_32 + 0x2294)) - 0x28) < 2U) {
                ApplyHeroGravityAndJumpMotion();
            } else {
                if (vec_length_xy((s32)g_hero.motion.velocity) < PER_SEC(2.5f)) {
                    ApproachValue((s32)&g_hero.ground_speed, PER_SEC(4), PER_SEC_SQ(40));
                    (*(f32*)((s8 *)temp_v1_32 + 0xF0)) = FastCos((*(f32*)((s8 *)temp_v1_32 + 0x64C))) * (*(f32*)((s8 *)temp_v1_32 + 0x1B4));
                    (*(f32*)((s8 *)temp_v1_32 + 0xF4)) = FastSin((*(f32*)((s8 *)temp_v1_32 + 0x64C))) * (*(f32*)((s8 *)temp_v1_32 + 0x1B4));
                }
                (*(f32*)((s8 *)temp_v1_32 + 0xF8)) = (f32) ((*(f32*)((s8 *)temp_v1_32 + 0xF8)) - PER_SEC_SQ(22));
            }
        } else {
            temp_f1_10 = (f32) g_hero.grind_direction;
            var_f20_10 = g_hero.grind_speed * temp_f1_10;
            if (g_hero.state.current == HERO_STATE_GRIND_HURT) {
                var_f20_10 = g_hero.grind_recoil_speed * temp_f1_10;
            }
            Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32)((VecQuad*)v0), (s32) &g_hero.rail_segment, (s32) &g_hero.rail_seg_frac, g_hero.rail_spline_loops, var_f20_10);
            if (g_hero.rail_switching != 0) {
                Spline_AdvanceByDistance((s32)g_hero.transfer_from_spline, (s32) ((VecQuad*)v10), (s32) &g_hero.prev_rail_segment, (s32) &g_hero.prev_rail_seg_frac, g_hero.transfer_from_loops, var_f20_10);
            }
            if (g_hero.control_mode_timer >= 0x5B) {
                temp_f20_14 = g_hero.motion.full_speed * 30.0f;
                qcopy(v20, g_hero.motion.pos);
                spFC = g_hero.rail_segment;
                sp100 = g_hero.rail_seg_frac;
                temp_s0_5 = Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32) ((VecQuad*)v20), (s32) &spFC, (s32) &sp100, g_hero.rail_spline_loops, temp_f20_14);
                qcopy(v30, g_hero.motion.pos);
                spFC = g_hero.rail_segment;
                sp100 = g_hero.rail_seg_frac;
                if ((((temp_s0_5 | Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32) ((VecQuad*)v30), (s32) &spFC, (s32) &sp100, g_hero.rail_spline_loops, temp_f20_14 + 0.1f)) == 0) || (g_hero.rail_spline_loops != 0)) && (g_hero.state.current == HERO_STATE_GRIND)) {
                    var_f20_11 = fast_subtract_rotations(g_hero.rail_dir_yaw, fast_arc_tan(v30[0] - v20[0], v30[1] - v20[1])) * 0.47f;
                    if (var_f20_11 > DEG(45)) {
                        var_f20_11 = DEG(45);
                    }
                    if (var_f20_11 < -DEG(45)) {
                        var_f20_11 = -DEG(45);
                    }
                    cam_set_limits_first(0.03f, 0.2f);
                    if (g_hero.grind_anim_variant != 0) {
                        (*(f32*)&g_hero_l20_signed_scalar) = -var_f20_11;
                    } else {
                        (*(f32*)&g_hero_l20_signed_scalar) = var_f20_11;
                    }
                }
            }
            temp_v1_30 = g_hero.state.current;
            if ((temp_v1_30 != HERO_STATE_GRIND_JUMP) && (temp_v1_30 != HERO_STATE_GRIND_HURT) && (temp_v1_30 != HERO_STATE_GRIND_RAIL_TRANSFER)) {
                (*(f32*)&g_hero_speed_blend_value) = fast_arc_tan(vec_length_xy((s32) g_hero.motion.displacement), g_hero.motion.displacement[2]);
            }
            if (temp_s7 != 0) {
                k03 = 0.3f;
                cam_set_limits_fourth(0.017f, k03);
                cam_set_limits_second(0.027f, k03);
                cam_set_limits_third(0.027f, k03);
                temp_a1_7 = (s32)g_hero.grind_look_moby;
                if (temp_a1_7 != 0) {
                    FastVecSub((s32) ((VecQuad*)v20), temp_a1_7 + 0x10, (s32) g_hero.motion.pos);
                    matrix_mul_vec3((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), (s32) g_hero.inv_rot_matrix);
                    temp_f12_2 = fast_arc_tan(v20[0], v20[1]);
                    if (g_hero.moby->seq == HERO_ANIM_GRIND) {
                        temp_f12_2 = fast_subtract_rotations(temp_f12_2, DEG(90));
                        var_f1_4 = 0.2f;
                    } else {
                        temp_f12_2 = fast_subtract_rotations(temp_f12_2, -DEG(90));
                        var_f1_4 = 0.5f;
                    }
                    g_hero_joint_eases_l20[HERO_JOINT_HEAD_BASE].rot_target.f[2] = (f32) (temp_f12_2 * var_f1_4);
                    g_hero_joint_eases_l20[HERO_JOINT_HEAD].rot_target.f[2] = (f32) (temp_f12_2 * k03);
                } else {
                    temp_a0_14 = g_hero.moby->next_seq;
                    if (temp_a0_14 == 0x31) {
                        var_f21_7 = 0.58823526f;
                        var_f0_8 = FastAddRotations(-DEG(47), g_hero.rail_lean);
                        var_f20_12 = DEG(42);
                        g_hero_joint_eases_l20[HERO_JOINT_HEAD].rot_target.f[2] = var_f0_8;
                        g_hero_joint_eases_l20[HERO_JOINT_NECK].rot_target.f[2] = FastAddRotations(var_f20_12, g_hero.rail_lean * var_f21_7);
                        g_hero_joint_eases_l20[HERO_JOINT_HEAD_BASE].rot_target.f[2] = FastAddRotations(var_f20_12, g_hero.rail_lean * var_f21_7);
                    } else if (temp_a0_14 == 0x48) {
                        var_f21_7 = 0.5f;
                        var_f0_8 = FastAddRotations(DEG(8), g_hero.rail_lean);
                        var_f20_12 = -DEG(4);
                        g_hero_joint_eases_l20[HERO_JOINT_HEAD].rot_target.f[2] = var_f0_8;
                        g_hero_joint_eases_l20[HERO_JOINT_NECK].rot_target.f[2] = FastAddRotations(var_f20_12, g_hero.rail_lean * var_f21_7);
                        g_hero_joint_eases_l20[HERO_JOINT_HEAD_BASE].rot_target.f[2] = FastAddRotations(var_f20_12, g_hero.rail_lean * var_f21_7);
                    } else if (temp_a0_14 == 0x47) {
                        var_f21_7 = 0.58823526f;
                        var_f0_8 = FastAddRotations(-DEG(47), g_hero.rail_lean);
                        var_f20_12 = DEG(42);
                        g_hero_joint_eases_l20[HERO_JOINT_HEAD].rot_target.f[2] = var_f0_8;
                        g_hero_joint_eases_l20[HERO_JOINT_NECK].rot_target.f[2] = FastAddRotations(var_f20_12, g_hero.rail_lean * var_f21_7);
                        g_hero_joint_eases_l20[HERO_JOINT_HEAD_BASE].rot_target.f[2] = FastAddRotations(var_f20_12, g_hero.rail_lean * var_f21_7);
                    }
                }
            }
            temp_v0_15 = path_advance_index((s32)g_hero.rail_spline, g_hero.rail_segment, g_hero.grind_direction, g_hero.rail_spline_loops);
            FastVecSub((s32) ((VecQuad*)v20), (s32) &((VecQuad *)g_hero.rail_spline)[temp_v0_15 + 1], (s32)((VecQuad*)v0));
            if (FastVecLength((s32) ((VecQuad*)v20)) < 0.001f) {
                if (g_hero.rail_segment == temp_v0_15) {
                    g_hero.rail_off_frames = 1;
                } else {
                    goto block_807;
                }
            } else {
                g_hero.rail_dir_yaw = fast_arc_tan(v20[0], v20[1]);
                g_hero.rail_pitch = fast_arc_tan(vec_length_xy((s32) ((VecQuad*)v20)), M2C_BITWISE(f32, v20[2]));
block_807:
                g_hero.motion.move_yaw = FastAddRotations(g_hero.rail_dir_yaw, g_hero.grind_yaw_offset);
                hero_steer_heading(0, 0.015f, 0.15f, PER_SEC(DEG(360)));
                temp_v1_31 = g_hero.state.current;
                if ((((u32) (temp_v1_31 - 0x28) < 2U) && (g_hero.frames_since_landing == 0)) || (temp_v1_31 == HERO_STATE_GRIND_HURT)) {
                    if (g_hero.rail_gap_jump != 0) {
                        temp_f0_27 = fast_arc_tan(g_hero.jump_target_pos[0] - g_hero.motion.pos[0], g_hero.jump_target_pos[1] - g_hero.motion.pos[1]);
                        if (FastDiffRots(g_hero.motion.rot[2], temp_f0_27) < DEG(90)) {
                            g_hero.motion.move_yaw = temp_f0_27;
                            hero_steer_heading(0, 0.04f, 0.2f, PER_SEC(DEG(360)));
                        }
                    }
                    if ((g_hero.rail_switching != 0) && (g_hero.rail_transfer_frames < 0x31)) {
                        FastVecSub((s32) ((VecQuad*)v20), (s32)((VecQuad*)v0), (s32) ((VecQuad*)v10));
                        temp_v0_16 = g_hero.rail_transfer_frames + 1;
                        g_hero.rail_transfer_frames = temp_v0_16;
                        FastVecScale((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), (f32) temp_v0_16 * PER_SEC_SQ(75));
                        temp_f20_15 = (f32) (g_hero.rail_transfer_frames - 1) * PER_SEC_SQ(75);
                        FastVecSub((s32) ((VecQuad*)v30), (s32)((VecQuad*)v0), (s32) ((VecQuad*)v10));
                        FastVecScale((s32) ((VecQuad*)v30), (s32) ((VecQuad*)v30), temp_f20_15);
                        g_hero.motion.pos[2] = (f32) (g_hero.motion.pos[2] + (M2C_BITWISE(f32, v20[2]) - v30[2]));
                        FastVecAdd((s32) ((VecQuad*)v30), (s32) ((VecQuad*)v10), (s32) ((VecQuad*)v20));
                        FastVecSub((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v30), (s32) g_hero.motion.pos);
                        g_hero.motion.velocity[0] = v20[0];
                        g_hero.motion.velocity[1] = v20[1];
                        FastVecSub((s32) ((VecQuad*)v20), (s32)((VecQuad*)v0), (s32) g_hero.rail_point);
                        temp_f2_5 = g_hero.rail_point[2];
                        temp_f1_11 = g_hero.motion.pos[2] + M2C_BITWISE(f32, v20[2]);
                        g_hero.motion.pos[2] = temp_f1_11;
                        if (temp_f1_11 < temp_f2_5) {
                            if (g_hero.rail_transfer_frames < 0x31) {
                                if (temp_f1_11 < temp_f2_5) {
                                    g_hero.motion.pos[2] = temp_f2_5;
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
                        if (FastVecLength((s32) ((VecQuad*)v30)) > PER_SEC(1)) {
                            vec_scale_to_length((s32) ((VecQuad*)v30), (s32) ((VecQuad*)v30), PER_SEC(1));
                        }
                        g_hero.motion.pos[0] = (f32) (g_hero.motion.pos[0] + v30[0]);
                        g_hero.motion.pos[1] = (f32) (g_hero.motion.pos[1] + v30[1]);
                    }
                    if (g_hero.state.current == HERO_STATE_GRIND_HURT) {
                        g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - PER_SEC_SQ(23));
                    } else {
                        ApplyHeroGravityAndJumpMotion();
                    }
                } else {
                    g_hero.rail_switching = 0;
                    var_f0_9 = 0.0f;
                    if ((g_hero.stick_magnitude > 0.2f) && (sp11C != 0)) {
                        hero_resolve_stick_direction(1.0f, 0);
                        var_f0_9 = fast_subtract_rotations(g_hero.motion.move_yaw, g_hero.rail_dir_yaw);
                        if (var_f0_9 > DEG(45)) {
                            var_f0_9 = DEG(45);
                        } else if (var_f0_9 < -DEG(45)) {
                            var_f0_9 = -DEG(45);
                        }
                    }
                    math_approach_with_velocity((s32)&g_hero.rail_lean, var_f0_9, (s32)&g_hero.grind_lean_vel, 0.015f, 0.3f, 0.0f, 0);
                    ApproachValue((s32)&g_hero.grind_base_speed, PER_SEC(12), PER_SEC_SQ(15));
                    sp104 = g_hero.rail_segment;
                    sp108 = g_hero.rail_seg_frac;
                    qcopy(v20, g_hero.motion.pos);
                    Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32) ((VecQuad*)v20), (s32) &sp104, (s32) &sp108, g_hero.rail_spline_loops, 0.3f);
                    temp_f0_24 = fast_arc_tan(vec_distance_xy((s32)g_hero.rail_point, (s32) ((VecQuad*)v20)), M2C_BITWISE(f32, v20[2]) - g_hero.rail_point[2]);
                    if (temp_f0_24 > 0.0f) {
                        var_f12_17 = temp_f0_24 * -0.07957746f;
                        if (temp_f0_24 > DEG_PER_SEC(900)) {
                            g_hero.grind_pose = 0;
                        } else if ((temp_f0_24 < DEG(8)) && (g_hero.grind_pose == 0)) {
                            g_hero.grind_pose = -1;
                        }
                    } else {
                        var_f12_17 = -temp_f0_24 * 0.38197184f;
                        if (temp_f0_24 < -DEG(11)) {
                            g_hero.grind_pose = 1;
                        } else if ((temp_f0_24 > -DEG(7)) && (g_hero.grind_pose == 1)) {
                            g_hero.grind_pose = -1;
                        }
                    }
                    if (g_hero.grind_slope_speed < var_f12_17) {
                        ApproachValue((s32) &g_hero.grind_slope_speed, var_f12_17, PER_SEC_SQ(8));
                    } else {
                        ApproachValue((s32) &g_hero.grind_slope_speed, var_f12_17, PER_SEC_SQ(2));
                    }
                    if (g_hero.grind_slope_speed > PER_SEC(12)) {
                        g_hero.grind_slope_speed = PER_SEC(12);
                    }
                    if (g_hero.grind_slope_speed < -PER_SEC(2.5f)) {
                        g_hero.grind_slope_speed = -PER_SEC(2.5f);
                    }
                    temp_f0_25 = g_hero.grind_base_speed + g_hero.grind_slope_speed;
                    g_hero.grind_speed = temp_f0_25;
                    if (temp_f0_25 < 0.0f) {
                        g_hero.grind_speed = 0.0f;
                    }
                    temp_s0_6 = g_hero.rail_point;
                    FastVecSub((s32) g_hero.motion.velocity, (s32)((VecQuad*)v0), (s32) temp_s0_6);
                    temp_s2_5 = &g_hero.motion;
                    FastVecSub((s32) ((VecQuad*)v20), (s32) temp_s0_6, (s32) temp_s2_5);
                    sp10C = -FastVecLength((s32) ((VecQuad*)v20));
                    math_spring_float_to_goal((s32) &sp10C, (s32) &g_hero.rail_pull_speed, 0.0f, 0.03f, 0.3f, PER_SEC(7));
                    temp_f0_26 = FastVecLength((s32) ((VecQuad*)v20));
                    if (temp_f0_26 < g_hero.rail_pull_speed) {
                        g_hero.rail_pull_speed = temp_f0_26;
                    }
                    temp_f12_3 = g_hero.rail_pull_speed;
                    if (temp_f12_3 < temp_f0_26) {
                        vec_scale_to_length((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), temp_f12_3);
                    }
                    FastVecAdd((s32) temp_s2_5, (s32) temp_s2_5, (s32) ((VecQuad*)v20));
                    temp_f3 = g_hero.motion.pos[2];
                    temp_f2_4 = g_hero.rail_point[2];
                    if (temp_f3 < temp_f2_4) {
                        if (g_hero.ground_distance < 1.0f) {
                            if (temp_f3 < temp_f2_4) {
                                g_hero.motion.pos[2] = temp_f2_4;
                            }
                        }
                    }
                }
                if (g_hero.state.current == HERO_STATE_GRIND_ATTACK) {
                    if (g_hero.state_timer < 0x14) {
                        temp_f0_28 = FastAddRotations(g_hero.rail_dir_yaw, math_random_signed_float_range(DEG(20), DEG(35)));
                        v50[0] = FastCos(temp_f0_28);
                        v50[1] = FastSin(temp_f0_28);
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
        FastVecSub((s32)g_hero.motion.move_dir, (s32)g_hero.ledge_hang_pos, (s32)g_hero.ledge_pull_pos);
        g_hero.motion.move_yaw = fast_arc_tan(g_hero.motion.move_dir[0], g_hero.motion.move_dir[1]);
        hero_steer_heading(0, 0.04f, 0.2f, PER_SEC(DEG(360)));
        if (g_hero.gravity_mode != HERO_GRAVITY_TOWARD_REFERENCE_POINT) {
            StepAngleTowardTarget((s32)&g_hero.motion.rot[1], 0, 0.0f, DEG_PER_SEC(270));
        }
        FastVecSub((s32)g_hero.motion.velocity, (s32)g_hero.ledge_pull_pos, (s32)g_hero.motion.pos);
        vec_clamp_length((s32)g_hero.motion.velocity, PER_SEC(4));
        ApproachValue((s32)&g_hero.ledge_smoothed_z, g_hero.motion.pos[2], PER_SEC(3));
        break;
    case HERO_STATE_CLANK_LEDGE_HANG_ENTRY:                                      /* switch 1 */
    case HERO_STATE_CLANK_LEDGE_HANG:                                      /* switch 1 */
        FastVecSub((s32)g_hero.motion.move_dir, (s32)g_hero.ledge_hang_pos, (s32)g_hero.ledge_pull_pos);
        g_hero.motion.move_yaw = fast_arc_tan(g_hero.motion.move_dir[0], g_hero.motion.move_dir[1]);
        hero_steer_heading(0, 0.02f, 0.2f, DEG_PER_SEC(270));
        FastVecSub((s32)g_hero.motion.velocity, (s32)g_hero.ledge_pull_pos, (s32)g_hero.motion.pos);
        vec_clamp_length((s32)g_hero.motion.velocity, 0.028333336f);
        ApproachValue((s32)&g_hero.ledge_smoothed_z, g_hero.motion.pos[2], PER_SEC(3));
        break;
    case HERO_STATE_LEDGE_SHIMMY_POSITIVE_YAW:                                      /* switch 1 */
    case HERO_STATE_LEDGE_SHIMMY_NEGATIVE_YAW:                                      /* switch 1 */
        FastVecSub((s32)g_hero.motion.move_dir, (s32)g_hero.ledge_hang_pos, (s32)g_hero.ledge_pull_pos);
        g_hero.motion.move_yaw = fast_arc_tan(g_hero.motion.move_dir[0], g_hero.motion.move_dir[1]);
        hero_steer_heading(0, 0.02f, 0.2f, DEG_PER_SEC(270));
        FastVecSub((s32) ((VecQuad*)v60), (s32)g_hero.ledge_hang_pos, (s32)g_hero.ledge_pull_pos);
        vec_clear_128((s32)g_hero.motion.velocity);
        if (g_hero.state.current == HERO_STATE_LEDGE_SHIMMY_POSITIVE_YAW) {
            FastVecCross((s32) v40, (s32)g_hero.gravity_dir, (s32) ((VecQuad*)v60));
        } else {
            FastVecCross((s32) v40, (s32) ((VecQuad*)v60), (s32)g_hero.gravity_dir);
        }
        vec_scale_to_length((s32) v40, (s32) v40, 0.2f);
        FastVecAdd((s32) v50, (s32)g_hero.motion.pos, (s32) v40);
        if ((hero_find_ledge_grab((s32)g_hero.motion.pos, (s32)g_hero.motion.rot, 0) != 0) && (hero_find_ledge_grab((s32) v50, (s32)g_hero.motion.rot, (s32)((VecQuad*)v0)) != 0)) {
            FastVecSub((s32)g_hero.motion.velocity, (s32)((VecQuad*)v0), (s32)g_hero.motion.pos);
            var_v0_8 = FloatToInt(g_hero.anim_frame) * 4;
            var_v1_4 = (s32)g_hero_state_machine_bytes;
            vec_scale_to_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, *(f32*)(var_v0_8 + var_v1_4) * 0.5f);
        }
        break;
    case HERO_STATE_SLIP:                                      /* switch 1 */
        g_hero.motion.move_yaw = g_hero.downhill_yaw;
        g_hero.target_speed = PER_SEC(5.5f);
        ApproachHeroVelocity(PER_SEC_SQ(25));
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.005f);
        break;
    case HERO_STATE_FALL:                                       /* switch 1 */
    case HERO_STATE_GRAPPLE_SWING_FALL:                                      /* switch 1 */
        if (g_hero.state.current == HERO_STATE_GRAPPLE_SWING_FALL) {
            var_f12_18 = 0.0f;
            if (g_hero.ground_distance > 4.0f) {
                var_f12_18 = DEG(25);
            }
            qcopy(v0, g_hero.motion.rot);
            math_approach_with_velocity((s32) &v0[1], var_f12_18, (s32) &g_hero.motion.rot_spring_vel[1], 0.02f, 0.3f, DEG_PER_SEC(150), 0);
            math_approach_with_velocity((s32)((VecQuad*)v0), 0.0f, (s32) g_hero.motion.rot_spring_vel, 0.02f, 0.3f, DEG_PER_SEC(150), 0);
            hero_start_pose_offset(g_hero.motion.rot_spring_vel[0], g_hero.motion.rot_spring_vel[1], 0.0f);
            if (g_hero.ground_distance > 1.0f) {
                g_hero.state.step = 1;
            }
        }
        hero_update_target_speed();
        if (g_hero.move_lock_timer == 0) {
            hero_update_airborne_steering();
        }
        var_s1_5 = g_hero.motion.velocity;
        hero_apply_mode_pose_offsets();
        hero_build_move_impulse(0.7f, 0.0f);
        hero_apply_mode_transform((s32) var_s1_5, (s32) var_s1_5, g_hero.fall_state_gravity);
        if (cam_get_view_space_height((s32) var_s1_5) < -PER_SEC(50)) {
            cam_set_view_space_height((s32) var_s1_5, (s32) var_s1_5, -PER_SEC(50));
        }
        break;
    case HERO_STATE_FATAL_FALL:                                      /* switch 1 */
        g_hero.item_use_locked = 1;
        var_s1_5_u2 = g_hero.motion.velocity;
        ApproachValue((s32) &g_hero.fatal_fall_roll_rate, g_hero.pivot_rot_x_target, DEG_PER_SEC_SQ(500));
        ApproachValue((s32) &g_hero.fixed_pivot_rot_y, g_hero.fatal_fall_tumble_target_y, DEG_PER_SEC_SQ(500));
        hero_start_pose_offset(g_hero.fatal_fall_roll_rate, g_hero.fixed_pivot_rot_y, 0.0f);
        clamp_vec_length_xy((s32) var_s1_5_u2, (s32) var_s1_5_u2, vec_length_xy((s32) var_s1_5_u2) * 0.9f);
        hero_apply_mode_transform((s32) var_s1_5_u2, (s32) var_s1_5_u2, g_hero.fall_state_gravity);
        if (cam_get_view_space_height((s32) var_s1_5_u2) < -PER_SEC(50)) {
            cam_set_view_space_height((s32) var_s1_5_u2, (s32) var_s1_5_u2, -PER_SEC(50));
        }
        break;
    case HERO_STATE_LEVITATOR:                                      /* switch 1 */
        snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        ang82 = (f32) math_lerp_int(0x2D0, 0xB4, g_hero.levitator_power * 0.02f) * DEG_PER_SEC(1);
        gauge_popup_show(2, math_update_angle_and_blend((s32) (&g_hero.levitator_gauge_angle), 0x60FFFFFF, 0x40FFC0A0, ang82), 0, 1.0f - (g_hero.levitator_power * 0.02f));
        var_a0_12 = g_pad_state.held & PAD_CROSS;
        if (g_hero.levitator_power == 0.0f) {
            var_a0_12 = 0;
        }
        if (var_a0_12 != 0) {
            ApproachValue((s32) &g_hero.levitator_power, 0.0f, 0.1f);
            temp_a0_15 = g_hero.motion.velocity;
            cam_offset_point_in_view_space((s32) temp_a0_15, (s32) temp_a0_15, 0.025f);
        } else {
            ApproachValue((s32) &g_hero.levitator_power, 0.0f, 0.02f);
        }
        if (g_pad_state.pressed & PAD_CROSS) {
            ApproachValue((s32)&g_hero.levitator_power, 0.0f, 0.5f);
        }
        hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, PER_SEC_SQ(27));
        if (cam_get_view_space_height((s32)g_hero.motion.velocity) > PER_SEC(6)) {
            cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, PER_SEC(6));
        }
        if (cam_get_view_space_height((s32)g_hero.motion.velocity) < -PER_SEC(12)) {
            cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, -PER_SEC(12));
        }
        temp_f12_4 = cam_get_view_space_height((s32)g_hero.motion.velocity);
        if ((g_hero.levitator_power > 25.0f) && (g_hero.levitator_low_frames < 0x5A) && (temp_f12_4 < 0.0f) && (temp_f2_6 = g_hero.ground_distance, (temp_f2_6 < 1.2f))) {
            var_f0_10 = (temp_f2_6 - 0.25f) * 1.0526315f;
            g_hero.levitator_low_frames = (s16) ((u16) g_hero.levitator_low_frames + 1);
            if (var_f0_10 < 0.0f) {
                var_f0_10 = 0.0f;
            }
            cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, temp_f12_4 * var_f0_10);
            if (g_hero.ground_distance < 0.25f) {
                math_spring_float_to_goal((s32)&g_hero.motion.pos[2], (s32)&g_hero.levitator_power_vel, g_hero.ground_z + 0.25f, 0.027f, 0.3f, PER_SEC(5));
            }
        } else if (temp_f12_4 > 0.0f) {
            g_hero.levitator_low_frames = 0;
        }
        (*(f32*)&g_camera_l20_view_height) = cam_get_view_space_height((s32)g_hero.motion.velocity);
        hero_apply_mode_pose_offsets();
        hero_resolve_stick_direction(g_hero.stick_magnitude * PER_SEC(12), 0);
        if (g_hero.stick_magnitude < 0.2f) {
            g_hero.motion.move_yaw = (f32) g_hero.motion.rot[2];
        }
        hero_steer_heading(0, 0.027f, 0.3f, g_hero.stick_magnitude * DEG(5));
        var_f12_19 = PER_SEC_SQ(5);
        if (g_hero.stick_magnitude < 0.2f) {
            var_f12_19 = PER_SEC_SQ(2);
        }
        ApproachHeroVelocity(var_f12_19);
        break;
    case HERO_STATE_PACK_GLIDE:                                       /* switch 1 */
        if (hero_slot_item_id(3) == ITEM_HELI_PACK) {
            temp_a2_3 = g_hero.sound_slots[4];
            if (temp_a2_3 != -1) {
                temp_a0_16 = VOICE_ROW(temp_a2_3);
                if ((((s32)temp_a0_16->voice.moby) == g_hero.moby) && (temp_a0_16->voice.state != VOICE_FREE)) {
                    snd_stop_voice(temp_a2_3);
                }
            }
            g_hero.sound_slots[4] = -1;
            snd_update_slot_object(3, (s32) g_hero.moby, 2);
        } else {
            temp_a2_4 = g_hero.sound_slots[3];
            if (temp_a2_4 != -1) {
                temp_a0_17 = VOICE_ROW(temp_a2_4);
                if ((((s32)temp_a0_17->voice.moby) == g_hero.moby) && (temp_a0_17->voice.state != VOICE_FREE)) {
                    snd_stop_voice(temp_a2_4);
                }
            }
            g_hero.sound_slots[3] = -1;
            snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        }
        var_f22_2 = PER_SEC(3);
        if (g_hero.items[3].item_id == ITEM_THRUSTER_PACK) {
            var_f22_2 = PER_SEC(5);
        }
        var_f23 = 0.72f;
        temp_f1_12 = g_hero.glide_boost;
        if (g_hero.hover_active != 0) {
            var_f22_2 = PER_SEC_SQ(462);
            var_f23 = 0.98640007f;
        }
        if (temp_f1_12 != 0.0f) {
            var_f23 = temp_f1_12;
        }
        temp_s0_7 = g_hero.motion.velocity;
        sp110 = cam_get_view_space_height((s32) temp_s0_7);
        hero_resolve_stick_direction(var_f22_2, 0);
        hero_steer_heading(0, 0.025f, 0.3f, PER_SEC(DEG(720)));
        hero_approach_speed(PER_SEC_SQ(15), PER_SEC_SQ(7));
        hero_compute_push_direction(99999.0f);
        hero_apply_mode_pose_offsets();
        cam_project_vector_onto_view_plane((s32) temp_s0_7, (s32) temp_s0_7);
        math_spring_float_to_goal((s32) &sp110, (s32) (&g_hero.glide_sink_vel), -var_f22_2 * var_f23, 0.025f, 0.3f, PER_SEC(17));
        hero_apply_mode_transform((s32) temp_s0_7, (s32) temp_s0_7, -sp110);
        temp_f12_5 = g_hero.motion.pos[2];
        if (temp_f12_5 < g_hero.smoothed_ground_z) {
            ApproachValue((s32) &g_hero.smoothed_ground_z, temp_f12_5, PER_SEC(4));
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
                hero_resolve_stick_direction(PER_SEC_SQ(357), 0);
            }
            hero_resolve_stick_direction(g_hero.air_stick_speed, 0);
        }
        if (g_hero.state.current == HERO_STATE_WATER_JUMP) {
            if (g_hero.state_timer == 0x14) {
                part_emit_hero_splash(3, 0x10, 1);
                if (g_ripple_surface != 0) {
                    RippleDisturb(g_ripple_surface, g_ripple_surface_data, 0, g_hero.motion.pos[0], g_hero.motion.pos[1], 0.4f, 0.35f);
                }
            }
            temp_f1_13 = g_hero.anim_frame;
            if ((temp_f1_13 >= 4.0f) && (temp_f1_13 <= 7.0f)) {
                EmitHeroRandomizedMotionEffects(7, 0, 0);
            }
        }
        temp_a2_5 = g_hero.takeoff_frame;
        temp_a1_8 = g_hero.state_timer;
        if (temp_a1_8 == temp_a2_5) {
            qcopy(g_hero.fall_look_point, g_hero.motion.pos);
        }
        if ((g_hero.frames_since_landing != 0) || ((temp_a1_8 < temp_a2_5) && (temp_v1_33 = g_hero.state.current, (temp_v1_33 != HERO_STATE_HIGH_JUMP)) && (temp_v1_33 != HERO_STATE_PACK_LONG_JUMP) && (temp_v1_33 != HERO_STATE_JUMP_12) && (temp_v1_33 != HERO_STATE_WALL_JUMP) && (temp_v1_33 != HERO_STATE_LEDGE_JUMP) && (temp_v1_33 != HERO_STATE_JUMP_137) && (temp_v1_33 != HERO_STATE_CLANK_LEDGE_JUMP))) {
            if (g_hero.jump_from_ice != 0) {
                hero_steer_reference_point();
                if ((g_hero.state.current == HERO_STATE_PACK_JUMP) && (g_hero.state_timer < 0xA) && (g_hero.motion.forward_speed < PER_SEC(7))) {
                    g_hero.motion.velocity[0] = (f32) (g_hero.motion.velocity[0] + (FastCos(g_hero.motion.rot[2]) * PER_SEC_SQ(42)));
                    g_hero.motion.velocity[1] = (f32) (g_hero.motion.velocity[1] + (FastSin(g_hero.motion.rot[2]) * PER_SEC_SQ(42)));
                    qcopy(g_hero.motion.resolved_velocity_xy, g_hero.motion.velocity);
                }
            } else {
                hero_steer_heading(0, 0.015f, 0.2f, PER_SEC(DEG(860)));
                temp_f20_16 = g_hero.ground_speed;
                if ((u8) g_hero.frames_since_landing >= 2U) {
                    g_hero.ground_speed = (f32) (temp_f20_16 * 0.4f);
                }
                if (g_hero.locked_on != 0) {
                    hero_compute_push_direction(g_hero.lock_yaw);
                } else {
                    hero_compute_push_direction(99999.0f);
                }
                g_hero.ground_speed = temp_f20_16;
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
                hero_build_move_impulse(0.5f, PER_SEC(2));
                if (g_hero.state.current == HERO_STATE_RUN_JUMP) {
                    temp_v1_34 = g_hero.state_timer;
                    if (temp_v1_34 < (g_hero.takeoff_frame + 4)) {
                        cam_offset_point_by_side_direction((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, (f32) temp_v1_34 * PER_SEC_SQ(16));
                    }
                }
                if (g_hero.state.current == HERO_STATE_PACK_JUMP) {
                    temp_v1_35 = g_hero.state_timer;
                    if (temp_v1_35 < 0x22) {
                        cam_offset_point_by_side_direction((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, (f32) temp_v1_35 * PER_SEC_SQ(53));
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
                temp_s0_8 = g_hero.motion.velocity;
                var_f0_11 = vec_length_xy((s32) temp_s0_8);
                if (var_f0_11 > PER_SEC(3.7f)) {
                    var_f0_11 = PER_SEC(3.7f);
                }
                vec_set_length_xy((s32) temp_s0_8, (s32) temp_s0_8, var_f0_11);
            }
        }
        temp_f1_14 = g_hero.ground_z;
        temp_f2_7 = g_hero.smoothed_ground_z;
        if (temp_f2_7 < temp_f1_14) {
            temp_f0_29 = temp_f2_7 + PER_SEC(6);
            g_hero.smoothed_ground_z = temp_f0_29;
            if (temp_f1_14 < temp_f0_29) {
                g_hero.smoothed_ground_z = temp_f1_14;
            }
        }
        temp_f1_15 = g_hero.motion.pos[2];
        if (temp_f1_15 < g_hero.smoothed_ground_z) {
            g_hero.smoothed_ground_z = temp_f1_15;
        }
        if ((g_hero.takeoff_frame < g_hero.state_timer) && (cam_get_view_space_height((s32) g_hero.motion.velocity) < 0.001f) && ((g_hero.velocity_keys_active == 0) || (g_hero.state_timer > g_hero.velocity_keys_end_frame)) && ((g_hero.state.current != HERO_STATE_DOUBLE_JUMP) || (g_hero.state_timer >= 0x12))) {
            temp_f1_16 = g_hero.fall_gravity;
            g_hero.past_jump_apex = 1U;
            if (temp_f1_16 != 0.0f) {
                g_hero.jump_gravity = temp_f1_16;
            }
        }
        if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            hero_apply_mode_pose_offsets();
        }
        if (g_hero.vehicle_mode == HERO_AS_CLANK) {
            UpdateHeroMotionResponseParameters();
        }
        temp_v1_36 = g_hero.state.current;
        if ((temp_v1_36 == HERO_STATE_PACK_LONG_JUMP) || (temp_v1_36 == HERO_STATE_THRUSTER_JUMP)) {
            moby_trail_update((s32) (&g_hero.trail), (g_hero.state_timer < 0xD) ? 0 : 2);
        }
        if (g_hero.state.current == HERO_STATE_BOUNCE_JUMP) {
            moby_trail_update((s32) (&g_hero.trail), (g_hero.state_timer < 0xE) ? 0 : 2);
        }
        if (g_hero.state.current == HERO_STATE_PACK_LONG_JUMP) {
            if (g_hero.state_timer >= 9) {
                if (g_hero.anim_frame < 28.0f) {
                    hero_build_relative_point((s32)((VecQuad*)v0), 1, 0.8f, 0.0f, 0.3f);
                    temp_v0_17 = coll_process_hit(0.9f, (s32)((VecQuad*)v0), 0, (s32) g_hero.moby, 0);
                    if (temp_v0_17 != 0) {
                        FastVecScale((s32) ((VecQuad*)v10), (s32) g_hero.motion.displacement, 7.0f);
                        for (var_s0_2 = 0; var_s0_2 < temp_v0_17; var_s0_2++) {
                            if (moby_is_in_special_class_range(((s32 *)g_special_moby_table)[var_s0_2]) != 0) {
                                moby_queue_hit(((s32 *)g_special_moby_table)[var_s0_2], (s32) g_hero.moby, 0x10000, (s32) g_hero.motion.pos, (s32) ((VecQuad*)v10), 1.0f);
                            }
                        }
                    }
                }
            }
        }
        if ((g_hero.state.current == HERO_STATE_BURN_JUMP) && (g_hero.past_jump_apex == 0) && (g_hero.motion.velocity[2] > PER_SEC(1.5f))) {
            EmitHeroTimedEffects();
        }
        ApplyHeroGravityAndJumpMotion();
        ProbeHeroAirborneWallContact();
        break;
    case HERO_STATE_HURT:                                      /* switch 1 */
        var_f20_13 = cam_get_view_space_vector_length((s32)g_hero.motion.velocity);
        var_f0_12 = PER_SEC_SQ(4);
        if ((g_hero.air_frames == 0) && (g_hero.state_timer >= 0xB)) {
            var_f0_12 = PER_SEC_SQ(10);
        }
        var_f20_13 = var_f20_13 - var_f0_12;
        if (var_f20_13 < 0.0f) {
            var_f20_13 = 0.0f;
        }
        if (g_hero.on_magnet_ground != 0) {
            hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        }
        var_s0_3 = g_hero.motion.velocity;
        cam_set_view_space_vector_length((s32) var_s0_3, (s32) var_s0_3, var_f20_13);
        hero_apply_mode_transform((s32) var_s0_3, (s32) var_s0_3, 0.004f);
        break;
    case HERO_STATE_SURFACE_HURT:                                      /* switch 1 */
        qzero(g_drive_velocity_view);
        g_hero.motion.velocity[2] = -PER_SEC(23);
        break;
    case HERO_STATE_APPROACH_TARGET_POSE:                                      /* switch 1 */
        FastVecSub((s32)((VecQuad*)v0), (s32)g_hero.target_pose, (s32)g_hero.motion.pos);
        g_hero.motion.move_yaw = fast_arc_tan(v0[0], v0[1]);
        temp_f0_30 = vec_length_xy((s32)((VecQuad*)v0));
        if (temp_f0_30 > 0.2f) {
            g_hero.stick_magnitude = 1.0f;
            g_hero.motion.move_yaw = fast_arc_tan(v0[0], v0[1]);
            g_hero.target_speed = temp_f0_30;
            if (temp_f0_30 < g_hero_l20_speed_params[0][2]) {
                g_hero.target_speed = g_hero_l20_speed_params[0][1] * PER_SEC(1);
            } else {
                g_hero.target_speed = g_hero_l20_speed_params[1][1] * PER_SEC(1);
            }
            if (g_hero.vehicle_mode == HERO_AS_CLANK) {
                g_hero.target_speed = PER_SEC(0.9f);
            }
        } else {
            g_hero.stick_magnitude = 1.0f;
            g_hero.motion.move_yaw = (f32) g_hero.target_pose[3];
            g_hero.target_speed = 0.0f;
        }
        speed62 = 1.0f;
        if (g_hero.vehicle_mode == HERO_AS_HOLOGUISE) {
            hero_steer_heading(0, 0.03f, 0.3f, PER_SEC(DEG(320)));
        } else if (g_hero.vehicle_mode == HERO_AS_CLANK) {
            hero_steer_heading(0, 0.03f, 0.3f, DEG_PER_SEC(450));
        } else if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            hero_steer_heading(0, 0.03f, 0.3f, DEG_PER_SEC(450));
        }
        if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            hero_apply_mode_pose_offsets();
        }
        hero_approach_speed(speed62 * 0.005f, PER_SEC_SQ(20));
        hero_compute_push_direction(99999.0f);
        if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            hero_slide_along_wall(1);
        }
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.displacement, PER_SEC_SQ(25));
            hero_cancel_velocity_into_wall();
        } else {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, PER_SEC(0.9f));
        }
        {
            s32 found, k, m;
            qcopy(v10, g_hero.motion.body_center);
            found = coll_process_hit(g_hero.capsule_radius + 0.2f, (s32)((VecQuad*)v10), 0, (s32) g_hero.moby, 0);
            for (k = 0; k < found; k++) {
                m = ((s32 *)g_special_moby_table)[k];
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
        FastVecSub((s32)((VecQuad*)v0), (s32)g_hero.target_pose, (s32)g_hero.motion.pos);
        if (FastVecDot((s32)((VecQuad*)v0), (s32)g_hero.motion.momentum) < 0.0f) {
            vec_clear_128((s32)g_hero.motion.momentum);
        }
        vec_clear_128((s32)g_hero.motion.velocity);
        hero_shrink_vector_by_amount(PER_SEC_SQ(27));
        hero_slide_along_wall(0);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.target_pose - 0x1790, PER_SEC_SQ(25));
            hero_cancel_velocity_into_wall();
            break;
        }
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, PER_SEC(0.9f));
        break;
    case HERO_STATE_FIDGET:                                      /* switch 1 */
    case HERO_STATE_AT_TARGET_POSE:                                      /* switch 1 */
        vec_clear_128((s32)g_hero.motion.velocity);
        break;
    case HERO_STATE_QUICKSAND_STUCK:                                      /* switch 1 */
        vec_clear_128((s32)g_hero.motion.velocity);
        if (((f32) g_hero.sink_jump_count * 0.5f) < (g_hero.sink_surface_z - g_hero.motion.pos[2])) {
            g_hero.motion.velocity[2] = -PER_SEC_SQ(15);
        } else {
            g_hero.motion.velocity[2] = -PER_SEC(1);
        }
        break;
    case HERO_STATE_BURN_DEATH:                                      /* switch 1 */
        part_emit_hero_radial_particles();
        /* fallthrough */
    case HERO_STATE_DEADLY_GROUND_SINK:                                      /* switch 1 */
        vec_clear_128((s32)g_hero.motion.velocity);
        (*(f32*)((s8 *)((g_hero.motion.velocity)) + 8)) = -PER_SEC(1);
        break;
    case HERO_STATE_CLANK_BURN_DEATH:                                      /* switch 1 */
        vec_clear_128((s32)g_hero.motion.velocity);
        (*(f32*)((s8 *)((g_hero.motion.velocity)) + 8)) = -PER_SEC_SQ(21);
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
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, PER_SEC_SQ(25));
            hero_cancel_velocity_into_wall();
            break;
        }
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, PER_SEC(0.9f));
        break;
    case HERO_STATE_CLANK_ATTACK:                                      /* switch 1 */
        g_hero.target_speed = 0.0f;
        temp_v1_37 = &g_hero_l20_action_table[g_hero.attack_record];
        temp_a0_21 = (*(s32*)((s8 *)temp_v1_37 + 4));
        switch (temp_a0_21) {
        case 0:
            if (g_hero.anim_frame < 5.5f) {
                g_hero.target_speed = PER_SEC(3.5f);
            }
            break;
        case 1:
            if (g_hero.anim_frame < 5.5f) {
                g_hero.target_speed = PER_SEC(3.5f);
            }
            break;
        }
        if (g_hero.anim_changing == 0) {
            temp_f1_17 = g_hero.anim_frame;
            if ((f32) (*(s32*)((s8 *)temp_v1_37 + 0x1C)) <= temp_f1_17) {
                if (temp_f1_17 <= (f32) (*(s32*)((s8 *)temp_v1_37 + 0x20))) {
                    temp_s0_9 = (((*(s32*)((s8 *)temp_v1_37 + 4)) ^ 1) == 0) ? 0 : 2;
                    moby_transform_joint_to_world((s32) g_hero.moby, temp_s0_9, (s32) ((VecQuad*)v10));
                    moby_transform_joint_to_world((s32) g_hero.moby, temp_s0_9 | 1, (s32) ((VecQuad*)v20));
                    FastVecAdd((s32)((VecQuad*)v0), (s32) ((VecQuad*)v10), (s32) ((VecQuad*)v20));
                    FastVecScale((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), 0.5f);
                    coll_sweep_from_object((s32) g_hero.moby, (s32)((VecQuad*)v0), 0x10000, 0.25f, 1.0f, 1.0f, 0, 1, 0);
                }
            }
        }
        ApproachValue((s32)&g_hero.anim_speed, 1.0f, 0.2f);
        if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
            g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
            hero_steer_heading(0, 0.05f, 0.2f, DEG_PER_SEC(970));
        } else {
            hero_l00_select_aim_target(5.0f, DEG(45), DEG(45));
        }
        hero_approach_speed(PER_SEC_SQ(37), PER_SEC_SQ(28));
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
            g_hero.motion.velocity[2] = (f32) (g_hero.motion.displacement[2] - PER_SEC_SQ(25));
            hero_cancel_velocity_into_wall();
        } else {
            g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - PER_SEC(0.9f));
        }
        hero_try_surface_push_response(0.7f, 0.0f, 0.3f);
        break;
    case HERO_STATE_CLANK_GLIDE:                                      /* switch 1 */
        hero_resolve_stick_direction(PER_SEC(2), 0);
        hero_steer_heading(0, 0.04f, 0.2f, DEG_PER_SEC(500));
        hero_approach_speed(PER_SEC_SQ(15), PER_SEC_SQ(7));
        hero_compute_push_direction(99999.0f);
        cam_project_vector_onto_view_plane((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity);
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.024000002f);
        break;
    case HERO_STATE_CLANK_SLIP:                                      /* switch 1 */
        g_hero.motion.move_yaw = (f32) g_hero.downhill_yaw;
        g_hero.target_speed = PER_SEC(5.5f);
        ApproachHeroVelocity(PER_SEC_SQ(25));
        var_f12_16_u2 = 0.005f;
        var_a1_5_u2 = g_hero.motion.resolved_velocity_z;
        hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32) var_a1_5_u2, var_f12_16_u2);
        break;
    case HERO_STATE_CLANK_FALL:                                      /* switch 1 */
        hero_resolve_stick_direction(PER_SEC(3), 0);
        if (g_hero.move_lock_timer == 0) {
            hero_update_airborne_steering();
        }
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0033333334f);
        if (g_hero.motion.velocity[2] < -PER_SEC(10)) {
            g_hero.motion.velocity[2] = -PER_SEC(10);
        }
        break;
    case 0x44:                                      /* switch 1 */
        if (g_hero.motion.velocity[2] > 0.0f) {
            hero_start_pose_offset(0.0f, PER_SEC(DEG(720)), 0.0f);
        }
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, PER_SEC_SQ(20));
        break;
    case HERO_STATE_CLANK_RUN:                                      /* switch 1 */
    case 0x4C:                                      /* switch 1 */
        hero_resolve_stick_direction(PER_SEC(3), 0);
        var_f14 = PER_SEC(DEG(570));
        var_f12_21 = 0.033f;
        if (g_hero.run_quick_turn != 0) {
            var_f14 = PER_SEC(DEG(670));
            var_f12_21 = 0.037f;
        }
        hero_steer_heading(0, var_f12_21, 0.15f, var_f14);
        hero_approach_speed(0.005f, PER_SEC_SQ(20));
        if (g_hero.motion.flat_speed < PER_SEC_SQ(42)) {
            g_hero.run_turning = 1U;
            if ((math_fabs(g_hero.motion.yaw_error) > DEG(100)) && (g_hero.stick_magnitude > 0.8f)) {
                g_hero.run_quick_turn = 1U;
            }
        }
        temp_f20_18 = ReadPadFloatHistory(0);
        if ((FastDiffRots(temp_f20_18, ReadPadFloatHistory(2)) > DEG(150)) && (math_fabs(g_hero.motion.yaw_error) > DEG(70)) && (g_hero.stick_magnitude > 0.8f)) {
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
                var_f2_4 = PER_SEC(3) - (math_fabs(g_hero.motion.yaw_error) * 0.02122066f);
                if (var_f2_4 < 0.0f) {
                    var_f2_4 = 0.0f;
                }
                if (var_f2_4 < g_hero.target_speed) {
                    g_hero.target_speed = var_f2_4;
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
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, PER_SEC_SQ(25));
            hero_cancel_velocity_into_wall();
        } else {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, PER_SEC(0.9f));
        }
        break;
    case HERO_STATE_CLANK_HURT:                                      /* switch 1 */
        temp_f12_6 = vec_length_xy((s32)g_hero.motion.velocity);
        if (g_hero.air_frames != 0) {
            temp_f12_6 = temp_f12_6 * 0.99f;
        } else {
            temp_f12_6 = temp_f12_6 * 0.92f;
        }
        clamp_vec_length_xy((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, temp_f12_6);
        temp_v1_38 = ((void*)g_hero.motion.velocity) - 0xF0;
        (*(s32*)((s8 *)temp_v1_38 + 0xF8)) = 0;
        if ((*(s16*)((s8 *)temp_v1_38 + 0x34E)) != 0) {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.resolved_velocity, PER_SEC_SQ(22));
        } else {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.004f);
        }
        break;
    case HERO_STATE_CLANK_LEDGE_SHIMMY_YAW_PLUS_90:                                      /* switch 1 */
    case HERO_STATE_CLANK_LEDGE_SHIMMY_YAW_MINUS_90:                                      /* switch 1 */
        g_hero.anim_speed = 1.3f;
        FastVecSub((s32)g_hero.motion.move_dir, (s32)g_hero.ledge_hang_pos, (s32)g_hero.ledge_pull_pos);
        g_hero.motion.move_yaw = fast_arc_tan(g_hero.motion.move_dir[0], g_hero.motion.move_dir[1]);
        hero_steer_heading(0, 0.02f, 0.2f, DEG_PER_SEC(270));
        FastVecSub((s32) ((VecQuad*)v60), (s32)g_hero.ledge_hang_pos, (s32)g_hero.ledge_pull_pos);
        vec_clear_128((s32) g_hero.motion.velocity);
        if (g_hero.state.current == HERO_STATE_CLANK_LEDGE_SHIMMY_YAW_PLUS_90) {
            FastVecCross((s32) v40, (s32) g_hero.gravity_dir, (s32) ((VecQuad*)v60));
        } else {
            FastVecCross((s32) v40, (s32) ((VecQuad*)v60), (s32) g_hero.gravity_dir);
        }
        vec_scale_to_length((s32) v40, (s32) v40, 0.2f);
        FastVecAdd((s32) v50, (s32)g_hero.motion.pos, (s32) v40);
        if ((hero_find_ledge_grab((s32)g_hero.motion.pos, (s32)g_hero.motion.rot, 0) != 0) && (hero_find_ledge_grab((s32) v50, (s32)g_hero.motion.rot, (s32)((VecQuad*)v0)) != 0)) {
            FastVecSub((s32)g_hero.motion.velocity, (s32)((VecQuad*)v0), (s32)g_hero.motion.pos);
            vec_scale_to_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, g_hero_l20_speed_scale_table[FloatToInt(g_hero.anim_frame)] * 0.5f);
            break;
        }
        break;
    case HERO_STATE_RECEIVER_BOT_IDLE:                                      /* switch 1 */
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        if ((g_hero_hazard_flag == 0) && (g_hero.state.current != HERO_STATE_STAND_STILL)) {
            temp_s1_8 = g_hero.motion.velocity;
            hero_update_held_grab();
            hero_resolve_stick_direction(1.0f, 0);
            g_hero.target_speed = 0.0f;
            hero_approach_speed(0.0f, 0.0035f);
            vec_clear_128((s32) temp_s1_8);
            hero_slide_along_wall(0);
            if (g_hero.air_frames != 0) {
                hero_apply_mode_transform((s32) temp_s1_8, (s32) g_hero.motion.resolved_velocity_z, PER_SEC_SQ(25));
                hero_cancel_velocity_into_wall();
                break;
            }
            hero_apply_mode_transform((s32) temp_s1_8, (s32) temp_s1_8, PER_SEC(0.9f));
            break;
        }
        break;
    case HERO_STATE_RECEIVER_BOT_DYING:                                      /* switch 1 */
        if (g_hero.move_lock_timer < 0xA) {
            if (g_hero_hazard_flag == 0) {
                if (g_hero.state.current != HERO_STATE_STAND_STILL) {
                    g_hero.move_lock_timer = 0x28;
                    g_hero.state.control_mode = HERO_MODE_IDLE;
                    g_hero.camera_id = HERO_CAMERA_FOLLOW;
                    hero_exit_vehicle_mode_us2(0);
                    FadeToBlack(0x10);
                    g_hero.fall_fade_pending = 1;
                }
            }
        }
        break;
    case HERO_STATE_ATTACK_147:                                      /* switch 1 */
        if ((g_hero_hazard_flag == 0) && (g_hero.state.current != HERO_STATE_STAND_STILL)) {
            g_hero.target_speed = 0.0f;
            hero_approach_speed(PER_SEC_SQ(37), PER_SEC_SQ(28));
            hero_compute_push_direction(99999.0f);
            if (g_hero.air_frames != 0) {
                g_hero.motion.velocity[2] = (f32) (g_hero.motion.displacement[2] - PER_SEC_SQ(25));
                hero_cancel_velocity_into_wall();
            } else {
                g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - PER_SEC(0.9f));
            }
            hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
            if (shooter_update_ranged_attack((s32) temp_fp) != 0) {
                hero_l20_set_move_state_us2(HERO_STATE_RECEIVER_BOT_IDLE, 1);
            }
        }
        break;
    case HERO_STATE_RECEIVER_BOT_SLIP:                                      /* switch 1 */
        if ((g_hero_hazard_flag == 0) && (g_hero.state.current != HERO_STATE_STAND_STILL)) {
            g_hero.motion.move_yaw = g_hero.downhill_yaw;
            g_hero.target_speed = PER_SEC(5.5f);
            ApproachHeroVelocity(PER_SEC_SQ(25));
                    hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.005f);
            break;
        }
        break;
    case HERO_STATE_RECEIVER_BOT_FALL:                                      /* switch 1 */
        if ((g_hero_hazard_flag == 0) && (g_hero.state.current != HERO_STATE_STAND_STILL)) {
            hero_update_held_grab();
            hero_resolve_stick_direction(PER_SEC(5.75f), 0);
            if (g_hero.move_lock_timer == 0) {
                hero_update_airborne_steering();
            }
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0033333334f);
            if (g_hero.motion.velocity[2] < -PER_SEC(10)) {
                g_hero.motion.velocity[2] = -PER_SEC(10);
            }
        }
        break;
    case HERO_STATE_RECEIVER_BOT_RUN:                                      /* switch 1 */
        if ((g_hero_hazard_flag == 0) && (g_hero.state.current != HERO_STATE_STAND_STILL)) {
            hero_resolve_stick_direction(PER_SEC(5.75f), 0);
            hero_update_held_grab();
            if (g_hero.locked_on != 0) {
                hero_update_turn_from_anim();
            } else {
                g_hero.lock_yaw = (f32) g_hero.motion.rot[2];
                qcopy(g_hero.lock_dir, g_hero.rot_matrix);
                var_f14_2 = DEG_PER_SEC(370);
                var_f12_22 = 0.033f;
                if (g_hero.run_quick_turn != 0) {
                    var_f14_2 = PER_SEC(DEG(470));
                    var_f12_22 = 0.037f;
                }
                hero_steer_heading(0, var_f12_22, 0.15f, var_f14_2);
            }
            hero_approach_speed(0.005f, PER_SEC_SQ(20));
            if (g_hero.motion.flat_speed < PER_SEC_SQ(42)) {
                g_hero.run_turning = 1U;
                if ((math_fabs(g_hero.motion.yaw_error) > DEG(100)) && (g_hero.stick_magnitude > 0.8f)) {
                    g_hero.run_quick_turn = 1U;
                }
            }
            temp_f20_19 = ReadPadFloatHistory(0);
            if ((FastDiffRots(temp_f20_19, ReadPadFloatHistory(2)) > DEG(150)) && (math_fabs(g_hero.motion.yaw_error) > DEG(70)) && (g_hero.stick_magnitude > 0.8f)) {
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
                    var_f2_5 = PER_SEC(5.75f) - (math_fabs(g_hero.motion.yaw_error) * 0.02122066f);
                    if (var_f2_5 < 0.0f) {
                        var_f2_5 = 0.0f;
                    }
                    if (var_f2_5 < g_hero.target_speed) {
                        g_hero.target_speed = var_f2_5;
                    }
                }
            }
            if (g_hero.locked_on != 0) {
                hero_set_push_direction((s32) g_hero.lock_dir);
            } else {
                hero_set_push_direction((s32) g_hero.motion.move_dir);
            }
            hero_slide_along_wall(1);
            if (g_hero.air_frames != 0) {
                hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, PER_SEC_SQ(25));
                hero_cancel_velocity_into_wall();
                break;
            }
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, PER_SEC(0.9f));
            break;
        }
        break;
    case HERO_STATE_RECEIVER_BOT_HURT:                                      /* switch 1 */
        if ((g_hero_hazard_flag == 0) && (g_hero.state.current != HERO_STATE_STAND_STILL)) {
            temp_f12_7 = vec_length_xy((s32)g_hero.motion.velocity);
            if (g_hero.air_frames != 0) {
                temp_f12_7 = temp_f12_7 * 0.99f;
            } else {
                temp_f12_7 = temp_f12_7 * 0.92f;
            }
            clamp_vec_length_xy((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, temp_f12_7);
            temp_v1_39 = ((void*)g_hero.motion.velocity) - 0xF0;
            (*(s32*)((s8 *)temp_v1_39 + 0xF8)) = 0;
            if ((*(s16*)((s8 *)temp_v1_39 + 0x34E)) != 0) {
                hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.resolved_velocity, PER_SEC_SQ(22));
            } else {
                hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.004f);
            }
        }
        break;
    case HERO_STATE_CRANK:                                      /* switch 1 */
        if (g_hero.moby->next_seq == HERO_ANIM_CRANK) {
            hero_steer_heading(0, 0.137f, 0.25f, DEG_PER_SEC(700));
        } else {
            hero_steer_heading(0, 1.0f, 0.1f, DEG_PER_SEC(1400));
        }
        break;
    case 0x60:                                      /* switch 1 */
    case HERO_STATE_CUTSCENE:                                      /* switch 1 */
        vec_clear_128((s32)g_hero.motion.velocity);
        break;
    }
    if (sp114 != g_hero.state.step) {
        g_hero.step_frames = 0;
    }
    if (sp118 != temp_fp->next_seq) {
        g_hero.anim_seq_frames = 0;
    }
}
