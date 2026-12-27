#include "common.h"
#include "structs/moby_trail.h"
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
#include "moby_classes.h"
#include "structs/usage_stat.h"
#include "enums/hero_anim.h"
#include "structs/camera.h"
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
extern f32 g_hero_walk_speed_ranges_l09[][4] MACRO_ADDR;
extern s32 g_spherical_world_l09 MACRO_ADDR;
extern u8 g_hero_state_machine_table_l09[];
extern s32 g_level_frame_count_l09 MACRO_ADDR;
extern s32 g_ripple_surfaces_l09 MACRO_ADDR;
extern s32 g_ripple_surface_count_l09 MACRO_ADDR;
extern CameraSystem g_camera_l09;
extern u8 g_nearby_mobys_l09[];
extern HeroEase g_hero_joint_eases_l09[];
extern HeroAttack g_hero_state_params_l09[];
extern u8 g_hero_blend_table_l09[];
extern s32 coll_process_hit(f32, s32, s32, s32, s32);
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
extern void hero_select_aim_target_l00(f32, f32, f32);
extern void hero_apply_mode_pose_offsets_pal(void);
extern void UpdateHeroLeanAndSwayParameters(void);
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
extern s32 hero_get_weapon_anim_id(s32);
extern void ClipHeroVelocityAgainstWall_pal(s32);
extern char g_impact_effect_data[] MACRO_ADDR;
extern void moby_raise_state_to_8_l00();
extern void moby_raise_state_to_eight_copy();

