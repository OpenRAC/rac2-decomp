#include "common.h"
#include "structs/moby_trail.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/camera.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/particles.h"
#include "game/audio.h"
#include "game/ui.h"
#include "enums/level.h"
#include "structs/camera.h"
#include "enums/hero_anim.h"
#include "structs/usage_stat.h"
#include "structs/moby.h"
#include "structs/voice.h"
#include "structs/weapon_row.h"
#include "structs/pad.h"
#include "structs/vector.h"
#include "enums/item_id.h"
#include "structs/hero_attack.h"
#include "structs/hero.h"

extern int moby_is_in_special_class_range(struct Moby *moby);
extern void moby_trail_start(void *target, struct MobyTrail *object);
extern void moby_trail_update(int, int);

#define M2C_BITWISE(type, expr) ((type)(expr))
extern char g_drive_velocity_view[];
extern UsageStat g_progress_statistics[];
extern u32 g_frame_counter MACRO_ADDR;
extern s32 g_current_map_index MACRO_ADDR;
extern u8 g_status_flag_b[0x40] MACRO_ADDR;
extern u8 g_hero_override_flag MACRO_ADDR;
extern f32 g_hero_walk_speed_ranges_l01[][4] MACRO_ADDR;
extern s32 g_spherical_world_l01 MACRO_ADDR;
extern u8 g_hero_state_machine_table_l01[];
extern CameraSystem g_camera_l01;
extern u8 g_nearby_mobys_l01[];
extern HeroEase g_hero_joint_eases_l01[];
extern HeroAttack g_hero_state_params_l01[];
extern s32 coll_process_hit(f32, s32, s32, s32, s32);
extern void make_hit_descriptor(s32, s32, s32, f32, s32);
extern void moby_queue_hit(s32, s32, s32, s32, s32, f32);
extern void pad_clamp_stick_to_unit_range(s32, s32, f32);
extern float AdjustHeroAnimationSpeedForTargetFrame(f32, f32, f32, f32);
extern void hero_start_pose_offset(f32, f32, f32);
extern void EmitHeroRandomizedMotionEffects_pal(s32, s32, s32);
extern void ProbeHeroAirborneWallContact_pal(void);
extern s32 ProbeLedgeGrab_pal(s32, s32, s32);
extern s32 hero_slot_item_id(s32);
extern void hero_update_turn_from_anim_pal(void);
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
extern void UpdateHeroVelocityForState_pal(void);
extern void hero_select_aim_target_l00(f32, f32, f32);
extern void hero_apply_mode_pose_offsets_pal(void);
extern void hero_apply_mode_pose_offsets_pal(void);
extern void UpdateHeroLeanAndSwayParameters(void);
extern void hero_shrink_vector_by_amount(f32);
extern f32 hero_get_direction_angle_delta(s32, s32);
extern s32 hero_play_sound(s32, s32);
extern void hero_try_surface_push_response(f32, f32, f32);
extern void part_emit_effects_at_nearby_mobys_pal(s32, s32);
extern void hero_setup_attached_object_transform_pal(void);
extern s32 hero_try_start_grab_pal(void);
extern void set_hero_animation_pal(s32, s32, f32);
extern void hero_apply_mode_transform(s32, s32, f32);
extern void hero_build_relative_point(s32, s32, f32, f32, f32);
extern void hero_apply_mode_transform_reversed(s32, s32, f32);
extern void moby_trail_add_copy(s32, s32, s32, f32);
extern void UpdateHeroAimTarget(f32, f32, f32);
extern s32 hero_get_weapon_anim_id(s32);
extern void ClipHeroVelocityAgainstWall_pal(s32);
extern s32 g_hero_sound_flag_2;
extern char g_impact_effect_data_alt[] MACRO_ADDR;
extern void moby_raise_state_to_8_l00();
extern void moby_raise_state_to_eight_copy();

