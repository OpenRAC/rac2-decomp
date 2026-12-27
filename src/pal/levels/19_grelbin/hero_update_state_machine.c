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
extern f32 g_hero_walk_speed_ranges_l19[][4] MACRO_ADDR;
extern s32 g_spherical_world_l19 MACRO_ADDR;
extern u8 g_hero_state_value_data[];
extern s32 g_target_lock_disabled_l19 MACRO_ADDR;
extern s32 g_level_frame_count_l19 MACRO_ADDR;
extern s32 g_ripple_surfaces_l19 MACRO_ADDR;
extern s32 g_ripple_surface_count_l19 MACRO_ADDR;
extern CameraSystem g_camera_l19;
extern u8 g_nearby_mobys_l19[];
extern HeroEase g_hero_joint_eases_l19[];
extern HeroAttack g_hero_state_params_l19[];
extern u8 g_hero_blend_table_l19[];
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
extern void hero_select_aim_target_l00(f32, f32, f32);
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
extern s32 hero_set_move_state_l19_pal(s32, s32);
extern char g_impact_effect_data[] MACRO_ADDR;
extern void moby_raise_state_to_8_l00();
extern void moby_raise_state_to_eight_copy();

/* Per-frame update of the hero state machine on Grelbin: reads the pad and runs the current movement state (PAL: 50 Hz speeds). */
void hero_update_state_machine_l19_pal(void) {
    f32 accel_factor;
    s32 frames_per_step;
    s32 *cnt32;
    f32 vec0[4] __attribute__((aligned(16)));
    f32 vec10[4] __attribute__((aligned(16)));
    f32 vec20[4] __attribute__((aligned(16)));
    f32 vec30[4] __attribute__((aligned(16)));
    f32 hit_point[4] __attribute__((aligned(16)));
    f32 probe_point[4] __attribute__((aligned(16)));
    f32 ledge_edge[4] __attribute__((aligned(16)));
    f32 local_frame[16] __attribute__((aligned(16)));
    f32 push_vec[4] __attribute__((aligned(16)));
    f32 rope_offset[4] __attribute__((aligned(16)));
    f32 hand_point[4] __attribute__((aligned(16)));
    f32 stick_turn;
    f32 k03;
    s32 next_anim;
    s32 next_blend;
    f32 run_accel;
    void *external_push;
    Moby *face_moby_aa4;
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
    s32 strike_start_time;
    s32 strike_end_time;
    s32 fall_start_time;
    s32 follower_mode;
    f32 k02;
    s32 down_hold_count;

    f32 coast_speed;
    f32 sink_drift_speed;
    f32 arrival_frames;
    f32 stack_ec;
    f32 clamped_speed;
    f32 boosted_speed;
    f32 vertical_speed;
    s32 stack_fc;
    f32 stack_100;
    s32 stack_104;
    f32 stack_108;
    f32 stack_10c;
    f32 glide_vertical_speed;
    s32 entry_substate;
    s32 entry_anim;
    s32 stack_11c;
    f32 anim_rate;
    f32 side_yaw;
    f32 hand_offset_y;
    f32 flat_swing_speed;
    f32 boost_dir_y;
    f32 air_target_distance;
    f32 hit_y_ahead;
    f32 float_val_9;
    f32 hit_y_right;
    f32 float_val_11;
    f32 hit_y_left;
    f32 half_lean;
    f32 float_val_14;
    f32 float_val_15;
    f32 float_val_16;
    f32 float_val_17;
    f32 float_val_18;
    f32 float_val_19;
    f32 float_val_20;
    f32 float_val_21;
    f32 raised_z;
    f32 roll_bend;
    f32 goal_distance;
    f32 paddle_velocity_y;
    f32 target_distance;
    f32 pull_offset_y;
    f32 frames_left;
    f32 float_val_29;
    f32 pump_y;
    f32 swing_speed;
    f32 max_swing_speed;
    f32 float_val_33;
    f32 float_val_34;
    f32 hover_vertical_speed;
    f32 glide_z;
    f32 float_val_37;
    f32 decayed_speed;
    f32 float_val_39;
    f32 float_val_40;
    f32 float_val_41;
    f32 sink_ratio_override;
    f32 landing_anim_time;
    f32 float_val_44;
    f32 hero_z;
    f32 landing_value;
    f32 float_val_47;
    f32 swim_anim_time;
    f32 small_pitch_bend;
    f32 paddle_anim_time;
    f32 float_val_51;
    f32 height_above_ground;
    f32 swing_time;
    f32 combo_turn_size;
    f32 pushed_speed;
    f32 old_pitch;
    f32 float_val_57;
    f32 float_val_58;
    f32 float_val_59;
    f32 float_val_60;
    f32 float_val_61;
    f32 float_val_62;
    f32 saved_speed;
    f32 float_val_64;
    f32 float_val_65;
    f32 current_stick_yaw;
    f32 paddle_speed;
    f32 drag_amount;
    f32 old_rope_length;
    f32 rope_length_change;
    f32 half_period;
    f32 float_val_72;
    f32 range_error;
    f32 recent_stick_yaw;
    f32 climb_angle;
    f32 target_roll;
    f32 float_val_77;
    f32 pitch_step;
    f32 hit_yaw;
    f32 float_val_80;
    f32 old_vertical_speed;
    f32 pitch_bend;
    f32 turn_sharpness;
    f32 slow_turn_sharpness;
    f32 float_val_85;
    f32 float_val_86;
    f32 hover_height;
    f32 tracked_z;
    f32 float_val_89;
    f32 float_val_90;
    f32 fall_damping;
    f32 jump_flat_speed;
    f32 slide_friction;
    f32 float_val_94;
    f32 float_val_95;
    f32 float_val_96;
    f32 min_input_scale;
    f32 aim_delta_size;
    f32 strike_range;
    f32 combo_turn_delta;
    f32 float_val_101;
    f32 float_val_102;
    f32 float_val_103;
    f32 float_val_104;
    f32 run_scale;
    f32 float_val_106;
    f32 float_val_107;
    f32 reach;
    f32 float_val_109;
    f32 lunge_scale;
    f32 float_val_111;
    f32 float_val_112;
    f32 tilt_target;
    f32 hover_accel;
    f32 float_val_115;
    f32 float_val_116;
    f32 turn_gain;
    f32 target_pitch;
    f32 down_pressure;
    f32 up_pressure;
    f32 stroke_speed;
    f32 lean_goal;
    f32 float_val_123;
    f32 float_val_124;
    f32 float_val_125;
    f32 speed_ratio;
    f32 skid_scale;
    f32 turn_slow_scale;
    f32 float_val_129;
    f32 float_val_130;
    f32 decel_rate;
    f32 float_val_132;
    f32 float_val_133;
    f32 float_val_134;
    f32 slide_speed;
    f32 target_yaw;
    f32 anchor_yaw;
    f32 pump_speed;
    f32 max_fall_speed;
    f32 aim_delta;
    f32 accel_scale;
    f32 run_decel;
    f32 float_val_143;
    f32 max_rise_speed;
    f32 float_val_145;
    f32 range_window;
    f32 turn_step;
    f32 float_val_148;
    f32 float_val_149;
    f32 float_val_150;
    f32 max_lunge_scale;
    f32 glide_speed;
    f32 sink_ratio;
    f32 swim_input_scale;
    f32 skid_speed_cap;
    f32 lean;
    f32 float_val_157;
    f32 reversal_speed_cap;
    s16 takeoff_time;
    s32 int_val_6;
    s16 swing_anim_phase;
    s32 full_press_frames;
    s32 up_hold_count;
    s32 int_val_10;
    s32 turn_anim;
    Moby *follow_moby;
    s32 splash_strength;
    s32 splash_count;
    s32 effect_strength;
    s32 int_val_16;
    Moby *air_target;
    Moby *combo_target;
    s32 int_val_19;
    s32 jump_time;
    s32 swim_voice;
    s32 int_val_22;
    s32 item_voice;
    s32 jump_voice;
    s32 int_val_25;
    s32 int_val_26;
    s32 int_val_27;
    Moby *new_moby;
    s32 hit_count;
    s32 int_val_30;
    s32 int_val_31;
    s32 int_val_32;
    s32 int_val_33;
    s32 swipe_hit_count;
    s32 swim_frames;
    s32 stat_frame;
    s32 sink_time;
    s32 pull_substate;
    s32 attack_time;
    s32 attack_type;
    s32 attack_kind;
    s32 strike_time;
    s32 int_val_43;
    s32 hit_time;
    s32 int_val_45;
    s32 flip_time;
    s32 long_jump_time;
    Moby *spawned_moby;
    s32 int_val_49;
    Moby *fading_moby;
    s32 surfacing_time;
    s32 swim_substate;
    s32 int_val_53;
    s32 int_val_54;
    s32 shallow_wading;
    s32 thrust_held;
    s32 ground_velocity;
    s32 bubble_delay_min;
    s32 int_val_59;
    s32 after_long_run;
    s32 may_auto_aim;
    s32 bubble_delay_max;
    s32 int_val_63;
    s32 hit_index;
    s32 j;
    s32 int_val_66;
    s32 wants_lunge;
    s32 fast_turn;
    s32 below_anchor;
    s32 int_val_70;
    s32 bubble_delay;
    s32 swinging_forward;
    s32 int_val_73;
    s32 int_val_74;
    s32 int_val_75;
    s32 table_offset;
    s32 int_val_77;
    s32 int_val_78;
    s32 may_aim_combo;
    s32 table_base;
    s32* ptr_val_7;
    s32* ptr_val_8;
    u16 int_val_81;
    u16 stat_count;
    u16 int_val_83;
    u32 int_val_84;
    u32 idle_state;
    u32 swim_state;
    u32 int_val_87;
    u32 int_val_88;
    u32 int_val_89;
    u32 int_val_90;
    u32 int_val_91;
    u32 jump_state;
    u32 final_state;
    u32 ground_state;
    u32 int_val_95;
    u8 int_val_96;
    u8 anim_now;
    u8 int_val_98;
    u8 int_val_99;
    void* ptr_val_9;
    void* ptr_val_10;
    void* ptr_val_11;
    void* ptr_val_12;
    void* ptr_val_13;
    VoicePoolRow *item_voice_slot;
    VoicePoolRow *jump_voice_slot;
    Moby *run_moby;
    VoicePoolRow *swim_voice_slot;
    Moby *follow_source;
    Moby *attach_moby;
    void* ptr_val_20;
    Moby *hero_moby;
    f32 pitch_to_target;
    f32 gauge_sweep;
    f32 min_swing_speed;
    Hero *hero_bubbles;
    void* ptr_val_22;
    void* ptr_val_23;
    void* ptr_val_24;
    MobyTrail *followers;
    void* ptr_val_26;
    void* ptr_val_27;
    void* ptr_val_28;
    void* ptr_val_29;
    void* ptr_val_30;
    void* ptr_val_31;
    void* ptr_val_32;
    HeroMotion *attack_position;
    HeroMotion *hit_origin;
    void* ptr_val_35;
    void* ptr_val_36;
    Hero *hero_base;
    HeroMotion *swing_position;
    HeroAttack *attack_entry;
    Moby *weapon_moby;
    void* ptr_val_41;
    Moby *bubble_gadget;
    void* ptr_val_43;
    HeroMotion *swing_base_position;
    Moby *back_swing_moby;
    Moby *ptr_val_46;
    void* ptr_val_47;
    Moby *speed_limit_moby;
    Moby *forward_swing_moby;
    Moby *landing_moby;
    Moby *anchor_moby;
    void* ptr_val_52;
    void* ptr_val_53;
    void* ptr_val_54;
    Hero *hero_data;
    void* ptr_val_56;
    void* ptr_val_57;
    void* ptr_val_58;
    void* ptr_val_59;
    void* ptr_val_60;
    Moby *face_moby_b10;

    entry_substate = g_hero.state.step;
    hero_moby = g_hero.moby;
    entry_anim = (s32) hero_moby->next_seq;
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
        idle_state = g_hero.state.current;
        if ((idle_state == HERO_STATE_LOOK) || (idle_state == HERO_STATE_LOOK_WITH_WEAPON)) {
            if (g_hero.hide_hero != 0) {
                (*(VecQuad*)vec0) = 0;
                vec0[0] = 1.0f;
                matrix_mul_vec3((s32) g_hero.motion.move_dir, (s32)((VecQuad*)vec0), (s32)g_camera_l19.matrix[0]);
                g_hero.motion.move_yaw = g_camera_l19.rot[2];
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
            if ((g_hero.stick_magnitude > 0.2f) || (anim_now = g_hero.moby->next_seq, (anim_now == 0xE)) || (anim_now == 0xF)) {
                if (g_hero.state.current == HERO_STATE_CROUCH) {
                    hero_steer_heading(0, PAL_ACCEL(0.002f), PAL_ACCEL(0.07f), 0.13962635f);
                }
                if (math_fabs(g_hero.motion.yaw_rate) > 0.0069813184f) {
                    turn_anim = g_hero.motion.yaw_rate < 0.0f;
                    turn_anim += 0xE;
                    if (g_hero.moby->next_seq != turn_anim) {
                        set_hero_animation_pal(turn_anim, 0, 4.0f);
                    }
                    anim_rate = math_fabs(g_hero.motion.yaw_rate) * 12.564863f;
                    g_hero.anim_speed = anim_rate;
                    if (anim_rate < 0.55f) {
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
            ground_state = g_hero.state.current;
            g_hero.target_speed = 0.0f;
            if (ground_state == HERO_STATE_STOP) {
                run_scale = g_hero.motion.move_slope + 1.0f;
                if (run_scale > 1.0f) {
                    run_scale = 1.0f;
                }
                run_moby = g_hero.moby;
                decel_rate = run_scale * 0.0108f;
                g_hero.stop_decel = decel_rate;
                if (run_moby->seq == run_moby->next_seq) {
                    speed_ratio = g_hero.motion.flat_speed / decel_rate;
                    if ((speed_ratio > 4.0f) && ((f32) run_moby->next_frame < 5.5f)) {
                        AdjustHeroAnimationSpeedForTargetFrame(13.0f, speed_ratio, 0.5f, -1.0f);
                        if (g_hero.anim_speed > 1.1f) {
                            g_hero.anim_speed = 1.1f;
                        }
                    } else if ((f32) g_hero.moby->next_frame > 6.5f) {
                        g_hero.anim_speed = 1.0f;
                    }
                }
            } else if (ground_state == HERO_STATE_CROUCH) {
                decel_rate = 0.0108f;
            } else {
                decel_rate = PAL_ACCEL(PER_SEC_SQ(17.7f));
            }
            hero_approach_speed(0.0f, decel_rate);
            vec_clear_128((s32)g_hero.motion.velocity);
            hero_shrink_vector_by_amount(decel_rate);
            if ((g_hero.on_magnet_ground != 0) && (g_status_flag_b[3] != 0)) {
                ground_velocity = g_hero.motion.velocity;
                if (g_hero.ground_distance > 0.2f) {
                    hero_apply_mode_transform(ground_velocity, ground_velocity + 0x30, 0.0088f);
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
    case HERO_STATE_FREEZE_IN_WATER:
        if (((s32)g_hero.freeze_moby) == 0) {
            new_moby = CreateMoby(MOBY_CLASS_ICE_CUBE);
            g_hero.freeze_moby = new_moby;
            if (((s32)g_hero.freeze_moby) != 0) {
            qcopy(new_moby->position, g_hero.motion.pos);
            qcopy(new_moby->rot, g_hero.motion.rot);
            new_moby->draw_dist = 0x40;
            g_hero.freeze_moby->in_view = 1;
            g_hero.freeze_moby->update_dist = 0;
            g_hero.freeze_moby->alpha = 0;
            spawned_moby = ((s32)g_hero.freeze_moby);
            (spawned_moby->flags) = (u16) ((spawned_moby->flags) | 0x800);
            refresh_moby_spatial_bounds(((s32)g_hero.freeze_moby));
            PlayMobySound(0, 0, ((s32)g_hero.freeze_moby));
            }
        }
        if (((s32)g_hero.freeze_moby) != 0) {
        g_hero.freeze_moby->alpha += FloatToInt(PAL_SPEED(5.0f));
        fading_moby = ((s32)g_hero.freeze_moby);
        if ((u8) (fading_moby->alpha) >= 0x81) {
            (fading_moby->alpha) = 0x80;
        }
        follow_moby = ((s32)g_hero.freeze_moby);
        follow_source = g_hero.moby;
        qcopy(follow_moby->position, follow_source->position);
        qcopy(follow_moby->rot, follow_source->rot);
        refresh_moby_spatial_bounds((s32)follow_moby);
        }
        g_hero.motion.velocity[2] = 0.0f;
        clamp_vec_length_xy((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, vec_length_xy((s32)g_hero.motion.velocity) * 0.90400004f);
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
            swim_voice = g_hero.sound_slots[5];
            if (swim_voice != -1) {
                swim_voice_slot = VOICE_ROW(swim_voice);
                if (((s32)swim_voice_slot->voice.moby) == g_hero.moby) {
                    if (swim_voice_slot->voice.state != VOICE_FREE) {
                        snd_stop_voice(swim_voice);
                    }
                }
            }
            g_hero.sound_slots[5] = -1;
        }
        if (g_hero.splash_effect_timer != 0) {
            FastDecTimer((s32) &g_hero.splash_effect_timer);
            splash_strength = (s32) ((u16) g_hero.splash_effect_timer << 0x10) >> 0x12;
            EmitHeroRandomizedMotionEffects_pal((splash_strength >= 9) ? 8 : splash_strength, 0, 0);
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
                surfacing_time = g_hero.state_timer;
                if (surfacing_time < 0xc) {
                    EmitHeroRandomizedMotionEffects_pal(((s32) (0x11 - surfacing_time) / 3) + 1, 1, 0);
                }
            }
        }
        swim_substate = g_hero.state.step;
        if (swim_substate == 1) {
            if (g_hero.state_timer == swim_substate) {
                part_emit_hero_dust_and_debris_pal(3, 0x10, 0);
                if (g_ripple_surfaces_l19 != 0) {
                    RippleDisturb(g_ripple_surfaces_l19, g_ripple_surface_count_l19, 0, g_hero.motion.pos[0], g_hero.motion.pos[1], 0.4f, -0.3f);
                }
                g_hero.splash_effect_timer = 0x3a;
            }
            swim_frames = g_hero.swim_enter_frames + 1;
            g_hero.swim_enter_frames = swim_frames;
            if (swim_frames >= 0x22) {
                g_hero.state.step = 0;
            }
        }
        stick_turn = 0.013962637f;
        stick_turn += (g_pad_state.analog[11] > g_pad_state.analog[10] ? g_pad_state.analog[11] : g_pad_state.analog[10]) * 0.010471976f;
        target_pitch = 0.0f;
        
        if ((((((PadDwords *)&g_pad_state)->held_pressed.l & (PAD_CROSS | PAD_SQUARE)) == 0x80)) || (g_hero.state.step == 1)) {
            up_pressure = g_pad_state.analog[11] * 1.5f;
            if (up_pressure > 1.0f) {
                up_pressure = 1.0f;
            }
            if (up_pressure < 0.2f) {
                up_pressure = 0.2f;
            }
            if (g_pad_state.model != 0x79) {
                up_hold_count = g_hero.swim_square_hold_frames + 1;
                g_hero.swim_cross_hold_frames = 0;
                up_pressure = ((f32) (s16) up_hold_count * 0.029411765f) + 0.5f;
                g_hero.swim_square_hold_frames = (u16) up_hold_count;
                if (up_pressure > 1.0f) {
                    up_pressure = 1.0f;
                }
            }
            if ((g_hero.state.step == 1) && (up_pressure < 0.35f)) {
                up_pressure = 0.35f;
            }
            target_pitch = up_pressure * DEG(78);
        } else if (g_pad_state.held & PAD_CROSS) {
            down_pressure = g_pad_state.analog[10] * 1.5f;
            if (down_pressure > 1.0f) {
                down_pressure = 1.0f;
            }
            if (down_pressure < 0.2f) {
                down_pressure = 0.2f;
            }
            if (g_pad_state.model != 0x79) {
                down_hold_count = g_hero.swim_cross_hold_frames + 1;
                g_hero.swim_square_hold_frames = 0;
                g_hero.swim_cross_hold_frames = down_hold_count;
                down_pressure = ((f32) (s16) down_hold_count * 0.029411765f) + 0.5f;
                if (down_pressure > 1.0f) {
                    down_pressure = 1.0f;
                }
            }
            if ((f32) g_hero.underwater_air < 1500.0f) {
                down_pressure = 1.0f;
            }
            target_pitch = down_pressure * -DEG(78);
        } else {
            g_hero.swim_cross_hold_frames = 0;
            g_hero.swim_square_hold_frames = 0;
        }
        if (g_pad_state.held & PAD_CROSS) {
            g_hero.jump_button_frames = (u16) (g_hero.jump_button_frames + 1);
            if (g_pad_state.analog[10] > 0.75f) {
                full_press_frames = g_hero.swim_hard_press_frames + 1;
                g_hero.swim_hard_press_frames = full_press_frames;
                if ((s16) full_press_frames >= 0x4c) {
                    stat_count = g_progress_statistics[11].count;
                    if (stat_count <= 0xFFFE) {
                        g_progress_statistics[11].count = (u16) (stat_count + 1);
                    }
                }
                stat_frame = g_frame_counter;
                if ((u32) g_progress_statistics[11].last_time < (u32) PAL_FRAMES(stat_frame)) {
                    g_progress_statistics[11].last_time = (u32) PAL_FRAMES(stat_frame);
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
            if ((g_level_frame_count_l19 - g_hero.swim_last_tap_frame) < 0x3a) {
                g_hero.swim_cross_tap_count++;
            }
            g_hero.swim_last_tap_frame = g_level_frame_count_l19;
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
        old_pitch = g_hero.motion.rot[1];
        math_approach_with_velocity((s32) &g_hero.motion.rot[1], target_pitch, (s32) (&g_hero.swim_pitch_vel), 0.0216f, PAL_ACCEL(0.2f), stick_turn, 0);
        pitch_step = fast_subtract_rotations(g_hero.motion.rot[1], old_pitch);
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
        swim_input_scale = g_hero.stick_magnitude;
        if ((g_pad_state.held & (PAD_CROSS | PAD_SQUARE)) || (g_hero.state.step == 1)) {
            if (swim_input_scale < 1.0f) {
                swim_input_scale = 1.0f;
            }
        }
        if (g_hero.stick_magnitude > 0.15f) {
            min_input_scale = 0.35f;
            if (g_hero.state.current == HERO_STATE_HYDRO_PACK_DASH) {
                min_input_scale = 0.4f;
            }
            if (swim_input_scale < min_input_scale) {
                swim_input_scale = min_input_scale;
            }
        }
        if ((g_hero.state.current != HERO_STATE_HYDRO_PACK_DASH) || !(g_pad_state.held & (PAD_R2 | PAD_R1))) {
            g_hero.target_speed = (f32) (g_hero.target_speed * swim_input_scale);
        }
        if (fast_dec_word_timer((s32)&g_hero.puff_timer) != 0) {
            hero_bubbles = &g_hero;
            moby_transform_joint_to_world((s32) g_hero.moby, 4, (s32)((VecQuad*)vec0));
            (*(VecQuad*)vec20) = 0;
            vec20[0] = 0.4f;
            matrix_mul_vec3((s32) ((VecQuad*)vec20), (s32) ((VecQuad*)vec20), (s32) g_hero.moby->rot_rows);
            FastVecAdd((s32)((VecQuad*)vec0), (s32)((VecQuad*)vec0), (s32) ((VecQuad*)vec20));
            qcopy(vec10, g_hero.motion.displacement);
            vec_scale_to_length((s32) ((VecQuad*)vec20), (s32) ((VecQuad*)vec20), PAL_SPEED(0.025f));
            FastVecAdd((s32) ((VecQuad*)vec10), (s32) ((VecQuad*)vec10), (s32) ((VecQuad*)vec20));
            vec10[2] += PAL_SPEED(PER_SEC(2));
            part_spawn_bubble_pal((s32)((VecQuad*)vec0), (s32) ((VecQuad*)vec10), 25200.0f, -1.0f);
            if ((f32) math_random_int_below(0x64) < 40.0f) {
                bubble_delay_min = 3;
                bubble_delay_max = 0x9;
            } else {
                bubble_delay_min = 0x21;
                bubble_delay_max = 0x4b;
            }
            hero_bubbles->puff_timer = math_random_int_range(bubble_delay_min, bubble_delay_max);
        }
        if (g_hero.state.current == HERO_STATE_HYDRO_PACK_DASH) {
            if (FastDecTimer((s32) &g_hero.pack_particle_timer) != 0) {
                bubble_gadget = g_hero.items[3].moby;
                if (bubble_gadget != 0) {
                    if (bubble_gadget->oclass == MOBY_CLASS_HYDRO_PACK) {
                        for (int_val_66 = 0; int_val_66 < 4; int_val_66++) {
                            moby_transform_joint_to_world((s32) bubble_gadget, int_val_66 % 2, (s32)((VecQuad*)vec0));
                            (*(VecQuad*)vec20) = 0;
                            vec20[0] = -0.15f;
                            matrix_mul_vec3((s32) ((VecQuad*)vec20), (s32) ((VecQuad*)vec20), (s32) g_hero.moby->rot_rows);
                            FastVecAdd((s32)((VecQuad*)vec0), (s32)((VecQuad*)vec0), (s32) ((VecQuad*)vec20));
                            vec0[0] += math_random_float_range(0.0f, 0.03f);
                            vec0[1] += math_random_float_range(0.0f, 0.03f);
                            vec0[2] += math_random_float_range(0.0f, 0.03f);
                            qcopy(vec10, g_hero.motion.displacement);
                            vec_add_offset((s32) ((VecQuad*)vec10), (s32) ((VecQuad*)vec10), -PER_SEC(0.9f), g_hero.motion.rot[2], g_hero.motion.rot[1]);
                            g_hero.pack_particle_timer = FloatToInt((PAL_SPEED(PER_SEC(7)) - g_hero.ground_speed) * 28.571424f);
                            part_spawn_bubble_pal((s32)((VecQuad*)vec0), (s32) ((VecQuad*)vec10), math_random_float_range(6300.0f, 9450.0f), -1.0f);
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
        climb_angle = FastAddRotations(-g_hero.motion.rot[1], 0.0f);
        swim_state = g_hero.state.current;
        if (swim_state == HERO_STATE_HYDRO_PACK_DASH) {
            vec_build_spherical_offset((s32) g_hero.motion.velocity, g_hero.ground_speed, g_hero.motion.rot[2], climb_angle);
        } else if (swim_state == HERO_STATE_SWIM) {
            stroke_speed = g_hero.ground_speed * math_blend_table_entries_by_clock((s32)g_hero_blend_table_l19, 0x1E) * 5.0f;
            if ((g_hero.state.prev == HERO_STATE_HYDRO_PACK_DASH) && (g_hero.state_timer < 0xc) && (stroke_speed < 0.09f)) {
                stroke_speed = 0.09f;
            }
            vec_build_spherical_offset((s32)g_hero.motion.velocity, stroke_speed, g_hero.motion.rot[2], climb_angle);
        } else if (swim_state == HERO_STATE_SWIM_IDLE) {
            coast_speed = FastVecLength((s32) g_hero.motion.momentum);
            if (g_hero.state.prev == HERO_STATE_HYDRO_PACK_DASH) {
                ApproachValue((s32) &coast_speed, 0.0f, PAL_ACCEL(PER_SEC_SQ(8)));
            } else {
                ApproachValue((s32) &coast_speed, 0.0f, PAL_ACCEL(PER_SEC_SQ(4)));
            }
            vec_scale_to_length((s32)g_hero.motion.momentum, (s32)g_hero.motion.momentum, coast_speed);
            qcopy(g_hero.motion.velocity, g_hero.motion.momentum);
        }
        ClipHeroVelocityAtWall_pal(0);
        target_roll = g_hero.swim_yaw_rate * FastCos(climb_angle) * -7.0f;
        math_approach_with_velocity((s32) g_hero.motion.rot, target_roll, (s32) (&g_hero.swim_roll_vel), 0.007f, 0.17f, 0.024434613f, 0);
        cam_set_limits_second(0.009f, 0.22f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        pitch_bend = pitch_step * 47.0f;
        g_hero_joint_eases_l19[HERO_JOINT_NECK].rot_target.f[1] = pitch_bend;
        g_hero_joint_eases_l19[HERO_JOINT_NECK].rot_target.f[2] = (f32) (target_roll * 1.5f);
        g_hero_joint_eases_l19[HERO_JOINT_NECK].rot_target.f[0] = (f32) (target_roll * 1.4f);
        if (pitch_bend > DEG(50)) {
            g_hero_joint_eases_l19[HERO_JOINT_NECK].rot_target.f[1] = DEG(50);
        } else if (pitch_bend < -DEG(50)) {
            g_hero_joint_eases_l19[HERO_JOINT_NECK].rot_target.f[1] = -DEG(50);
        }
        small_pitch_bend = pitch_step * 40.0f;
        roll_bend = target_roll * 1.1f;
        g_hero_joint_eases_l19[HERO_JOINT_FOOT_1].accel = 0.03f;
        g_hero_joint_eases_l19[HERO_JOINT_FOOT_1].max_speed = 0.22f;
        g_hero_joint_eases_l19[HERO_JOINT_FOOT_1].rot_target.f[1] = small_pitch_bend;
        g_hero_joint_eases_l19[HERO_JOINT_FOOT_1].rot_target.f[2] = roll_bend;
        g_hero_joint_eases_l19[HERO_JOINT_FOOT_2].accel = 0.03f;
        g_hero_joint_eases_l19[HERO_JOINT_FOOT_2].max_speed = 0.22f;
        g_hero_joint_eases_l19[HERO_JOINT_FOOT_2].rot_target.f[1] = small_pitch_bend;
        g_hero_joint_eases_l19[HERO_JOINT_FOOT_2].rot_target.f[2] = roll_bend;
        break;
    case HERO_STATE_SWIM_HURT:
        splash_count = 0xA - ((s32) g_hero.state_timer / 3);
        ptr_val_29 = g_hero.motion.velocity;
        EmitHeroRandomizedMotionEffects_pal((splash_count >= 9) ? 8 : splash_count, 0, 0);
        g_hero.motion.velocity[2] = 0.0f;
        clamp_vec_length_xy((s32) ptr_val_29, (s32) ptr_val_29, vec_length_xy((s32) ptr_val_29) * 0.90400004f);
        ClipHeroVelocityAtWall_pal(0);
        break;
    case HERO_STATE_WATER_SURFACE_HURT:
        part_spawn_jittered_after_delay(0xF, 0x1E);
        g_hero.motion.velocity[2] = 0.0f;
        clamp_vec_length_xy((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, vec_length_xy((s32)g_hero.motion.velocity) * 0.90400004f);
        ClipHeroVelocityAtWall_pal(0);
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
            moby_transform_joint_to_world(((s32)hero_base->moby), 4, (s32)((VecQuad*)vec0));
            (*(VecQuad*)vec20) = 0;
            vec20[0] = 0.4f;
            matrix_mul_vec3((s32) ((VecQuad*)vec20), (s32) ((VecQuad*)vec20), hero_base->moby->rot_rows[0]);
            FastVecAdd((s32)((VecQuad*)vec0), (s32)((VecQuad*)vec0), (s32) ((VecQuad*)vec20));
            qcopy(vec10, g_hero.motion.displacement);
            vec_scale_to_length((s32) ((VecQuad*)vec20), (s32) ((VecQuad*)vec20), PAL_SPEED(0.025f));
            FastVecAdd((s32) ((VecQuad*)vec10), (s32) ((VecQuad*)vec10), (s32) ((VecQuad*)vec20));
            vec10[2] += PAL_SPEED(PER_SEC(2));
            part_spawn_bubble_pal((s32)((VecQuad*)vec0), (s32) ((VecQuad*)vec10), 25200.0f, -1.0f);
            sink_time = (hero_base->state_timer);
            if (sink_time < 0x21) {
                frames_per_step = 5;
                bubble_delay = math_random_int_range(2, 4) + ((s32) (hero_base->state_timer) / frames_per_step);
                goto block_224;
            }
            if (sink_time >= 0x3b) {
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
            effect_strength = g_hero.splash_effect_timer >> 3;
            EmitHeroRandomizedMotionEffects_pal((effect_strength >= 7) ? 6 : effect_strength, 0, 0);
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
            paddle_speed = g_hero.ground_speed * math_blend_table_entries_by_clock((s32)g_hero_blend_table_l19, 0x1E) * 5.5f;
            g_hero.motion.velocity[0] = (f32) (FastCos(g_hero.motion.rot[2]) * paddle_speed);
            paddle_velocity_y = FastSin(g_hero.motion.rot[2]) * paddle_speed;
            g_hero.motion.velocity[2] = 0.0f;
            g_hero.motion.velocity[1] = paddle_velocity_y;
        } else {
            g_hero.ground_speed = 0.0f;
            vec_clear_128((s32)g_hero.motion.velocity);
        }
        if ((g_hero.state.current == HERO_STATE_WATER_SURFACE_MOVE) && (g_hero.anim_changing == 0)) {
            paddle_anim_time = g_hero.anim_frame;
            if ((paddle_anim_time > 0.0f) && (paddle_anim_time < 10.0f)) {
                EmitHeroRandomizedMotionEffects_pal(4, 1, 0);
            }
        }
        hero_shrink_vector_by_amount(PAL_ACCEL(0.0011666666f));
        ClipHeroVelocityAtWall_pal(0);
        hero_update_height_offset_pal();
        break;
    case HERO_STATE_BIKE_85:
        attach_moby = g_hero.ship_moby;
        qcopy(g_hero.motion.pos, attach_moby->position);
        qcopy(g_hero.motion.rot, attach_moby->rot);
        break;
    case HERO_STATE_BIKE_RACE:
        FastVecScale((s32)((VecQuad*)vec0), (s32)g_hero.gravity_dir, -1.0f);
        lean_goal = 0.0f;
        if (g_hero.stick_magnitude > 0.2f) {
            lean_goal = -g_hero.stick_y * 0.75f;
        }
        math_spring_float_to_goal((s32)&g_hero.slip_lean, (s32)&g_hero.slip_lean_vel, lean_goal, 0.01008f, PAL_ACCEL(0.3f), PAL_ACCEL(0.025f));
        FastVecScale((s32) ((VecQuad*)vec10), (s32)((u8 *)&g_hero), g_hero.slip_lean);
        FastVecAdd((s32)((VecQuad*)vec0), (s32)((VecQuad*)vec0), (s32) ((VecQuad*)vec10));
        vec_scale_to_length((s32)((VecQuad*)vec0), (s32)((VecQuad*)vec0), 1.0f);
        hero_apply_reference_tilt_rotation((s32)((VecQuad*)vec0), (s32) ((VecQuad*)vec30), 0, PAL_ACCEL(0.025f), PAL_ACCEL(0.4f), 0.0f);
        g_hero.ground_speed = PAL_SPEED(PER_SEC(13));
        vec_scale_to_length((s32)g_hero.motion.velocity, (s32)((u8 *)&g_hero), PAL_SPEED(PER_SEC(13)));
        cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0f);
        vec_clear_128((s32)((VecQuad*)vec0));
        vec0[1] = -g_hero.stick_x;
        matrix_mul_vec3((s32)g_hero.motion.move_dir, (s32)((VecQuad*)vec0), (s32)g_camera_l19.matrix[0]);
        hero_steer_heading(0, PAL_ACCEL(0.02f), PAL_ACCEL(0.3f), 0.04188791f);
        break;
    case HERO_STATE_WAIT_FOR_ITEM_RELEASE_THEN_IDLE:
        next_anim = -1;
        next_blend = 0;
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
            set_hero_animation_pal(next_anim, 0, (f32) next_blend);
        } else {
            landing_moby = g_hero.moby;
            if ((landing_moby->anim_flags & 2) && (landing_moby->seq == 0x36)) {
                set_hero_animation_pal(hero_get_anim_id(0), 0, 4.0f);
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
        face_moby_b10 = g_hero.pull_target;
        if (face_moby_b10 != 0) {
            g_hero.motion.move_yaw = fast_arc_tan(face_moby_b10->position[0] - hero_moby->position[0], face_moby_b10->position[1] - hero_moby->position[1]);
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
        face_moby_aa4 = g_hero.grapple_target;
        if (face_moby_aa4 != 0) {
            g_hero.motion.move_yaw = fast_arc_tan(face_moby_aa4->position[0] - hero_moby->position[0], face_moby_aa4->position[1] - hero_moby->position[1]);
            hero_steer_heading(0, PAL_ACCEL(0.02f), PAL_ACCEL(0.15f), PAL_SPEED(PER_SEC(DEG(360))));
        }
        break;
    case HERO_STATE_GRAPPLE_PULL:
        qcopy(vec0, g_hero.grapple_target->position);
        target_distance = fast_vec_dist((s32) g_hero.motion.pos, (s32)((VecQuad*)vec0));
        g_hero.grapple_distance = target_distance;
        g_hero.target_arrival_frames = 50.0f;
        if (g_hero.grapple_pull_speed > 0.0f) {
            g_hero.target_arrival_frames = (f32) (target_distance / g_hero.motion.full_speed);
        }
        pull_substate = g_hero.state.step;
        if (pull_substate == 0) {
            ApproachValue((s32) &g_hero.grapple_pull_speed, PAL_SPEED(PER_SEC(27)), PAL_ACCEL(PER_SEC_SQ(80)));
            ptr_val_46 = g_hero.grapple_target;
            target_yaw = fast_arc_tan(ptr_val_46->position[0] - hero_moby->position[0], ptr_val_46->position[1] - hero_moby->position[1]);
            if (g_hero.platform_moby != 0) {
                if (FastDiffRots(g_hero.motion.rot[2], target_yaw) > (PI / 2)) {
                    target_yaw = FastAddRotations(target_yaw, PI);
                }
            }
            g_hero.motion.move_yaw = target_yaw;
            hero_steer_heading(0, PAL_ACCEL(0.03f), PAL_ACCEL(0.15f), 0.14660768f);
        } else if (pull_substate == 1) {
            ApproachValue((s32) &g_hero.grapple_pull_speed, 0.0f, PAL_ACCEL(PER_SEC_SQ(42)));
        }
        if ((math_solve_quadratic((s32) &arrival_frames, (s32) &stack_ec, -PAL_SPEED(0.007f), g_hero.grapple_pull_speed, 1.9f - g_hero.grapple_distance) > 0) && (arrival_frames > 0.0f)) {
            g_hero.target_arrival_frames = arrival_frames;
            g_hero.state.step = 1;
        }
        g_hero.grapple_pull_timer = 3;
        if (g_hero.target_arrival_frames < 17.0f) {
            g_hero.grapple_pull_ending = 1;
        }
        if (g_hero.grapple_pull_ending != 0) {
            StepAngleTowardTarget((s32) &g_hero.motion.rot[1], 0, 0.0f, PAL_SPEED(DEG_PER_SEC(220)));
        } else {
            pitch_to_target = FastAddRotations(-fast_arc_tan(vec_distance_xy((s32) g_hero.motion.pos, (s32)((VecQuad*)vec0)), vec0[2] - g_hero.motion.pos[2]), DEG(90));
            StepAngleTowardTarget((s32) &g_hero.motion.rot[1], 0, pitch_to_target, PAL_SPEED(DEG_PER_SEC(370)));
        }
        vec20[0] = FastCos(FastAddRotations(g_hero.motion.rot[2], -DEG(90))) * -0.57f;
        pull_offset_y = FastSin(FastAddRotations(g_hero.motion.rot[2], -DEG(90))) * -0.57f;
        vec20[2] = 0;
        vec20[1] = pull_offset_y;
        FastVecAdd((s32) ((VecQuad*)vec20), (s32) ((VecQuad*)vec20), (s32) g_hero.motion.pos);
        FastVecSub((s32) ((VecQuad*)vec10), (s32) g_hero.grapple_target->position, (s32) ((VecQuad*)vec20));
        vec_scale_to_length((s32) g_hero.motion.velocity, (s32) ((VecQuad*)vec10), g_hero.grapple_pull_speed);
        frames_left = g_hero.target_arrival_frames;
        if (frames_left < 25.0f) {
            g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - ((25.0f - frames_left) * PAL_ACCEL(PER_SEC_SQ(29))));
        }
        break;
    case HERO_STATE_GRAPPLE_HANG:
        ApproachValue((s32)&g_hero.tether_radius, g_hero.grapple_target_radius, PAL_SPEED(PER_SEC(10)));
        qcopy(g_hero.motion.velocity, g_hero.motion.displacement);
        FastVecScale((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.9f);
        g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - 0.006f);
        qcopy(vec0, g_hero.grapple_target->position);
        g_hero.grapple_distance = fast_vec_dist((s32)g_hero.motion.pos, (s32)((VecQuad*)vec0));
        FastVecAdd((s32) ((VecQuad*)vec10), (s32)g_hero.motion.pos, (s32)g_hero.motion.velocity);
        FastVecSub((s32) ((VecQuad*)vec30), (s32) ((VecQuad*)vec10), (s32)((VecQuad*)vec0));
        vec_scale_to_length((s32) ((VecQuad*)vec30), (s32) ((VecQuad*)vec30), g_hero.tether_radius);
        FastVecAdd((s32) ((VecQuad*)vec20), (s32)((VecQuad*)vec0), (s32) ((VecQuad*)vec30));
        FastVecSub((s32)g_hero.motion.velocity, (s32) ((VecQuad*)vec20), (s32)g_hero.motion.pos);
        break;
    case HERO_STATE_GRAPPLE_SWING:
        if ((g_hero.anim_flags & 2) && (hero_moby->next_seq == 0x34)) {
            set_hero_animation_pal(HERO_ANIM_SWING_ON, 0xA, PAL_TO_USA_SPEED(12.0f));
            g_hero.anim_speed = 0.3f;
        }
        anchor_moby = g_hero.swing_target_moby;
        old_vertical_speed = g_hero.motion.velocity[2];
        if (anchor_moby != 0) {
            ptr_val_47 = anchor_moby->pvars;
            if ((ptr_val_47 != 0) && ((*(s32*)((s8 *)ptr_val_47 + 0x34)) != 0)) {
                anchor_yaw = anchor_moby->rot[2];
                if (FastDiffRots(anchor_yaw, g_hero.motion.rot[2]) > 90.0f) {
                    anchor_yaw = FastAddRotations(anchor_yaw, PI);
                }
                math_approach_with_velocity((s32) &g_hero.swing_yaw, anchor_yaw, (s32) &g_hero.swing_yaw_vel, PAL_ACCEL(0.02f), PAL_ACCEL(0.3f), 0.0f, 0);
            }
        }
        g_hero.motion.move_yaw = (f32) g_hero.swing_yaw;
        hero_steer_heading(0, PAL_ACCEL(0.02f), PAL_ACCEL(0.3f), PAL_SPEED(DEG_PER_SEC(270)));
        FastVecSub((s32)((VecQuad*)vec0), (s32) g_hero.swing_target_moby->position, (s32) g_hero.motion.pos);
        vec_scale_to_length((s32)((VecQuad*)vec0), (s32)((VecQuad*)vec0), 1.0f);
        if (vec0[2] < 0.23f) {
            vec0[2] = 0.23f;
        }
        vec_clear_128((s32) ((VecQuad*)ledge_edge));
        ledge_edge[2] = g_hero.motion.rot[2];
        euler_to_matrix((s32) ((VecQuad*)vec20), (s32) ((VecQuad*)ledge_edge));
        matrix_from_basis_rows((s32) ((VecQuad*)local_frame), (s32) ((VecQuad*)vec20));
        transform_vector((s32)((VecQuad*)vec0), (s32)((VecQuad*)vec0), (s32) ((VecQuad*)local_frame));
        vec10[0] = -fast_arc_tan(square_root((vec0[0] * vec0[0]) + (vec0[2] * vec0[2])), vec0[1]);
        float_val_29 = fast_arc_tan(vec0[2], vec0[0]);
        vec10[1] = float_val_29;
        math_approach_with_velocity((s32) &g_hero.motion.rot[1], float_val_29, (s32) &g_hero.motion.rot_spring_vel[1], PAL_ACCEL(0.04f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(550)), 0);
        math_approach_with_velocity((s32) g_hero.motion.rot, vec10[0], (s32) g_hero.motion.rot_spring_vel, PAL_ACCEL(0.04f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(550)), 0);
        below_anchor = g_hero.motion.pos[2] < g_hero.swing_target_moby->position[2];
        if (g_hero.swing_hooked != 0) {
            if ((below_anchor != 0) && (g_hero.state_timer >= 0x22) && (g_hero.stick_magnitude > 0.25f)) {
                hero_resolve_stick_direction(1.0f, 0);
                pump_speed = g_hero.stick_magnitude * PAL_SPEED(0.0035f);
                if (pump_speed > PER_SEC(6)) {
                    pump_speed = PER_SEC(6);
                }
                push_vec[0] = FastCos(g_hero.motion.move_yaw) * pump_speed;
                pump_y = FastSin(g_hero.motion.move_yaw) * pump_speed;
                ptr_val_9 = g_hero.motion.velocity;
                push_vec[2] = 0;
                push_vec[1] = pump_y;
                FastVecAdd((s32) ptr_val_9, (s32) ptr_val_9, (s32) ((VecQuad*)push_vec));
            }
            if (g_hero.swing_hooked != 0) {
                swing_position = &g_hero.motion;
                if ((vec_distance_xy((s32)swing_position, (s32) g_hero.swing_target_moby->position) < (g_hero.swing_rest_length * 1.57f)) || (g_hero.ground_distance > 1.5f)) {
                    ptr_val_30 = g_hero.motion.velocity;
                    hero_apply_mode_transform((s32) ptr_val_30, (s32) g_hero.motion.displacement, 0.016f);
                    if ((g_hero.swing_entry_push != 0) && (cam_get_view_space_height((s32) ptr_val_30) > 0.0f)) {
                        FastVecSub((s32) ((VecQuad*)push_vec), (s32)swing_position, (s32) g_hero.swing_target_moby->position);
                        hero_apply_mode_transform((s32) ptr_val_30, (s32) ptr_val_30, 0.0228f);
                    }
                }
                drag_amount = FastVecLength((s32)g_hero.motion.velocity) * 0.0003f;
                FastVecScale((s32) ((VecQuad*)push_vec), (s32)g_hero.motion.velocity, -1.0f);
                vec_scale_to_length((s32) ((VecQuad*)push_vec), (s32) ((VecQuad*)push_vec), drag_amount);
                FastVecAdd((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, (s32) ((VecQuad*)push_vec));
            }
        }
        speed_limit_moby = g_hero.swing_target_moby;
        if (speed_limit_moby != 0) {
            ptr_val_22 = speed_limit_moby->pvars;
            ptr_val_31 = g_hero.motion.velocity;
            if (ptr_val_22 != 0) {
                swing_speed = FastVecLength((s32) ptr_val_31);
                max_swing_speed = (*(f32*)((s8 *)ptr_val_22 + 0xC));
                clamped_speed = swing_speed;
                if (max_swing_speed < swing_speed) {
                    ApproachValue((s32) &clamped_speed, max_swing_speed, 0.006f);
                    vec_scale_to_length((s32) ptr_val_31, (s32) ptr_val_31, clamped_speed);
                }
            }
        }
        side_yaw = FastAddRotations(g_hero.motion.rot[2], -DEG(90));
        swing_base_position = &g_hero.motion;
        ptr_val_43 = g_hero.motion.velocity;
        hand_point[0] = FastCos(side_yaw) * 0.15f;
        hand_offset_y = FastSin(side_yaw) * 0.15f;
        hand_point[2] = 0;
        hand_point[1] = hand_offset_y;
        FastVecAdd((s32) hand_point, (s32) hand_point, (s32)swing_base_position);
        FastVecAdd((s32) ((VecQuad*)push_vec), (s32) hand_point, (s32) ptr_val_43);
        FastVecSub((s32) ((VecQuad*)rope_offset), (s32) ((VecQuad*)push_vec), (s32) g_hero.swing_target_moby->position);
        vec_scale_to_length((s32) ((VecQuad*)rope_offset), (s32) ((VecQuad*)rope_offset), g_hero.swing_length);
        FastVecAdd((s32) ((VecQuad*)push_vec), (s32) g_hero.swing_target_moby->position, (s32) ((VecQuad*)rope_offset));
        FastVecSub((s32) ptr_val_43, (s32) ((VecQuad*)push_vec), (s32) hand_point);
        old_rope_length = g_hero.swing_length;
        math_spring_float_to_goal((s32) &g_hero.swing_length, (s32) &g_hero.swing_length_vel, g_hero.swing_rest_length, g_hero.swing_rope_spring_k, g_hero.swing_rope_damping, g_hero.swing_rope_max_speed);
        rope_length_change = g_hero.swing_length - old_rope_length;
        if (g_hero.swing_length < FastVecLength((s32) ((VecQuad*)rope_offset))) {
            vec_scale_to_length((s32) ((VecQuad*)rope_offset), (s32) ((VecQuad*)rope_offset), rope_length_change);
            FastVecAdd((s32)swing_base_position, (s32)swing_base_position, (s32) ((VecQuad*)rope_offset));
        }
        if ((g_hero.swing_entry_push != 0) && (below_anchor != 0)) {
            min_swing_speed = PAL_SPEED(PER_SEC(14));
            flat_swing_speed = vec_length_xy((s32) ptr_val_43);
            boosted_speed = flat_swing_speed;
            if (flat_swing_speed < min_swing_speed) {
                math_spring_float_to_goal((s32) &boosted_speed, (s32) &g_hero.swing_push_speed, min_swing_speed, 0.06768f, PAL_ACCEL(0.3f), 0.0f);
                push_vec[0] = FastCos(g_hero.swing_yaw) * g_hero.swing_push_speed;
                boost_dir_y = FastSin(g_hero.swing_yaw);
                push_vec[2] = 0.0f;
                push_vec[1] = boost_dir_y * g_hero.swing_push_speed;
                FastVecAdd((s32) ptr_val_43, (s32) ptr_val_43, (s32) ((VecQuad*)push_vec));
            }
        }
        if ((g_hero.swing_hooked != 0) && (g_hero.air_frames != 0) && (((old_vertical_speed < 0.0f) && (g_hero.motion.velocity[2] > 0.0f)) || (g_hero.swing_anim_dir != 0))) {
            g_hero.swing_entry_push = 0;
            half_period = square_root(g_hero.swing_rest_length / g_hero.swing_gravity) * PI;
            swing_anim_phase = g_hero.swing_anim_dir;
            if (swing_anim_phase != 0) {
                swinging_forward = swing_anim_phase == 1;
            } else {
                (*(VecQuad*)push_vec) = *(VecQuad *)g_hero.motion.displacement;
                swinging_forward = hero_get_speed_along_forward((s32) ((VecQuad*)push_vec)) > 0.0f;
            }
            if (swinging_forward != 0) {
                if (hero_moby->next_seq != 0x35) {
                    set_hero_animation_pal(HERO_ANIM_SWING_ON, 6, 14.0f);
                    g_hero.swing_anim_dir = 1;
                } else {
                    forward_swing_moby = g_hero.moby;
                    if (forward_swing_moby->seq == forward_swing_moby->next_seq) {
                        AdjustHeroAnimationSpeedForTargetFrame(42.0f, half_period, 0.5f, -1.0f);
                        g_hero.swing_anim_dir = 0;
                    }
                }
            } else if (hero_moby->next_seq != 0x35) {
                set_hero_animation_pal(HERO_ANIM_SWING_ON, 0x15, 7.0f);
                g_hero.swing_anim_dir = 2;
            } else {
                back_swing_moby = g_hero.moby;
                if (back_swing_moby->seq == back_swing_moby->next_seq) {
                    AdjustHeroAnimationSpeedForTargetFrame(12.0f, half_period, 0.5f, -1.0f);
                    g_hero.swing_anim_dir = 0;
                }
            }
        }
        break;
    case HERO_STATE_WRENCH_SLAM:
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_state_params_l19[g_hero.attack_record].end_frame)) {
            g_hero.items[0].timer = 2;
        }
        g_hero.target_speed = 0.0f;
        wants_lunge = 0;
        if ((*(s64 *)&g_hero.ground_type & (0xFFFFULL << 40)) || (g_hero.on_deadly_ground != 0) || (g_hero.ground_distance > 4.0f)) {
            wants_lunge = 1;
        }
        air_target = g_hero.melee_target;
        if (air_target != 0) {
            FastVecSub((s32)((VecQuad*)vec0), (int)air_target->position, (s32) g_hero.motion.pos);
            air_target_distance = cam_get_view_space_vector_length((s32)((VecQuad*)vec0));
            if (((air_target_distance > 2.0f) && (air_target_distance < 5.0f)) || (wants_lunge != 0)) {
                g_hero.target_speed = PAL_SPEED(0.075f);
            }
            hero_approach_speed(PAL_ACCEL(PER_SEC_SQ(25)), PAL_ACCEL(PER_SEC_SQ(25)));
            vec_scale_to_length((s32) ((VecQuad*)vec10), (s32)((u8 *)&g_hero), g_hero.ground_speed);
            cam_set_view_space_vector_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0f);
            FastVecAdd((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, (s32) ((VecQuad*)vec10));
        } else {
            if ((wants_lunge != 0) && (g_hero.state_timer < 0x3a)) {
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
        height_above_ground = g_hero.ground_distance;
        max_rise_speed = 0.15400001f;
        if (height_above_ground > 2.25f) {
            max_rise_speed = 0.07700001f;
        } else if (height_above_ground > 1.8f) {
            max_rise_speed = 0.10780001f;
        }
        if ((g_hero.anim_changing == 0) && (g_hero.anim_frame > 23.5f) && (g_hero.motion.displacement[2] < 0.0f) && (g_hero.air_frames != 0)) {
            qcopy(vec0, g_hero.motion.pos);
            hero_apply_mode_transform_reversed((s32)((VecQuad*)vec0), (s32)((VecQuad*)vec0), -0.5f);
            vec_scale_to_length((s32) hit_point, (s32)((u8 *)&g_hero), 2.0f);
            make_hit_descriptor((s32) ((VecQuad*)vec10), (s32) g_hero.moby, 0x10000, 2.0f, (s32) hit_point);
            vec10[3] = HIT_PUSH_MARK;
            (*(u8*)((u8*)vec20+9)) = 1;
            (*(u16*)((u8*)vec20+0xA)) = 0x47;
            (*(u8*)((u8*)vec20+8)) = 0;
            coll_process_hit(0.4f, (s32)((VecQuad*)vec0), 0x10, (s32) g_hero.moby, (s32) ((VecQuad*)vec10));
        }
        if (math_is_below_plane_within_depth(25.7f) != 0) {
            actuator_play_pattern(0x19);
            g_hero.item_hold_up_timer = 0x2a;
            if (g_hero_override_flag != 0) {
                g_camera_l19.shake[2].amplitude = 0.1f;
                g_camera_l19.shake[2].frames = 0x19;
                g_hero.charge_hit_timer = 0x1d;
                g_camera_l19.shake[0].frames_max = 0;
            }
        }
        attack_time = g_hero.state_timer;
        fall_start_time = 0xc;
        if (attack_time < 7) {
            ptr_val_23 = g_hero.motion.velocity;
            vertical_speed = cam_get_view_space_height((s32) ptr_val_23);
            ApproachValue((s32) &vertical_speed, max_rise_speed, PAL_SPEED(0.05f));
            cam_set_view_space_height((s32) ptr_val_23, (s32) ptr_val_23, vertical_speed);
        } else if (attack_time > fall_start_time) {
            ptr_val_32 = g_hero.motion.velocity;
            hero_apply_mode_transform((s32) ptr_val_32, (s32) ptr_val_32, 0.052f);
            if (cam_get_view_space_height((s32) ptr_val_32) < 0.0f) {
                g_hero.slam_descending = 1.0f;
            }
            max_fall_speed = -0.74000007f;
            if (g_spherical_world_l19 != 0) {
                max_fall_speed = -PAL_SPEED(PER_SEC(70));
            }
            if (cam_get_view_space_height((s32) ptr_val_32) < max_fall_speed) {
                cam_set_view_space_height((s32) ptr_val_32, (s32) ptr_val_32, max_fall_speed);
            }
        }
        break;
    case HERO_STATE_WRENCH_THROW:
    case HERO_STATE_AIMED_ATTACK:
        g_hero.target_speed = 0.0f;
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_state_params_l19[g_hero.attack_record].end_frame)) {
            g_hero.items[0].timer = 2;
        }
        after_long_run = (g_hero.state.prev == HERO_STATE_LOOK) && (g_hero.state.prev_timer >= 0x12);
        if (after_long_run == 0) {
            if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
                fast_turn = 0;
                if (g_hero.gravity_mode != HERO_GRAVITY_WORLD_DOWN) {
                    ptr_val_24 = g_hero.melee_target_dir;
                    aim_delta = hero_get_direction_angle_delta((s32) ptr_val_24, 0);
                    aim_delta_size = hero_get_direction_angle_delta((s32) ptr_val_24, 1);
                } else {
                    aim_delta = fast_subtract_rotations(g_hero.attack_target_yaw, g_hero.motion.rot[2]);
                    aim_delta_size = math_shortest_angle_delta(1, g_hero.attack_target_yaw, g_hero.motion.rot[2]);
                }
                if (aim_delta_size < DEG(250)) {
                    fast_turn = 1;
                }
                if (aim_delta > 0.0f) {
                    g_hero.anim_speed = (f32) (1.0f / (aim_delta_size + 1.0f));
                }
                g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
                qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
                if (fast_turn != 0) {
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
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_state_params_l19[g_hero.attack_record].hit_end_frame)) {
            g_hero.items[0].timer = 2;
        }
        combo_target = g_hero.melee_target;
        g_hero.target_speed = 0.0f;
        attack_entry = &g_hero_state_params_l19[g_hero.attack_record];
        if (((s32)combo_target != 0) && (g_hero.state_timer < 3)) {
            attack_position = &g_hero.motion;
            reach = vec_distance_xy((int)combo_target->position, (s32)attack_position);
            if (g_spherical_world_l19 != 0) {
                reach = fast_vec_dist(g_hero.melee_target->position, (s32)attack_position);
            }
            reach = reach - 0.5f;
            if (reach < 0.0f) {
                reach = 0.0f;
            }
            attack_type = (attack_entry->swing);
            if (attack_type == 0) {
                strike_range = 0.75f;
                range_window = 0.8f;
                max_lunge_scale = 4.0f;
            } else if (attack_type == 1) {
                strike_range = 0.6f;
                range_window = 1.7f;
                max_lunge_scale = 4.0f;
            } else {
                strike_range = 1.3f;
                range_window = 1.7f;
                max_lunge_scale = 1.9f;
            }
            range_error = reach - strike_range;
            if (math_fabs(range_error) < (range_window + 3.0f)) {
                lunge_scale = range_error * PER_SEC_SQ(4000);
                if (max_lunge_scale < lunge_scale) {
                    lunge_scale = max_lunge_scale;
                }
                if (lunge_scale > 1.0f) {
                    g_hero.speed_scale = lunge_scale;
                }
            }
        }
        attack_kind = (attack_entry->swing);
        switch (attack_kind) {
        case 0:
            if (g_hero.anim_frame < 18.0f) {
                g_hero.target_speed = g_hero.speed_scale * PAL_SPEED(PER_SEC(4.4f));
            }
            break;
        case 1:
            swing_time = g_hero.anim_frame;
            if ((g_hero.anim_changing != 0) || (swing_time < 9.0f)) {
                if (swing_time > 8.0f) {
                    g_hero.target_speed = g_hero.speed_scale * 0.060000002f;
                } else if (swing_time > 7.0f) {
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
            combo_turn_delta = hero_get_direction_angle_delta((s32)g_hero.melee_target_dir, 0);
        } else {
            combo_turn_delta = fast_subtract_rotations(g_hero.attack_target_yaw, g_hero.motion.rot[2]);
        }
        combo_turn_size = math_fabs(combo_turn_delta);
        if (((attack_entry->swing) == 1) && (combo_turn_delta > 0.0f)) {
            g_hero.anim_speed = (f32) (1.0f / (combo_turn_size + 1.0f));
        }
        g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
        qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
        hero_steer_heading(0, PAL_ACCEL(0.05f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(970)));
    } else {
        may_aim_combo = 1;
        if (((attack_entry->swing) == 1) && (g_hero.anim_changing == 0) && (g_hero.anim_frame > 7.0f)) {
            may_aim_combo = 0;
        }
        if (may_aim_combo != 0) {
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
            ptr_val_11 = g_hero.motion.velocity;
            hero_apply_mode_transform((s32) ptr_val_11, (s32) ptr_val_11, 0.0216f);
        }
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
            break;
    case HERO_STATE_WALL_BONK:
        ApproachValue((s32)&g_hero.ground_speed, 0.0f, PAL_ACCEL(0.006666667f));
        if (g_spherical_world_l19 != 0) {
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
        strike_start_time = 0x8;
        strike_end_time = 0xF;
        strike_time = g_hero.state_timer;
        g_hero.target_speed = 0.0f;
        if (strike_time > strike_start_time) {
            if (strike_time < 0xf) {
                g_hero.target_speed = PAL_SPEED(0.3f);
            }
        }
        if ((g_hero.state_timer == 7) && (g_hero.motion.platform_speed < PAL_SPEED(PER_SEC(20)))) {
            followers = &g_hero.trail;
            moby_trail_start((s32) g_hero.moby, (s32)followers);
            moby_trail_add_copy((s32)followers, 0x30, 2, 0.0f);
            moby_trail_add_copy((s32)followers, 0x17, 4, 0.0f);
            moby_trail_add_copy((s32)followers, 0xC, 6, 0.0f);
        }
        follower_mode = (g_hero.state_timer > strike_end_time) ? 5 : 0;
        moby_trail_update((s32) (&g_hero.trail), follower_mode);
        if (g_hero.state_timer > strike_start_time) {
            hero_approach_speed(PAL_ACCEL(PER_SEC_SQ(190)), PAL_ACCEL(0.025f));
        }
        if (g_hero.heading_locked != 0) {
            hero_compute_push_direction(g_hero.attack_target_yaw);
        } else {
            hero_compute_push_direction(99999.0f);
        }
        if (g_hero.state.current == HERO_STATE_WALLOPER_ATTACK) {
            hit_time = g_hero.state_timer;
            if ((hit_time > strike_start_time) && (hit_time < 0x12)) {
                weapon_moby = g_hero.items[0].moby;
                if (weapon_moby != 0) {
                    hit_origin = &g_hero.motion;
                    vec30[0] = 2.0f * FastCos(g_hero.motion.rot[2]);
                    vec30[1] = 2.0f * FastSin(g_hero.motion.rot[2]);
                    vec30[2] = 1.3f;
                    make_hit_descriptor((s32)((VecQuad*)vec0), (s32) g_hero.moby, 0x30000, 3.0f, (s32) ((VecQuad*)vec30));
                    (*(u8*)((u8*)vec10+9)) = 3;
                    vec0[3] = HIT_PUSH_MARK;
                    (*(u8*)((u8*)vec10+8)) = 0;
                    hit_yaw = g_hero.motion.rot[2];
                    (*(u16*)((u8*)vec10+0xA)) = ((u16)weapon_moby->oclass);
                    hit_point[0] = FastCos(hit_yaw) * 0.8f;
                    hit_y_ahead = FastSin(hit_yaw) * 0.8f;
                    hit_point[2] = 0.55f;
                    hit_point[1] = hit_y_ahead;
                    FastVecAdd((s32) hit_point, (s32) hit_point, (s32)hit_origin);
                    part_emit_effects_at_nearby_mobys_pal((s32) weapon_moby, coll_process_hit(0.8f, (s32) hit_point, 0, (s32) weapon_moby, (s32)((VecQuad*)vec0)));
                    hit_yaw = FastAddRotations(g_hero.motion.rot[2], -DEG(50));
                    hit_point[0] = FastCos(hit_yaw) * 0.8f;
                    hit_y_right = FastSin(hit_yaw) * 0.8f;
                    hit_point[2] = 0.55f;
                    hit_point[1] = hit_y_right;
                    FastVecAdd((s32) hit_point, (s32) hit_point, (s32)hit_origin);
                    part_emit_effects_at_nearby_mobys_pal((s32) weapon_moby, coll_process_hit(0.8f, (s32) hit_point, 0, (s32) g_hero.moby, (s32)((VecQuad*)vec0)));
                    hit_yaw = FastAddRotations(g_hero.motion.rot[2], DEG(50));
                    hit_point[0] = FastCos(hit_yaw) * 0.8f;
                    hit_y_left = FastSin(hit_yaw) * 0.8f;
                    hit_point[2] = 0.55f;
                    hit_point[1] = hit_y_left;
                    FastVecAdd((s32) hit_point, (s32) hit_point, (s32)hit_origin);
                    part_emit_effects_at_nearby_mobys_pal((s32) weapon_moby, coll_process_hit(0.8f, (s32) hit_point, 0, (s32) weapon_moby, (s32)((VecQuad*)vec0)));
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
        shallow_wading = 0;
        if ((g_hero.in_water != 0) && (g_hero.water_depth < 0.25f)) {
            shallow_wading = 1;
        }
        if ((g_hero.wading != 0) || (shallow_wading != 0)) {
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
            recent_stick_yaw = ReadPadFloatHistory(1);
            if ((FastDiffRots(recent_stick_yaw, ReadPadFloatHistory(7)) > DEG(110)) && (math_fabs(g_hero.motion.yaw_error) > DEG(70)) && (g_hero.stick_magnitude == 1.0f)) {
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
            external_push = g_hero.move_impulse;
            hero_build_move_impulse(0.7f, 0.0f);
            (*(VecQuad*)vec0) = *(VecQuad *)g_hero.move_impulse;
            pushed_speed = g_hero.target_speed + hero_get_speed_along_forward((s32)((VecQuad*)vec0));
            g_hero.target_speed = pushed_speed;
            if (pushed_speed < 0.014f) {
                g_hero.target_speed = PAL_SPEED(PER_SEC_SQ(42));
            }
            vec_clear_128((s32) external_push);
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
                turn_sharpness = math_fabs(g_hero.motion.yaw_error);
                if (((g_hero.stick_magnitude < 0.9f) || ((g_hero.item_anim_held != 0) && (g_hero.run_quick_turn == 0))) && (turn_sharpness > DEG(45))) {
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
        slow_turn_sharpness = math_fabs(g_hero.motion.yaw_error);
        if ((g_hero.stick_magnitude < 0.75f) && (slow_turn_sharpness > DEG(35))) {
            turn_slow_scale = 1.0f - (slow_turn_sharpness * 0.4f);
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
    case HERO_STATE_CHARGE_BOOTS:
        snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        hero_resolve_stick_direction(1.0f, 0);
        g_hero.target_speed = PAL_SPEED(PER_SEC(11.5f));
        pad_clamp_stick_to_unit_range((s32)((VecQuad*)vec0), (s32) g_hero.swim_stick, PAL_ACCEL(0.17f));
        turn_step = (g_hero.stick_magnitude * 0.024434613f) * vec0[0];
        if (g_spherical_world_l19 == 0) {
            if (g_hero.state_timer < 0x32) {
                turn_step *= 0.1f;
                g_hero.target_speed = PAL_SPEED(0.5f);
            }
        }
        if (g_hero.stick_magnitude > 0.2f) {
            hero_rotate_matrix(0.0f, 0.0f, turn_step);
        }
        hero_approach_speed(PAL_ACCEL(PER_SEC_SQ(100)), 0.006f);
        hero_compute_push_direction(99999.0f);
        if (g_spherical_world_l19 != 0) {
            qcopy(vec10, g_hero.ground_point);
            hero_apply_mode_transform_reversed((s32) ((VecQuad*)vec10), (s32) ((VecQuad*)vec10), 0.17f);
            vec_spring_to_target((s32) g_hero.motion.pos, (s32) ((VecQuad*)vec10), (s32) g_hero.swim_pos_vel, PAL_ACCEL(0.04f), PAL_ACCEL(0.3f), 0.15f);
        } else {
            math_spring_float_to_goal((s32) &g_hero.motion.pos[2], (s32) g_hero.swim_pos_vel, g_hero.ground_z + 0.17f, PAL_ACCEL(0.04f), PAL_ACCEL(0.3f), PAL_SPEED(0.125f));
        }
        FastVecScale((s32) ((VecQuad*)vec10), (s32)g_hero.motion.displacement, 3.0f);
        FastVecAdd((s32) ((VecQuad*)vec10), (s32) ((VecQuad*)vec10), (s32)g_hero.motion.body_center);
        hit_count = coll_process_hit(0.57f, (s32) ((VecQuad*)vec10), 0, (s32) g_hero.moby, 0);
        if (hit_count != 0) {
            FastVecScale((s32) ((VecQuad*)vec20), (s32)g_hero.motion.displacement, 7.0f);
            for (hit_index = 0; hit_index < hit_count; hit_index++) {
                if (moby_is_in_special_class_range(((s32 *)g_nearby_mobys_l19)[hit_index]) != 0) {
                    moby_queue_hit(((s32 *)g_nearby_mobys_l19)[hit_index], (s32) g_hero.moby, 0x10000, (s32) g_hero.motion.pos, (s32) ((VecQuad*)vec20), 1.0f);
                }
            }
        }
        cam_set_limits_first(PAL_ACCEL(0.017f), PAL_ACCEL(0.3f));
        cam_set_limits_third(PAL_ACCEL(0.025f), PAL_ACCEL(0.3f));
        cam_set_limits_fourth(PAL_ACCEL(0.03f), PAL_ACCEL(0.27f));
        lean = turn_step * 27.0f;
        if (lean > 1.7f) {
            lean = 1.7f;
        } else if (lean < -1.7f) {
            lean = -1.7f;
        }
        half_lean = lean * 0.5f;
        g_hero_joint_eases_l19[HERO_JOINT_BASE].rot_target.f[0] = (f32) -lean;
        g_hero_joint_eases_l19[HERO_JOINT_HEAD].rot_target.f[2] = half_lean;
        g_hero_joint_eases_l19[HERO_JOINT_HEAD_BASE].rot_target.f[2] = half_lean;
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
        FastVecSub((s32) ((VecQuad*)ledge_edge), (s32)g_hero.ledge_hang_pos, (s32)g_hero.ledge_pull_pos);
        vec_clear_128((s32)g_hero.motion.velocity);
        if (g_hero.state.current == HERO_STATE_LEDGE_SHIMMY_POSITIVE_YAW) {
            FastVecCross((s32) hit_point, (s32)g_hero.gravity_dir, (s32) ((VecQuad*)ledge_edge));
        } else {
            FastVecCross((s32) hit_point, (s32) ((VecQuad*)ledge_edge), (s32)g_hero.gravity_dir);
        }
        vec_scale_to_length((s32) hit_point, (s32) hit_point, 0.2f);
        FastVecAdd((s32) probe_point, (s32)g_hero.motion.pos, (s32) hit_point);
        if ((ProbeLedgeGrab_pal((s32)g_hero.motion.pos, (s32)g_hero.motion.rot, 0) != 0) && (ProbeLedgeGrab_pal((s32) probe_point, (s32)g_hero.motion.rot, (s32)((VecQuad*)vec0)) != 0)) {
            FastVecSub((s32)g_hero.motion.velocity, (s32)((VecQuad*)vec0), (s32)g_hero.motion.pos);
            table_offset = FloatToInt(g_hero.anim_frame) * 4;
            table_base = g_hero_state_value_data;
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
            tilt_target = 0.0f;
            if (g_hero.ground_distance > 4.0f) {
                tilt_target = 0.43633235f;
            }
            qcopy(vec0, g_hero.motion.rot);
            math_approach_with_velocity((s32) &vec0[1], tilt_target, (s32) &g_hero.motion.rot_spring_vel[1], PAL_ACCEL(0.02f), PAL_ACCEL(0.3f), PAL_SPEED(DEG_PER_SEC(150)), 0);
            math_approach_with_velocity((s32)((VecQuad*)vec0), 0.0f, (s32) g_hero.motion.rot_spring_vel, PAL_ACCEL(0.02f), PAL_ACCEL(0.3f), PAL_SPEED(DEG_PER_SEC(150)), 0);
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
    case HERO_STATE_FATAL_FALL:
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
    case HERO_STATE_LEVITATOR:
        snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        gauge_sweep = (f32) math_lerp_int(0x2D0, 0xB4, g_hero.levitator_power * 0.02f) * PAL_SPEED(DEG_PER_SEC(1));
        gauge_popup_show(2, math_update_angle_and_blend((s32) (&g_hero.levitator_gauge_angle), 0x60FFFFFF, 0x40FFC0A0, gauge_sweep), 0, 1.0f - (g_hero.levitator_power * 0.02f));
        thrust_held = g_pad_state.held & PAD_CROSS;
        if (g_hero.levitator_power == 0.0f) {
            thrust_held = 0;
        }
        if (thrust_held != 0) {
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
        hover_vertical_speed = cam_get_view_space_height((s32)g_hero.motion.velocity);
        if ((g_hero.levitator_power > 25.0f) && (g_hero.levitator_low_frames < 0x4b) && (hover_vertical_speed < 0.0f) && (hover_height = g_hero.ground_distance, (hover_height < 1.2f))) {
            fall_damping = (hover_height - 0.25f) * 1.0526315f;
            g_hero.levitator_low_frames = (s16) ((u16) g_hero.levitator_low_frames + 1);
            if (fall_damping < 0.0f) {
                fall_damping = 0.0f;
            }
            cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, hover_vertical_speed * fall_damping);
            if (g_hero.ground_distance < 0.25f) {
                math_spring_float_to_goal((s32)&g_hero.motion.pos[2], (s32)&g_hero.levitator_power_vel, g_hero.ground_z + 0.25f, PAL_ACCEL(0.027f), PAL_ACCEL(0.3f), PAL_SPEED(PER_SEC(5)));
            }
        } else if (hover_vertical_speed > 0.0f) {
            g_hero.levitator_low_frames = 0;
        }
        (g_camera_l19.water_offset) = cam_get_view_space_height((s32)g_hero.motion.velocity);
        hero_apply_mode_pose_offsets_pal();
        hero_resolve_stick_direction(g_hero.stick_magnitude * 0.24000001f, 0);
        if (g_hero.stick_magnitude < 0.2f) {
            g_hero.motion.move_yaw = (f32) g_hero.motion.rot[2];
        }
        hero_steer_heading(0, PAL_ACCEL(0.027f), PAL_ACCEL(0.3f), g_hero.stick_magnitude * PAL_SPEED(DEG(5)));
        hover_accel = 0.002f;
        if (g_hero.stick_magnitude < 0.2f) {
            hover_accel = PAL_ACCEL(PER_SEC_SQ(2));
        }
        hero_approach_velocity_pal(hover_accel);
        break;
    case HERO_STATE_PACK_GLIDE:
        if (hero_slot_item_id(3) == ITEM_HELI_PACK) {
            item_voice = g_hero.sound_slots[4];
            if (item_voice != -1) {
                item_voice_slot = VOICE_ROW(item_voice);
                if ((((s32)item_voice_slot->voice.moby) == g_hero.moby) && (item_voice_slot->voice.state != VOICE_FREE)) {
                    snd_stop_voice(item_voice);
                }
            }
            g_hero.sound_slots[4] = -1;
            snd_update_slot_object(3, (s32) g_hero.moby, 2);
        } else {
            jump_voice = g_hero.sound_slots[3];
            if (jump_voice != -1) {
                jump_voice_slot = VOICE_ROW(jump_voice);
                if ((((s32)jump_voice_slot->voice.moby) == g_hero.moby) && (jump_voice_slot->voice.state != VOICE_FREE)) {
                    snd_stop_voice(jump_voice);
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
        ptr_val_27 = g_hero.motion.velocity;
        glide_vertical_speed = cam_get_view_space_height((s32) ptr_val_27);
        hero_resolve_stick_direction(glide_speed, 0);
        hero_steer_heading(0, PAL_ACCEL(0.025f), PAL_ACCEL(0.3f), PAL_SPEED(PER_SEC(DEG(720))));
        hero_approach_speed(0.006f, PAL_ACCEL(PER_SEC_SQ(7)));
        hero_compute_push_direction(99999.0f);
        hero_apply_mode_pose_offsets_pal();
        cam_project_vector_onto_view_plane((s32) ptr_val_27, (s32) ptr_val_27);
        math_spring_float_to_goal((s32) &glide_vertical_speed, (s32) (&g_hero.glide_sink_vel), -glide_speed * sink_ratio, PAL_ACCEL(0.025f), PAL_ACCEL(0.3f), PAL_SPEED(PER_SEC(17)));
        hero_apply_mode_transform((s32) ptr_val_27, (s32) ptr_val_27, -glide_vertical_speed);
        glide_z = g_hero.motion.pos[2];
        if (glide_z < g_hero.smoothed_ground_z) {
            ApproachValue((s32) &g_hero.smoothed_ground_z, glide_z, PAL_SPEED(PER_SEC(4)));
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
                if (g_ripple_surfaces_l19 != 0) {
                    RippleDisturb(g_ripple_surfaces_l19, g_ripple_surface_count_l19, 0, g_hero.motion.pos[0], g_hero.motion.pos[1], 0.4f, 0.35f);
                }
            }
            landing_anim_time = g_hero.anim_frame;
            if ((landing_anim_time >= 4.0f) && (landing_anim_time <= 7.0f)) {
                EmitHeroRandomizedMotionEffects_pal(7, 0, 0);
            }
        }
        takeoff_time = g_hero.takeoff_frame;
        jump_time = g_hero.state_timer;
        if (jump_time == takeoff_time) {
            qcopy(g_hero.fall_look_point, g_hero.motion.pos);
        }
        if ((g_hero.frames_since_landing != 0) || ((jump_time < takeoff_time) && (jump_state = g_hero.state.current, (jump_state != HERO_STATE_HIGH_JUMP)) && (jump_state != HERO_STATE_PACK_LONG_JUMP) && (jump_state != HERO_STATE_JUMP_12) && (jump_state != HERO_STATE_WALL_JUMP) && (jump_state != HERO_STATE_LEDGE_JUMP) && (jump_state != HERO_STATE_JUMP_137) && (jump_state != HERO_STATE_CLANK_LEDGE_JUMP))) {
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
                flip_time = g_hero.state_timer;
                if (flip_time < (g_hero.takeoff_frame + 3)) {
                    cam_offset_point_by_side_direction((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, (f32) flip_time * PAL_ACCEL(PER_SEC_SQ(16)));
                }
            }
            if (g_hero.state.current == HERO_STATE_PACK_JUMP) {
                long_jump_time = g_hero.state_timer;
                if (long_jump_time < 0x1c) {
                    cam_offset_point_by_side_direction((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, (f32) long_jump_time * PAL_ACCEL(PER_SEC_SQ(53)));
                }
            }
            if ((g_hero.state_timer < 0x8) && (g_hero.stick_magnitude > 0.2f)) {
                qcopy(vec0, g_hero.motion.pos);
                cam_offset_point_in_view_space((s32)((VecQuad*)vec0), (s32)((VecQuad*)vec0), 0.5f);
                cam_offset_point_by_side_direction((s32) ((VecQuad*)vec10), (s32)((VecQuad*)vec0), 0.95f);
                if (CollLine((s32)((VecQuad*)vec0), (s32) ((VecQuad*)vec10), 4, (s32) g_hero.moby, 0) != 0) {
                    g_hero.jump_blocked_ahead = 1;
                }
            }
        } else {
            UpdateHeroVelocityForStateWithYawSpring_pal();
            if (g_hero.state.current == HERO_STATE_WATER_JUMP) {
                ptr_val_28 = g_hero.motion.velocity;
                jump_flat_speed = vec_length_xy((s32) ptr_val_28);
                if (jump_flat_speed > PAL_SPEED(PER_SEC(3.7f))) {
                    jump_flat_speed = PAL_SPEED(PER_SEC(3.7f));
                }
                vec_set_length_xy((s32) ptr_val_28, (s32) ptr_val_28, jump_flat_speed);
            }
        }
        float_val_44 = g_hero.ground_z;
        tracked_z = g_hero.smoothed_ground_z;
        if (tracked_z < float_val_44) {
            raised_z = tracked_z + PAL_ACCEL(PER_SEC(5));
            g_hero.smoothed_ground_z = raised_z;
            if (float_val_44 < raised_z) {
                g_hero.smoothed_ground_z = float_val_44;
            }
        }
        hero_z = g_hero.motion.pos[2];
        if (hero_z < g_hero.smoothed_ground_z) {
            g_hero.smoothed_ground_z = hero_z;
        }
        if ((g_hero.takeoff_frame < g_hero.state_timer) && (cam_get_view_space_height((s32) g_hero.motion.velocity) < 0.001f) && ((g_hero.velocity_keys_active == 0) || (g_hero.state_timer > g_hero.velocity_keys_end_frame)) && ((g_hero.state.current != HERO_STATE_DOUBLE_JUMP) || (g_hero.state_timer >= 0xf))) {
            landing_value = g_hero.fall_gravity;
            g_hero.past_jump_apex = 1;
            if (landing_value != 0.0f) {
                g_hero.jump_gravity = landing_value;
            }
        }
        if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            hero_apply_mode_pose_offsets_pal();
        }
        final_state = g_hero.state.current;
        if ((final_state == HERO_STATE_PACK_LONG_JUMP) || (final_state == HERO_STATE_THRUSTER_JUMP)) {
            moby_trail_update((s32) (&g_hero.trail), (g_hero.state_timer < 0xb) ? 0 : 2);
        }
        if (g_hero.state.current == HERO_STATE_BOUNCE_JUMP) {
            moby_trail_update((s32) (&g_hero.trail), (g_hero.state_timer < 0xc) ? 0 : 2);
        }
        if (g_hero.state.current == HERO_STATE_PACK_LONG_JUMP) {
            if (g_hero.state_timer >= 8) {
                if (g_hero.anim_frame < 28.0f) {
                    hero_build_relative_point((s32)((VecQuad*)vec0), 1, 0.8f, 0.0f, 0.3f);
                    swipe_hit_count = coll_process_hit(0.9f, (s32)((VecQuad*)vec0), 0, (s32) g_hero.moby, 0);
                    if (swipe_hit_count != 0) {
                        FastVecScale((s32) ((VecQuad*)vec10), (s32) g_hero.motion.displacement, 7.0f);
                        for (j = 0; j < swipe_hit_count; j++) {
                            if (moby_is_in_special_class_range(((s32 *)g_nearby_mobys_l19)[j]) != 0) {
                                moby_queue_hit(((s32 *)g_nearby_mobys_l19)[j], (s32) g_hero.moby, 0x10000, (s32) g_hero.motion.pos, (s32) ((VecQuad*)vec10), 1.0f);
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
        slide_speed = cam_get_view_space_vector_length((s32)g_hero.motion.velocity);
        slide_friction = PAL_ACCEL(PER_SEC_SQ(4));
        if ((g_hero.air_frames == 0) && (g_hero.state_timer >= 0x9)) {
            slide_friction = 0.004f;
        }
        slide_speed = slide_speed - slide_friction;
        if (slide_speed < 0.0f) {
            slide_speed = 0.0f;
        }
        if (g_hero.on_magnet_ground != 0) {
            hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        }
        ptr_val_59 = g_hero.motion.velocity;
        cam_set_view_space_vector_length((s32) ptr_val_59, (s32) ptr_val_59, slide_speed);
        hero_apply_mode_transform((s32) ptr_val_59, (s32) ptr_val_59, 0.004f);
        break;
    case HERO_STATE_SURFACE_HURT:
        qzero(g_drive_velocity_view);
        g_hero.motion.velocity[2] = -PAL_SPEED(PER_SEC(23));
        break;
    case HERO_STATE_APPROACH_TARGET_POSE:
        FastVecSub((s32)((VecQuad*)vec0), (s32)g_hero.target_pose, (s32)g_hero.motion.pos);
        g_hero.motion.move_yaw = fast_arc_tan(vec0[0], vec0[1]);
        goal_distance = vec_length_xy((s32)((VecQuad*)vec0));
        if (goal_distance > 0.2f) {
            g_hero.stick_magnitude = 1.0f;
            g_hero.motion.move_yaw = fast_arc_tan(vec0[0], vec0[1]);
            g_hero.target_speed = goal_distance;
            if (goal_distance < g_hero_walk_speed_ranges_l19[0][2]) {
                g_hero.target_speed = g_hero_walk_speed_ranges_l19[0][1] * PAL_SPEED(PER_SEC(1));
            } else {
                g_hero.target_speed = g_hero_walk_speed_ranges_l19[1][1] * PAL_SPEED(PER_SEC(1));
            }
            if (g_hero.vehicle_mode == HERO_AS_CLANK) {
                g_hero.target_speed = PAL_SPEED(PER_SEC(0.9f));
            }
        } else {
            g_hero.stick_magnitude = 1.0f;
            g_hero.motion.move_yaw = (f32) g_hero.target_pose[3];
            g_hero.target_speed = 0.0f;
        }
        accel_factor = 1.0f;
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
        hero_approach_speed(accel_factor * PAL_ACCEL(0.005f), 0.008f);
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
            qcopy(vec10, g_hero.motion.body_center);
            found = coll_process_hit(g_hero.capsule_radius + 0.2f, (s32)((VecQuad*)vec10), 0, (s32) g_hero.moby, 0);
            for (k = 0; k < found; k++) {
                m = ((s32 *)g_nearby_mobys_l19)[k];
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
        FastVecSub((s32)((VecQuad*)vec0), (s32)g_hero.target_pose, (s32)g_hero.motion.pos);
        if (FastVecDot((s32)((VecQuad*)vec0), (s32)g_hero.motion.momentum) < 0.0f) {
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
    case HERO_STATE_FIDGET:
    case HERO_STATE_AT_TARGET_POSE:
        vec_clear_128((s32)g_hero.motion.velocity);
        break;
    case HERO_STATE_BURN_DEATH:
        part_emit_hero_radial_particles_pal();
        vec_clear_128((s32)g_drive_velocity_view);
        ((f32 *)g_drive_velocity_view)[2] = -PAL_SPEED(PER_SEC(1));
        break;
    case HERO_STATE_RECEIVER_BOT_IDLE:
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        if ((g_target_lock_disabled_l19 == 0) && (g_hero.state.current != HERO_STATE_STAND_STILL)) {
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
    case HERO_STATE_RECEIVER_BOT_DYING:
        if (g_hero.move_lock_timer < 0x8) {
            if (g_target_lock_disabled_l19 == 0) {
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
    case HERO_STATE_ATTACK_147:
        if ((g_target_lock_disabled_l19 == 0) && (g_hero.state.current != HERO_STATE_STAND_STILL)) {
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
            if (shooter_update_ranged_attack_pal((s32) hero_moby) != 0) {
                hero_set_move_state_l19_pal(HERO_STATE_RECEIVER_BOT_IDLE, 1);
            }
        }
        break;
    case HERO_STATE_RECEIVER_BOT_SLIP:
        if ((g_target_lock_disabled_l19 == 0) && (g_hero.state.current != HERO_STATE_STAND_STILL)) {
            g_hero.motion.move_yaw = g_hero.downhill_yaw;
            g_hero.target_speed = PAL_SPEED(PER_SEC(5.5f));
            hero_approach_velocity_pal(PAL_ACCEL(PER_SEC_SQ(25)));
                    hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, PAL_ACCEL(0.005f));
            break;
        }
        break;
    case HERO_STATE_RECEIVER_BOT_FALL:
        if ((g_target_lock_disabled_l19 == 0) && (g_hero.state.current != HERO_STATE_STAND_STILL)) {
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
    case HERO_STATE_RECEIVER_BOT_RUN:
        if ((g_target_lock_disabled_l19 == 0) && (g_hero.state.current != HERO_STATE_STAND_STILL)) {
            hero_resolve_stick_direction(PAL_SPEED(PER_SEC(5.75f)), 0);
            hero_update_held_grab_pal();
            if (g_hero.locked_on != 0) {
                hero_update_turn_from_anim_pal();
            } else {
                g_hero.lock_yaw = (f32) g_hero.motion.rot[2];
                qcopy(g_hero.lock_dir, g_hero.rot_matrix);
                float_val_125 = PAL_SPEED(DEG_PER_SEC(370));
                turn_gain = 0.04752f;
                if (g_hero.run_quick_turn != 0) {
                    float_val_125 = PAL_SPEED(PER_SEC(DEG(470)));
                    turn_gain = PAL_ACCEL(0.037f);
                }
                hero_steer_heading(0, turn_gain, PAL_ACCEL(0.15f), float_val_125);
            }
            hero_approach_speed(PAL_ACCEL(0.005f), PAL_ACCEL(PER_SEC_SQ(20)));
            if (g_hero.motion.flat_speed < PAL_SPEED(PER_SEC_SQ(42))) {
                g_hero.run_turning = 1;
                if ((math_fabs(g_hero.motion.yaw_error) > DEG(100)) && (g_hero.stick_magnitude > 0.8f)) {
                    g_hero.run_quick_turn = 1;
                }
            }
            current_stick_yaw = ReadPadFloatHistory(0);
            if ((FastDiffRots(current_stick_yaw, ReadPadFloatHistory(2)) > DEG(150)) && (math_fabs(g_hero.motion.yaw_error) > DEG(70)) && (g_hero.stick_magnitude > 0.8f)) {
                g_hero.run_quick_turn = 1;
                g_hero.run_turning = 1;
            }
            if (math_fabs(g_hero.motion.yaw_error) < DEG(5)) {
                g_hero.run_turning = 0;
            }
            if (g_hero.run_quick_turn != 0) {
                if (math_fabs(g_hero.motion.yaw_error) < DEG(4)) {
                    g_hero.run_quick_turn = 0;
                }
                if (g_hero.run_quick_turn != 0) {
                    reversal_speed_cap = PAL_SPEED(PER_SEC(5.75f)) - (math_fabs(g_hero.motion.yaw_error) * 0.025464792f);
                    if (reversal_speed_cap < 0.0f) {
                        reversal_speed_cap = 0.0f;
                    }
                    if (reversal_speed_cap < g_hero.target_speed) {
                        g_hero.target_speed = reversal_speed_cap;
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
    case HERO_STATE_RECEIVER_BOT_HURT:
        if ((g_target_lock_disabled_l19 == 0) && (g_hero.state.current != HERO_STATE_STAND_STILL)) {
            decayed_speed = vec_length_xy((s32)g_hero.motion.velocity);
            if (g_hero.air_frames != 0) {
                decayed_speed = decayed_speed * 0.98800004f;
            } else {
                decayed_speed = decayed_speed * 0.90400004f;
            }
            clamp_vec_length_xy((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, decayed_speed);
            hero_data = &g_hero;
            (*(s32 *)&hero_data->motion.velocity[2]) = 0;
            if ((hero_data->air_frames) != 0) {
                hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.resolved_velocity, 0.0088f);
            } else {
                hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.004f);
            }
        }
        break;
    case 0x60:
    case HERO_STATE_CUTSCENE:
        vec_clear_128((s32)g_hero.motion.velocity);
        break;
    }
    if (entry_substate != g_hero.state.step) {
        g_hero.step_frames = 0;
    }
    if (entry_anim != hero_moby->next_seq) {
        g_hero.anim_seq_frames = 0;
    }
}