/* Runs every frame for the player and handles whatever the current action is (walking, jumping, swinging, gliding and so on) (PAL: 50 Hz timings). */
void hero_update_state_machine_l09_pal(void) {
    f32 approach_scale;
    s32 frames_per_step;
    s32 *cnt32;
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
    f32 stick_turn;
    f32 k03;
    s32 next_anim;
    s32 blend_frames;
    f32 run_accel;
    void *impulse;
    Moby *watched_moby;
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
    s32 strike_start_frame;
    s32 trail_change_frame;
    s32 launch_end_frame;
    s32 trail_mode;
    f32 k02;
    s32 cross_frames;

    f32 drift_speed;
    f32 sink_drift_speed;
    f32 frame_slot4;
    f32 spEC;
    f32 eased_speed;
    f32 eased_horizontal_speed;
    f32 rise_speed;
    s32 spFC;
    f32 sp100;
    s32 sp104;
    f32 sp108;
    f32 sp10C;
    f32 glide_vertical_speed;
    s32 prev_substate;
    s32 prev_anim_id;
    s32 sp11C;
    f32 temp_f0;
    f32 side_yaw;
    f32 hand_offset_y;
    f32 horizontal_speed_now;
    f32 swing_heading_y;
    f32 jump_target_distance;
    f32 center_offset_y;
    f32 temp_f0_16;
    f32 right_offset_y;
    f32 temp_f0_18;
    f32 left_offset_y;
    f32 half_lean;
    f32 temp_f0_21;
    f32 temp_f0_22;
    f32 temp_f0_23;
    f32 temp_f0_24;
    f32 temp_f0_25;
    f32 temp_f0_26;
    f32 temp_f0_27;
    f32 temp_f0_28;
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
    f32 temp_f12_2;
    f32 temp_f12_3;
    f32 vertical_speed;
    f32 position_z;
    f32 temp_f12_6;
    f32 temp_f12_7;
    f32 temp_f1;
    f32 temp_f1_10;
    f32 temp_f1_11;
    f32 sink_ratio_override;
    f32 scalar43;
    f32 temp_f1_14;
    f32 body_z;
    f32 pending_value;
    f32 temp_f1_17;
    f32 swim_anim_time;
    f32 limb_pitch;
    f32 ground_anim_time;
    f32 temp_f1_5;
    f32 ground_clearance;
    f32 attack_anim_time;
    f32 attack_angle_abs;
    f32 boosted_speed;
    f32 prev_pitch;
    f32 temp_f20_10;
    f32 temp_f20_11;
    f32 temp_f20_12;
    f32 temp_f20_13;
    f32 temp_f20_14;
    f32 temp_f20_15;
    f32 saved_speed;
    f32 temp_f20_17;
    f32 temp_f20_18;
    f32 temp_f20_19;
    f32 pulsed_speed;
    f32 drag_length;
    f32 old_rope_length;
    f32 rope_length_change;
    f32 half_swing_frames;
    f32 temp_f20_7;
    f32 reach_error;
    f32 latest_stick_angle;
    f32 neg_pitch;
    f32 target_roll;
    f32 temp_f21_3;
    f32 pitch_delta;
    f32 sweep_yaw;
    f32 temp_f22_3;
    f32 prev_vertical_velocity;
    f32 lean_angle;
    f32 turn_error;
    f32 sharp_turn_error;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 hover_clearance;
    f32 floor_z;
    f32 temp_f3;
    f32 var_f0;
    f32 hover_damping;
    f32 landing_speed;
    f32 coast_decel;
    f32 var_f0_13;
    f32 var_f0_14;
    f32 var_f0_15;
    f32 min_speed_scale;
    f32 aim_turn_amount;
    f32 attack_reach;
    f32 attack_angle_delta;
    f32 var_f0_6;
    f32 var_f0_7;
    f32 var_f0_8;
    f32 var_f0_9;
    f32 brake_scale;
    f32 var_f12_10;
    f32 var_f12_11;
    f32 attack_target_distance;
    f32 var_f12_14;
    f32 lunge_scale;
    f32 var_f12_16;
    f32 var_f12_17;
    f32 target_tilt;
    f32 drift_accel;
    f32 var_f12_20;
    f32 var_f12_21;
    f32 var_f12_22;
    f32 target_pitch;
    f32 cross_pitch;
    f32 square_pitch;
    f32 swim_speed;
    f32 var_f12_8;
    f32 var_f12_9;
    f32 var_f14;
    f32 var_f14_2;
    f32 frames_to_stop;
    f32 skid_scale;
    f32 turn_slow_scale;
    f32 var_f1_4;
    f32 var_f1_5;
    f32 brake_rate;
    f32 var_f20_10;
    f32 var_f20_11;
    f32 var_f20_12;
    f32 coast_speed;
    f32 target_yaw;
    f32 swing_target_yaw;
    f32 pump_push;
    f32 max_fall_speed;
    f32 aim_angle_delta;
    f32 accel_scale;
    f32 run_decel;
    f32 var_f20_9;
    f32 launch_rise_speed;
    f32 var_f21_2;
    f32 reach_margin;
    f32 turn_rate;
    f32 var_f21_5;
    f32 var_f21_6;
    f32 var_f21_7;
    f32 max_lunge_scale;
    f32 glide_speed;
    f32 sink_ratio;
    f32 var_f2;
    f32 skid_speed_cap;
    f32 lean;
    f32 var_f2_4;
    f32 var_f2_5;
    s16 temp_a2_5;
    s32 temp_v0_4;
    s16 swing_anim_phase;
    s32 dive_hold_frames;
    s32 square_frames;
    s32 temp_a0_21;
    s32 turn_anim;
    s32 temp_a0_5;
    s32 spray_count;
    s32 puff_count;
    s32 trail_particle_count;
    s32 temp_a1_3;
    Moby *jump_target_moby;
    Moby *attack_target_moby;
    s32 temp_a1_7;
    s32 airborne_frames;
    s32 splash_voice;
    s32 temp_a2_2;
    s32 loop_voice;
    s32 other_voice;
    s32 temp_s0_5;
    s32 temp_s0_9;
    s32 temp_s7;
    s32 temp_v0;
    s32 bump_hit_count;
    s32 temp_v0_13;
    s32 temp_v0_14;
    s32 temp_v0_15;
    s32 temp_v0_16;
    s32 swipe_hit_count;
    s32 splash_frames;
    s32 frame_now;
    s32 sink_frames;
    s32 reach_substate;
    s32 jump_frames;
    s32 attack_kind;
    s32 lunge_kind;
    s32 swing_frames;
    s32 temp_v1_23;
    s32 hit_frames;
    s32 temp_v1_26;
    s32 hop_frames;
    s32 flip_frames;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 surface_frames;
    s32 substate_now;
    s32 var_a0;
    s32 var_a0_10;
    s32 kick_up_dust;
    s32 thrusting;
    s32 velocity_addr;
    s32 bubble_delay_min;
    s32 var_a0_5;
    s32 keep_heading;
    s32 may_auto_aim;
    s32 bubble_delay_max;
    s32 var_a2;
    s32 bump_hit_index;
    s32 swipe_hit_index;
    s32 nozzle;
    s32 long_jump;
    s32 wide_turn;
    s32 below_anchor;
    s32 var_v0;
    s32 bubble_delay;
    s32 swinging_forward;
    s32 var_v0_5;
    s32 var_v0_6;
    s32 var_v0_7;
    s32 table_offset;
    s32 var_v1;
    s32 var_v1_2;
    s32 attack_may_aim;
    s32 table_base;
    s32* var_s1_4;
    s32* var_s1_6;
    u16 temp_v0_3;
    u16 long_dive_count;
    u16 temp_v1_2;
    u32 temp_a0;
    u32 state_on_entry;
    u32 swim_state;
    u32 temp_v1_27;
    u32 temp_v1_28;
    u32 temp_v1_29;
    u32 temp_v1_30;
    u32 temp_v1_31;
    u32 air_state;
    u32 air_state_now;
    u32 idle_state;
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
    VoicePoolRow *loop_voice_slot;
    VoicePoolRow *other_voice_slot;
    Moby *anim_moby;
    VoicePoolRow *splash_voice_slot;
    void* temp_a1;
    Moby *carrier_moby;
    void* temp_a1_6;
    Moby *hero_moby;
    void* hero7C;
    f32 target_tilt_pitch;
    f32 pulse_step;
    f32 min_swing_speed;
    Hero *bubble_hero;
    void* temp_s0;
    void* temp_s0_2;
    void* temp_s0_3;
    MobyTrail *weapon_trail;
    void* temp_s0_6;
    void* temp_s0_7;
    void* temp_s0_8;
    void* temp_s1;
    void* temp_s1_2;
    void* temp_s1_3;
    void* temp_s1_4;
    HeroMotion *attacker_position;
    HeroMotion *hit_origin;
    void* temp_s1_7;
    void* temp_s1_8;
    Hero *hero_base;
    HeroMotion *swing_position;
    HeroAttack *attack_def;
    Moby *weapon_moby;
    void* temp_s2_5;
    Moby *pack_moby;
    void* temp_s4_2;
    HeroMotion *rope_position;
    Moby *back_anim_moby;
    Moby *target_moby;
    void* temp_v0_6;
    Moby *limit_moby;
    Moby *forward_anim_moby;
    Moby *landed_moby;
    Moby *swing_moby;
    void* temp_v1_32;
    void* temp_v1_37;
    void* temp_v1_38;
    void* temp_v1_39;
    void* var_a0_13;
    void* var_a0_7;
    void* var_a1_5;
    void* var_s0_3;
    void* var_s1_5;
    Moby *facing_moby;

    prev_substate = g_hero.state.step;
    hero_moby = g_hero.moby;
    prev_anim_id = (s32) hero_moby->next_seq;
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
        if (g_hero.wading != 0) {
            part_spawn_jittered_after_delay(0xF, 0x1E);
        }
        hero_build_move_impulse(0.5f, PAL_SPEED(PER_SEC(2)));
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        hero_resolve_stick_direction(1.0f, 0);
        state_on_entry = g_hero.state.current;
        if ((state_on_entry == HERO_STATE_LOOK) || (state_on_entry == HERO_STATE_LOOK_WITH_WEAPON)) {
            if (g_hero.hide_hero != 0) {
                (*(VecQuad*)v0) = 0;
                v0[0] = 1.0f;
                matrix_mul_vec3((s32) g_hero.motion.move_dir, (s32)((VecQuad*)v0), (s32)g_camera_l09.matrix[0]);
                g_hero.motion.move_yaw = g_camera_l09.rot[2];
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
                    turn_anim = g_hero.motion.yaw_rate < 0.0f;
                    turn_anim += 0xE;
                    if (g_hero.moby->next_seq != turn_anim) {
                        set_hero_animation_pal(turn_anim, 0, 4.0f);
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
            idle_state = g_hero.state.current;
            g_hero.target_speed = 0.0f;
            if (idle_state == HERO_STATE_STOP) {
                brake_scale = g_hero.motion.move_slope + 1.0f;
                if (brake_scale > 1.0f) {
                    brake_scale = 1.0f;
                }
                anim_moby = g_hero.moby;
                brake_rate = brake_scale * 0.0108f;
                g_hero.stop_decel = brake_rate;
                if (anim_moby->seq == anim_moby->next_seq) {
                    frames_to_stop = g_hero.motion.flat_speed / brake_rate;
                    if ((frames_to_stop > 4.0f) && ((f32) anim_moby->next_frame < 5.5f)) {
                        AdjustHeroAnimationSpeedForTargetFrame(13.0f, frames_to_stop, 0.5f, -1.0f);
                        if (g_hero.anim_speed > 1.1f) {
                            g_hero.anim_speed = 1.1f;
                        }
                    } else if ((f32) g_hero.moby->next_frame > 6.5f) {
                        g_hero.anim_speed = 1.0f;
                    }
                }
            } else if (idle_state == HERO_STATE_CROUCH) {
                brake_rate = 0.0108f;
            } else {
                brake_rate = PAL_ACCEL(PER_SEC_SQ(17.7f));
            }
            hero_approach_speed(0.0f, brake_rate);
            vec_clear_128((s32)g_hero.motion.velocity);
            hero_shrink_vector_by_amount(brake_rate);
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
            splash_voice = g_hero.sound_slots[5];
            if (splash_voice != -1) {
                splash_voice_slot = VOICE_ROW(splash_voice);
                if (((s32)splash_voice_slot->voice.moby) == g_hero.moby) {
                    if (splash_voice_slot->voice.state != VOICE_FREE) {
                        snd_stop_voice(splash_voice);
                    }
                }
            }
            g_hero.sound_slots[5] = -1;
        }
        if (g_hero.splash_effect_timer != 0) {
            FastDecTimer((s32) &g_hero.splash_effect_timer);
            spray_count = (s32) ((u16) g_hero.splash_effect_timer << 0x10) >> 0x12;
            EmitHeroRandomizedMotionEffects_pal((spray_count >= 9) ? 8 : spray_count, 0, 0);
        }
        if ((g_hero.state.current == HERO_STATE_SWIM) && (g_hero.anim_changing == 0)) {
            swim_anim_time = g_hero.anim_frame;
            if (swim_anim_time > 0.0f) {
                if (swim_anim_time < 10.0f) {
                    EmitHeroRandomizedMotionEffects_pal(4, 1, 0);
                }
            }
        }
        if (g_hero.state.current == HERO_STATE_SWIM_IDLE) {
            if (g_hero.state.prev == HERO_STATE_HYDRO_PACK_DASH) {
                surface_frames = g_hero.state_timer;
                if (surface_frames < 0xc) {
                    EmitHeroRandomizedMotionEffects_pal(((s32) (0x11 - surface_frames) / 3) + 1, 1, 0);
                }
            }
        }
        substate_now = g_hero.state.step;
        if (substate_now == 1) {
            if (g_hero.state_timer == substate_now) {
                part_emit_hero_dust_and_debris_pal(3, 0x10, 0);
                if (g_ripple_surfaces_l09 != 0) {
                    RippleDisturb(g_ripple_surfaces_l09, g_ripple_surface_count_l09, 0, g_hero.motion.pos[0], g_hero.motion.pos[1], 0.4f, -0.3f);
                }
                g_hero.splash_effect_timer = 0x3a;
            }
            splash_frames = g_hero.swim_enter_frames + 1;
            g_hero.swim_enter_frames = splash_frames;
            if (splash_frames >= 0x22) {
                g_hero.state.step = 0;
            }
        }
        stick_turn = 0.013962637f;
        stick_turn += (g_pad_state.analog[11] > g_pad_state.analog[10] ? g_pad_state.analog[11] : g_pad_state.analog[10]) * 0.010471976f;
        target_pitch = 0.0f;
        
        if ((((((PadDwords *)&g_pad_state)->held_pressed.l & (PAD_CROSS | PAD_SQUARE)) == 0x80)) || (g_hero.state.step == 1)) {
            square_pitch = g_pad_state.analog[11] * 1.5f;
            if (square_pitch > 1.0f) {
                square_pitch = 1.0f;
            }
            if (square_pitch < 0.2f) {
                square_pitch = 0.2f;
            }
            if (g_pad_state.model != 0x79) {
                square_frames = g_hero.swim_square_hold_frames + 1;
                g_hero.swim_cross_hold_frames = 0;
                square_pitch = ((f32) (s16) square_frames * 0.029411765f) + 0.5f;
                g_hero.swim_square_hold_frames = (u16) square_frames;
                if (square_pitch > 1.0f) {
                    square_pitch = 1.0f;
                }
            }
            if ((g_hero.state.step == 1) && (square_pitch < 0.35f)) {
                square_pitch = 0.35f;
            }
            target_pitch = square_pitch * DEG(78);
        } else if (g_pad_state.held & PAD_CROSS) {
            cross_pitch = g_pad_state.analog[10] * 1.5f;
            if (cross_pitch > 1.0f) {
                cross_pitch = 1.0f;
            }
            if (cross_pitch < 0.2f) {
                cross_pitch = 0.2f;
            }
            if (g_pad_state.model != 0x79) {
                cross_frames = g_hero.swim_cross_hold_frames + 1;
                g_hero.swim_square_hold_frames = 0;
                g_hero.swim_cross_hold_frames = cross_frames;
                cross_pitch = ((f32) (s16) cross_frames * 0.029411765f) + 0.5f;
                if (cross_pitch > 1.0f) {
                    cross_pitch = 1.0f;
                }
            }
            if ((f32) g_hero.underwater_air < 1500.0f) {
                cross_pitch = 1.0f;
            }
            target_pitch = cross_pitch * -DEG(78);
        } else {
            g_hero.swim_cross_hold_frames = 0;
            g_hero.swim_square_hold_frames = 0;
        }
        if (g_pad_state.held & PAD_CROSS) {
            g_hero.jump_button_frames = (u16) (g_hero.jump_button_frames + 1);
            if (g_pad_state.analog[10] > 0.75f) {
                dive_hold_frames = g_hero.swim_hard_press_frames + 1;
                g_hero.swim_hard_press_frames = dive_hold_frames;
                if ((s16) dive_hold_frames >= 0x4c) {
                    long_dive_count = g_progress_statistics[11].count;
                    if (long_dive_count <= 0xFFFE) {
                        g_progress_statistics[11].count = (u16) (long_dive_count + 1);
                    }
                }
                frame_now = g_frame_counter;
                if ((u32) g_progress_statistics[11].last_time < (u32) PAL_FRAMES(frame_now)) {
                    g_progress_statistics[11].last_time = (u32) PAL_FRAMES(frame_now);
                }
                g_progress_statistics[11].level_mask = (s32) (g_progress_statistics[11].level_mask | (1 << g_current_map_index) | 0x80000000);
            } else {
                g_hero.swim_hard_press_frames = 0;
            }
        } else {
            g_hero.jump_button_frames = 0;
            g_hero.swim_hard_press_frames = 0;
        }
        if (g_pad_state.pressed & PAD_CROSS) {
            if ((g_level_frame_count_l09 - g_hero.swim_last_tap_frame) < 0x3a) {
                g_hero.swim_cross_tap_count++;
            }
            g_hero.swim_last_tap_frame = g_level_frame_count_l09;
        }
        if ((s16) g_hero.jump_button_frames >= 0x3b) {
            g_hero.swim_cross_tap_count = 0;
        }
        if (g_pad_state.held & PAD_SQUARE) {
            g_hero.swim_cross_tap_count = 0;
        }
        if (g_hero.state.current == HERO_STATE_SWIM_IDLE) {
            target_pitch = 0.0f;
        }
        prev_pitch = g_hero.motion.rot[1];
        math_approach_with_velocity((s32) &g_hero.motion.rot[1], target_pitch, (s32) (&g_hero.swim_pitch_vel), 0.0216f, PAL_ACCEL(0.2f), stick_turn, 0);
        pitch_delta = fast_subtract_rotations(g_hero.motion.rot[1], prev_pitch);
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
        var_f2 = g_hero.stick_magnitude;
        if ((g_pad_state.held & (PAD_CROSS | PAD_SQUARE)) || (g_hero.state.step == 1)) {
            if (var_f2 < 1.0f) {
                var_f2 = 1.0f;
            }
        }
        if (g_hero.stick_magnitude > 0.15f) {
            min_speed_scale = 0.35f;
            if (g_hero.state.current == HERO_STATE_HYDRO_PACK_DASH) {
                min_speed_scale = 0.4f;
            }
            if (var_f2 < min_speed_scale) {
                var_f2 = min_speed_scale;
            }
        }
        if ((g_hero.state.current != HERO_STATE_HYDRO_PACK_DASH) || !(g_pad_state.held & (PAD_R2 | PAD_R1))) {
            g_hero.target_speed = (f32) (g_hero.target_speed * var_f2);
        }
        if (fast_dec_word_timer((s32)&g_hero.puff_timer) != 0) {
            bubble_hero = &g_hero;
            moby_transform_joint_to_world((s32) g_hero.moby, 4, (s32)((VecQuad*)v0));
            (*(VecQuad*)v20) = 0;
            v20[0] = 0.4f;
            matrix_mul_vec3((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), (s32) g_hero.moby->rot_rows);
            FastVecAdd((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), (s32) ((VecQuad*)v20));
            qcopy(v10, g_hero.motion.displacement);
            vec_scale_to_length((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), 0.030000001f);
            FastVecAdd((s32) ((VecQuad*)v10), (s32) ((VecQuad*)v10), (s32) ((VecQuad*)v20));
            v10[2] += PAL_SPEED(PER_SEC(2));
            part_spawn_bubble_pal((s32)((VecQuad*)v0), (s32) ((VecQuad*)v10), 25200.0f, -1.0f);
            if ((f32) math_random_int_below(0x64) < 40.0f) {
                bubble_delay_min = 3;
                bubble_delay_max = 0x9;
            } else {
                bubble_delay_min = 0x21;
                bubble_delay_max = 0x4b;
            }
            bubble_hero->puff_timer = math_random_int_range(bubble_delay_min, bubble_delay_max);
        }
        if (g_hero.state.current == HERO_STATE_HYDRO_PACK_DASH) {
            if (FastDecTimer((s32) &g_hero.pack_particle_timer) != 0) {
                pack_moby = g_hero.items[3].moby;
                if (pack_moby != 0) {
                    if (pack_moby->oclass == MOBY_CLASS_HYDRO_PACK) {
                        for (nozzle = 0; nozzle < 4; nozzle++) {
                            moby_transform_joint_to_world((s32) pack_moby, nozzle % 2, (s32)((VecQuad*)v0));
                            (*(VecQuad*)v20) = 0;
                            v20[0] = -0.15f;
                            matrix_mul_vec3((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), (s32) g_hero.moby->rot_rows);
                            FastVecAdd((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), (s32) ((VecQuad*)v20));
                            v0[0] += math_random_float_range(0.0f, 0.03f);
                            v0[1] += math_random_float_range(0.0f, 0.03f);
                            v0[2] += math_random_float_range(0.0f, 0.03f);
                            qcopy(v10, g_hero.motion.displacement);
                            vec_add_offset((s32) ((VecQuad*)v10), (s32) ((VecQuad*)v10), -0.015000001f, g_hero.motion.rot[2], g_hero.motion.rot[1]);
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
        neg_pitch = FastAddRotations(-g_hero.motion.rot[1], 0.0f);
        swim_state = g_hero.state.current;
        if (swim_state == HERO_STATE_HYDRO_PACK_DASH) {
            vec_build_spherical_offset((s32) g_hero.motion.velocity, g_hero.ground_speed, g_hero.motion.rot[2], neg_pitch);
        } else if (swim_state == HERO_STATE_SWIM) {
            swim_speed = g_hero.ground_speed * math_blend_table_entries_by_clock((s32)g_hero_blend_table_l09, 0x1E) * 5.0f;
            if ((g_hero.state.prev == HERO_STATE_HYDRO_PACK_DASH) && (g_hero.state_timer < 0xc) && (swim_speed < 0.09f)) {
                swim_speed = 0.09f;
            }
            vec_build_spherical_offset((s32)g_hero.motion.velocity, swim_speed, g_hero.motion.rot[2], neg_pitch);
        } else if (swim_state == HERO_STATE_SWIM_IDLE) {
            drift_speed = FastVecLength((s32) g_hero.motion.momentum);
            if (g_hero.state.prev == HERO_STATE_HYDRO_PACK_DASH) {
                ApproachValue((s32) &drift_speed, 0.0f, PAL_ACCEL(PER_SEC_SQ(8)));
            } else {
                ApproachValue((s32) &drift_speed, 0.0f, PAL_ACCEL(PER_SEC_SQ(4)));
            }
            vec_scale_to_length((s32)g_hero.motion.momentum, (s32)g_hero.motion.momentum, drift_speed);
            qcopy(g_hero.motion.velocity, g_hero.motion.momentum);
        }
        ClipHeroVelocityAgainstWall_pal(0);
        target_roll = g_hero.swim_yaw_rate * FastCos(neg_pitch) * -7.0f;
        math_approach_with_velocity((s32) g_hero.motion.rot, target_roll, (s32) (&g_hero.swim_roll_vel), 0.007f, 0.17f, 0.024434613f, 0);
        cam_set_limits_second(0.009f, 0.22f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        lean_angle = pitch_delta * 47.0f;
        g_hero_joint_eases_l09[HERO_JOINT_NECK].rot_target.f[1] = lean_angle;
        g_hero_joint_eases_l09[HERO_JOINT_NECK].rot_target.f[2] = (f32) (target_roll * 1.5f);
        g_hero_joint_eases_l09[HERO_JOINT_NECK].rot_target.f[0] = (f32) (target_roll * 1.4f);
        if (lean_angle > DEG(50)) {
            g_hero_joint_eases_l09[HERO_JOINT_NECK].rot_target.f[1] = DEG(50);
        } else if (lean_angle < -DEG(50)) {
            g_hero_joint_eases_l09[HERO_JOINT_NECK].rot_target.f[1] = -DEG(50);
        }
        limb_pitch = pitch_delta * 40.0f;
        limb_roll = target_roll * 1.1f;
        g_hero_joint_eases_l09[HERO_JOINT_FOOT_1].accel = 0.03f;
        g_hero_joint_eases_l09[HERO_JOINT_FOOT_1].max_speed = 0.22f;
        g_hero_joint_eases_l09[HERO_JOINT_FOOT_1].rot_target.f[1] = limb_pitch;
        g_hero_joint_eases_l09[HERO_JOINT_FOOT_1].rot_target.f[2] = limb_roll;
        g_hero_joint_eases_l09[HERO_JOINT_FOOT_2].accel = 0.03f;
        g_hero_joint_eases_l09[HERO_JOINT_FOOT_2].max_speed = 0.22f;
        g_hero_joint_eases_l09[HERO_JOINT_FOOT_2].rot_target.f[1] = limb_pitch;
        g_hero_joint_eases_l09[HERO_JOINT_FOOT_2].rot_target.f[2] = limb_roll;
        break;
    case HERO_STATE_SWIM_HURT:
        puff_count = 0xA - ((s32) g_hero.state_timer / 3);
        temp_s1 = g_hero.motion.velocity;
        EmitHeroRandomizedMotionEffects_pal((puff_count >= 9) ? 8 : puff_count, 0, 0);
        g_hero.motion.velocity[2] = 0.0f;
        clamp_vec_length_xy((s32) temp_s1, (s32) temp_s1, vec_length_xy((s32) temp_s1) * 0.90400004f);
        ClipHeroVelocityAgainstWall_pal(0);
        break;
    case HERO_STATE_WATER_SURFACE_HURT:
        part_spawn_jittered_after_delay(0xF, 0x1E);
        g_hero.motion.velocity[2] = 0.0f;
        clamp_vec_length_xy((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, vec_length_xy((s32)g_hero.motion.velocity) * 0.90400004f);
        ClipHeroVelocityAgainstWall_pal(0);
        hero_update_height_offset_pal();
        break;
    case HERO_STATE_DROWN:
    case HERO_STATE_DYING_UNDERWATER:
        sink_drift_speed = FastVecLength((s32)g_hero.motion.momentum);
        ApproachValue((s32) &sink_drift_speed, 0.0f, PAL_ACCEL(PER_SEC_SQ(4)));
        vec_scale_to_length((s32)g_hero.motion.momentum, (s32)g_hero.motion.momentum, sink_drift_speed);
        qcopy(g_hero.motion.velocity, g_hero.motion.momentum);
        if (fast_dec_word_timer((s32) (&g_hero.puff_timer)) == 2) {
            hero_base = &g_hero;
            moby_transform_joint_to_world(((s32)hero_base->moby), 4, (s32)((VecQuad*)v0));
            (*(VecQuad*)v20) = 0;
            v20[0] = 0.4f;
            matrix_mul_vec3((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), hero_base->moby->rot_rows[0]);
            FastVecAdd((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), (s32) ((VecQuad*)v20));
            qcopy(v10, g_hero.motion.displacement);
            vec_scale_to_length((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), 0.030000001f);
            FastVecAdd((s32) ((VecQuad*)v10), (s32) ((VecQuad*)v10), (s32) ((VecQuad*)v20));
            v10[2] += PAL_SPEED(PER_SEC(2));
            part_spawn_bubble_pal((s32)((VecQuad*)v0), (s32) ((VecQuad*)v10), 25200.0f, -1.0f);
            sink_frames = (hero_base->state_timer);
            if (sink_frames < 0x21) {
                frames_per_step = 5;
                bubble_delay = math_random_int_range(2, 4) + ((s32) (hero_base->state_timer) / frames_per_step);
                goto block_224;
            }
            if (sink_frames >= 0x3b) {
                bubble_delay = math_random_int_range(0x8, 0x11);
block_224:
                (hero_base->puff_timer) = bubble_delay;
            }
        }
        if (g_hero.water_spring_vel > 0.0f) {
            g_hero.water_spring_vel = 0.0f;
        }
        ApproachValue((s32) &g_hero.water_spring_vel, -0.030000001f, PAL_ACCEL(PER_SEC_SQ(1.5f)));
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
        if ((g_hero.state.current == HERO_STATE_WATER_SURFACE_MOVE) && (g_hero.motion.flat_speed > PAL_SPEED(PER_SEC(1)))) {
            part_emit_hero_side_particles_pal(0, 1);
        }
        if (g_hero.splash_effect_timer != 0) {
            g_hero.splash_effect_timer -= 1;
            trail_particle_count = g_hero.splash_effect_timer >> 3;
            EmitHeroRandomizedMotionEffects_pal((trail_particle_count >= 7) ? 6 : trail_particle_count, 0, 0);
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
            pulsed_speed = g_hero.ground_speed * math_blend_table_entries_by_clock((s32)g_hero_blend_table_l09, 0x1E) * 5.5f;
            g_hero.motion.velocity[0] = (f32) (FastCos(g_hero.motion.rot[2]) * pulsed_speed);
            pulsed_velocity_y = FastSin(g_hero.motion.rot[2]) * pulsed_speed;
            g_hero.motion.velocity[2] = 0.0f;
            g_hero.motion.velocity[1] = pulsed_velocity_y;
        } else {
            g_hero.ground_speed = 0.0f;
            vec_clear_128((s32)g_hero.motion.velocity);
        }
        if ((g_hero.state.current == HERO_STATE_WATER_SURFACE_MOVE) && (g_hero.anim_changing == 0)) {
            ground_anim_time = g_hero.anim_frame;
            if ((ground_anim_time > 0.0f) && (ground_anim_time < 10.0f)) {
                EmitHeroRandomizedMotionEffects_pal(4, 1, 0);
            }
        }
        hero_shrink_vector_by_amount(PAL_ACCEL(0.0011666666f));
        ClipHeroVelocityAgainstWall_pal(0);
        hero_update_height_offset_pal();
        break;
    case HERO_STATE_BIKE_85:
        carrier_moby = g_hero.ship_moby;
        qcopy(g_hero.motion.pos, carrier_moby->position);
        qcopy(g_hero.motion.rot, carrier_moby->rot);
        break;
    case HERO_STATE_WAIT_FOR_ITEM_RELEASE_THEN_IDLE:
        next_anim = -1;
        blend_frames = 0;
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
        if ((next_anim != -1) && (g_hero.moby->seq != HERO_ANIM_ITEM_RELEASE)) {
            set_hero_animation_pal(next_anim, 0, (f32) blend_frames);
        } else {
            landed_moby = g_hero.moby;
            if ((landed_moby->anim_flags & 2) && (landed_moby->seq == 0x36)) {
                set_hero_animation_pal(hero_get_weapon_anim_id(0), 0, 4.0f);
            }
        }
        break;
    case HERO_STATE_PULL_SHOOT:
    case HERO_STATE_PULL:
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
        facing_moby = g_hero.pull_target;
        if (facing_moby != 0) {
            g_hero.motion.move_yaw = fast_arc_tan(facing_moby->position[0] - hero_moby->position[0], facing_moby->position[1] - hero_moby->position[1]);
            hero_steer_heading(0, PAL_ACCEL(0.02f), PAL_ACCEL(0.15f), PAL_SPEED(PER_SEC(DEG(360))));
        }
        break;
    case HERO_STATE_GRAPPLE_SHOOT:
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
        watched_moby = g_hero.grapple_target;
        if (watched_moby != 0) {
            g_hero.motion.move_yaw = fast_arc_tan(watched_moby->position[0] - hero_moby->position[0], watched_moby->position[1] - hero_moby->position[1]);
            hero_steer_heading(0, PAL_ACCEL(0.02f), PAL_ACCEL(0.15f), PAL_SPEED(PER_SEC(DEG(360))));
        }
        break;
    case HERO_STATE_GRAPPLE_PULL:
        qcopy(v0, g_hero.grapple_target->position);
        target_distance = fast_vec_dist((s32) g_hero.motion.pos, (s32)((VecQuad*)v0));
        g_hero.grapple_distance = target_distance;
        g_hero.target_arrival_frames = 50.0f;
        if (g_hero.grapple_pull_speed > 0.0f) {
            g_hero.target_arrival_frames = (f32) (target_distance / g_hero.motion.full_speed);
        }
        reach_substate = g_hero.state.step;
        if (reach_substate == 0) {
            ApproachValue((s32) &g_hero.grapple_pull_speed, PAL_SPEED(PER_SEC(27)), PAL_ACCEL(PER_SEC_SQ(80)));
            target_moby = g_hero.grapple_target;
            target_yaw = fast_arc_tan(target_moby->position[0] - hero_moby->position[0], target_moby->position[1] - hero_moby->position[1]);
            if (g_hero.platform_moby != 0) {
                if (FastDiffRots(g_hero.motion.rot[2], target_yaw) > (PI / 2)) {
                    target_yaw = FastAddRotations(target_yaw, PI);
                }
            }
            g_hero.motion.move_yaw = target_yaw;
            hero_steer_heading(0, PAL_ACCEL(0.03f), PAL_ACCEL(0.15f), 0.14660768f);
        } else if (reach_substate == 1) {
            ApproachValue((s32) &g_hero.grapple_pull_speed, 0.0f, PAL_ACCEL(PER_SEC_SQ(42)));
        }
        if ((math_solve_quadratic((s32) &frame_slot4, (s32) &spEC, -PAL_SPEED(0.007f), g_hero.grapple_pull_speed, 1.9f - g_hero.grapple_distance) > 0) && (frame_slot4 > 0.0f)) {
            g_hero.target_arrival_frames = frame_slot4;
            g_hero.state.step = 1;
        }
        g_hero.grapple_pull_timer = 3;
        if (g_hero.target_arrival_frames < 17.0f) {
            g_hero.grapple_pull_ending = 1;
        }
        if (g_hero.grapple_pull_ending != 0) {
            StepAngleTowardTarget((s32) &g_hero.motion.rot[1], 0, 0.0f, PAL_SPEED(DEG_PER_SEC(220)));
        } else {
            target_tilt_pitch = FastAddRotations(-fast_arc_tan(vec_distance_xy((s32) g_hero.motion.pos, (s32)((VecQuad*)v0)), v0[2] - g_hero.motion.pos[2]), DEG(90));
            StepAngleTowardTarget((s32) &g_hero.motion.rot[1], 0, target_tilt_pitch, PAL_SPEED(DEG_PER_SEC(370)));
        }
        v20[0] = FastCos(FastAddRotations(g_hero.motion.rot[2], -DEG(90))) * -0.57f;
        side_offset_y = FastSin(FastAddRotations(g_hero.motion.rot[2], -DEG(90))) * -0.57f;
        v20[2] = 0;
        v20[1] = side_offset_y;
        FastVecAdd((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), (s32) g_hero.motion.pos);
        FastVecSub((s32) ((VecQuad*)v10), (s32) g_hero.grapple_target->position, (s32) ((VecQuad*)v20));
        vec_scale_to_length((s32) g_hero.motion.velocity, (s32) ((VecQuad*)v10), g_hero.grapple_pull_speed);
        frames_to_arrive = g_hero.target_arrival_frames;
        if (frames_to_arrive < 25.0f) {
            g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - ((25.0f - frames_to_arrive) * PAL_ACCEL(PER_SEC_SQ(29))));
        }
        break;
    case HERO_STATE_GRAPPLE_HANG:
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
    case HERO_STATE_GRAPPLE_SWING:
        if ((g_hero.anim_flags & 2) && (hero_moby->next_seq == 0x34)) {
            set_hero_animation_pal(HERO_ANIM_SWING_ON, 0xA, PAL_TO_USA_SPEED(12.0f));
            g_hero.anim_speed = 0.3f;
        }
        swing_moby = g_hero.swing_target_moby;
        prev_vertical_velocity = g_hero.motion.velocity[2];
        if (swing_moby != 0) {
            temp_v0_6 = swing_moby->pvars;
            if ((temp_v0_6 != 0) && ((*(s32*)((s8 *)temp_v0_6 + 0x34)) != 0)) {
                swing_target_yaw = swing_moby->rot[2];
                if (FastDiffRots(swing_target_yaw, g_hero.motion.rot[2]) > 90.0f) {
                    swing_target_yaw = FastAddRotations(swing_target_yaw, PI);
                }
                math_approach_with_velocity((s32) &g_hero.swing_yaw, swing_target_yaw, (s32) &g_hero.swing_yaw_vel, PAL_ACCEL(0.02f), PAL_ACCEL(0.3f), 0.0f, 0);
            }
        }
        g_hero.motion.move_yaw = (f32) g_hero.swing_yaw;
        hero_steer_heading(0, PAL_ACCEL(0.02f), PAL_ACCEL(0.3f), PAL_SPEED(DEG_PER_SEC(270)));
        FastVecSub((s32)((VecQuad*)v0), (s32) g_hero.swing_target_moby->position, (s32) g_hero.motion.pos);
        vec_scale_to_length((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), 1.0f);
        if (v0[2] < 0.23f) {
            v0[2] = 0.23f;
        }
        vec_clear_128((s32) ((VecQuad*)v20));
        v20[2] = g_hero.motion.rot[2];
        euler_to_matrix((s32) ((VecQuad*)v40), (s32) ((VecQuad*)v20));
        matrix_from_basis_rows((s32) ((VecQuad*)to_yaw_frame), (s32) ((VecQuad*)v40));
        transform_vector((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), (s32) ((VecQuad*)to_yaw_frame));
        v10[0] = -fast_arc_tan(square_root((v0[0] * v0[0]) + (v0[2] * v0[2])), v0[1]);
        scalar29 = fast_arc_tan(v0[2], v0[0]);
        v10[1] = scalar29;
        math_approach_with_velocity((s32) &g_hero.motion.rot[1], scalar29, (s32) &g_hero.motion.rot_spring_vel[1], PAL_ACCEL(0.04f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(550)), 0);
        math_approach_with_velocity((s32) g_hero.motion.rot, v10[0], (s32) g_hero.motion.rot_spring_vel, PAL_ACCEL(0.04f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(550)), 0);
        below_anchor = g_hero.motion.pos[2] < g_hero.swing_target_moby->position[2];
        if (g_hero.swing_hooked != 0) {
            if ((below_anchor != 0) && (g_hero.state_timer >= 0x22) && (g_hero.stick_magnitude > 0.25f)) {
                hero_resolve_stick_direction(1.0f, 0);
                pump_push = g_hero.stick_magnitude * PAL_SPEED(0.0035f);
                if (pump_push > PER_SEC(6)) {
                    pump_push = PER_SEC(6);
                }
                v30[0] = FastCos(g_hero.motion.move_yaw) * pump_push;
                pump_push_y = FastSin(g_hero.motion.move_yaw) * pump_push;
                temp_a0_10 = g_hero.motion.velocity;
                v30[2] = 0;
                v30[1] = pump_push_y;
                FastVecAdd((s32) temp_a0_10, (s32) temp_a0_10, (s32) ((VecQuad*)v30));
            }
            if (g_hero.swing_hooked != 0) {
                swing_position = &g_hero.motion;
                if ((vec_distance_xy((s32)swing_position, (s32) g_hero.swing_target_moby->position) < (g_hero.swing_rest_length * 1.57f)) || (g_hero.ground_distance > 1.5f)) {
                    temp_s1_2 = g_hero.motion.velocity;
                    hero_apply_mode_transform((s32) temp_s1_2, (s32) g_hero.motion.displacement, 0.016f);
                    if ((g_hero.swing_entry_push != 0) && (cam_get_view_space_height((s32) temp_s1_2) > 0.0f)) {
                        FastVecSub((s32) ((VecQuad*)v30), (s32)swing_position, (s32) g_hero.swing_target_moby->position);
                        hero_apply_mode_transform((s32) temp_s1_2, (s32) temp_s1_2, 0.0228f);
                    }
                }
                drag_length = FastVecLength((s32)g_hero.motion.velocity) * 0.0003f;
                FastVecScale((s32) ((VecQuad*)v30), (s32)g_hero.motion.velocity, -1.0f);
                vec_scale_to_length((s32) ((VecQuad*)v30), (s32) ((VecQuad*)v30), drag_length);
                FastVecAdd((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, (s32) ((VecQuad*)v30));
            }
        }
        limit_moby = g_hero.swing_target_moby;
        if (limit_moby != 0) {
            temp_s0 = limit_moby->pvars;
            temp_s1_3 = g_hero.motion.velocity;
            if (temp_s0 != 0) {
                swing_speed = FastVecLength((s32) temp_s1_3);
                max_swing_speed = (*(f32*)((s8 *)temp_s0 + 0xC));
                eased_speed = swing_speed;
                if (max_swing_speed < swing_speed) {
                    ApproachValue((s32) &eased_speed, max_swing_speed, 0.006f);
                    vec_scale_to_length((s32) temp_s1_3, (s32) temp_s1_3, eased_speed);
                }
            }
        }
        side_yaw = FastAddRotations(g_hero.motion.rot[2], -DEG(90));
        rope_position = &g_hero.motion;
        temp_s4_2 = g_hero.motion.velocity;
        hand_offset[0] = FastCos(side_yaw) * 0.15f;
        hand_offset_y = FastSin(side_yaw) * 0.15f;
        hand_offset[2] = 0;
        hand_offset[1] = hand_offset_y;
        FastVecAdd((s32) hand_offset, (s32) hand_offset, (s32)rope_position);
        FastVecAdd((s32) ((VecQuad*)v30), (s32) hand_offset, (s32) temp_s4_2);
        FastVecSub((s32) ((VecQuad*)rope_vector), (s32) ((VecQuad*)v30), (s32) g_hero.swing_target_moby->position);
        vec_scale_to_length((s32) ((VecQuad*)rope_vector), (s32) ((VecQuad*)rope_vector), g_hero.swing_length);
        FastVecAdd((s32) ((VecQuad*)v30), (s32) g_hero.swing_target_moby->position, (s32) ((VecQuad*)rope_vector));
        FastVecSub((s32) temp_s4_2, (s32) ((VecQuad*)v30), (s32) hand_offset);
        old_rope_length = g_hero.swing_length;
        math_spring_float_to_goal((s32) &g_hero.swing_length, (s32) &g_hero.swing_length_vel, g_hero.swing_rest_length, g_hero.swing_rope_spring_k, g_hero.swing_rope_damping, g_hero.swing_rope_max_speed);
        rope_length_change = g_hero.swing_length - old_rope_length;
        if (g_hero.swing_length < FastVecLength((s32) ((VecQuad*)rope_vector))) {
            vec_scale_to_length((s32) ((VecQuad*)rope_vector), (s32) ((VecQuad*)rope_vector), rope_length_change);
            FastVecAdd((s32)rope_position, (s32)rope_position, (s32) ((VecQuad*)rope_vector));
        }
        if ((g_hero.swing_entry_push != 0) && (below_anchor != 0)) {
            min_swing_speed = PAL_SPEED(PER_SEC(14));
            horizontal_speed_now = vec_length_xy((s32) temp_s4_2);
            eased_horizontal_speed = horizontal_speed_now;
            if (horizontal_speed_now < min_swing_speed) {
                math_spring_float_to_goal((s32) &eased_horizontal_speed, (s32) &g_hero.swing_push_speed, min_swing_speed, 0.06768f, PAL_ACCEL(0.3f), 0.0f);
                v30[0] = FastCos(g_hero.swing_yaw) * g_hero.swing_push_speed;
                swing_heading_y = FastSin(g_hero.swing_yaw);
                v30[2] = 0.0f;
                v30[1] = swing_heading_y * g_hero.swing_push_speed;
                FastVecAdd((s32) temp_s4_2, (s32) temp_s4_2, (s32) ((VecQuad*)v30));
            }
        }
        if ((g_hero.swing_hooked != 0) && (g_hero.air_frames != 0) && (((prev_vertical_velocity < 0.0f) && (g_hero.motion.velocity[2] > 0.0f)) || (g_hero.swing_anim_dir != 0))) {
            g_hero.swing_entry_push = 0;
            half_swing_frames = square_root(g_hero.swing_rest_length / g_hero.swing_gravity) * PI;
            swing_anim_phase = g_hero.swing_anim_dir;
            if (swing_anim_phase != 0) {
                swinging_forward = swing_anim_phase == 1;
            } else {
                (*(VecQuad*)v30) = *(VecQuad *)g_hero.motion.displacement;
                swinging_forward = hero_get_speed_along_forward((s32) ((VecQuad*)v30)) > 0.0f;
            }
            if (swinging_forward != 0) {
                if (hero_moby->next_seq != 0x35) {
                    set_hero_animation_pal(HERO_ANIM_SWING_ON, 6, 14.0f);
                    g_hero.swing_anim_dir = 1;
                } else {
                    forward_anim_moby = g_hero.moby;
                    if (forward_anim_moby->seq == forward_anim_moby->next_seq) {
                        AdjustHeroAnimationSpeedForTargetFrame(42.0f, half_swing_frames, 0.5f, -1.0f);
                        g_hero.swing_anim_dir = 0;
                    }
                }
            } else if (hero_moby->next_seq != 0x35) {
                set_hero_animation_pal(HERO_ANIM_SWING_ON, 0x15, 7.0f);
                g_hero.swing_anim_dir = 2;
            } else {
                back_anim_moby = g_hero.moby;
                if (back_anim_moby->seq == back_anim_moby->next_seq) {
                    AdjustHeroAnimationSpeedForTargetFrame(12.0f, half_swing_frames, 0.5f, -1.0f);
                    g_hero.swing_anim_dir = 0;
                }
            }
        }
        break;
    case HERO_STATE_WRENCH_SLAM:
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_state_params_l09[g_hero.attack_record].end_frame)) {
            g_hero.items[0].timer = 2;
        }
        g_hero.target_speed = 0.0f;
        long_jump = 0;
        if ((*(s64 *)&g_hero.ground_type & (0xFFFFULL << 40)) || (g_hero.on_deadly_ground != 0) || (g_hero.ground_distance > 4.0f)) {
            long_jump = 1;
        }
        jump_target_moby = g_hero.melee_target;
        if (jump_target_moby != 0) {
            FastVecSub((s32)((VecQuad*)v0), (int)jump_target_moby->position, (s32) g_hero.motion.pos);
            jump_target_distance = cam_get_view_space_vector_length((s32)((VecQuad*)v0));
            if (((jump_target_distance > 2.0f) && (jump_target_distance < 5.0f)) || (long_jump != 0)) {
                g_hero.target_speed = PAL_SPEED(0.075f);
            }
            hero_approach_speed(PAL_ACCEL(PER_SEC_SQ(25)), PAL_ACCEL(PER_SEC_SQ(25)));
            vec_scale_to_length((s32) ((VecQuad*)v10), (s32)((u8 *)&g_hero), g_hero.ground_speed);
            cam_set_view_space_vector_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0f);
            FastVecAdd((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, (s32) ((VecQuad*)v10));
        } else {
            if ((long_jump != 0) && (g_hero.state_timer < 0x3a)) {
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
        ground_clearance = g_hero.ground_distance;
        launch_rise_speed = 0.15400001f;
        if (ground_clearance > 2.25f) {
            launch_rise_speed = 0.07700001f;
        } else if (ground_clearance > 1.8f) {
            launch_rise_speed = 0.10780001f;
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
                g_camera_l09.shake[2].amplitude = 0.1f;
                g_camera_l09.shake[2].frames = 0x19;
                g_hero.charge_hit_timer = 0x1d;
                g_camera_l09.shake[0].frames_max = 0;
            }
        }
        jump_frames = g_hero.state_timer;
        launch_end_frame = 0xc;
        if (jump_frames < 7) {
            temp_s0_2 = g_hero.motion.velocity;
            rise_speed = cam_get_view_space_height((s32) temp_s0_2);
            ApproachValue((s32) &rise_speed, launch_rise_speed, PAL_SPEED(0.05f));
            cam_set_view_space_height((s32) temp_s0_2, (s32) temp_s0_2, rise_speed);
        } else if (jump_frames > launch_end_frame) {
            temp_s1_4 = g_hero.motion.velocity;
            hero_apply_mode_transform((s32) temp_s1_4, (s32) temp_s1_4, 0.052f);
            if (cam_get_view_space_height((s32) temp_s1_4) < 0.0f) {
                g_hero.slam_descending = 1.0f;
            }
            max_fall_speed = -0.74000007f;
            if (g_spherical_world_l09 != 0) {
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
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_state_params_l09[g_hero.attack_record].end_frame)) {
            g_hero.items[0].timer = 2;
        }
        keep_heading = (g_hero.state.prev == HERO_STATE_LOOK) && (g_hero.state.prev_timer >= 0x12);
        if (keep_heading == 0) {
            if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
                wide_turn = 0;
                if (g_hero.gravity_mode != HERO_GRAVITY_WORLD_DOWN) {
                    temp_s0_3 = g_hero.melee_target_dir;
                    aim_angle_delta = hero_get_direction_angle_delta((s32) temp_s0_3, 0);
                    aim_turn_amount = hero_get_direction_angle_delta((s32) temp_s0_3, 1);
                } else {
                    aim_angle_delta = fast_subtract_rotations(g_hero.attack_target_yaw, g_hero.motion.rot[2]);
                    aim_turn_amount = math_shortest_angle_delta(1, g_hero.attack_target_yaw, g_hero.motion.rot[2]);
                }
                if (aim_turn_amount < DEG(250)) {
                    wide_turn = 1;
                }
                if (aim_angle_delta > 0.0f) {
                    g_hero.anim_speed = (f32) (1.0f / (aim_turn_amount + 1.0f));
                }
                g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
                qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
                if (wide_turn != 0) {
                    hero_steer_heading(1, PAL_ACCEL(0.057f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(970)));
                } else {
                    hero_steer_heading(0, PAL_ACCEL(0.057f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(970)));
                }
            } else {
                    may_auto_aim = 1;
                    if ((g_hero.state.current == HERO_STATE_AIMED_ATTACK) && (g_hero.state_timer >= 0xa)) {
                        may_auto_aim = 0;
                    } else if ((g_hero.anim_changing == 0) && (g_hero.anim_frame > 6.0f)) {
                        may_auto_aim = 0;
                    }
                    if (may_auto_aim != 0) {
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
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_state_params_l09[g_hero.attack_record].hit_end_frame)) {
            g_hero.items[0].timer = 2;
        }
        attack_target_moby = g_hero.melee_target;
        g_hero.target_speed = 0.0f;
        attack_def = &g_hero_state_params_l09[g_hero.attack_record];
        if (((s32)attack_target_moby != 0) && (g_hero.state_timer < 3)) {
            attacker_position = &g_hero.motion;
            attack_target_distance = vec_distance_xy((int)attack_target_moby->position, (s32)attacker_position);
            if (g_spherical_world_l09 != 0) {
                attack_target_distance = fast_vec_dist(g_hero.melee_target->position, (s32)attacker_position);
            }
            attack_target_distance = attack_target_distance - 0.5f;
            if (attack_target_distance < 0.0f) {
                attack_target_distance = 0.0f;
            }
            attack_kind = (attack_def->swing);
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
                lunge_scale = reach_error * PER_SEC_SQ(4000);
                if (max_lunge_scale < lunge_scale) {
                    lunge_scale = max_lunge_scale;
                }
                if (lunge_scale > 1.0f) {
                    g_hero.speed_scale = lunge_scale;
                }
            }
        }
        lunge_kind = (attack_def->swing);
        switch (lunge_kind) {
        case 0:
            if (g_hero.anim_frame < 18.0f) {
                g_hero.target_speed = g_hero.speed_scale * PAL_SPEED(PER_SEC(4.4f));
            }
            break;
        case 1:
            attack_anim_time = g_hero.anim_frame;
            if ((g_hero.anim_changing != 0) || (attack_anim_time < 9.0f)) {
                if (attack_anim_time > 8.0f) {
                    g_hero.target_speed = g_hero.speed_scale * 0.060000002f;
                } else if (attack_anim_time > 7.0f) {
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
            attack_angle_delta = hero_get_direction_angle_delta((s32)g_hero.melee_target_dir, 0);
        } else {
            attack_angle_delta = fast_subtract_rotations(g_hero.attack_target_yaw, g_hero.motion.rot[2]);
        }
        attack_angle_abs = math_fabs(attack_angle_delta);
        if (((attack_def->swing) == 1) && (attack_angle_delta > 0.0f)) {
            g_hero.anim_speed = (f32) (1.0f / (attack_angle_abs + 1.0f));
        }
        g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
        qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
        hero_steer_heading(0, PAL_ACCEL(0.05f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(970)));
    } else {
        attack_may_aim = 1;
        if (((attack_def->swing) == 1) && (g_hero.anim_changing == 0) && (g_hero.anim_frame > 7.0f)) {
            attack_may_aim = 0;
        }
        if (attack_may_aim != 0) {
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
        if (g_spherical_world_l09 != 0) {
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
            hero_select_aim_target_l00(11.0f, DEG(50), -1.0f);
        }
        strike_start_frame = 0x8;
        trail_change_frame = 0xF;
        swing_frames = g_hero.state_timer;
        g_hero.target_speed = 0.0f;
        if (swing_frames > strike_start_frame) {
            if (swing_frames < 0xf) {
                g_hero.target_speed = PAL_SPEED(0.3f);
            }
        }
        if ((g_hero.state_timer == 7) && (g_hero.motion.platform_speed < PAL_SPEED(PER_SEC(20)))) {
            weapon_trail = &g_hero.trail;
            moby_trail_start((s32) g_hero.moby, (s32)weapon_trail);
            moby_trail_add_copy((s32)weapon_trail, 0x30, 2, 0.0f);
            moby_trail_add_copy((s32)weapon_trail, 0x17, 4, 0.0f);
            moby_trail_add_copy((s32)weapon_trail, 0xC, 6, 0.0f);
        }
        trail_mode = (g_hero.state_timer > trail_change_frame) ? 5 : 0;
        moby_trail_update((s32) (&g_hero.trail), trail_mode);
        if (g_hero.state_timer > strike_start_frame) {
            hero_approach_speed(PAL_ACCEL(PER_SEC_SQ(190)), PAL_ACCEL(0.025f));
        }
        if (g_hero.heading_locked != 0) {
            hero_compute_push_direction(g_hero.attack_target_yaw);
        } else {
            hero_compute_push_direction(99999.0f);
        }
        if (g_hero.state.current == HERO_STATE_WALLOPER_ATTACK) {
            hit_frames = g_hero.state_timer;
            if ((hit_frames > strike_start_frame) && (hit_frames < 0x12)) {
                weapon_moby = g_hero.items[0].moby;
                if (weapon_moby != 0) {
                    hit_origin = &g_hero.motion;
                    v30[0] = 2.0f * FastCos(g_hero.motion.rot[2]);
                    v30[1] = 2.0f * FastSin(g_hero.motion.rot[2]);
                    v30[2] = 1.3f;
                    make_hit_descriptor((s32)((VecQuad*)v0), (s32) g_hero.moby, 0x30000, 3.0f, (s32) ((VecQuad*)v30));
                    (*(u8*)((u8*)v10+9)) = 3;
                    v0[3] = HIT_PUSH_MARK;
                    (*(u8*)((u8*)v10+8)) = 0;
                    sweep_yaw = g_hero.motion.rot[2];
                    (*(u16*)((u8*)v10+0xA)) = ((u16)weapon_moby->oclass);
                    v40[0] = FastCos(sweep_yaw) * 0.8f;
                    center_offset_y = FastSin(sweep_yaw) * 0.8f;
                    v40[2] = 0.55f;
                    v40[1] = center_offset_y;
                    FastVecAdd((s32) v40, (s32) v40, (s32)hit_origin);
                    part_emit_effects_at_nearby_mobys_pal((s32) weapon_moby, coll_process_hit(0.8f, (s32) v40, 0, (s32) weapon_moby, (s32)((VecQuad*)v0)));
                    sweep_yaw = FastAddRotations(g_hero.motion.rot[2], -DEG(50));
                    v40[0] = FastCos(sweep_yaw) * 0.8f;
                    right_offset_y = FastSin(sweep_yaw) * 0.8f;
                    v40[2] = 0.55f;
                    v40[1] = right_offset_y;
                    FastVecAdd((s32) v40, (s32) v40, (s32)hit_origin);
                    part_emit_effects_at_nearby_mobys_pal((s32) weapon_moby, coll_process_hit(0.8f, (s32) v40, 0, (s32) g_hero.moby, (s32)((VecQuad*)v0)));
                    sweep_yaw = FastAddRotations(g_hero.motion.rot[2], DEG(50));
                    v40[0] = FastCos(sweep_yaw) * 0.8f;
                    left_offset_y = FastSin(sweep_yaw) * 0.8f;
                    v40[2] = 0.55f;
                    v40[1] = left_offset_y;
                    FastVecAdd((s32) v40, (s32) v40, (s32)hit_origin);
                    part_emit_effects_at_nearby_mobys_pal((s32) weapon_moby, coll_process_hit(0.8f, (s32) v40, 0, (s32) weapon_moby, (s32)((VecQuad*)v0)));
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
            hero_select_aim_target_l00(11.0f, DEG(50), -1.0f);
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
        kick_up_dust = 0;
        if ((g_hero.in_water != 0) && (g_hero.water_depth < 0.25f)) {
            kick_up_dust = 1;
        }
        if ((g_hero.wading != 0) || (kick_up_dust != 0)) {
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
                g_hero.run_turning = 1;
                if ((math_fabs(g_hero.motion.yaw_error) > DEG(120)) && (g_hero.stick_magnitude == 1.0f)) {
                    g_hero.run_quick_turn = 1;
                }
            }
            latest_stick_angle = ReadPadFloatHistory(1);
            if ((FastDiffRots(latest_stick_angle, ReadPadFloatHistory(7)) > DEG(110)) && (math_fabs(g_hero.motion.yaw_error) > DEG(70)) && (g_hero.stick_magnitude == 1.0f)) {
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
            impulse = g_hero.move_impulse;
            hero_build_move_impulse(0.7f, 0.0f);
            (*(VecQuad*)v0) = *(VecQuad *)g_hero.move_impulse;
            boosted_speed = g_hero.target_speed + hero_get_speed_along_forward((s32)((VecQuad*)v0));
            g_hero.target_speed = boosted_speed;
            if (boosted_speed < 0.014f) {
                g_hero.target_speed = PAL_SPEED(PER_SEC_SQ(42));
            }
            vec_clear_128((s32) impulse);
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
                turn_error = math_fabs(g_hero.motion.yaw_error);
                if (((g_hero.stick_magnitude < 0.9f) || ((g_hero.item_anim_held != 0) && (g_hero.run_quick_turn == 0))) && (turn_error > DEG(45))) {
                    accel_scale = 0.0f;
                }
                hero_set_turn_rates_pal();
            }
        }
        hero_apply_mode_pose_offsets_pal();
        UpdateHeroLeanAndSwayParameters();
        if (g_hero.run_quick_turn != 0) {
            skid_speed_cap = 0.119f - (math_fabs(g_hero.motion.yaw_error) * PAL_SPEED(0.029178405f));
            if (skid_speed_cap < 0.0f) {
                skid_speed_cap = 0.0f;
            }
            if (skid_speed_cap < g_hero.target_speed) {
                g_hero.target_speed = skid_speed_cap;
            }
        }
        run_accel = accel_scale * PAL_ACCEL(0.005f);
        run_decel = 0.008f;
        if (g_hero.run_quick_turn != 0) {
            skid_scale = DEG(150) - g_hero.motion.yaw_error;
            if (skid_scale > 1.0f) {
                skid_scale = 1.0f;
            }
            if (skid_scale < 0.2f) {
                skid_scale = 0.2f;
            }
            run_decel = 0.0068000006f;
            g_hero.target_speed = (f32) (g_hero.target_speed * skid_scale);
        }
        sharp_turn_error = math_fabs(g_hero.motion.yaw_error);
        if ((g_hero.stick_magnitude < 0.75f) && (sharp_turn_error > DEG(35))) {
            turn_slow_scale = 1.0f - (sharp_turn_error * 0.4f);
            if (turn_slow_scale < 0.0f) {
                turn_slow_scale = 0.0f;
            }
            g_hero.target_speed = (f32) (g_hero.target_speed * turn_slow_scale);
        }
        hero_approach_speed(run_accel, run_decel);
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
        pad_clamp_stick_to_unit_range((s32)((VecQuad*)v0), (s32) g_hero.swim_stick, PAL_ACCEL(0.17f));
        turn_rate = (g_hero.stick_magnitude * 0.024434613f) * v0[0];
        if (g_spherical_world_l09 == 0) {
            if (g_hero.state_timer < 0x32) {
                turn_rate *= 0.1f;
                g_hero.target_speed = PAL_SPEED(0.5f);
            }
        }
        if (g_hero.stick_magnitude > 0.2f) {
            hero_rotate_matrix(0.0f, 0.0f, turn_rate);
        }
        hero_approach_speed(PAL_ACCEL(PER_SEC_SQ(100)), 0.006f);
        hero_compute_push_direction(99999.0f);
        if (g_spherical_world_l09 != 0) {
            qcopy(v10, g_hero.ground_point);
            hero_apply_mode_transform_reversed((s32) ((VecQuad*)v10), (s32) ((VecQuad*)v10), 0.17f);
            vec_spring_to_target((s32) g_hero.motion.pos, (s32) ((VecQuad*)v10), (s32) g_hero.swim_pos_vel, PAL_ACCEL(0.04f), PAL_ACCEL(0.3f), PAL_SPEED(0.125f));
        } else {
            math_spring_float_to_goal((s32) &g_hero.motion.pos[2], (s32) g_hero.swim_pos_vel, g_hero.ground_z + 0.17f, PAL_ACCEL(0.04f), PAL_ACCEL(0.3f), PAL_SPEED(0.125f));
        }
        FastVecScale((s32) ((VecQuad*)v10), (s32)g_hero.motion.displacement, 3.0f);
        FastVecAdd((s32) ((VecQuad*)v10), (s32) ((VecQuad*)v10), (s32)g_hero.motion.body_center);
        bump_hit_count = coll_process_hit(0.57f, (s32) ((VecQuad*)v10), 0, (s32) g_hero.moby, 0);
        if (bump_hit_count != 0) {
            FastVecScale((s32) ((VecQuad*)v20), (s32)g_hero.motion.displacement, 7.0f);
            for (bump_hit_index = 0; bump_hit_index < bump_hit_count; bump_hit_index++) {
                if (moby_is_in_special_class_range(((s32 *)g_nearby_mobys_l09)[bump_hit_index]) != 0) {
                    moby_queue_hit(((s32 *)g_nearby_mobys_l09)[bump_hit_index], (s32) g_hero.moby, 0x10000, (s32) g_hero.motion.pos, (s32) ((VecQuad*)v20), 1.0f);
                }
            }
        }
        cam_set_limits_first(PAL_ACCEL(0.017f), PAL_ACCEL(0.3f));
        cam_set_limits_third(PAL_ACCEL(0.025f), PAL_ACCEL(0.3f));
        cam_set_limits_fourth(PAL_ACCEL(0.03f), PAL_ACCEL(0.27f));
        lean = turn_rate * 27.0f;
        if (lean > 1.7f) {
            lean = 1.7f;
        } else if (lean < -1.7f) {
            lean = -1.7f;
        }
        half_lean = lean * 0.5f;
        g_hero_joint_eases_l09[HERO_JOINT_BASE].rot_target.f[0] = (f32) -lean;
        g_hero_joint_eases_l09[HERO_JOINT_HEAD].rot_target.f[2] = half_lean;
        g_hero_joint_eases_l09[HERO_JOINT_HEAD_BASE].rot_target.f[2] = half_lean;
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
            table_offset = FloatToInt(g_hero.anim_frame) * 4;
            table_base = g_hero_state_machine_table_l09;
            vec_scale_to_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, *(f32*)(table_offset + table_base) * 0.5f);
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
        if (g_hero.state.current == HERO_STATE_GRAPPLE_SWING_FALL) {
            target_tilt = 0.0f;
            if (g_hero.ground_distance > 4.0f) {
                target_tilt = 0.43633235f;
            }
            qcopy(v0, g_hero.motion.rot);
            math_approach_with_velocity((s32) &v0[1], target_tilt, (s32) &g_hero.motion.rot_spring_vel[1], PAL_ACCEL(0.02f), PAL_ACCEL(0.3f), PAL_SPEED(DEG_PER_SEC(150)), 0);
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
        pulse_step = (f32) math_lerp_int(0x2D0, 0xB4, g_hero.levitator_power * 0.02f) * PAL_SPEED(DEG_PER_SEC(1));
        gauge_popup_show(2, math_update_angle_and_blend((s32) (&g_hero.levitator_gauge_angle), 0x60FFFFFF, 0x40FFC0A0, pulse_step), 0, 1.0f - (g_hero.levitator_power * 0.02f));
        thrusting = g_pad_state.held & PAD_CROSS;
        if (g_hero.levitator_power == 0.0f) {
            thrusting = 0;
        }
        if (thrusting != 0) {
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
        vertical_speed = cam_get_view_space_height((s32)g_hero.motion.velocity);
        if ((g_hero.levitator_power > 25.0f) && (g_hero.levitator_low_frames < 0x4b) && (vertical_speed < 0.0f) && (hover_clearance = g_hero.ground_distance, (hover_clearance < 1.2f))) {
            hover_damping = (hover_clearance - 0.25f) * 1.0526315f;
            g_hero.levitator_low_frames = (s16) ((u16) g_hero.levitator_low_frames + 1);
            if (hover_damping < 0.0f) {
                hover_damping = 0.0f;
            }
            cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, vertical_speed * hover_damping);
            if (g_hero.ground_distance < 0.25f) {
                math_spring_float_to_goal((s32)&g_hero.motion.pos[2], (s32)&g_hero.levitator_power_vel, g_hero.ground_z + 0.25f, PAL_ACCEL(0.027f), PAL_ACCEL(0.3f), PAL_SPEED(PER_SEC(5)));
            }
        } else if (vertical_speed > 0.0f) {
            g_hero.levitator_low_frames = 0;
        }
        (g_camera_l09.water_offset) = cam_get_view_space_height((s32)g_hero.motion.velocity);
        hero_apply_mode_pose_offsets_pal();
        hero_resolve_stick_direction(g_hero.stick_magnitude * 0.24000001f, 0);
        if (g_hero.stick_magnitude < 0.2f) {
            g_hero.motion.move_yaw = (f32) g_hero.motion.rot[2];
        }
        hero_steer_heading(0, PAL_ACCEL(0.027f), PAL_ACCEL(0.3f), g_hero.stick_magnitude * PAL_SPEED(DEG(5)));
        drift_accel = 0.002f;
        if (g_hero.stick_magnitude < 0.2f) {
            drift_accel = PAL_ACCEL(PER_SEC_SQ(2));
        }
        hero_approach_velocity_pal(drift_accel);
        break;
    case HERO_STATE_PACK_GLIDE:
        if (hero_slot_item_id(3) == ITEM_HELI_PACK) {
            loop_voice = g_hero.sound_slots[4];
            if (loop_voice != -1) {
                loop_voice_slot = VOICE_ROW(loop_voice);
                if ((((s32)loop_voice_slot->voice.moby) == g_hero.moby) && (loop_voice_slot->voice.state != VOICE_FREE)) {
                    snd_stop_voice(loop_voice);
                }
            }
            g_hero.sound_slots[4] = -1;
            snd_update_slot_object(3, (s32) g_hero.moby, 2);
        } else {
            other_voice = g_hero.sound_slots[3];
            if (other_voice != -1) {
                other_voice_slot = VOICE_ROW(other_voice);
                if ((((s32)other_voice_slot->voice.moby) == g_hero.moby) && (other_voice_slot->voice.state != VOICE_FREE)) {
                    snd_stop_voice(other_voice);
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
        position_z = g_hero.motion.pos[2];
        if (position_z < g_hero.smoothed_ground_z) {
            ApproachValue((s32) &g_hero.smoothed_ground_z, position_z, PAL_SPEED(PER_SEC(4)));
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
                if (g_ripple_surfaces_l09 != 0) {
                    RippleDisturb(g_ripple_surfaces_l09, g_ripple_surface_count_l09, 0, g_hero.motion.pos[0], g_hero.motion.pos[1], 0.4f, 0.35f);
                }
            }
            scalar43 = g_hero.anim_frame;
            if ((scalar43 >= 4.0f) && (scalar43 <= 7.0f)) {
                EmitHeroRandomizedMotionEffects_pal(7, 0, 0);
            }
        }
        temp_a2_5 = g_hero.takeoff_frame;
        airborne_frames = g_hero.state_timer;
        if (airborne_frames == temp_a2_5) {
            qcopy(g_hero.fall_look_point, g_hero.motion.pos);
        }
        if ((g_hero.frames_since_landing != 0) || ((airborne_frames < temp_a2_5) && (air_state = g_hero.state.current, (air_state != HERO_STATE_HIGH_JUMP)) && (air_state != HERO_STATE_PACK_LONG_JUMP) && (air_state != HERO_STATE_JUMP_12) && (air_state != HERO_STATE_WALL_JUMP) && (air_state != HERO_STATE_LEDGE_JUMP) && (air_state != HERO_STATE_JUMP_137) && (air_state != HERO_STATE_CLANK_LEDGE_JUMP))) {
            hero_steer_heading(0, PAL_ACCEL(0.015f), PAL_ACCEL(0.2f), 0.30019668f);
            saved_speed = g_hero.ground_speed;
            if ((u8) g_hero.frames_since_landing >= 2) {
                g_hero.ground_speed = (f32) (saved_speed * 0.4f);
            }
            if (g_hero.locked_on != 0) {
                hero_compute_push_direction(g_hero.lock_yaw);
            } else {
                hero_compute_push_direction(99999.0f);
            }
            g_hero.ground_speed = saved_speed;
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
                hop_frames = g_hero.state_timer;
                if (hop_frames < (g_hero.takeoff_frame + 3)) {
                    cam_offset_point_by_side_direction((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, (f32) hop_frames * PAL_ACCEL(PER_SEC_SQ(16)));
                }
            }
            if (g_hero.state.current == HERO_STATE_PACK_JUMP) {
                flip_frames = g_hero.state_timer;
                if (flip_frames < 0x1c) {
                    cam_offset_point_by_side_direction((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, (f32) flip_frames * PAL_ACCEL(PER_SEC_SQ(53)));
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
                temp_s0_8 = g_hero.motion.velocity;
                landing_speed = vec_length_xy((s32) temp_s0_8);
                if (landing_speed > PAL_SPEED(PER_SEC(3.7f))) {
                    landing_speed = PAL_SPEED(PER_SEC(3.7f));
                }
                vec_set_length_xy((s32) temp_s0_8, (s32) temp_s0_8, landing_speed);
            }
        }
        temp_f1_14 = g_hero.ground_z;
        floor_z = g_hero.smoothed_ground_z;
        if (floor_z < temp_f1_14) {
            raised_floor_z = floor_z + PAL_ACCEL(PER_SEC(5));
            g_hero.smoothed_ground_z = raised_floor_z;
            if (temp_f1_14 < raised_floor_z) {
                g_hero.smoothed_ground_z = temp_f1_14;
            }
        }
        body_z = g_hero.motion.pos[2];
        if (body_z < g_hero.smoothed_ground_z) {
            g_hero.smoothed_ground_z = body_z;
        }
        if ((g_hero.takeoff_frame < g_hero.state_timer) && (cam_get_view_space_height((s32) g_hero.motion.velocity) < 0.001f) && ((g_hero.velocity_keys_active == 0) || (g_hero.state_timer > g_hero.velocity_keys_end_frame)) && ((g_hero.state.current != HERO_STATE_DOUBLE_JUMP) || (g_hero.state_timer >= 0xf))) {
            pending_value = g_hero.fall_gravity;
            g_hero.past_jump_apex = 1;
            if (pending_value != 0.0f) {
                g_hero.jump_gravity = pending_value;
            }
        }
        if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            hero_apply_mode_pose_offsets_pal();
        }
        air_state_now = g_hero.state.current;
        if ((air_state_now == HERO_STATE_PACK_LONG_JUMP) || (air_state_now == HERO_STATE_THRUSTER_JUMP)) {
            moby_trail_update((s32) (&g_hero.trail), (g_hero.state_timer < 0xb) ? 0 : 2);
        }
        if (g_hero.state.current == HERO_STATE_BOUNCE_JUMP) {
            moby_trail_update((s32) (&g_hero.trail), (g_hero.state_timer < 0xc) ? 0 : 2);
        }
        if (g_hero.state.current == HERO_STATE_PACK_LONG_JUMP) {
            if (g_hero.state_timer >= 8) {
                if (g_hero.anim_frame < 28.0f) {
                    hero_build_relative_point((s32)((VecQuad*)v0), 1, 0.8f, 0.0f, 0.3f);
                    swipe_hit_count = coll_process_hit(0.9f, (s32)((VecQuad*)v0), 0, (s32) g_hero.moby, 0);
                    if (swipe_hit_count != 0) {
                        FastVecScale((s32) ((VecQuad*)v10), (s32) g_hero.motion.displacement, 7.0f);
                        for (swipe_hit_index = 0; swipe_hit_index < swipe_hit_count; swipe_hit_index++) {
                            if (moby_is_in_special_class_range(((s32 *)g_nearby_mobys_l09)[swipe_hit_index]) != 0) {
                                moby_queue_hit(((s32 *)g_nearby_mobys_l09)[swipe_hit_index], (s32) g_hero.moby, 0x10000, (s32) g_hero.motion.pos, (s32) ((VecQuad*)v10), 1.0f);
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
    case HERO_STATE_HURT:
        coast_speed = cam_get_view_space_vector_length((s32)g_hero.motion.velocity);
        coast_decel = PAL_ACCEL(PER_SEC_SQ(4));
        if ((g_hero.air_frames == 0) && (g_hero.state_timer >= 0x9)) {
            coast_decel = 0.004f;
        }
        coast_speed = coast_speed - coast_decel;
        if (coast_speed < 0.0f) {
            coast_speed = 0.0f;
        }
        if (g_hero.on_magnet_ground != 0) {
            hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        }
        var_s0_3 = g_hero.motion.velocity;
        cam_set_view_space_vector_length((s32) var_s0_3, (s32) var_s0_3, coast_speed);
        hero_apply_mode_transform((s32) var_s0_3, (s32) var_s0_3, 0.004f);
        break;
    case HERO_STATE_SURFACE_HURT:
        qzero(g_drive_velocity_view);
        g_hero.motion.velocity[2] = -PAL_SPEED(PER_SEC(23));
        break;
    case HERO_STATE_APPROACH_TARGET_POSE:
        FastVecSub((s32)((VecQuad*)v0), (s32)g_hero.target_pose, (s32)g_hero.motion.pos);
        g_hero.motion.move_yaw = fast_arc_tan(v0[0], v0[1]);
        move_distance = vec_length_xy((s32)((VecQuad*)v0));
        if (move_distance > 0.2f) {
            g_hero.stick_magnitude = 1.0f;
            g_hero.motion.move_yaw = fast_arc_tan(v0[0], v0[1]);
            g_hero.target_speed = move_distance;
            if (move_distance < g_hero_walk_speed_ranges_l09[0][2]) {
                g_hero.target_speed = g_hero_walk_speed_ranges_l09[0][1] * PAL_SPEED(PER_SEC(1));
            } else {
                g_hero.target_speed = g_hero_walk_speed_ranges_l09[1][1] * PAL_SPEED(PER_SEC(1));
            }
            if (g_hero.vehicle_mode == HERO_AS_CLANK) {
                g_hero.target_speed = PAL_SPEED(PER_SEC(0.9f));
            }
        } else {
            g_hero.stick_magnitude = 1.0f;
            g_hero.motion.move_yaw = (f32) g_hero.target_pose[3];
            g_hero.target_speed = 0.0f;
        }
        approach_scale = 1.0f;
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
        hero_approach_speed(approach_scale * PAL_ACCEL(0.005f), 0.008f);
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
            qcopy(v10, g_hero.motion.body_center);
            found = coll_process_hit(g_hero.capsule_radius + 0.2f, (s32)((VecQuad*)v10), 0, (s32) g_hero.moby, 0);
            for (k = 0; k < found; k++) {
                m = ((s32 *)g_nearby_mobys_l09)[k];
                if (m != 0) {
                    switch (*(s16 *)(m + 0xAA)) {
                    case 0xCB:
                        moby_queue_hit(m, (s32) g_hero.moby, 0x10000, (s32) g_hero.motion.body_center, (s32) g_impact_effect_data, 100.0f);
                        break;
                    case 0x1366:
                        moby_raise_state_to_8_l00();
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
        FastVecSub((s32)((VecQuad*)v0), (s32)g_hero.target_pose, (s32)g_hero.motion.pos);
        if (FastVecDot((s32)((VecQuad*)v0), (s32)g_hero.motion.momentum) < 0.0f) {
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
    case HERO_STATE_BURN_DEATH:
        part_emit_hero_radial_particles_pal();
        /* fallthrough */
    case HERO_STATE_DEADLY_GROUND_SINK:
        vec_clear_128((s32)g_hero.motion.velocity);
        (*(f32*)((s8 *)((g_hero.motion.velocity)) + 8)) = -PAL_SPEED(PER_SEC(1));
        break;
    case 0x60:
    case HERO_STATE_CUTSCENE:
        vec_clear_128((s32)g_hero.motion.velocity);
        break;
    }
    if (prev_substate != g_hero.state.step) {
        g_hero.step_frames = 0;
    }
    if (prev_anim_id != hero_moby->next_seq) {
        g_hero.anim_seq_frames = 0;
    }
}