/* Runs the hero's per-frame logic for whichever action the hero is in (idle, run, jump, swing and so on) (PAL copy). */
void hero_update_state_machine_l01_pal(void) {
    f32 speed62;
    s32 lim67;
    s32 *cnt32;
    f32 work_vec0[4] __attribute__((aligned(16)));
    f32 work_vec1[4] __attribute__((aligned(16)));
    f32 work_vec2[8] __attribute__((aligned(16)));
    f32 hit_point[4] __attribute__((aligned(16)));
    f32 probe_point[4] __attribute__((aligned(16)));
    f32 work_vec5[4] __attribute__((aligned(16)));
    f32 stick_turn;
    f32 k03;
    s32 next_anim_id;
    s32 next_anim_blend;
    f32 accel;
    void *impulse_vec;
    void* var_v0_3_u2;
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
    s32 early_frame;
    s32 late_frame;
    s32 middle_frame;
    s32 follower_mode;
    f32 k02;
    s32 cntA40;

    f32 spE0;
    f32 spE4;
    f32 spE8;
    f32 spEC;
    f32 spF0;
    f32 spF4;
    f32 vertical_speed;
    s32 spFC;
    f32 sp100;
    s32 sp104;
    f32 sp108;
    f32 sp10C;
    f32 glide_vertical_speed;
    s32 entry_state_counter;
    s32 entry_anim_id;
    s32 sp11C;
    f32 temp_f0;
    f32 temp_f0_10;
    f32 temp_f0_11;
    f32 temp_f0_12;
    f32 temp_f0_13;
    f32 target_range;
    f32 probe_y;
    f32 temp_f0_16;
    f32 probe_y_right;
    f32 temp_f0_18;
    f32 probe_y_left;
    f32 half_lean;
    f32 temp_f0_21;
    f32 fall_speed;
    f32 temp_f0_23;
    f32 temp_f0_24;
    f32 temp_f0_25;
    f32 temp_f0_26;
    f32 temp_f0_27;
    f32 temp_f0_28;
    f32 raised_z;
    f32 temp_f0_2;
    f32 target_distance;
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
    f32 vertical_speed_2;
    f32 hero_z;
    f32 temp_f12_6;
    f32 temp_f12_7;
    f32 temp_f1;
    f32 temp_f1_10;
    f32 temp_f1_11;
    f32 sink_ratio_override;
    f32 temp_f1_13;
    f32 floor_z;
    f32 current_z;
    f32 temp_f1_16;
    f32 temp_f1_17;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 height_above_floor;
    f32 attack_clock;
    f32 abs_target_angle;
    f32 new_speed;
    f32 temp_f20;
    f32 temp_f20_10;
    f32 old_heading;
    f32 turn_lean;
    f32 temp_f20_13;
    f32 temp_f20_14;
    f32 temp_f20_15;
    f32 saved_move_speed;
    f32 temp_f20_17;
    f32 temp_f20_18;
    f32 temp_f20_19;
    f32 temp_f20_2;
    f32 temp_f20_3;
    f32 temp_f20_4;
    f32 temp_f20_5;
    f32 temp_f20_6;
    f32 temp_f20_7;
    f32 distance_gap;
    f32 recent_stick_angle;
    f32 temp_f21;
    f32 temp_f21_2;
    f32 temp_f21_3;
    f32 temp_f22;
    f32 probe_angle;
    f32 temp_f22_3;
    f32 temp_f24;
    f32 temp_f2;
    f32 abs_turn;
    f32 abs_turn_2;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 height_above_floor_2;
    f32 tracked_z;
    f32 temp_f3;
    f32 var_f0;
    f32 damping_scale;
    f32 var_f0_11;
    f32 slow_step;
    f32 var_f0_13;
    f32 var_f0_14;
    f32 var_f0_15;
    f32 var_f0_2;
    f32 abs_turn_to_target;
    f32 stop_distance;
    f32 angle_to_target;
    f32 var_f0_6;
    f32 var_f0_7;
    f32 var_f0_8;
    f32 var_f0_9;
    f32 rate_scale;
    f32 var_f12_10;
    f32 var_f12_11;
    f32 distance_to_target;
    f32 var_f12_14;
    f32 chase_scale;
    f32 var_f12_16;
    f32 var_f12_17;
    f32 var_f12_18;
    f32 approach_rate;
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
    f32 speed_ratio;
    f32 turn_factor;
    f32 speed_keep;
    f32 var_f1_4;
    f32 var_f1_5;
    f32 decel_rate;
    f32 var_f20_10;
    f32 var_f20_11;
    f32 var_f20_12;
    f32 horizontal_speed;
    f32 var_f20_2;
    f32 var_f20_3;
    f32 var_f20_4;
    f32 max_fall_speed;
    f32 signed_turn_to_target;
    f32 accel_scale;
    f32 decel;
    f32 var_f20_9;
    f32 rise_speed;
    f32 var_f21_2;
    f32 reach;
    f32 roll_step;
    f32 var_f21_5;
    f32 turn_step;
    f32 var_f21_7;
    f32 max_chase_scale;
    f32 glide_speed;
    f32 sink_ratio;
    f32 var_f2;
    f32 speed_cap;
    f32 lean;
    f32 var_f2_4;
    f32 var_f2_5;
    s16 launch_frame;
    s32 temp_v0_4;
    s16 temp_v0_8;
    s32 temp_v1_10;
    s32 temp_v1_9;
    s32 temp_a0_21;
    s32 turn_anim_id;
    s32 temp_a0_5;
    s32 temp_a0_7;
    s32 temp_a0_8;
    s32 temp_a0_9;
    s32 temp_a1_3;
    Moby *target_moby;
    Moby *lunge_target_moby;
    s32 temp_a1_7;
    s32 frames_in_state;
    s32 temp_a2;
    s32 temp_a2_2;
    s32 voice_index;
    s32 voice_index_2;
    s32 temp_s0_5;
    s32 temp_s0_9;
    s32 temp_s7;
    s32 temp_v0;
    s32 hit_count;
    s32 temp_v0_13;
    s32 temp_v0_14;
    s32 temp_v0_15;
    s32 temp_v0_16;
    s32 hit_count_2;
    s32 temp_v0_2;
    s32 temp_v1_12;
    s32 temp_v1_14;
    s32 temp_v1_16;
    s32 state_frames;
    s32 attack_kind;
    s32 attack_kind_2;
    s32 state_frames_2;
    s32 temp_v1_23;
    s32 state_frames_3;
    s32 map_index;
    s32 frames_state9;
    s32 frames_state10;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 temp_v1_7;
    s32 temp_v1_8;
    s32 var_a0;
    s32 var_a0_10;
    s32 var_a0_11;
    s32 button_held;
    s32 velocity_addr;
    s32 var_a0_4;
    s32 var_a0_5;
    s32 var_a0_8;
    s32 can_aim;
    s32 var_a1_2;
    s32 var_a2;
    s32 i;
    s32 j;
    s32 var_s1;
    s32 force_lunge_speed;
    s32 turn_within_limit;
    s32 var_s7;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_4;
    s32 var_v0_5;
    s32 map_index_2;
    s32 var_v0_7;
    s32 table_offset;
    s32 var_v1;
    s32 var_v1_2;
    s32 can_aim_2;
    s32 speed_table;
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
    u32 state_2;
    u32 state_3;
    u32 state_4;
    u32 var_a1_3;
    u8 temp_a0_14;
    u8 anim_id;
    u8 temp_v1_25;
    u8 var_a0_6;
    void* temp_a0_10;
    void* temp_a0_11;
    void* temp_a0_12;
    void* temp_a0_13;
    void* temp_a0_15;
    VoicePoolRow *temp_a0_16;
    VoicePoolRow *voice_2;
    Moby *hero_moby;
    void* temp_a0_6;
    void* temp_a1;
    Moby *mount_moby;
    void* temp_a1_6;
    Moby *entry_hero_moby;
    void* hero7C;
    f32 turn24;
    f32 gauge_angle;
    f32 min2B;
    void* heroA30;
    void* temp_s0;
    void* temp_s0_2;
    void* temp_s0_3;
    MobyTrail *trail_history;
    void* temp_s0_6;
    void* temp_s0_7;
    void* temp_s0_8;
    void* temp_s1;
    void* temp_s1_2;
    void* temp_s1_3;
    void* temp_s1_4;
    HeroMotion *temp_s1_5;
    HeroMotion *position_2;
    void* temp_s1_7;
    void* temp_s1_8;
    void* temp_s2;
    void* temp_s2_2;
    HeroAttack *attack_timing;
    Moby *held_moby;
    void* temp_s2_5;
    void* temp_s4;
    void* temp_s4_2;
    void* temp_s5;
    void* temp_v0_10;
    void* temp_v0_5;
    void* temp_v0_6;
    void* temp_v0_7;
    void* temp_v0_9;
    Moby *current_hero_moby;
    void* temp_v1_17;
    void* temp_v1_32;
    void* temp_v1_37;
    void* temp_v1_38;
    void* temp_v1_39;
    void* var_a0_13;
    void* var_a0_7;
    void* var_a1_5;
    void* var_s0_3;
    void* var_s1_5;
    void* var_v0_3;

    entry_state_counter = g_hero.state.step;
    entry_hero_moby = g_hero.moby;
    entry_anim_id = (s32) entry_hero_moby->next_seq;
    switch (g_hero.state.current) {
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
        hero_build_move_impulse(0.5f, PAL_SPEED(PER_SEC(2)));
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        hero_resolve_stick_direction(1.0f, 0);
        temp_v1 = g_hero.state.current;
        if ((temp_v1 == HERO_STATE_LOOK) || (temp_v1 == HERO_STATE_LOOK_WITH_WEAPON)) {
            if (g_hero.hide_hero != 0) {
                (*(VecQuad*)work_vec0) = 0;
                work_vec0[0] = 1.0f;
                matrix_mul_vec3((s32) g_hero.motion.move_dir, (s32)((VecQuad*)work_vec0), (s32)g_camera_l01.matrix[0]);
                g_hero.motion.move_yaw = g_camera_l01.rot[2];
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
            if ((g_hero.stick_magnitude > 0.2f) || (anim_id = g_hero.moby->next_seq, (anim_id == 0xE)) || (anim_id == 0xF)) {
                if (g_hero.state.current == HERO_STATE_CROUCH) {
                    hero_steer_heading(0, PAL_ACCEL(0.002f), PAL_ACCEL(0.07f), 0.13962635f);
                }
                if (math_fabs(g_hero.motion.yaw_rate) > 0.0069813184f) {
                    turn_anim_id = g_hero.motion.yaw_rate < 0.0f;
                    turn_anim_id += 0xE;
                    if (g_hero.moby->next_seq != turn_anim_id) {
                        set_hero_animation_pal(turn_anim_id, 0, 4.0f);
                    }
                    temp_f0 = math_fabs(g_hero.motion.yaw_rate) * 12.564863f;
                    g_hero.anim_speed = temp_f0;
                    if (temp_f0 < 0.55f) {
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
            state_4 = g_hero.state.current;
            g_hero.target_speed = 0.0f;
            if (state_4 == HERO_STATE_STOP) {
                rate_scale = g_hero.motion.move_slope + 1.0f;
                if (rate_scale > 1.0f) {
                    rate_scale = 1.0f;
                }
                hero_moby = g_hero.moby;
                decel_rate = rate_scale * 0.0108f;
                g_hero.stop_decel = decel_rate;
                if (hero_moby->seq == hero_moby->next_seq) {
                    speed_ratio = g_hero.motion.flat_speed / decel_rate;
                    if ((speed_ratio > 4.0f) && ((f32) hero_moby->next_frame < 5.5f)) {
                        AdjustHeroAnimationSpeedForTargetFrame(13.0f, speed_ratio, 0.5f, -1.0f);
                        if (g_hero.anim_speed > 1.1f) {
                            g_hero.anim_speed = 1.1f;
                        }
                    } else if ((f32) g_hero.moby->next_frame > 6.5f) {
                        g_hero.anim_speed = 1.0f;
                    }
                }
            } else if (state_4 == HERO_STATE_CROUCH) {
                decel_rate = 0.0108f;
            } else {
                decel_rate = PAL_ACCEL(PER_SEC_SQ(17.7f));
            }
            hero_approach_speed(0.0f, decel_rate);
            vec_clear_128((s32)g_hero.motion.velocity);
            hero_shrink_vector_by_amount(decel_rate);
            if ((g_hero.on_magnet_ground != 0) && (g_status_flag_b[3] != 0)) {
                velocity_addr = g_hero.motion.velocity;
                if (g_hero.ground_distance > 0.2f) {
                    hero_apply_mode_transform(velocity_addr, velocity_addr + 0x30, 0.0088f);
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
                    hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, PAL_ACCEL(PER_SEC_SQ(25)));
                    hero_cancel_velocity_into_wall_pal();
                }
            }
        break;
    case HERO_STATE_BIKE_85:
        mount_moby = g_hero.ship_moby;
        qcopy(g_hero.motion.pos, mount_moby->position);
        qcopy(g_hero.motion.rot, mount_moby->rot);
        break;
    case HERO_STATE_WAIT_FOR_ITEM_RELEASE_THEN_IDLE:
        next_anim_id = -1;
        next_anim_blend = 0;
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
        if ((next_anim_id != -1) && (g_hero.moby->seq != HERO_ANIM_ITEM_RELEASE)) {
            set_hero_animation_pal(next_anim_id, 0, (f32) next_anim_blend);
        } else {
            current_hero_moby = g_hero.moby;
            if ((current_hero_moby->anim_flags & 2) && (current_hero_moby->seq == 0x36)) {
                set_hero_animation_pal(hero_get_weapon_anim_id(0), 0, 4.0f);
            }
        }
        break;
    case HERO_STATE_WRENCH_SLAM:
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_state_params_l01[g_hero.attack_record].end_frame)) {
            g_hero.items[0].timer = 2;
        }
        g_hero.target_speed = 0.0f;
        force_lunge_speed = 0;
        if ((*(s64 *)&g_hero.ground_type & (0xFFFFULL << 40)) || (g_hero.on_deadly_ground != 0) || (g_hero.ground_distance > 4.0f)) {
            force_lunge_speed = 1;
        }
        target_moby = g_hero.melee_target;
        if (target_moby != 0) {
            FastVecSub((s32)((VecQuad*)work_vec0), (int)target_moby->position, (s32) g_hero.motion.pos);
            target_range = cam_get_view_space_vector_length((s32)((VecQuad*)work_vec0));
            if (((target_range > 2.0f) && (target_range < 5.0f)) || (force_lunge_speed != 0)) {
                g_hero.target_speed = PAL_SPEED(0.075f);
            }
            hero_approach_speed(PAL_ACCEL(PER_SEC_SQ(25)), PAL_ACCEL(PER_SEC_SQ(25)));
            vec_scale_to_length((s32) ((VecQuad*)work_vec1), (s32)((u8 *)&g_hero), g_hero.ground_speed);
            cam_set_view_space_vector_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0f);
            FastVecAdd((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, (s32) ((VecQuad*)work_vec1));
        } else {
            if ((force_lunge_speed != 0) && (g_hero.state_timer < 0x3a)) {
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
            hero_select_aim_target_l00(8.0f, DEG(60), DEG(60));
        }
        height_above_floor = g_hero.ground_distance;
        rise_speed = 0.15400001f;
        if (height_above_floor > 2.25f) {
            rise_speed = 0.07700001f;
        } else if (height_above_floor > 1.8f) {
            rise_speed = 0.10780001f;
        }
        if ((g_hero.anim_changing == 0) && (g_hero.anim_frame > 23.5f) && (g_hero.motion.displacement[2] < 0.0f) && (g_hero.air_frames != 0)) {
            qcopy(work_vec0, g_hero.motion.pos);
            hero_apply_mode_transform_reversed((s32)((VecQuad*)work_vec0), (s32)((VecQuad*)work_vec0), -0.5f);
            vec_scale_to_length((s32) (VecQuad*)work_vec1, (s32)((u8 *)&g_hero), 2.0f);
            make_hit_descriptor((s32) ((VecQuad*)work_vec2), (s32) g_hero.moby, 0x10000, 2.0f, (s32) (VecQuad*)work_vec1);
            work_vec2[3] = 5627.925f;
            (*(u8*)((u8*)work_vec2+0x19)) = 1;
            (*(u16*)((u8*)work_vec2+0x1A)) = 0x47;
            (*(u8*)((u8*)work_vec2+0x18)) = 0;
            coll_process_hit(0.4f, (s32)((VecQuad*)work_vec0), 0x10, (s32) g_hero.moby, (s32) ((VecQuad*)work_vec2));
        }
        if (math_is_below_plane_within_depth(25.7f) != 0) {
            actuator_play_pattern(0x19);
            g_hero.item_hold_up_timer = 0x2a;
            if (g_hero_override_flag != 0) {
                g_camera_l01.shake[2].amplitude = 0.1f;
                g_camera_l01.shake[2].frames = 0x19;
                g_hero.charge_hit_timer = 0x1d;
                g_camera_l01.shake[0].frames_max = 0;
            }
        }
        state_frames = g_hero.state_timer;
        middle_frame = 0xc;
        if (state_frames < 7) {
            temp_s0_2 = g_hero.motion.velocity;
            vertical_speed = cam_get_view_space_height((s32) temp_s0_2);
            ApproachValue((s32) &vertical_speed, rise_speed, PAL_SPEED(0.05f));
            cam_set_view_space_height((s32) temp_s0_2, (s32) temp_s0_2, vertical_speed);
        } else if (state_frames > middle_frame) {
            temp_s1_4 = g_hero.motion.velocity;
            hero_apply_mode_transform((s32) temp_s1_4, (s32) temp_s1_4, 0.052f);
            if (cam_get_view_space_height((s32) temp_s1_4) < 0.0f) {
                g_hero.slam_descending = 1.0f;
            }
            max_fall_speed = -0.74000007f;
            if (g_spherical_world_l01 != 0) {
                max_fall_speed = -PAL_SPEED(PER_SEC(70));
            }
            if (cam_get_view_space_height((s32) temp_s1_4) < max_fall_speed) {
                cam_set_view_space_height((s32) temp_s1_4, (s32) temp_s1_4, max_fall_speed);
            }
        }
        break;
    case HERO_STATE_WRENCH_THROW:
    case HERO_STATE_AIMED_ATTACK:
        g_hero.target_speed = 0.0f;
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_state_params_l01[g_hero.attack_record].end_frame)) {
            g_hero.items[0].timer = 2;
        }
        var_a0_8 = (g_hero.state.prev == HERO_STATE_LOOK) && (g_hero.state.prev_timer >= 0x12);
        if (var_a0_8 == 0) {
            if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
                turn_within_limit = 0;
                if (g_hero.gravity_mode != HERO_GRAVITY_WORLD_DOWN) {
                    temp_s0_3 = g_hero.melee_target_dir;
                    signed_turn_to_target = hero_get_direction_angle_delta((s32) temp_s0_3, 0);
                    abs_turn_to_target = hero_get_direction_angle_delta((s32) temp_s0_3, 1);
                } else {
                    signed_turn_to_target = fast_subtract_rotations(g_hero.attack_target_yaw, g_hero.motion.rot[2]);
                    abs_turn_to_target = math_shortest_angle_delta(1, g_hero.attack_target_yaw, g_hero.motion.rot[2]);
                }
                if (abs_turn_to_target < DEG(250)) {
                    turn_within_limit = 1;
                }
                if (signed_turn_to_target > 0.0f) {
                    g_hero.anim_speed = (f32) (1.0f / (abs_turn_to_target + 1.0f));
                }
                g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
                qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
                if (turn_within_limit != 0) {
                    hero_steer_heading(1, PAL_ACCEL(0.057f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(970)));
                } else {
                    hero_steer_heading(0, PAL_ACCEL(0.057f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(970)));
                }
            } else {
                    can_aim = 1;
                    if ((g_hero.state.current == HERO_STATE_AIMED_ATTACK) && (g_hero.state_timer >= 0xa)) {
                        can_aim = 0;
                    } else if ((g_hero.anim_changing == 0) && (g_hero.anim_frame > 6.0f)) {
                        can_aim = 0;
                    }
                    if (can_aim != 0) {
                        if (g_hero.state.current == HERO_STATE_WRENCH_THROW) {
                            hero_select_aim_target_l00(14.0f, DEG(30), DEG(45));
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
    case HERO_STATE_WRENCH_COMBO:
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_state_params_l01[g_hero.attack_record].hit_end_frame)) {
            g_hero.items[0].timer = 2;
        }
        lunge_target_moby = g_hero.melee_target;
        g_hero.target_speed = 0.0f;
        attack_timing = &g_hero_state_params_l01[g_hero.attack_record];
        if (((s32)lunge_target_moby != 0) && (g_hero.state_timer < 3)) {
            temp_s1_5 = &g_hero.motion;
            distance_to_target = vec_distance_xy((int)lunge_target_moby->position, (s32)temp_s1_5);
            if (g_spherical_world_l01 != 0) {
                distance_to_target = fast_vec_dist(g_hero.melee_target->position, (s32)temp_s1_5);
            }
            distance_to_target = distance_to_target - 0.5f;
            if (distance_to_target < 0.0f) {
                distance_to_target = 0.0f;
            }
            attack_kind = (attack_timing->swing);
            if (attack_kind == 0) {
                stop_distance = 0.75f;
                reach = 0.8f;
                max_chase_scale = 4.0f;
            } else if (attack_kind == 1) {
                stop_distance = 0.6f;
                reach = 1.7f;
                max_chase_scale = 4.0f;
            } else {
                stop_distance = 1.3f;
                reach = 1.7f;
                max_chase_scale = 1.9f;
            }
            distance_gap = distance_to_target - stop_distance;
            if (math_fabs(distance_gap) < (reach + 3.0f)) {
                chase_scale = distance_gap * PER_SEC_SQ(4000);
                if (max_chase_scale < chase_scale) {
                    chase_scale = max_chase_scale;
                }
                if (chase_scale > 1.0f) {
                    g_hero.speed_scale = chase_scale;
                }
            }
        }
        attack_kind_2 = (attack_timing->swing);
        switch (attack_kind_2) {
        case 0:
            if (g_hero.anim_frame < 18.0f) {
                g_hero.target_speed = g_hero.speed_scale * PAL_SPEED(PER_SEC(4.4f));
            }
            break;
        case 1:
            attack_clock = g_hero.anim_frame;
            if ((g_hero.anim_changing != 0) || (attack_clock < 9.0f)) {
                if (attack_clock > 8.0f) {
                    g_hero.target_speed = g_hero.speed_scale * 0.060000002f;
                } else if (attack_clock > 7.0f) {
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
            angle_to_target = hero_get_direction_angle_delta((s32)g_hero.melee_target_dir, 0);
        } else {
            angle_to_target = fast_subtract_rotations(g_hero.attack_target_yaw, g_hero.motion.rot[2]);
        }
        abs_target_angle = math_fabs(angle_to_target);
        if (((attack_timing->swing) == 1) && (angle_to_target > 0.0f)) {
            g_hero.anim_speed = (f32) (1.0f / (abs_target_angle + 1.0f));
        }
        g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
        qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
        hero_steer_heading(0, PAL_ACCEL(0.05f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(970)));
    } else {
        can_aim_2 = 1;
        if (((attack_timing->swing) == 1) && (g_hero.anim_changing == 0) && (g_hero.anim_frame > 7.0f)) {
            can_aim_2 = 0;
        }
        if (can_aim_2 != 0) {
            hero_select_aim_target_l00(5.0f, DEG(45), DEG(45));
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
            temp_a0_12 = g_hero.motion.velocity;
            hero_apply_mode_transform((s32) temp_a0_12, (s32) temp_a0_12, 0.0216f);
        }
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
            break;
    case HERO_STATE_WALL_BONK:
        ApproachValue((s32)&g_hero.ground_speed, 0.0f, PAL_ACCEL(0.006666667f));
        if (g_spherical_world_l01 != 0) {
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
    case HERO_STATE_WALLOPER_ATTACK:
        if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
            g_hero.motion.move_yaw = g_hero.attack_target_yaw;
            hero_steer_heading(0, PAL_ACCEL(0.05f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(970)));
        } else if (g_hero.state_timer < 3) {
            hero_select_aim_target_l00(11.0f, 0.8726647f, -1.0f);
        }
        early_frame = 0x8;
        late_frame = 0xF;
        state_frames_2 = g_hero.state_timer;
        g_hero.target_speed = 0.0f;
        if (state_frames_2 > early_frame) {
            if (state_frames_2 < 0xf) {
                g_hero.target_speed = PAL_SPEED(0.3f);
            }
        }
        if ((g_hero.state_timer == 7) && (g_hero.motion.platform_speed < PAL_SPEED(PER_SEC(20)))) {
            trail_history = &g_hero.trail;
            moby_trail_start((s32) g_hero.moby, (s32)trail_history);
            moby_trail_add_copy((s32)trail_history, 0x30, 2, 0.0f);
            moby_trail_add_copy((s32)trail_history, 0x17, 4, 0.0f);
            moby_trail_add_copy((s32)trail_history, 0xC, 6, 0.0f);
        }
        follower_mode = (g_hero.state_timer > late_frame) ? 5 : 0;
        moby_trail_update((s32) (&g_hero.trail), follower_mode);
        if (g_hero.state_timer > early_frame) {
            hero_approach_speed(PAL_ACCEL(PER_SEC_SQ(190)), PAL_ACCEL(0.025f));
        }
        if (g_hero.heading_locked != 0) {
            hero_compute_push_direction(g_hero.attack_target_yaw);
        } else {
            hero_compute_push_direction(99999.0f);
        }
        if (g_hero.state.current == HERO_STATE_WALLOPER_ATTACK) {
            state_frames_3 = g_hero.state_timer;
            if ((state_frames_3 > early_frame) && (state_frames_3 < 0x12)) {
                held_moby = g_hero.items[0].moby;
                if (held_moby != 0) {
                    position_2 = &g_hero.motion;
                    work_vec2[4] = 2.0f * FastCos(g_hero.motion.rot[2]);
                    work_vec2[5] = 2.0f * FastSin(g_hero.motion.rot[2]);
                    work_vec2[6] = 1.3f;
                    make_hit_descriptor((s32)((VecQuad*)work_vec0), (s32) g_hero.moby, 0x30000, 3.0f, (s32) ((VecQuad*)&work_vec2[4]));
                    (*(u8*)((u8*)work_vec1+9)) = 3;
                    work_vec0[3] = 5627.925f;
                    (*(u8*)((u8*)work_vec1+8)) = 0;
                    probe_angle = g_hero.motion.rot[2];
                    (*(u16*)((u8*)work_vec1+0xA)) = ((u16)held_moby->oclass);
                    hit_point[0] = FastCos(probe_angle) * 0.8f;
                    probe_y = FastSin(probe_angle) * 0.8f;
                    hit_point[2] = 0.55f;
                    hit_point[1] = probe_y;
                    FastVecAdd((s32) hit_point, (s32) hit_point, (s32)position_2);
                    part_emit_effects_at_nearby_mobys_pal((s32) held_moby, coll_process_hit(0.8f, (s32) hit_point, 0, (s32) held_moby, (s32)((VecQuad*)work_vec0)));
                    probe_angle = FastAddRotations(g_hero.motion.rot[2], -0.8726647f);
                    hit_point[0] = FastCos(probe_angle) * 0.8f;
                    probe_y_right = FastSin(probe_angle) * 0.8f;
                    hit_point[2] = 0.55f;
                    hit_point[1] = probe_y_right;
                    FastVecAdd((s32) hit_point, (s32) hit_point, (s32)position_2);
                    part_emit_effects_at_nearby_mobys_pal((s32) held_moby, coll_process_hit(0.8f, (s32) hit_point, 0, (s32) g_hero.moby, (s32)((VecQuad*)work_vec0)));
                    probe_angle = FastAddRotations(g_hero.motion.rot[2], 0.8726647f);
                    hit_point[0] = FastCos(probe_angle) * 0.8f;
                    probe_y_left = FastSin(probe_angle) * 0.8f;
                    hit_point[2] = 0.55f;
                    hit_point[1] = probe_y_left;
                    FastVecAdd((s32) hit_point, (s32) hit_point, (s32)position_2);
                    part_emit_effects_at_nearby_mobys_pal((s32) held_moby, coll_process_hit(0.8f, (s32) hit_point, 0, (s32) held_moby, (s32)((VecQuad*)work_vec0)));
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
            hero_steer_heading(0, PAL_ACCEL(0.04f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(970)));
        } else {
            hero_select_aim_target_l00(11.0f, 0.8726647f, -1.0f);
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
        if (g_hero.locked_on == 0) {
            if (g_hero.motion.flat_speed < 0.034f) {
                g_hero.run_turning = 1;
                if ((math_fabs(g_hero.motion.yaw_error) > DEG(120)) && (g_hero.stick_magnitude == 1.0f)) {
                    g_hero.run_quick_turn = 1;
                }
            }
            recent_stick_angle = ReadPadFloatHistory(1);
            if ((FastDiffRots(recent_stick_angle, ReadPadFloatHistory(7)) > DEG(110)) && (math_fabs(g_hero.motion.yaw_error) > DEG(70)) && (g_hero.stick_magnitude == 1.0f)) {
                g_hero.run_quick_turn = 1;
                g_hero.run_turning = 1;
            }
            if (math_fabs(g_hero.motion.yaw_error) < DEG(5)) {
                g_hero.run_turning = 0;
            }
        }
        if ((g_hero.run_quick_turn != 0) && (math_fabs(g_hero.motion.yaw_error) < DEG(4))) {
            g_hero.run_quick_turn = 0;
        }
        if (g_hero.stick_magnitude < 0.2f) {
            if (g_hero.run_dir_held != 0) {
                g_hero.run_quick_turn = 1;
            }
            g_hero.target_speed = 0.0f;
            qcopy(g_hero.motion.move_dir, g_hero.run_start_dir);
            g_hero.motion.move_yaw = (f32) g_hero.run_yaw;
        } else {
            hero_refresh_speed_from_timer_pal();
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
            impulse_vec = g_hero.move_impulse;
            hero_build_move_impulse(0.7f, 0.0f);
            (*(VecQuad*)work_vec0) = *(VecQuad *)g_hero.move_impulse;
            new_speed = g_hero.target_speed + hero_get_speed_along_forward((s32)((VecQuad*)work_vec0));
            g_hero.target_speed = new_speed;
            if (new_speed < 0.014f) {
                g_hero.target_speed = PAL_SPEED(PER_SEC_SQ(42));
            }
            vec_clear_128((s32) impulse_vec);
        }
        accel_scale = 1.0f;
        if (g_hero.locked_on != 0) {
            hero_update_turn_from_anim_pal();
        } else {
            g_hero.lock_yaw = (f32) g_hero.motion.rot[2];
            qcopy(g_hero.lock_dir, g_hero.rot_matrix);
            if ((g_hero.state.step == 1) && (g_hero.run_quick_turn == 0) && (g_hero.item_anim_held == 0)) {
                hero_steer_heading(0, PAL_ACCEL(0.02f), PAL_ACCEL(0.17f), 0.19896756f);
            } else {
                abs_turn = math_fabs(g_hero.motion.yaw_error);
                if (((g_hero.stick_magnitude < 0.9f) || ((g_hero.item_anim_held != 0) && (g_hero.run_quick_turn == 0))) && (abs_turn > DEG(45))) {
                    accel_scale = 0.0f;
                }
                hero_set_turn_rates_pal();
            }
        }
        hero_apply_mode_pose_offsets_pal();
        UpdateHeroLeanAndSwayParameters();
        if (g_hero.run_quick_turn != 0) {
            speed_cap = 0.119f - (math_fabs(g_hero.motion.yaw_error) * PAL_SPEED(0.029178405f));
            if (speed_cap < 0.0f) {
                speed_cap = 0.0f;
            }
            if (speed_cap < g_hero.target_speed) {
                g_hero.target_speed = speed_cap;
            }
        }
        accel = accel_scale * PAL_ACCEL(0.005f);
        decel = 0.008f;
        if (g_hero.run_quick_turn != 0) {
            turn_factor = DEG(150) - g_hero.motion.yaw_error;
            if (turn_factor > 1.0f) {
                turn_factor = 1.0f;
            }
            if (turn_factor < 0.2f) {
                turn_factor = 0.2f;
            }
            decel = 0.0068000006f;
            g_hero.target_speed = (f32) (g_hero.target_speed * turn_factor);
        }
        abs_turn_2 = math_fabs(g_hero.motion.yaw_error);
        if ((g_hero.stick_magnitude < 0.75f) && (abs_turn_2 > DEG(35))) {
            speed_keep = 1.0f - (abs_turn_2 * 0.4f);
            if (speed_keep < 0.0f) {
                speed_keep = 0.0f;
            }
            g_hero.target_speed = (f32) (g_hero.target_speed * speed_keep);
        }
        hero_approach_speed(accel, decel);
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
        ClipHeroVelocityAgainstWall_pal(1);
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
    case HERO_STATE_CHARGE_BOOTS:
        snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        hero_resolve_stick_direction(1.0f, 0);
        g_hero.target_speed = PAL_SPEED(PER_SEC(11.5f));
        pad_clamp_stick_to_unit_range((s32)((VecQuad*)work_vec0), (s32) g_hero.swim_stick, PAL_ACCEL(0.17f));
        roll_step = (g_hero.stick_magnitude * 0.024434613f) * work_vec0[0];
        if (g_spherical_world_l01 == 0) {
            if (g_hero.state_timer < 0x32) {
                roll_step *= 0.1f;
                g_hero.target_speed = PAL_SPEED(0.5f);
            }
        }
        if (g_hero.stick_magnitude > 0.2f) {
            hero_rotate_matrix(0.0f, 0.0f, roll_step);
        }
        hero_approach_speed(PAL_ACCEL(PER_SEC_SQ(100)), 0.006f);
        hero_compute_push_direction(99999.0f);
        if (g_spherical_world_l01 != 0) {
            qcopy(work_vec1, g_hero.ground_point);
            hero_apply_mode_transform_reversed((s32) ((VecQuad*)work_vec1), (s32) ((VecQuad*)work_vec1), 0.17f);
            vec_spring_to_target((s32) g_hero.motion.pos, (s32) ((VecQuad*)work_vec1), (s32) g_hero.swim_pos_vel, PAL_ACCEL(0.04f), PAL_ACCEL(0.3f), PAL_SPEED(0.125f));
        } else {
            math_spring_float_to_goal((s32) &g_hero.motion.pos[2], (s32) g_hero.swim_pos_vel, g_hero.ground_z + 0.17f, PAL_ACCEL(0.04f), PAL_ACCEL(0.3f), PAL_SPEED(0.125f));
        }
        FastVecScale((s32) ((VecQuad*)work_vec1), (s32)g_hero.motion.displacement, 3.0f);
        FastVecAdd((s32) ((VecQuad*)work_vec1), (s32) ((VecQuad*)work_vec1), (s32)g_hero.motion.body_center);
        hit_count = coll_process_hit(0.57f, (s32) ((VecQuad*)work_vec1), 0, (s32) g_hero.moby, 0);
        if (hit_count != 0) {
            FastVecScale((s32) ((VecQuad*)work_vec2), (s32)g_hero.motion.displacement, 7.0f);
            for (i = 0; i < hit_count; i++) {
                if (moby_is_in_special_class_range(((s32 *)g_nearby_mobys_l01)[i]) != 0) {
                    moby_queue_hit(((s32 *)g_nearby_mobys_l01)[i], (s32) g_hero.moby, 0x10000, (s32) g_hero.motion.pos, (s32) ((VecQuad*)work_vec2), 1.0f);
                }
            }
        }
        cam_set_limits_first(PAL_ACCEL(0.017f), PAL_ACCEL(0.3f));
        cam_set_limits_third(PAL_ACCEL(0.025f), PAL_ACCEL(0.3f));
        cam_set_limits_fourth(PAL_ACCEL(0.03f), PAL_ACCEL(0.27f));
        lean = roll_step * 27.0f;
        if (lean > 1.7f) {
            lean = 1.7f;
        } else if (lean < -1.7f) {
            lean = -1.7f;
        }
        half_lean = lean * 0.5f;
        g_hero_joint_eases_l01[HERO_JOINT_BASE].rot_target.f[0] = (f32) -lean;
        g_hero_joint_eases_l01[HERO_JOINT_HEAD].rot_target.f[2] = half_lean;
        g_hero_joint_eases_l01[HERO_JOINT_HEAD_BASE].rot_target.f[2] = half_lean;
        break;
    case HERO_STATE_SLIDE:
        map_index = g_current_map_index;
        if (map_index == LEVEL_ARANOS_TUTORIAL || (map_index == LEVEL_OOZLA && g_hero_sound_flag_2 == 0)) {
            snd_update_slot_object(2, (s32) g_hero.moby, 0x13);
        }
        map_index_2 = g_current_map_index;
        if ((u32) map_index_2 < 2) {
            EmitHeroRandomizedMotionEffects_pal(4, 2, 1);
        } else {
            EmitHeroRandomizedMotionEffects_pal(4, 2, 0);
            work_vec0[0] = g_hero.motion.pos[0] + math_random_float_range(-0.25f, 0.25f);
            work_vec0[1] = g_hero.motion.pos[1] + math_random_float_range(-0.25f, 0.25f);
            work_vec0[2] = g_hero.motion.pos[2] + math_random_float_range(-0.1f, 0.4f);
            FastVecScale((s32) ((VecQuad*)work_vec1), (s32) g_hero.motion.displacement, 0.9f);
            work_vec1[0] += math_random_float_range(-PAL_SPEED(PER_SEC_SQ(42)), PAL_SPEED(PER_SEC_SQ(42)));
            work_vec1[1] += math_random_float_range(-PAL_SPEED(PER_SEC_SQ(42)), PAL_SPEED(PER_SEC_SQ(42)));
            work_vec1[2] = M2C_BITWISE(f32, work_vec1[2]) + math_random_float_range(PAL_SPEED(PER_SEC(1)), PAL_SPEED(PER_SEC(2)));
            part_spawn_two_point_effect((s32)((VecQuad*)work_vec0), (s32) ((VecQuad*)work_vec1), math_random_float_range(37800.0f, 75600.0f));
        }
        g_hero.motion.move_yaw = (f32) g_hero.slide_yaw;
        old_heading = g_hero.motion.rot[2];
        hero_steer_heading(0, PAL_ACCEL(0.033f), PAL_ACCEL(0.3f), 0.08377582f);
        turn_step = FastDiffRots(g_hero.motion.rot[2], old_heading);
        vec_clear_128((s32) g_hero.motion.velocity);
        hero_shrink_vector_by_amount(PAL_ACCEL(PER_SEC_SQ(7)));
        fall_speed = g_hero.motion.displacement[2] - PAL_SPEED(PER_SEC(1));
        g_hero.motion.velocity[2] = fall_speed;
        if (fall_speed > -0.016f) {
            g_hero.motion.velocity[2] = -PAL_ACCEL(PER_SEC_SQ(40));
        }
        if (turn_step > 0.027925273f) {
            turn_step = 0.027925273f;
        }
        turn_lean = turn_step * 9.0f;
        math_approach_with_velocity((s32) g_hero.motion.rot, turn_lean * 0.5f, (s32) &g_hero.roll_spring_velocity, 0.007f, 0.17f, 0.024434613f, 0);
        math_approach_with_velocity((s32) &g_hero.motion.rot[1], -g_hero.slide_pitch, (s32) &g_hero.slide_pitch_vel, PAL_ACCEL(0.035f), PAL_ACCEL(0.3f), PAL_SPEED(DEG_PER_SEC(110)), 0);
        cam_set_limits_second(0.009f, 0.22f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        g_hero_joint_eases_l01[HERO_JOINT_NECK].rot_target.f[2] = (f32) (turn_lean * 2.1f);
        g_hero_joint_eases_l01[HERO_JOINT_NECK].rot_target.f[0] = (f32) (turn_lean * 3.5f);
        break;
    case HERO_STATE_LEDGE_HANG_ENTRY:
    case HERO_STATE_LEDGE_HANG:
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
    case HERO_STATE_LEDGE_SHIMMY_POSITIVE_YAW:
    case HERO_STATE_LEDGE_SHIMMY_NEGATIVE_YAW:
        FastVecSub((s32)g_hero.motion.move_dir, (s32)g_hero.ledge_hang_pos, (s32)g_hero.ledge_pull_pos);
        g_hero.motion.move_yaw = fast_arc_tan(g_hero.motion.move_dir[0], g_hero.motion.move_dir[1]);
        hero_steer_heading(0, PAL_ACCEL(0.02f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(270)));
        FastVecSub((s32) ((VecQuad*)work_vec5), (s32)g_hero.ledge_hang_pos, (s32)g_hero.ledge_pull_pos);
        vec_clear_128((s32)g_hero.motion.velocity);
        if (g_hero.state.current == HERO_STATE_LEDGE_SHIMMY_POSITIVE_YAW) {
            FastVecCross((s32) hit_point, (s32)g_hero.gravity_dir, (s32) ((VecQuad*)work_vec5));
        } else {
            FastVecCross((s32) hit_point, (s32) ((VecQuad*)work_vec5), (s32)g_hero.gravity_dir);
        }
        vec_scale_to_length((s32) hit_point, (s32) hit_point, 0.2f);
        FastVecAdd((s32) probe_point, (s32)g_hero.motion.pos, (s32) hit_point);
        if ((ProbeLedgeGrab_pal((s32)g_hero.motion.pos, (s32)g_hero.motion.rot, 0) != 0) && (ProbeLedgeGrab_pal((s32) probe_point, (s32)g_hero.motion.rot, (s32)((VecQuad*)work_vec0)) != 0)) {
            FastVecSub((s32)g_hero.motion.velocity, (s32)((VecQuad*)work_vec0), (s32)g_hero.motion.pos);
            table_offset = FloatToInt(g_hero.anim_frame) * 4;
            speed_table = g_hero_state_machine_table_l01;
            vec_scale_to_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, *(f32*)(table_offset + speed_table) * 0.5f);
        }
        break;
    case HERO_STATE_SLIP:
        g_hero.motion.move_yaw = g_hero.downhill_yaw;
        g_hero.target_speed = PAL_SPEED(PER_SEC(5.5f));
        hero_approach_velocity_pal(PAL_ACCEL(PER_SEC_SQ(25)));
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, PAL_ACCEL(0.005f));
        break;
    case HERO_STATE_FALL:
    case HERO_STATE_GRAPPLE_SWING_FALL:
        hero_refresh_speed_from_timer_pal();
        if (g_hero.move_lock_timer == 0) {
            UpdateHeroVelocityForState_pal();
        }
        var_s1_5 = g_hero.motion.velocity;
        hero_apply_mode_pose_offsets_pal();
        hero_build_move_impulse(0.7f, 0.0f);
        hero_apply_mode_transform((s32) var_s1_5, (s32) var_s1_5, g_hero.fall_state_gravity);
        if (cam_get_view_space_height((s32) var_s1_5) < -PAL_SPEED(PER_SEC(50))) {
            cam_set_view_space_height((s32) var_s1_5, (s32) var_s1_5, -PAL_SPEED(PER_SEC(50)));
        }
        break;
    case HERO_STATE_FATAL_FALL:
        g_hero.item_use_locked = 1;
        var_s1_5_u2 = g_hero.motion.velocity;
        ApproachValue((s32) &g_hero.fatal_fall_roll_rate, g_hero.pivot_rot_x_target, PAL_ACCEL(DEG_PER_SEC_SQ(500)));
        ApproachValue((s32) &g_hero.fixed_pivot_rot_y, g_hero.fatal_fall_tumble_target_y, PAL_ACCEL(DEG_PER_SEC_SQ(500)));
        hero_start_pose_offset(g_hero.fatal_fall_roll_rate, g_hero.fixed_pivot_rot_y, 0.0f);
        clamp_vec_length_xy((s32) var_s1_5_u2, (s32) var_s1_5_u2, vec_length_xy((s32) var_s1_5_u2) * 0.88f);
        hero_apply_mode_transform((s32) var_s1_5_u2, (s32) var_s1_5_u2, g_hero.fall_state_gravity);
        if (cam_get_view_space_height((s32) var_s1_5_u2) < -PAL_SPEED(PER_SEC(50))) {
            cam_set_view_space_height((s32) var_s1_5_u2, (s32) var_s1_5_u2, -PAL_SPEED(PER_SEC(50)));
        }
        break;
    case HERO_STATE_LEVITATOR:
        snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        gauge_angle = (f32) math_lerp_int(0x2D0, 0xB4, g_hero.levitator_power * 0.02f) * PAL_SPEED(DEG_PER_SEC(1));
        gauge_popup_show(2, math_update_angle_and_blend((s32) (&g_hero.levitator_gauge_angle), 0x60FFFFFF, 0x40FFC0A0, gauge_angle), 0, 1.0f - (g_hero.levitator_power * 0.02f));
        button_held = g_pad_state.held & PAD_CROSS;
        if (g_hero.levitator_power == 0.0f) {
            button_held = 0;
        }
        if (button_held != 0) {
            ApproachValue((s32) &g_hero.levitator_power, 0.0f, PAL_SPEED(0.1f));
            temp_a0_15 = g_hero.motion.velocity;
            cam_offset_point_in_view_space((s32) temp_a0_15, (s32) temp_a0_15, PAL_ACCEL(0.025f));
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
        vertical_speed_2 = cam_get_view_space_height((s32)g_hero.motion.velocity);
        if ((g_hero.levitator_power > 25.0f) && (g_hero.levitator_low_frames < 0x4b) && (vertical_speed_2 < 0.0f) && (height_above_floor_2 = g_hero.ground_distance, (height_above_floor_2 < 1.2f))) {
            damping_scale = (height_above_floor_2 - 0.25f) * 1.0526315f;
            g_hero.levitator_low_frames = (s16) ((u16) g_hero.levitator_low_frames + 1);
            if (damping_scale < 0.0f) {
                damping_scale = 0.0f;
            }
            cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, vertical_speed_2 * damping_scale);
            if (g_hero.ground_distance < 0.25f) {
                math_spring_float_to_goal((s32)&g_hero.motion.pos[2], (s32)&g_hero.levitator_power_vel, g_hero.ground_z + 0.25f, PAL_ACCEL(0.027f), PAL_ACCEL(0.3f), PAL_SPEED(PER_SEC(5)));
            }
        } else if (vertical_speed_2 > 0.0f) {
            g_hero.levitator_low_frames = 0;
        }
        (g_camera_l01.water_offset) = cam_get_view_space_height((s32)g_hero.motion.velocity);
        hero_apply_mode_pose_offsets_pal();
        hero_resolve_stick_direction(g_hero.stick_magnitude * 0.24000001f, 0);
        if (g_hero.stick_magnitude < 0.2f) {
            g_hero.motion.move_yaw = (f32) g_hero.motion.rot[2];
        }
        hero_steer_heading(0, PAL_ACCEL(0.027f), PAL_ACCEL(0.3f), g_hero.stick_magnitude * PAL_SPEED(DEG(5)));
        approach_rate = 0.002f;
        if (g_hero.stick_magnitude < 0.2f) {
            approach_rate = PAL_ACCEL(PER_SEC_SQ(2));
        }
        hero_approach_velocity_pal(approach_rate);
        break;
    case HERO_STATE_PACK_GLIDE:
        if (hero_slot_item_id(3) == ITEM_HELI_PACK) {
            voice_index = g_hero.sound_slots[4];
            if (voice_index != -1) {
                temp_a0_16 = VOICE_ROW(voice_index);
                if ((((s32)temp_a0_16->voice.moby) == g_hero.moby) && (temp_a0_16->voice.state != VOICE_FREE)) {
                    snd_stop_voice(voice_index);
                }
            }
            g_hero.sound_slots[4] = -1;
            snd_update_slot_object(3, (s32) g_hero.moby, 2);
        } else {
            voice_index_2 = g_hero.sound_slots[3];
            if (voice_index_2 != -1) {
                voice_2 = VOICE_ROW(voice_index_2);
                if ((((s32)voice_2->voice.moby) == g_hero.moby) && (voice_2->voice.state != VOICE_FREE)) {
                    snd_stop_voice(voice_index_2);
                }
            }
            g_hero.sound_slots[3] = -1;
            snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        }
        glide_speed = PAL_SPEED(0.05f);
        if (g_hero.items[3].item_id == ITEM_THRUSTER_PACK) {
            glide_speed = PER_SEC(6);
        }
        sink_ratio = 0.72f;
        sink_ratio_override = g_hero.glide_boost;
        if (g_hero.hover_active != 0) {
            glide_speed = 0.15400001f;
            sink_ratio = 0.98640007f;
        }
        if (sink_ratio_override != 0.0f) {
            sink_ratio = sink_ratio_override;
        }
        temp_s0_7 = g_hero.motion.velocity;
        glide_vertical_speed = cam_get_view_space_height((s32) temp_s0_7);
        hero_resolve_stick_direction(glide_speed, 0);
        hero_steer_heading(0, PAL_ACCEL(0.025f), PAL_ACCEL(0.3f), PAL_SPEED(PER_SEC(DEG(720))));
        hero_approach_speed(0.006f, PAL_ACCEL(PER_SEC_SQ(7)));
        hero_compute_push_direction(99999.0f);
        hero_apply_mode_pose_offsets_pal();
        cam_project_vector_onto_view_plane((s32) temp_s0_7, (s32) temp_s0_7);
        math_spring_float_to_goal((s32) &glide_vertical_speed, (s32) (&g_hero.glide_sink_vel), -glide_speed * sink_ratio, PAL_ACCEL(0.025f), PAL_ACCEL(0.3f), PAL_SPEED(PER_SEC(17)));
        hero_apply_mode_transform((s32) temp_s0_7, (s32) temp_s0_7, -glide_vertical_speed);
        hero_z = g_hero.motion.pos[2];
        if (hero_z < g_hero.smoothed_ground_z) {
            ApproachValue((s32) &g_hero.smoothed_ground_z, hero_z, PAL_SPEED(PER_SEC(4)));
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
        launch_frame = g_hero.takeoff_frame;
        frames_in_state = g_hero.state_timer;
        if (frames_in_state == launch_frame) {
            qcopy(g_hero.fall_look_point, g_hero.motion.pos);
        }
        if ((g_hero.frames_since_landing != 0) || ((frames_in_state < launch_frame) && (state_2 = g_hero.state.current, (state_2 != HERO_STATE_HIGH_JUMP)) && (state_2 != HERO_STATE_PACK_LONG_JUMP) && (state_2 != HERO_STATE_JUMP_12) && (state_2 != HERO_STATE_WALL_JUMP) && (state_2 != HERO_STATE_LEDGE_JUMP) && (state_2 != HERO_STATE_JUMP_137) && (state_2 != HERO_STATE_CLANK_LEDGE_JUMP))) {
            hero_steer_heading(0, PAL_ACCEL(0.015f), PAL_ACCEL(0.2f), 0.30019668f);
            saved_move_speed = g_hero.ground_speed;
            if ((u8) g_hero.frames_since_landing >= 2) {
                g_hero.ground_speed = (f32) (saved_move_speed * 0.4f);
            }
            if (g_hero.locked_on != 0) {
                hero_compute_push_direction(g_hero.lock_yaw);
            } else {
                hero_compute_push_direction(99999.0f);
            }
            g_hero.ground_speed = saved_move_speed;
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
                frames_state9 = g_hero.state_timer;
                if (frames_state9 < (g_hero.takeoff_frame + 3)) {
                    cam_offset_point_by_side_direction((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, (f32) frames_state9 * PAL_ACCEL(PER_SEC_SQ(16)));
                }
            }
            if (g_hero.state.current == HERO_STATE_PACK_JUMP) {
                frames_state10 = g_hero.state_timer;
                if (frames_state10 < 0x1c) {
                    cam_offset_point_by_side_direction((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, (f32) frames_state10 * PAL_ACCEL(PER_SEC_SQ(53)));
                }
            }
            if ((g_hero.state_timer < 0x8) && (g_hero.stick_magnitude > 0.2f)) {
                qcopy(work_vec0, g_hero.motion.pos);
                cam_offset_point_in_view_space((s32)((VecQuad*)work_vec0), (s32)((VecQuad*)work_vec0), 0.5f);
                cam_offset_point_by_side_direction((s32) ((VecQuad*)work_vec1), (s32)((VecQuad*)work_vec0), 0.95f);
                if (CollLine((s32)((VecQuad*)work_vec0), (s32) ((VecQuad*)work_vec1), 4, (s32) g_hero.moby, 0) != 0) {
                    g_hero.jump_blocked_ahead = 1;
                }
            }
        } else {
            UpdateHeroVelocityForState_pal();
        }
        floor_z = g_hero.ground_z;
        tracked_z = g_hero.smoothed_ground_z;
        if (tracked_z < floor_z) {
            raised_z = tracked_z + PAL_SPEED(0.1f);
            g_hero.smoothed_ground_z = raised_z;
            if (floor_z < raised_z) {
                g_hero.smoothed_ground_z = floor_z;
            }
        }
        current_z = g_hero.motion.pos[2];
        if (current_z < g_hero.smoothed_ground_z) {
            g_hero.smoothed_ground_z = current_z;
        }
        if ((g_hero.takeoff_frame < g_hero.state_timer) && (cam_get_view_space_height((s32) g_hero.motion.velocity) < 0.001f) && ((g_hero.velocity_keys_active == 0) || (g_hero.state_timer > g_hero.velocity_keys_end_frame)) && ((g_hero.state.current != HERO_STATE_DOUBLE_JUMP) || (g_hero.state_timer >= 0xf))) {
            temp_f1_16 = g_hero.fall_gravity;
            g_hero.past_jump_apex = 1;
            if (temp_f1_16 != 0.0f) {
                g_hero.jump_gravity = temp_f1_16;
            }
        }
        if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            hero_apply_mode_pose_offsets_pal();
        }
        state_3 = g_hero.state.current;
        if ((state_3 == HERO_STATE_PACK_LONG_JUMP) || (state_3 == HERO_STATE_THRUSTER_JUMP)) {
            moby_trail_update((s32) (&g_hero.trail), (g_hero.state_timer < 0xb) ? 0 : 2);
        }
        if (g_hero.state.current == HERO_STATE_BOUNCE_JUMP) {
            moby_trail_update((s32) (&g_hero.trail), (g_hero.state_timer < 0xc) ? 0 : 2);
        }
        if (g_hero.state.current == HERO_STATE_PACK_LONG_JUMP) {
            if (g_hero.state_timer >= 8) {
                if (g_hero.anim_frame < 28.0f) {
                    hero_build_relative_point((s32)((VecQuad*)work_vec0), 1, 0.8f, 0.0f, 0.3f);
                    hit_count_2 = coll_process_hit(0.9f, (s32)((VecQuad*)work_vec0), 0, (s32) g_hero.moby, 0);
                    if (hit_count_2 != 0) {
                        FastVecScale((s32) ((VecQuad*)work_vec1), (s32) g_hero.motion.displacement, 7.0f);
                        for (j = 0; j < hit_count_2; j++) {
                            if (moby_is_in_special_class_range(((s32 *)g_nearby_mobys_l01)[j]) != 0) {
                                moby_queue_hit(((s32 *)g_nearby_mobys_l01)[j], (s32) g_hero.moby, 0x10000, (s32) g_hero.motion.pos, (s32) ((VecQuad*)work_vec1), 1.0f);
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
        horizontal_speed = cam_get_view_space_vector_length((s32)g_hero.motion.velocity);
        slow_step = PAL_ACCEL(PER_SEC_SQ(4));
        if ((g_hero.air_frames == 0) && (g_hero.state_timer >= 0x9)) {
            slow_step = 0.004f;
        }
        horizontal_speed = horizontal_speed - slow_step;
        if (horizontal_speed < 0.0f) {
            horizontal_speed = 0.0f;
        }
        if (g_hero.on_magnet_ground != 0) {
            hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        }
        var_s0_3 = g_hero.motion.velocity;
        cam_set_view_space_vector_length((s32) var_s0_3, (s32) var_s0_3, horizontal_speed);
        hero_apply_mode_transform((s32) var_s0_3, (s32) var_s0_3, 0.004f);
        break;
    case HERO_STATE_SURFACE_HURT:
        qzero(g_drive_velocity_view);
        g_hero.motion.velocity[2] = -PAL_SPEED(PER_SEC(23));
        break;
    case HERO_STATE_APPROACH_TARGET_POSE:
        FastVecSub((s32)((VecQuad*)work_vec0), (s32)g_hero.target_pose, (s32)g_hero.motion.pos);
        g_hero.motion.move_yaw = fast_arc_tan(work_vec0[0], work_vec0[1]);
        target_distance = vec_length_xy((s32)((VecQuad*)work_vec0));
        if (target_distance > 0.2f) {
            g_hero.stick_magnitude = 1.0f;
            g_hero.motion.move_yaw = fast_arc_tan(work_vec0[0], work_vec0[1]);
            g_hero.target_speed = target_distance;
            if (target_distance < g_hero_walk_speed_ranges_l01[0][2]) {
                g_hero.target_speed = g_hero_walk_speed_ranges_l01[0][1] * PAL_SPEED(PER_SEC(1));
            } else {
                g_hero.target_speed = g_hero_walk_speed_ranges_l01[1][1] * PAL_SPEED(PER_SEC(1));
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
            ClipHeroVelocityAgainstWall_pal(1);
        }
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.displacement, PAL_ACCEL(PER_SEC_SQ(25)));
            hero_cancel_velocity_into_wall_pal();
        } else {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0216f);
        }
        {
            s32 found, k, m;
            qcopy(work_vec1, g_hero.motion.body_center);
            found = coll_process_hit(g_hero.capsule_radius + 0.2f, (s32)((VecQuad*)work_vec1), 0, (s32) g_hero.moby, 0);
            for (k = 0; k < found; k++) {
                m = ((s32 *)g_nearby_mobys_l01)[k];
                if (m != 0) {
                    switch (*(s16 *)(m + 0xAA)) {
                    case 0xCB:
                        moby_queue_hit(m, (s32) g_hero.moby, 0x10000, (s32) g_hero.motion.body_center, (s32) g_impact_effect_data_alt, 100.0f);
                        break;
                    case MOBY_CLASS_MINITURRET:
                        moby_raise_state_to_8_l00();
                        break;
                    case MOBY_CLASS_MEGATURRET:
                        moby_raise_state_to_eight_copy();
                        break;
                    }
                }
            }
        }
        break;
    case HERO_STATE_BRAKE_AT_TARGET_POSITION:
        FastVecSub((s32)((VecQuad*)work_vec0), (s32)g_hero.target_pose, (s32)g_hero.motion.pos);
        if (FastVecDot((s32)((VecQuad*)work_vec0), (s32)g_hero.motion.momentum) < 0.0f) {
            vec_clear_128((s32)g_hero.motion.momentum);
        }
        vec_clear_128((s32)g_hero.motion.velocity);
        hero_shrink_vector_by_amount(0.0108f);
        ClipHeroVelocityAgainstWall_pal(0);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.target_pose - 0x1790, PAL_ACCEL(PER_SEC_SQ(25)));
            hero_cancel_velocity_into_wall_pal();
            break;
        }
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0216f);
        break;
    case HERO_STATE_FIDGET:
    case HERO_STATE_AT_TARGET_POSE:
        vec_clear_128((s32)g_hero.motion.velocity);
        break;
    case HERO_STATE_QUICKSAND_STUCK:
        vec_clear_128((s32)g_hero.motion.velocity);
        if (((f32) g_hero.sink_jump_count * 0.5f) < (g_hero.sink_surface_z - g_hero.motion.pos[2])) {
            g_hero.motion.velocity[2] = -PAL_SPEED(PER_SEC_SQ(15));
        } else {
            g_hero.motion.velocity[2] = -PAL_SPEED(PER_SEC(1));
        }
        break;
    case HERO_STATE_DEADLY_GROUND_SINK:
        vec_clear_128((s32)g_hero.motion.velocity);
        (*(f32*)((s8 *)((g_hero.motion.velocity)) + 8)) = -PAL_SPEED(PER_SEC(1));
        break;
    case 0x60:
    case HERO_STATE_CUTSCENE:
        vec_clear_128((s32)g_hero.motion.velocity);
        break;
    }
    if (entry_state_counter != g_hero.state.step) {
        g_hero.step_frames = 0;
    }
    if (entry_anim_id != entry_hero_moby->next_seq) {
        g_hero.anim_seq_frames = 0;
    }
}
