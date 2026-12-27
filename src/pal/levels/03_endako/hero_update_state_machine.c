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
extern f32 g_hero_scale_table[];
extern char g_drive_velocity_view[];
extern UsageStat g_progress_statistics[];
extern u32 g_frame_counter MACRO_ADDR;
extern s32 g_current_map_index MACRO_ADDR;
extern u8 g_status_flag_b[0x40] MACRO_ADDR;
extern u8 g_hero_override_flag MACRO_ADDR;
extern f32 g_hero_walk_speed_ranges_l03[][4] MACRO_ADDR;
extern s32 g_spherical_world_l03 MACRO_ADDR;
extern u8 g_hero_state_buffer[];
extern CameraSystem g_camera_l03;
extern u8 g_nearby_mobys_l03[];
extern HeroEase g_hero_joint_eases_l03[];
extern u8 g_hero_speed_value_l03[];
extern u8 g_hero_signed_scalar_l03[];
extern HeroAttack g_hero_state_params_l03[];
extern WeaponRow g_weapon_table_l03[];
extern s32 coll_process_hit(f32, s32, s32, s32, s32);
extern void make_hit_descriptor(s32, s32, s32, f32, s32);
extern int coll_sweep_from_object(s32, s32, s32, f32, f32, f32, s32, s32, s32);
extern void moby_queue_hit(s32, s32, s32, s32, s32, f32);
extern void part_spawn_white_flash_pal(s32, s32, s32, f32);
extern void pad_clamp_stick_to_unit_range(s32, s32, f32);
extern float AdjustHeroAnimationSpeedForTargetFrame(f32, f32, f32, f32);
extern void hero_start_pose_offset(f32, f32, f32);
extern void EmitHeroTimedEffects_pal(void);
extern void ProbeHeroAirborneWallContact_pal(void);
extern s32 hero_find_ledge_grab_pal(s32, s32, s32);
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
extern void hero_update_hop_velocity_pal(void);
extern void hero_select_aim_target_l00(f32, f32, f32);
extern void hero_apply_mode_pose_offsets_pal(void);
extern void UpdateHeroMotionResponseParameters_pal(void);
extern void UpdateHeroLeanAndSwayParameters(void);
extern void hero_shrink_vector_by_amount(f32);
extern f32 hero_get_direction_angle_delta(s32, s32);
extern s32 hero_play_sound(s32, s32);
extern void hero_try_surface_push_response(f32, f32, f32);
extern void part_emit_effects_at_nearby_mobys_pal(s32, s32);
extern void part_emit_hero_radial_particles_pal(void);
extern void hero_setup_attached_object_transform_pal(void);
extern s32 hero_try_start_grab_pal(void);
extern void set_hero_animation_pal(s32, s32, f32);
extern void hero_apply_mode_transform(s32, s32, f32);
extern void hero_build_relative_point(s32, s32, f32, f32, f32);
extern void hero_apply_mode_transform_reversed(s32, s32, f32);
extern void moby_trail_add_copy(s32, s32, s32, f32);
extern void UpdateHeroAimTarget(f32, f32, f32);
extern s32 hero_get_gadget_value(s32);
extern void DeflectHeroOffSteepSurface_pal(s32);
extern char g_impact_effect_data[] MACRO_ADDR;
extern void moby_raise_state_to_8_l00();
extern void moby_raise_state_to_eight_copy();

/* Runs the hero's current move state each frame: movement, aiming, camera limits and animation. (PAL: 50 Hz timings) */
void hero_update_state_machine_l03_pal(void) {
    f32 speed_scale;
    s32 frame_limit;
    s32 *counter_ptr;
    f32 vec0[4] __attribute__((aligned(16)));
    f32 vec10[4] __attribute__((aligned(16)));
    f32 vec20[4] __attribute__((aligned(16)));
    f32 vec30[4] __attribute__((aligned(16)));
    f32 vec40[4] __attribute__((aligned(16)));
    f32 vec50[4] __attribute__((aligned(16)));
    f32 vec60[8] __attribute__((aligned(16)));
    f32 matrix70[16] __attribute__((aligned(16)));
    f32 vec_c0[4] __attribute__((aligned(16)));
    f32 vec_d0[4] __attribute__((aligned(16)));
    f32 stick_turn;
    f32 aim_blend;
    f32 ratio;
    s32 forced_anim;
    s32 forced_blend;
    f32 run_accel;
    void *impulse;
    Moby *face_moby_23;
    void* ptr_2;
    f32 launch_accel;
    void* ptr_3;
    s32 val_1;
    void* ptr_4;
    s32 val_2;
    s32 val_3;
    void* ptr_5;
    s32 val_4;
    void* ptr_6;
    s32 move_start_frame;
    s32 move_end_frame;
    s32 rise_end_frame;
    s32 history_mode;
    f32 ratio_b;
    s32 counter;

    f32 local_e0;
    f32 local_e4;
    f32 arrival_frames;
    f32 local_ec;
    f32 limited_speed;
    f32 sprung_speed;
    f32 vertical_speed;
    s32 probe_segment;
    f32 probe_fraction;
    s32 ahead_segment;
    f32 ahead_fraction;
    f32 sprung_offset;
    f32 glide_vertical_speed;
    s32 entry_substate;
    s32 entry_anim_id;
    s32 can_lean;
    f32 turn_anim_speed;
    f32 side_angle;
    f32 side_offset_dy;
    f32 horizontal_speed;
    f32 push_cos;
    f32 jump_target_range;
    f32 probe_y_center;
    f32 fval_20;
    f32 probe_y_right;
    f32 fval_22;
    f32 probe_y_left;
    f32 half_steer_lean;
    f32 fval_25;
    f32 fval_26;
    f32 spark_velocity_y;
    f32 slope_angle;
    f32 rail_speed;
    f32 offset_length;
    f32 yaw_to_other_rail;
    f32 hit_angle;
    f32 raised_z;
    f32 fval_34;
    f32 goal_distance;
    f32 fval_36;
    f32 target_distance;
    f32 side_offset_y;
    f32 frames_to_arrive;
    f32 heading_yaw;
    f32 stick_push_y;
    f32 speed;
    f32 max_speed;
    f32 aim_angle;
    f32 max_offset;
    f32 hover_vertical_speed;
    f32 glide_z;
    f32 damped_speed;
    f32 fval_49;
    f32 fval_50;
    f32 rail_direction;
    f32 new_z;
    f32 sink_ratio_override;
    f32 fval_54;
    f32 fval_55;
    f32 position_z;
    f32 override_value;
    f32 attack_frame_4d;
    f32 fval_59;
    f32 fval_60;
    f32 fval_61;
    f32 fval_62;
    f32 ground_clearance;
    f32 attack_frame;
    f32 lunge_turn_magnitude;
    f32 fval_66;
    f32 fval_67;
    f32 fval_68;
    f32 fval_69;
    f32 fval_70;
    f32 spark_angle;
    f32 lookahead_distance;
    f32 prev_switch_blend;
    f32 saved_speed;
    f32 fval_75;
    f32 prior_stick_angle;
    f32 fval_77;
    f32 fval_78;
    f32 drag;
    f32 prev_rope_length;
    f32 rope_length_change;
    f32 swing_half_period;
    f32 fval_83;
    f32 distance_error;
    f32 old_stick_angle;
    f32 fval_86;
    f32 fval_87;
    f32 spark_speed;
    f32 fval_89;
    f32 probe_angle;
    f32 fval_91;
    f32 prev_vertical_velocity;
    f32 fval_93;
    f32 turn_error;
    f32 sharp_turn_error;
    f32 rail_point_z;
    f32 rail_floor_z;
    f32 hover_clearance;
    f32 tracked_z;
    f32 rail_position_z;
    f32 fval_101;
    f32 hover_damping;
    f32 fval_103;
    f32 friction;
    f32 fval_105;
    f32 fval_106;
    f32 fval_107;
    f32 fval_108;
    f32 turn_angle_magnitude;
    f32 stop_distance;
    f32 lunge_turn_angle;
    f32 fval_112;
    f32 fval_113;
    f32 aim_joint_angle;
    f32 lean_target;
    f32 ramp;
    f32 fval_117;
    f32 fval_118;
    f32 target_gap;
    f32 fval_120;
    f32 lunge_scale;
    f32 fval_122;
    f32 slope_boost;
    f32 lean_angle;
    f32 hover_accel;
    f32 fval_126;
    f32 turn_accel;
    f32 fval_128;
    f32 fval_129;
    f32 fval_130;
    f32 fval_131;
    f32 fval_132;
    f32 fval_133;
    f32 fval_134;
    f32 fval_135;
    f32 fval_136;
    f32 anim_time_ratio;
    f32 skid_scale;
    f32 sharp_turn_scale;
    f32 fval_140;
    f32 fval_141;
    f32 decel;
    f32 advance_distance;
    f32 curve_lean;
    f32 aim_base_angle;
    f32 slide_speed;
    f32 target_yaw;
    f32 swing_moby_yaw;
    f32 stick_push;
    f32 min_vertical_speed;
    f32 turn_angle;
    f32 accel_scale;
    f32 run_decel;
    f32 fval_154;
    f32 rise_speed;
    f32 fval_156;
    f32 lunge_window;
    f32 steer_turn;
    f32 fval_159;
    f32 fval_160;
    f32 aim_scale;
    f32 max_lunge_scale;
    f32 glide_speed;
    f32 glide_sink_ratio;
    f32 fval_165;
    f32 skid_speed_cap;
    f32 steer_lean;
    f32 air_skid_cap;
    f32 fval_169;
    s16 val_10;
    s32 val_11;
    s16 swing_phase;
    s32 val_13;
    s32 val_14;
    s32 attack_kind_4d;
    s32 turn_anim;
    s32 val_17;
    s32 val_18;
    s32 val_19;
    s32 val_20;
    s32 val_21;
    Moby *jump_target_moby;
    Moby *lunge_target_moby;
    Moby *aim_target_moby;
    s32 val_25;
    s32 val_26;
    s32 voice_slot;
    s32 voice_slot_a;
    s32 voice_slot_b;
    s32 probe_hit_end;
    s32 joint_index;
    s32 aims_item;
    s32 val_33;
    s32 hit_count;
    s32 rail_end_frames;
    s32 val_36;
    s32 next_path_node;
    s32 switch_frames;
    s32 slam_hit_count;
    s32 val_40;
    s32 val_41;
    s32 val_42;
    s32 pull_substate;
    s32 jump_frames;
    s32 attack_kind;
    s32 attack_kind_switch;
    s32 combo_frames;
    s32 val_48;
    s32 strike_frames;
    s32 val_50;
    s32 frames_state_9;
    s32 frames_state_a;
    s32 val_53;
    s32 val_54;
    s32 val_55;
    s32 val_56;
    s32 val_57;
    s32 val_58;
    s32 val_59;
    s32 val_60;
    s32 boost_held;
    s32 velocity_addr;
    s32 val_63;
    s32 val_64;
    s32 keep_heading;
    s32 auto_aim;
    s32 val_67;
    s32 left_rail_high;
    s32 hit_index;
    s32 slam_hit_index;
    s32 val_71;
    s32 force_forward_speed;
    s32 use_turn_mode_1;
    s32 below_target;
    s32 val_75;
    s32 val_76;
    s32 swinging_forward;
    s32 val_78;
    s32 val_79;
    s32 val_80;
    s32 scale_offset;
    s32 val_82;
    s32 val_83;
    s32 lunge_auto_aim;
    s32 scale_table;
    s32* ptr_7;
    s32* ptr_8;
    u16 val_86;
    u16 val_87;
    u16 val_88;
    u32 val_89;
    u32 state_now;
    u32 val_91;
    u32 rail_state;
    u32 spark_state;
    u32 height_check_state;
    u32 slope_state;
    u32 follow_state;
    u32 air_state;
    u32 history_state;
    u32 stop_state;
    u32 val_100;
    u8 aim_anim_id;
    u8 anim_id;
    u8 val_103;
    u8 val_104;
    void* ptr_9;
    void* ptr_10;
    void* ptr_11;
    VoicePoolRow *ptr_12;
    void* ptr_13;
    VoicePoolRow *voice_a;
    VoicePoolRow *voice_b;
    Moby *anim_moby;
    void* ptr_17;
    void* ptr_18;
    Moby *ride_moby;
    void* ptr_20;
    Moby *ptr_21;
    void* hero_moby;
    f32 target_pitch;
    f32 pulse_step;
    f32 min_speed;
    void* heroA30;
    void* ptr_22;
    void* ptr_23;
    void* ptr_24;
    MobyTrail *history_data;
    void* ptr_26;
    void* ptr_27;
    void* ptr_28;
    void* ptr_29;
    void* ptr_30;
    void* ptr_31;
    void* ptr_32;
    HeroMotion *position_lunge;
    HeroMotion *position_strike;
    HeroMotion *position_rail;
    void* ptr_36;
    void* ptr_37;
    HeroMotion *position_swing;
    HeroAttack *attack_params;
    Moby *held_moby;
    HeroMotion *position_on_rail;
    void* ptr_42;
    void* ptr_43;
    HeroMotion *position_rope;
    Moby *anim_moby_back;
    Moby *ptr_46;
    void* ptr_47;
    Moby *speed_limit_moby;
    Moby *anim_moby_forward;
    Moby *anim_moby_2f;
    Moby *swing_moby;
    Hero *rail_hero;
    HeroAttack *attack_params_4d;
    Hero *hero_base;
    void* ptr_55;
    void* ptr_56;
    void* ptr_57;
    void* ptr_58;
    void* ptr_59;
    void* ptr_60;
    Moby *face_moby_8a;

    entry_substate = g_hero.state.step;
    ptr_21 = g_hero.moby;
    entry_anim_id = (s32) ptr_21->next_seq;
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
        state_now = g_hero.state.current;
        if ((state_now == HERO_STATE_LOOK) || (state_now == HERO_STATE_LOOK_WITH_WEAPON)) {
            if (g_hero.hide_hero != 0) {
                (*(VecQuad*)vec0) = 0;
                vec0[0] = 1.0f;
                matrix_mul_vec3((s32) g_hero.motion.move_dir, (s32)((VecQuad*)vec0), (s32)g_camera_l03.matrix[0]);
                g_hero.motion.move_yaw = g_camera_l03.rot[2];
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
                    turn_anim_speed = math_fabs(g_hero.motion.yaw_rate) * 12.564863f;
                    g_hero.anim_speed = turn_anim_speed;
                    if (turn_anim_speed < 0.55f) {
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
            stop_state = g_hero.state.current;
            g_hero.target_speed = 0.0f;
            if (stop_state == HERO_STATE_STOP) {
                ramp = g_hero.motion.move_slope + 1.0f;
                if (ramp > 1.0f) {
                    ramp = 1.0f;
                }
                anim_moby = g_hero.moby;
                decel = ramp * 0.0108f;
                g_hero.stop_decel = decel;
                if (anim_moby->seq == anim_moby->next_seq) {
                    anim_time_ratio = g_hero.motion.flat_speed / decel;
                    if ((anim_time_ratio > 4.0f) && ((f32) anim_moby->next_frame < 5.5f)) {
                        AdjustHeroAnimationSpeedForTargetFrame(13.0f, anim_time_ratio, 0.5f, -1.0f);
                        if (g_hero.anim_speed > 1.1f) {
                            g_hero.anim_speed = 1.1f;
                        }
                    } else if ((f32) g_hero.moby->next_frame > 6.5f) {
                        g_hero.anim_speed = 1.0f;
                    }
                }
            } else if (stop_state == HERO_STATE_CROUCH) {
                decel = 0.0108f;
            } else {
                decel = PAL_ACCEL(PER_SEC_SQ(17.7f));
            }
            hero_approach_speed(0.0f, decel);
            vec_clear_128((s32)g_hero.motion.velocity);
            hero_shrink_vector_by_amount(decel);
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
                DeflectHeroOffSteepSurface_pal(0);
                if (g_hero.air_frames == 0) {
                    hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0216f);
                } else {
                    hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, PAL_ACCEL(PER_SEC_SQ(25)));
                    hero_cancel_velocity_into_wall_pal();
                }
            }
        break;
    case HERO_STATE_BIKE_85:
        ride_moby = g_hero.ship_moby;
        qcopy(g_hero.motion.pos, ride_moby->position);
        qcopy(g_hero.motion.rot, ride_moby->rot);
        break;
    case HERO_STATE_WAIT_FOR_ITEM_RELEASE_THEN_IDLE:
        forced_anim = -1;
        forced_blend = 0;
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
        if ((forced_anim != -1) && (g_hero.moby->seq != HERO_ANIM_ITEM_RELEASE)) {
            set_hero_animation_pal(forced_anim, 0, (f32) forced_blend);
        } else {
            anim_moby_2f = g_hero.moby;
            if ((anim_moby_2f->anim_flags & 2) && (anim_moby_2f->seq == 0x36)) {
                set_hero_animation_pal(hero_get_gadget_value(0), 0, 4.0f);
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
        face_moby_8a = g_hero.pull_target;
        if (face_moby_8a != 0) {
            g_hero.motion.move_yaw = fast_arc_tan(face_moby_8a->position[0] - ptr_21->position[0], face_moby_8a->position[1] - ptr_21->position[1]);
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
        face_moby_23 = g_hero.grapple_target;
        if (face_moby_23 != 0) {
            g_hero.motion.move_yaw = fast_arc_tan(face_moby_23->position[0] - ptr_21->position[0], face_moby_23->position[1] - ptr_21->position[1]);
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
            ptr_46 = g_hero.grapple_target;
            target_yaw = fast_arc_tan(ptr_46->position[0] - ptr_21->position[0], ptr_46->position[1] - ptr_21->position[1]);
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
        if ((math_solve_quadratic((s32) &arrival_frames, (s32) &local_ec, -PAL_ACCEL(PER_SEC_SQ(21)), g_hero.grapple_pull_speed, 1.9f - g_hero.grapple_distance) > 0) && (arrival_frames > 0.0f)) {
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
            target_pitch = FastAddRotations(-fast_arc_tan(vec_distance_xy((s32) g_hero.motion.pos, (s32)((VecQuad*)vec0)), vec0[2] - g_hero.motion.pos[2]), DEG(90));
            StepAngleTowardTarget((s32) &g_hero.motion.rot[1], 0, target_pitch, PAL_SPEED(DEG_PER_SEC(370)));
        }
        vec20[0] = FastCos(FastAddRotations(g_hero.motion.rot[2], -DEG(90))) * -0.57f;
        side_offset_y = FastSin(FastAddRotations(g_hero.motion.rot[2], -DEG(90))) * -0.57f;
        vec20[2] = 0;
        vec20[1] = side_offset_y;
        FastVecAdd((s32) ((VecQuad*)vec20), (s32) ((VecQuad*)vec20), (s32) g_hero.motion.pos);
        FastVecSub((s32) ((VecQuad*)vec10), (s32) g_hero.grapple_target->position, (s32) ((VecQuad*)vec20));
        vec_scale_to_length((s32) g_hero.motion.velocity, (s32) ((VecQuad*)vec10), g_hero.grapple_pull_speed);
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
        qcopy(vec0, g_hero.grapple_target->position);
        g_hero.grapple_distance = fast_vec_dist((s32)g_hero.motion.pos, (s32)((VecQuad*)vec0));
        FastVecAdd((s32) ((VecQuad*)vec10), (s32)g_hero.motion.pos, (s32)g_hero.motion.velocity);
        FastVecSub((s32) ((VecQuad*)vec30), (s32) ((VecQuad*)vec10), (s32)((VecQuad*)vec0));
        vec_scale_to_length((s32) ((VecQuad*)vec30), (s32) ((VecQuad*)vec30), g_hero.tether_radius);
        FastVecAdd((s32) ((VecQuad*)vec20), (s32)((VecQuad*)vec0), (s32) ((VecQuad*)vec30));
        FastVecSub((s32)g_hero.motion.velocity, (s32) ((VecQuad*)vec20), (s32)g_hero.motion.pos);
        break;
    case HERO_STATE_GRAPPLE_SWING:
        if ((g_hero.anim_flags & 2) && (ptr_21->next_seq == 0x34)) {
            set_hero_animation_pal(HERO_ANIM_SWING_ON, 0xA, PAL_TO_USA_SPEED(12.0f));
            g_hero.anim_speed = 0.3f;
        }
        swing_moby = g_hero.swing_target_moby;
        prev_vertical_velocity = g_hero.motion.velocity[2];
        if (swing_moby != 0) {
            ptr_47 = swing_moby->pvars;
            if ((ptr_47 != 0) && ((*(s32*)((s8 *)ptr_47 + 0x34)) != 0)) {
                swing_moby_yaw = swing_moby->rot[2];
                if (FastDiffRots(swing_moby_yaw, g_hero.motion.rot[2]) > 90.0f) {
                    swing_moby_yaw = FastAddRotations(swing_moby_yaw, PI);
                }
                math_approach_with_velocity((s32) &g_hero.swing_yaw, swing_moby_yaw, (s32) &g_hero.swing_yaw_vel, PAL_ACCEL(0.02f), PAL_ACCEL(0.3f), 0.0f, 0);
            }
        }
        g_hero.motion.move_yaw = (f32) g_hero.swing_yaw;
        hero_steer_heading(0, PAL_ACCEL(0.02f), PAL_ACCEL(0.3f), PAL_SPEED(DEG_PER_SEC(270)));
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
        heading_yaw = fast_arc_tan(vec0[2], vec0[0]);
        vec10[1] = heading_yaw;
        math_approach_with_velocity((s32) &g_hero.motion.rot[1], heading_yaw, (s32) &g_hero.motion.rot_spring_vel[1], PAL_ACCEL(0.04f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(550)), 0);
        math_approach_with_velocity((s32) g_hero.motion.rot, vec10[0], (s32) g_hero.motion.rot_spring_vel, PAL_ACCEL(0.04f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(550)), 0);
        below_target = g_hero.motion.pos[2] < g_hero.swing_target_moby->position[2];
        if (g_hero.swing_hooked != 0) {
            if ((below_target != 0) && (g_hero.state_timer >= 0x22) && (g_hero.stick_magnitude > 0.25f)) {
                hero_resolve_stick_direction(1.0f, 0);
                stick_push = g_hero.stick_magnitude * PAL_SPEED(0.0035f);
                if (stick_push > PAL_SPEED(PER_SEC(5))) {
                    stick_push = PAL_SPEED(PER_SEC(5));
                }
                vec30[0] = FastCos(g_hero.motion.move_yaw) * stick_push;
                stick_push_y = FastSin(g_hero.motion.move_yaw) * stick_push;
                ptr_9 = g_hero.motion.velocity;
                vec30[2] = 0;
                vec30[1] = stick_push_y;
                FastVecAdd((s32) ptr_9, (s32) ptr_9, (s32) ((VecQuad*)vec30));
            }
            if (g_hero.swing_hooked != 0) {
                position_swing = &g_hero.motion;
                if ((vec_distance_xy((s32)position_swing, (s32) g_hero.swing_target_moby->position) < (g_hero.swing_rest_length * 1.57f)) || (g_hero.ground_distance > 1.5f)) {
                    ptr_30 = g_hero.motion.velocity;
                    hero_apply_mode_transform((s32) ptr_30, (s32) g_hero.motion.displacement, 0.016f);
                    if ((g_hero.swing_entry_push != 0) && (cam_get_view_space_height((s32) ptr_30) > 0.0f)) {
                        FastVecSub((s32) ((VecQuad*)vec30), (s32)position_swing, (s32) g_hero.swing_target_moby->position);
                        hero_apply_mode_transform((s32) ptr_30, (s32) ptr_30, 0.0228f);
                    }
                }
                drag = FastVecLength((s32)g_hero.motion.velocity) * 0.0003f;
                FastVecScale((s32) ((VecQuad*)vec30), (s32)g_hero.motion.velocity, -1.0f);
                vec_scale_to_length((s32) ((VecQuad*)vec30), (s32) ((VecQuad*)vec30), drag);
                FastVecAdd((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, (s32) ((VecQuad*)vec30));
            }
        }
        speed_limit_moby = g_hero.swing_target_moby;
        if (speed_limit_moby != 0) {
            ptr_22 = speed_limit_moby->pvars;
            ptr_31 = g_hero.motion.velocity;
            if (ptr_22 != 0) {
                speed = FastVecLength((s32) ptr_31);
                max_speed = (*(f32*)((s8 *)ptr_22 + 0xC));
                limited_speed = speed;
                if (max_speed < speed) {
                    ApproachValue((s32) &limited_speed, max_speed, 0.006f);
                    vec_scale_to_length((s32) ptr_31, (s32) ptr_31, limited_speed);
                }
            }
        }
        side_angle = FastAddRotations(g_hero.motion.rot[2], -DEG(90));
        position_rope = &g_hero.motion;
        ptr_43 = g_hero.motion.velocity;
        vec_d0[0] = FastCos(side_angle) * 0.15f;
        side_offset_dy = FastSin(side_angle) * 0.15f;
        vec_d0[2] = 0;
        vec_d0[1] = side_offset_dy;
        FastVecAdd((s32) vec_d0, (s32) vec_d0, (s32)position_rope);
        FastVecAdd((s32) ((VecQuad*)vec30), (s32) vec_d0, (s32) ptr_43);
        FastVecSub((s32) ((VecQuad*)vec_c0), (s32) ((VecQuad*)vec30), (s32) g_hero.swing_target_moby->position);
        vec_scale_to_length((s32) ((VecQuad*)vec_c0), (s32) ((VecQuad*)vec_c0), g_hero.swing_length);
        FastVecAdd((s32) ((VecQuad*)vec30), (s32) g_hero.swing_target_moby->position, (s32) ((VecQuad*)vec_c0));
        FastVecSub((s32) ptr_43, (s32) ((VecQuad*)vec30), (s32) vec_d0);
        prev_rope_length = g_hero.swing_length;
        math_spring_float_to_goal((s32) &g_hero.swing_length, (s32) &g_hero.swing_length_vel, g_hero.swing_rest_length, g_hero.swing_rope_spring_k, g_hero.swing_rope_damping, g_hero.swing_rope_max_speed);
        rope_length_change = g_hero.swing_length - prev_rope_length;
        if (g_hero.swing_length < FastVecLength((s32) ((VecQuad*)vec_c0))) {
            vec_scale_to_length((s32) ((VecQuad*)vec_c0), (s32) ((VecQuad*)vec_c0), rope_length_change);
            FastVecAdd((s32)position_rope, (s32)position_rope, (s32) ((VecQuad*)vec_c0));
        }
        if ((g_hero.swing_entry_push != 0) && (below_target != 0)) {
            min_speed = PAL_SPEED(PER_SEC(14));
            horizontal_speed = vec_length_xy((s32) ptr_43);
            sprung_speed = horizontal_speed;
            if (horizontal_speed < min_speed) {
                math_spring_float_to_goal((s32) &sprung_speed, (s32) &g_hero.swing_push_speed, min_speed, 0.06768f, PAL_ACCEL(0.3f), 0.0f);
                vec30[0] = FastCos(g_hero.swing_yaw) * g_hero.swing_push_speed;
                push_cos = FastSin(g_hero.swing_yaw);
                vec30[2] = 0.0f;
                vec30[1] = push_cos * g_hero.swing_push_speed;
                FastVecAdd((s32) ptr_43, (s32) ptr_43, (s32) ((VecQuad*)vec30));
            }
        }
        if ((g_hero.swing_hooked != 0) && (g_hero.air_frames != 0) && (((prev_vertical_velocity < 0.0f) && (g_hero.motion.velocity[2] > 0.0f)) || (g_hero.swing_anim_dir != 0))) {
            g_hero.swing_entry_push = 0;
            swing_half_period = square_root(g_hero.swing_rest_length / g_hero.swing_gravity) * PI;
            swing_phase = g_hero.swing_anim_dir;
            if (swing_phase != 0) {
                swinging_forward = swing_phase == 1;
            } else {
                (*(VecQuad*)vec30) = *(VecQuad *)g_hero.motion.displacement;
                swinging_forward = hero_get_speed_along_forward((s32) ((VecQuad*)vec30)) > 0.0f;
            }
            if (swinging_forward != 0) {
                if (ptr_21->next_seq != 0x35) {
                    set_hero_animation_pal(HERO_ANIM_SWING_ON, 6, 14.0f);
                    g_hero.swing_anim_dir = 1;
                } else {
                    anim_moby_forward = g_hero.moby;
                    if (anim_moby_forward->seq == anim_moby_forward->next_seq) {
                        AdjustHeroAnimationSpeedForTargetFrame(42.0f, swing_half_period, 0.5f, -1.0f);
                        g_hero.swing_anim_dir = 0;
                    }
                }
            } else if (ptr_21->next_seq != 0x35) {
                set_hero_animation_pal(HERO_ANIM_SWING_ON, 0x15, 7.0f);
                g_hero.swing_anim_dir = 2;
            } else {
                anim_moby_back = g_hero.moby;
                if (anim_moby_back->seq == anim_moby_back->next_seq) {
                    AdjustHeroAnimationSpeedForTargetFrame(12.0f, swing_half_period, 0.5f, -1.0f);
                    g_hero.swing_anim_dir = 0;
                }
            }
        }
        break;
    case HERO_STATE_WRENCH_SLAM:
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_state_params_l03[g_hero.attack_record].end_frame)) {
            g_hero.items[0].timer = 2;
        }
        g_hero.target_speed = 0.0f;
        force_forward_speed = 0;
        if ((*(s64 *)&g_hero.ground_type & (0xFFFFULL << 40)) || (g_hero.on_deadly_ground != 0) || (g_hero.ground_distance > 4.0f)) {
            force_forward_speed = 1;
        }
        jump_target_moby = g_hero.melee_target;
        if (jump_target_moby != 0) {
            FastVecSub((s32)((VecQuad*)vec0), (int)jump_target_moby->position, (s32) g_hero.motion.pos);
            jump_target_range = cam_get_view_space_vector_length((s32)((VecQuad*)vec0));
            if (((jump_target_range > 2.0f) && (jump_target_range < 5.0f)) || (force_forward_speed != 0)) {
                g_hero.target_speed = PAL_SPEED(0.075f);
            }
            hero_approach_speed(PAL_ACCEL(PER_SEC_SQ(25)), PAL_ACCEL(PER_SEC_SQ(25)));
            vec_scale_to_length((s32) ((VecQuad*)vec10), (s32)((u8 *)&g_hero), g_hero.ground_speed);
            cam_set_view_space_vector_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0f);
            FastVecAdd((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, (s32) ((VecQuad*)vec10));
        } else {
            if ((force_forward_speed != 0) && (g_hero.state_timer < 0x3a)) {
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
        rise_speed = 0.15400001f;
        if (ground_clearance > 2.25f) {
            rise_speed = 0.07700001f;
        } else if (ground_clearance > 1.8f) {
            rise_speed = 0.10780001f;
        }
        if ((g_hero.anim_changing == 0) && (g_hero.anim_frame > 23.5f) && (g_hero.motion.displacement[2] < 0.0f) && (g_hero.air_frames != 0)) {
            qcopy(vec0, g_hero.motion.pos);
            hero_apply_mode_transform_reversed((s32)((VecQuad*)vec0), (s32)((VecQuad*)vec0), -0.5f);
            vec_scale_to_length((s32) vec40, (s32)((u8 *)&g_hero), 2.0f);
            make_hit_descriptor((s32) ((VecQuad*)vec10), (s32) g_hero.moby, 0x10000, 2.0f, (s32) vec40);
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
                g_camera_l03.shake[2].amplitude = 0.1f;
                g_camera_l03.shake[2].frames = 0x19;
                g_hero.charge_hit_timer = 0x1d;
                g_camera_l03.shake[0].frames_max = 0;
            }
        }
        jump_frames = g_hero.state_timer;
        rise_end_frame = 0xc;
        if (jump_frames < 7) {
            ptr_23 = g_hero.motion.velocity;
            vertical_speed = cam_get_view_space_height((s32) ptr_23);
            ApproachValue((s32) &vertical_speed, rise_speed, PAL_SPEED(0.05f));
            cam_set_view_space_height((s32) ptr_23, (s32) ptr_23, vertical_speed);
        } else if (jump_frames > rise_end_frame) {
            ptr_32 = g_hero.motion.velocity;
            hero_apply_mode_transform((s32) ptr_32, (s32) ptr_32, 0.052f);
            if (cam_get_view_space_height((s32) ptr_32) < 0.0f) {
                g_hero.slam_descending = 1.0f;
            }
            min_vertical_speed = -0.74000007f;
            if (g_spherical_world_l03 != 0) {
                min_vertical_speed = -PAL_SPEED(PER_SEC(70));
            }
            if (cam_get_view_space_height((s32) ptr_32) < min_vertical_speed) {
                cam_set_view_space_height((s32) ptr_32, (s32) ptr_32, min_vertical_speed);
            }
        }
        break;
    case HERO_STATE_WRENCH_THROW:
    case HERO_STATE_AIMED_ATTACK:
        g_hero.target_speed = 0.0f;
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_state_params_l03[g_hero.attack_record].end_frame)) {
            g_hero.items[0].timer = 2;
        }
        keep_heading = (g_hero.state.prev == HERO_STATE_LOOK) && (g_hero.state.prev_timer >= 0x12);
        if (keep_heading == 0) {
            if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
                use_turn_mode_1 = 0;
                if (g_hero.gravity_mode != HERO_GRAVITY_WORLD_DOWN) {
                    ptr_24 = g_hero.melee_target_dir;
                    turn_angle = hero_get_direction_angle_delta((s32) ptr_24, 0);
                    turn_angle_magnitude = hero_get_direction_angle_delta((s32) ptr_24, 1);
                } else {
                    turn_angle = fast_subtract_rotations(g_hero.attack_target_yaw, g_hero.motion.rot[2]);
                    turn_angle_magnitude = math_shortest_angle_delta(1, g_hero.attack_target_yaw, g_hero.motion.rot[2]);
                }
                if (turn_angle_magnitude < DEG(250)) {
                    use_turn_mode_1 = 1;
                }
                if (turn_angle > 0.0f) {
                    g_hero.anim_speed = (f32) (1.0f / (turn_angle_magnitude + 1.0f));
                }
                g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
                qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
                if (use_turn_mode_1 != 0) {
                    hero_steer_heading(1, PAL_ACCEL(0.057f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(970)));
                } else {
                    hero_steer_heading(0, PAL_ACCEL(0.057f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(970)));
                }
            } else {
                    auto_aim = 1;
                    if ((g_hero.state.current == HERO_STATE_AIMED_ATTACK) && (g_hero.state_timer >= 0xa)) {
                        auto_aim = 0;
                    } else if ((g_hero.anim_changing == 0) && (g_hero.anim_frame > 6.0f)) {
                        auto_aim = 0;
                    }
                    if (auto_aim != 0) {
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
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_state_params_l03[g_hero.attack_record].hit_end_frame)) {
            g_hero.items[0].timer = 2;
        }
        lunge_target_moby = g_hero.melee_target;
        g_hero.target_speed = 0.0f;
        attack_params = &g_hero_state_params_l03[g_hero.attack_record];
        if (((s32)lunge_target_moby != 0) && (g_hero.state_timer < 3)) {
            position_lunge = &g_hero.motion;
            target_gap = vec_distance_xy((int)lunge_target_moby->position, (s32)position_lunge);
            if (g_spherical_world_l03 != 0) {
                target_gap = fast_vec_dist(g_hero.melee_target->position, (s32)position_lunge);
            }
            target_gap = target_gap - 0.5f;
            if (target_gap < 0.0f) {
                target_gap = 0.0f;
            }
            attack_kind = (attack_params->swing);
            if (attack_kind == 0) {
                stop_distance = 0.75f;
                lunge_window = 0.8f;
                max_lunge_scale = 4.0f;
            } else if (attack_kind == 1) {
                stop_distance = 0.6f;
                lunge_window = 1.7f;
                max_lunge_scale = 4.0f;
            } else {
                stop_distance = 1.3f;
                lunge_window = 1.7f;
                max_lunge_scale = 1.9f;
            }
            distance_error = target_gap - stop_distance;
            if (math_fabs(distance_error) < (lunge_window + 3.0f)) {
                lunge_scale = distance_error * PER_SEC_SQ(4000);
                if (max_lunge_scale < lunge_scale) {
                    lunge_scale = max_lunge_scale;
                }
                if (lunge_scale > 1.0f) {
                    g_hero.speed_scale = lunge_scale;
                }
            }
        }
        attack_kind_switch = (attack_params->swing);
        switch (attack_kind_switch) {
        case 0:
            if (g_hero.anim_frame < 18.0f) {
                g_hero.target_speed = g_hero.speed_scale * PAL_SPEED(PER_SEC(4.4f));
            }
            break;
        case 1:
            attack_frame = g_hero.anim_frame;
            if ((g_hero.anim_changing != 0) || (attack_frame < 9.0f)) {
                if (attack_frame > 8.0f) {
                    g_hero.target_speed = g_hero.speed_scale * 0.060000002f;
                } else if (attack_frame > 7.0f) {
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
            lunge_turn_angle = hero_get_direction_angle_delta((s32)g_hero.melee_target_dir, 0);
        } else {
            lunge_turn_angle = fast_subtract_rotations(g_hero.attack_target_yaw, g_hero.motion.rot[2]);
        }
        lunge_turn_magnitude = math_fabs(lunge_turn_angle);
        if (((attack_params->swing) == 1) && (lunge_turn_angle > 0.0f)) {
            g_hero.anim_speed = (f32) (1.0f / (lunge_turn_magnitude + 1.0f));
        }
        g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
        qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
        hero_steer_heading(0, PAL_ACCEL(0.05f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(970)));
    } else {
        lunge_auto_aim = 1;
        if (((attack_params->swing) == 1) && (g_hero.anim_changing == 0) && (g_hero.anim_frame > 7.0f)) {
            lunge_auto_aim = 0;
        }
        if (lunge_auto_aim != 0) {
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
            ptr_11 = g_hero.motion.velocity;
            hero_apply_mode_transform((s32) ptr_11, (s32) ptr_11, 0.0216f);
        }
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
            break;
    case HERO_STATE_WALL_BONK:
        ApproachValue((s32)&g_hero.ground_speed, 0.0f, PAL_ACCEL(0.006666667f));
        if (g_spherical_world_l03 != 0) {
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
        move_start_frame = 0x8;
        move_end_frame = 0xF;
        combo_frames = g_hero.state_timer;
        g_hero.target_speed = 0.0f;
        if (combo_frames > move_start_frame) {
            if (combo_frames < 0xf) {
                g_hero.target_speed = PAL_SPEED(0.3f);
            }
        }
        if ((g_hero.state_timer == 7) && (g_hero.motion.platform_speed < PAL_SPEED(PER_SEC(20)))) {
            history_data = &g_hero.trail;
            moby_trail_start((s32) g_hero.moby, (s32)history_data);
            moby_trail_add_copy((s32)history_data, 0x30, 2, 0.0f);
            moby_trail_add_copy((s32)history_data, 0x17, 4, 0.0f);
            moby_trail_add_copy((s32)history_data, 0xC, 6, 0.0f);
        }
        history_mode = (g_hero.state_timer > move_end_frame) ? 5 : 0;
        moby_trail_update((s32) (&g_hero.trail), history_mode);
        if (g_hero.state_timer > move_start_frame) {
            hero_approach_speed(PAL_ACCEL(PER_SEC_SQ(190)), PAL_ACCEL(0.025f));
        }
        if (g_hero.heading_locked != 0) {
            hero_compute_push_direction(g_hero.attack_target_yaw);
        } else {
            hero_compute_push_direction(99999.0f);
        }
        if (g_hero.state.current == HERO_STATE_WALLOPER_ATTACK) {
            strike_frames = g_hero.state_timer;
            if ((strike_frames > move_start_frame) && (strike_frames < 0x12)) {
                held_moby = g_hero.items[0].moby;
                if (held_moby != 0) {
                    position_strike = &g_hero.motion;
                    vec30[0] = 2.0f * FastCos(g_hero.motion.rot[2]);
                    vec30[1] = 2.0f * FastSin(g_hero.motion.rot[2]);
                    vec30[2] = 1.3f;
                    make_hit_descriptor((s32)((VecQuad*)vec0), (s32) g_hero.moby, 0x30000, 3.0f, (s32) ((VecQuad*)vec30));
                    (*(u8*)((u8*)vec10+9)) = 3;
                    vec0[3] = HIT_PUSH_MARK;
                    (*(u8*)((u8*)vec10+8)) = 0;
                    probe_angle = g_hero.motion.rot[2];
                    (*(u16*)((u8*)vec10+0xA)) = ((u16)held_moby->oclass);
                    vec40[0] = FastCos(probe_angle) * 0.8f;
                    probe_y_center = FastSin(probe_angle) * 0.8f;
                    vec40[2] = 0.55f;
                    vec40[1] = probe_y_center;
                    FastVecAdd((s32) vec40, (s32) vec40, (s32)position_strike);
                    part_emit_effects_at_nearby_mobys_pal((s32) held_moby, coll_process_hit(0.8f, (s32) vec40, 0, (s32) held_moby, (s32)((VecQuad*)vec0)));
                    probe_angle = FastAddRotations(g_hero.motion.rot[2], -0.8726647f);
                    vec40[0] = FastCos(probe_angle) * 0.8f;
                    probe_y_right = FastSin(probe_angle) * 0.8f;
                    vec40[2] = 0.55f;
                    vec40[1] = probe_y_right;
                    FastVecAdd((s32) vec40, (s32) vec40, (s32)position_strike);
                    part_emit_effects_at_nearby_mobys_pal((s32) held_moby, coll_process_hit(0.8f, (s32) vec40, 0, (s32) g_hero.moby, (s32)((VecQuad*)vec0)));
                    probe_angle = FastAddRotations(g_hero.motion.rot[2], 0.8726647f);
                    vec40[0] = FastCos(probe_angle) * 0.8f;
                    probe_y_left = FastSin(probe_angle) * 0.8f;
                    vec40[2] = 0.55f;
                    vec40[1] = probe_y_left;
                    FastVecAdd((s32) vec40, (s32) vec40, (s32)position_strike);
                    part_emit_effects_at_nearby_mobys_pal((s32) held_moby, coll_process_hit(0.8f, (s32) vec40, 0, (s32) held_moby, (s32)((VecQuad*)vec0)));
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
            old_stick_angle = ReadPadFloatHistory(1);
            if ((FastDiffRots(old_stick_angle, ReadPadFloatHistory(7)) > DEG(110)) && (math_fabs(g_hero.motion.yaw_error) > DEG(70)) && (g_hero.stick_magnitude == 1.0f)) {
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
            impulse = g_hero.move_impulse;
            hero_build_move_impulse(0.7f, 0.0f);
            (*(VecQuad*)vec0) = *(VecQuad *)g_hero.move_impulse;
            fval_66 = g_hero.target_speed + hero_get_speed_along_forward((s32)((VecQuad*)vec0));
            g_hero.target_speed = fval_66;
            if (fval_66 < 0.014f) {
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
            sharp_turn_scale = 1.0f - (sharp_turn_error * 0.4f);
            if (sharp_turn_scale < 0.0f) {
                sharp_turn_scale = 0.0f;
            }
            g_hero.target_speed = (f32) (g_hero.target_speed * sharp_turn_scale);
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
        DeflectHeroOffSteepSurface_pal(1);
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
        steer_turn = (g_hero.stick_magnitude * 0.024434613f) * vec0[0];
        if (g_spherical_world_l03 == 0) {
            if (g_hero.state_timer < 0x32) {
                steer_turn *= 0.1f;
                g_hero.target_speed = PAL_SPEED(0.5f);
            }
        }
        if (g_hero.stick_magnitude > 0.2f) {
            hero_rotate_matrix(0.0f, 0.0f, steer_turn);
        }
        hero_approach_speed(PAL_ACCEL(PER_SEC_SQ(100)), 0.006f);
        hero_compute_push_direction(99999.0f);
        if (g_spherical_world_l03 != 0) {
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
                if (moby_is_in_special_class_range(((s32 *)g_nearby_mobys_l03)[hit_index]) != 0) {
                    moby_queue_hit(((s32 *)g_nearby_mobys_l03)[hit_index], (s32) g_hero.moby, 0x10000, (s32) g_hero.motion.pos, (s32) ((VecQuad*)vec20), 1.0f);
                }
            }
        }
        cam_set_limits_first(PAL_ACCEL(0.017f), PAL_ACCEL(0.3f));
        cam_set_limits_third(PAL_ACCEL(0.025f), PAL_ACCEL(0.3f));
        cam_set_limits_fourth(PAL_ACCEL(0.03f), PAL_ACCEL(0.27f));
        steer_lean = steer_turn * 27.0f;
        if (steer_lean > 1.7f) {
            steer_lean = 1.7f;
        } else if (steer_lean < -1.7f) {
            steer_lean = -1.7f;
        }
        half_steer_lean = steer_lean * 0.5f;
        g_hero_joint_eases_l03[HERO_JOINT_BASE].rot_target.f[0] = (f32) -steer_lean;
        g_hero_joint_eases_l03[HERO_JOINT_HEAD].rot_target.f[2] = half_steer_lean;
        g_hero_joint_eases_l03[HERO_JOINT_HEAD_BASE].rot_target.f[2] = half_steer_lean;
        break;
    case HERO_STATE_GRIND:
    case HERO_STATE_GRIND_JUMP:
    case HERO_STATE_GRIND_RAIL_TRANSFER:
    case HERO_STATE_GRIND_ATTACK:
    case HERO_STATE_GRIND_HURT:
        rail_state = g_hero.state.current;
        if (((u32) (rail_state - 0x28) >= 2) && (rail_state != HERO_STATE_GRIND_HURT)) {
            snd_update_slot_object(0, (s32) g_hero.moby, 0);
        } else {
            voice_slot = g_hero.sound_slots[0];
            if (voice_slot != -1) {
                ptr_12 = VOICE_ROW(voice_slot);
                if (((s32)ptr_12->voice.moby) == g_hero.moby) {
                    if (ptr_12->voice.state != VOICE_FREE) {
                        snd_stop_voice(voice_slot);
                    }
                }
            }
            g_hero.sound_slots[0] = -1;
        }
        spark_state = g_hero.state.current;
        if ((spark_state == HERO_STATE_GRIND) || (spark_state == HERO_STATE_GRIND_ATTACK)) {
            qcopy(vec0, g_hero.motion.pos);
            spark_angle = FastAddRotations(g_hero.rail_dir_yaw, math_random_signed_float_range(0.0f, DEG(30)));
            spark_speed = math_random_float_range(PAL_SPEED(PER_SEC(4)), PAL_SPEED(PER_SEC(7)));
            vec10[0] = FastCos(spark_angle) * spark_speed;
            spark_velocity_y = FastSin(spark_angle) * spark_speed;
            vec10[2] = 0.0f;
            vec10[1] = spark_velocity_y;
            vec10[2] = math_random_float_range(PAL_SPEED(0.05f), PAL_SPEED(PER_SEC(5)));
            vec10[3] = -0.012f;
            part_spawn_white_flash_pal((s32)((VecQuad*)vec0), (s32) ((VecQuad*)vec10), 0, -1.0f);
        }
        ptr_20 = g_hero.items[0].item_id;
        can_lean = 0;
        aims_item = ((&g_weapon_table_l03[g_item_slot_to_record[(s32)ptr_20]])->hold_type != 0);
        if ((s32)ptr_20 == 0xD) {
            aims_item = 0;
        }
        if (aims_item != 0) {
            can_lean = g_hero.item_anim_held != 0;
        }
        position_rail = &g_hero.motion;
        find_nearest_path_point((s32)g_hero.rail_spline, (s32)position_rail, (s32) g_hero.rail_point, (s32) &g_hero.rail_segment, (s32) &g_hero.rail_seg_frac, g_hero.rail_spline_loops, 999.0f, 2.0f, 2.5f);
        if (g_hero.rail_switching != 0) {
            find_nearest_path_point((s32)g_hero.transfer_from_spline, (s32)position_rail, (s32) g_hero.prev_rail_point, (s32) &g_hero.prev_rail_segment, (s32) &g_hero.prev_rail_seg_frac, g_hero.transfer_from_loops, 999.0f, 2.0f, 2.5f);
        }
        left_rail_high = 0;
        if (g_hero.ground_distance > 1.0699999f) {
            height_check_state = g_hero.state.current;
            if ((height_check_state != HERO_STATE_GRIND_JUMP) && (height_check_state != HERO_STATE_GRIND_HURT) && (g_hero.rail_switching == 0)) {
                left_rail_high = g_hero.control_mode_timer >= 0x1a;
            }
        }
        if (left_rail_high != 0) {
            g_hero.rail_drop_frames = (s32) (g_hero.rail_drop_frames + 1);
        } else {
            g_hero.rail_drop_frames = 0;
        }
        rail_end_frames = g_hero.rail_off_frames;
        if (((rail_end_frames != 0) && ((g_hero.rail_off_frames = rail_end_frames + 1) != 0)) || (left_rail_high != 0)) {
            qcopy(g_hero.motion.velocity, g_hero.motion.resolved_velocity);
            rail_hero = &g_hero;
            if ((u32) ((rail_hero->state.current) - 0x28) < 2) {
                ApplyHeroGravityAndJumpMotion_pal();
            } else {
                if (vec_length_xy((s32)g_hero.motion.velocity) < PAL_SPEED(PER_SEC(2.5f))) {
                    ApproachValue((s32)&g_hero.ground_speed, PAL_SPEED(PER_SEC(4)), 0.016f);
                    (rail_hero->motion.velocity[0]) = FastCos((rail_hero->rail_dir_yaw)) * (rail_hero->ground_speed);
                    (rail_hero->motion.velocity[1]) = FastSin((rail_hero->rail_dir_yaw)) * (rail_hero->ground_speed);
                }
                (rail_hero->motion.velocity[2]) = (f32) ((rail_hero->motion.velocity[2]) - 0.0088f);
            }
        } else {
            rail_direction = (f32) g_hero.grind_direction;
            advance_distance = g_hero.grind_speed * rail_direction;
            if (g_hero.state.current == HERO_STATE_GRIND_HURT) {
                advance_distance = g_hero.grind_recoil_speed * rail_direction;
            }
            Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32)((VecQuad*)vec0), (s32) &g_hero.rail_segment, (s32) &g_hero.rail_seg_frac, g_hero.rail_spline_loops, advance_distance);
            if (g_hero.rail_switching != 0) {
                Spline_AdvanceByDistance((s32)g_hero.transfer_from_spline, (s32) ((VecQuad*)vec10), (s32) &g_hero.prev_rail_segment, (s32) &g_hero.prev_rail_seg_frac, g_hero.transfer_from_loops, advance_distance);
            }
            if (g_hero.control_mode_timer >= 0x4c) {
                lookahead_distance = g_hero.motion.full_speed * 25.333334f;
                qcopy(vec20, g_hero.motion.pos);
                probe_segment = g_hero.rail_segment;
                probe_fraction = g_hero.rail_seg_frac;
                probe_hit_end = Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32) ((VecQuad*)vec20), (s32) &probe_segment, (s32) &probe_fraction, g_hero.rail_spline_loops, lookahead_distance);
                qcopy(vec30, g_hero.motion.pos);
                probe_segment = g_hero.rail_segment;
                probe_fraction = g_hero.rail_seg_frac;
                if ((((probe_hit_end | Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32) ((VecQuad*)vec30), (s32) &probe_segment, (s32) &probe_fraction, g_hero.rail_spline_loops, lookahead_distance + 0.1f)) == 0) || (g_hero.rail_spline_loops != 0)) && (g_hero.state.current == HERO_STATE_GRIND)) {
                    curve_lean = fast_subtract_rotations(g_hero.rail_dir_yaw, fast_arc_tan(vec30[0] - vec20[0], vec30[1] - vec20[1])) * 0.47f;
                    if (curve_lean > DEG(45)) {
                        curve_lean = DEG(45);
                    }
                    if (curve_lean < -DEG(45)) {
                        curve_lean = -DEG(45);
                    }
                    cam_set_limits_first(0.03f, 0.2f);
                    if (g_hero.grind_anim_variant != 0) {
                        (*(f32*)&g_hero_signed_scalar_l03) = -curve_lean;
                    } else {
                        (*(f32*)&g_hero_signed_scalar_l03) = curve_lean;
                    }
                }
            }
            slope_state = g_hero.state.current;
            if ((slope_state != HERO_STATE_GRIND_JUMP) && (slope_state != HERO_STATE_GRIND_HURT) && (slope_state != HERO_STATE_GRIND_RAIL_TRANSFER)) {
                (*(f32*)&g_hero_speed_value_l03) = fast_arc_tan(vec_length_xy((s32) g_hero.motion.displacement), g_hero.motion.displacement[2]);
            }
            if (aims_item != 0) {
                aim_blend = PAL_ACCEL(0.3f);
                cam_set_limits_fourth(PAL_ACCEL(0.017f), aim_blend);
                cam_set_limits_second(0.03888f, aim_blend);
                cam_set_limits_third(0.03888f, aim_blend);
                aim_target_moby = g_hero.grind_look_moby;
                if (aim_target_moby != 0) {
                    FastVecSub((s32) ((VecQuad*)vec20), (int)aim_target_moby->position, (s32) g_hero.motion.pos);
                    matrix_mul_vec3((s32) ((VecQuad*)vec20), (s32) ((VecQuad*)vec20), (s32) g_hero.inv_rot_matrix);
                    aim_angle = fast_arc_tan(vec20[0], vec20[1]);
                    if (g_hero.moby->seq == HERO_ANIM_GRIND) {
                        aim_angle = fast_subtract_rotations(aim_angle, DEG(90));
                        g_hero_joint_eases_l03[HERO_JOINT_HEAD].rot_target.f[2] = (f32) (aim_angle * 0.3f);
                        g_hero_joint_eases_l03[HERO_JOINT_HEAD_BASE].rot_target.f[2] = (f32) (aim_angle * 0.2f);
                    } else {
                        aim_angle = fast_subtract_rotations(aim_angle, -DEG(90));
                        g_hero_joint_eases_l03[HERO_JOINT_HEAD].rot_target.f[2] = (f32) (aim_angle * 0.3f);
                        g_hero_joint_eases_l03[HERO_JOINT_HEAD_BASE].rot_target.f[2] = (f32) (aim_angle * 0.5f);
                    }
                } else {
                    aim_anim_id = g_hero.moby->next_seq;
                    if (aim_anim_id == 0x31) {
                        aim_scale = 0.58823526f;
                        aim_joint_angle = FastAddRotations(-DEG(47), g_hero.rail_lean);
                        aim_base_angle = PAL_SPEED(DEG(35));
                        g_hero_joint_eases_l03[HERO_JOINT_HEAD].rot_target.f[2] = aim_joint_angle;
                        g_hero_joint_eases_l03[HERO_JOINT_NECK].rot_target.f[2] = FastAddRotations(aim_base_angle, g_hero.rail_lean * aim_scale);
                        g_hero_joint_eases_l03[HERO_JOINT_HEAD_BASE].rot_target.f[2] = FastAddRotations(aim_base_angle, g_hero.rail_lean * aim_scale);
                    } else if (aim_anim_id == 0x48) {
                        aim_scale = 0.5f;
                        aim_joint_angle = FastAddRotations(DEG(8), g_hero.rail_lean);
                        aim_base_angle = -DEG(4);
                        g_hero_joint_eases_l03[HERO_JOINT_HEAD].rot_target.f[2] = aim_joint_angle;
                        g_hero_joint_eases_l03[HERO_JOINT_NECK].rot_target.f[2] = FastAddRotations(aim_base_angle, g_hero.rail_lean * aim_scale);
                        g_hero_joint_eases_l03[HERO_JOINT_HEAD_BASE].rot_target.f[2] = FastAddRotations(aim_base_angle, g_hero.rail_lean * aim_scale);
                    } else if (aim_anim_id == 0x47) {
                        aim_scale = 0.58823526f;
                        aim_joint_angle = FastAddRotations(-DEG(47), g_hero.rail_lean);
                        aim_base_angle = PAL_SPEED(DEG(35));
                        g_hero_joint_eases_l03[HERO_JOINT_HEAD].rot_target.f[2] = aim_joint_angle;
                        g_hero_joint_eases_l03[HERO_JOINT_NECK].rot_target.f[2] = FastAddRotations(aim_base_angle, g_hero.rail_lean * aim_scale);
                        g_hero_joint_eases_l03[HERO_JOINT_HEAD_BASE].rot_target.f[2] = FastAddRotations(aim_base_angle, g_hero.rail_lean * aim_scale);
                    }
                }
            }
            next_path_node = path_advance_index((s32)g_hero.rail_spline, g_hero.rail_segment, g_hero.grind_direction, g_hero.rail_spline_loops);
            FastVecSub((s32) ((VecQuad*)vec20), (s32) &((VecQuad *)g_hero.rail_spline)[next_path_node + 1], (s32)((VecQuad*)vec0));
            if (FastVecLength((s32) ((VecQuad*)vec20)) < 0.001f) {
                if (g_hero.rail_segment == next_path_node) {
                    g_hero.rail_off_frames = 1;
                } else {
                    goto block_807;
                }
            } else {
                g_hero.rail_dir_yaw = fast_arc_tan(vec20[0], vec20[1]);
                g_hero.rail_pitch = fast_arc_tan(vec_length_xy((s32) ((VecQuad*)vec20)), M2C_BITWISE(f32, vec20[2]));
block_807:
                g_hero.motion.move_yaw = FastAddRotations(g_hero.rail_dir_yaw, g_hero.grind_yaw_offset);
                hero_steer_heading(0, PAL_ACCEL(0.015f), PAL_ACCEL(0.15f), PAL_SPEED(PER_SEC(DEG(360))));
                follow_state = g_hero.state.current;
                if ((((u32) (follow_state - 0x28) < 2) && (g_hero.frames_since_landing == 0)) || (follow_state == HERO_STATE_GRIND_HURT)) {
                    if (g_hero.rail_gap_jump != 0) {
                        yaw_to_other_rail = fast_arc_tan(g_hero.jump_target_pos[0] - g_hero.motion.pos[0], g_hero.jump_target_pos[1] - g_hero.motion.pos[1]);
                        if (FastDiffRots(g_hero.motion.rot[2], yaw_to_other_rail) < DEG(90)) {
                            g_hero.motion.move_yaw = yaw_to_other_rail;
                            hero_steer_heading(0, PAL_ACCEL(0.04f), PAL_ACCEL(0.2f), PAL_SPEED(PER_SEC(DEG(360))));
                        }
                    }
                    if ((g_hero.rail_switching != 0) && (g_hero.rail_transfer_frames < 0x29)) {
                        FastVecSub((s32) ((VecQuad*)vec20), (s32)((VecQuad*)vec0), (s32) ((VecQuad*)vec10));
                        switch_frames = g_hero.rail_transfer_frames + 1;
                        g_hero.rail_transfer_frames = switch_frames;
                        FastVecScale((s32) ((VecQuad*)vec20), (s32) ((VecQuad*)vec20), (f32) switch_frames * 0.025f);
                        prev_switch_blend = (f32) (g_hero.rail_transfer_frames - 1) * 0.025f;
                        FastVecSub((s32) ((VecQuad*)vec30), (s32)((VecQuad*)vec0), (s32) ((VecQuad*)vec10));
                        FastVecScale((s32) ((VecQuad*)vec30), (s32) ((VecQuad*)vec30), prev_switch_blend);
                        g_hero.motion.pos[2] = (f32) (g_hero.motion.pos[2] + (M2C_BITWISE(f32, vec20[2]) - vec30[2]));
                        FastVecAdd((s32) ((VecQuad*)vec30), (s32) ((VecQuad*)vec10), (s32) ((VecQuad*)vec20));
                        FastVecSub((s32) ((VecQuad*)vec20), (s32) ((VecQuad*)vec30), (s32) g_hero.motion.pos);
                        g_hero.motion.velocity[0] = vec20[0];
                        g_hero.motion.velocity[1] = vec20[1];
                        FastVecSub((s32) ((VecQuad*)vec20), (s32)((VecQuad*)vec0), (s32) g_hero.rail_point);
                        rail_floor_z = g_hero.rail_point[2];
                        new_z = g_hero.motion.pos[2] + M2C_BITWISE(f32, vec20[2]);
                        g_hero.motion.pos[2] = new_z;
                        if (new_z < rail_floor_z) {
                            if (g_hero.rail_transfer_frames < 0x29) {
                                if (new_z < rail_floor_z) {
                                    g_hero.motion.pos[2] = rail_floor_z;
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
                        if (FastVecLength((s32) ((VecQuad*)vec30)) > PAL_SPEED(PER_SEC(1))) {
                            vec_scale_to_length((s32) ((VecQuad*)vec30), (s32) ((VecQuad*)vec30), PAL_SPEED(PER_SEC(1)));
                        }
                        g_hero.motion.pos[0] = (f32) (g_hero.motion.pos[0] + vec30[0]);
                        g_hero.motion.pos[1] = (f32) (g_hero.motion.pos[1] + vec30[1]);
                    }
                    if (g_hero.state.current == HERO_STATE_GRIND_HURT) {
                        g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - 0.0092f);
                    } else {
                        ApplyHeroGravityAndJumpMotion_pal();
                    }
                } else {
                    g_hero.rail_switching = 0;
                    lean_target = 0.0f;
                    if ((g_hero.stick_magnitude > 0.2f) && (can_lean != 0)) {
                        hero_resolve_stick_direction(1.0f, 0);
                        lean_target = fast_subtract_rotations(g_hero.motion.move_yaw, g_hero.rail_dir_yaw);
                        if (lean_target > DEG(45)) {
                            lean_target = DEG(45);
                        } else if (lean_target < -DEG(45)) {
                            lean_target = -DEG(45);
                        }
                    }
                    math_approach_with_velocity((s32)&g_hero.rail_lean, lean_target, (s32)&g_hero.grind_lean_vel, 0.0216f, PAL_ACCEL(0.3f), 0.0f, 0);
                    ApproachValue((s32)&g_hero.grind_base_speed, 0.24000001f, 0.006f);
                    ahead_segment = g_hero.rail_segment;
                    ahead_fraction = g_hero.rail_seg_frac;
                    ratio = 0.3f;
                    qcopy(vec20, g_hero.motion.pos);
                    Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32) ((VecQuad*)vec20), (s32) &ahead_segment, (s32) &ahead_fraction, g_hero.rail_spline_loops, ratio);
                    slope_angle = fast_arc_tan(vec_distance_xy((s32)g_hero.rail_point, (s32) ((VecQuad*)vec20)), M2C_BITWISE(f32, vec20[2]) - g_hero.rail_point[2]);
                    if (slope_angle > 0.0f) {
                        slope_boost = slope_angle * -PAL_SPEED(0.07957746f);
                        if (slope_angle > DEG_PER_SEC(900)) {
                            g_hero.grind_pose = 0;
                        } else if ((slope_angle < DEG(8)) && (g_hero.grind_pose == 0)) {
                            g_hero.grind_pose = -1;
                        }
                    } else {
                        slope_boost = -slope_angle * 0.4583662f;
                        if (slope_angle < -DEG(11)) {
                            g_hero.grind_pose = 1;
                        } else if ((slope_angle > -DEG(7)) && (g_hero.grind_pose == 1)) {
                            g_hero.grind_pose = -1;
                        }
                    }
                    if (g_hero.grind_slope_speed < slope_boost) {
                        ApproachValue((s32) &g_hero.grind_slope_speed, slope_boost, PAL_ACCEL(PER_SEC_SQ(8)));
                    } else {
                        ApproachValue((s32) &g_hero.grind_slope_speed, slope_boost, PAL_ACCEL(PER_SEC_SQ(2)));
                    }
                    if (g_hero.grind_slope_speed > 0.24000001f) {
                        g_hero.grind_slope_speed = 0.24000001f;
                    }
                    if (g_hero.grind_slope_speed < -PAL_SPEED(PER_SEC(2.5f))) {
                        g_hero.grind_slope_speed = -PAL_SPEED(PER_SEC(2.5f));
                    }
                    rail_speed = g_hero.grind_base_speed + g_hero.grind_slope_speed;
                    g_hero.grind_speed = rail_speed;
                    if (rail_speed < 0.0f) {
                        g_hero.grind_speed = 0.0f;
                    }
                    ptr_26 = g_hero.rail_point;
                    FastVecSub((s32) g_hero.motion.velocity, (s32)((VecQuad*)vec0), (s32) ptr_26);
                    position_on_rail = &g_hero.motion;
                    FastVecSub((s32) ((VecQuad*)vec20), (s32) ptr_26, (s32)position_on_rail);
                    sprung_offset = -FastVecLength((s32) ((VecQuad*)vec20));
                    math_spring_float_to_goal((s32) &sprung_offset, (s32) &g_hero.rail_pull_speed, 0.0f, 0.0432f, PAL_ACCEL(0.3f), PAL_SPEED(PER_SEC(7)));
                    offset_length = FastVecLength((s32) ((VecQuad*)vec20));
                    if (offset_length < g_hero.rail_pull_speed) {
                        g_hero.rail_pull_speed = offset_length;
                    }
                    max_offset = g_hero.rail_pull_speed;
                    if (max_offset < offset_length) {
                        vec_scale_to_length((s32) ((VecQuad*)vec20), (s32) ((VecQuad*)vec20), max_offset);
                    }
                    FastVecAdd((s32)position_on_rail, (s32)position_on_rail, (s32) ((VecQuad*)vec20));
                    rail_position_z = g_hero.motion.pos[2];
                    rail_point_z = g_hero.rail_point[2];
                    if (rail_position_z < rail_point_z) {
                        if (g_hero.ground_distance < 1.0f) {
                            if (rail_position_z < rail_point_z) {
                                g_hero.motion.pos[2] = rail_point_z;
                            }
                        }
                    }
                }
                if (g_hero.state.current == HERO_STATE_GRIND_ATTACK) {
                    if (g_hero.state_timer < 0x11) {
                        hit_angle = FastAddRotations(g_hero.rail_dir_yaw, math_random_signed_float_range(DEG(20), DEG(35)));
                        vec50[0] = FastCos(hit_angle);
                        vec50[1] = FastSin(hit_angle);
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
    case HERO_STATE_CLANK_LEDGE_HANG_ENTRY:
    case HERO_STATE_CLANK_LEDGE_HANG:
        FastVecSub((s32)g_hero.motion.move_dir, (s32)g_hero.ledge_hang_pos, (s32)g_hero.ledge_pull_pos);
        g_hero.motion.move_yaw = fast_arc_tan(g_hero.motion.move_dir[0], g_hero.motion.move_dir[1]);
        hero_steer_heading(0, PAL_ACCEL(0.02f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(270)));
        FastVecSub((s32)g_hero.motion.velocity, (s32)g_hero.ledge_pull_pos, (s32)g_hero.motion.pos);
        vec_clamp_length((s32)g_hero.motion.velocity, 0.034f);
        ApproachValue((s32)&g_hero.ledge_smoothed_z, g_hero.motion.pos[2], 0.060000002f);
        break;
    case HERO_STATE_LEDGE_SHIMMY_POSITIVE_YAW:
    case HERO_STATE_LEDGE_SHIMMY_NEGATIVE_YAW:
        FastVecSub((s32)g_hero.motion.move_dir, (s32)g_hero.ledge_hang_pos, (s32)g_hero.ledge_pull_pos);
        g_hero.motion.move_yaw = fast_arc_tan(g_hero.motion.move_dir[0], g_hero.motion.move_dir[1]);
        hero_steer_heading(0, PAL_ACCEL(0.02f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(270)));
        FastVecSub((s32) ((VecQuad*)vec60), (s32)g_hero.ledge_hang_pos, (s32)g_hero.ledge_pull_pos);
        vec_clear_128((s32)g_hero.motion.velocity);
        if (g_hero.state.current == HERO_STATE_LEDGE_SHIMMY_POSITIVE_YAW) {
            FastVecCross((s32) vec40, (s32)g_hero.gravity_dir, (s32) ((VecQuad*)vec60));
        } else {
            FastVecCross((s32) vec40, (s32) ((VecQuad*)vec60), (s32)g_hero.gravity_dir);
        }
        vec_scale_to_length((s32) vec40, (s32) vec40, 0.2f);
        FastVecAdd((s32) vec50, (s32)g_hero.motion.pos, (s32) vec40);
        if ((hero_find_ledge_grab_pal((s32)g_hero.motion.pos, (s32)g_hero.motion.rot, 0) != 0) && (hero_find_ledge_grab_pal((s32) vec50, (s32)g_hero.motion.rot, (s32)((VecQuad*)vec0)) != 0)) {
            FastVecSub((s32)g_hero.motion.velocity, (s32)((VecQuad*)vec0), (s32)g_hero.motion.pos);
            scale_offset = FloatToInt(g_hero.anim_frame) * 4;
            scale_table = g_hero_state_buffer;
            vec_scale_to_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, *(f32*)(scale_offset + scale_table) * 0.5f);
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
            lean_angle = 0.0f;
            if (g_hero.ground_distance > 4.0f) {
                lean_angle = 0.43633235f;
            }
            qcopy(vec0, g_hero.motion.rot);
            math_approach_with_velocity((s32) &vec0[1], lean_angle, (s32) &g_hero.motion.rot_spring_vel[1], PAL_ACCEL(0.02f), PAL_ACCEL(0.3f), PAL_SPEED(DEG_PER_SEC(150)), 0);
            math_approach_with_velocity((s32)((VecQuad*)vec0), 0.0f, (s32) g_hero.motion.rot_spring_vel, PAL_ACCEL(0.02f), PAL_ACCEL(0.3f), PAL_SPEED(DEG_PER_SEC(150)), 0);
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
        if (cam_get_view_space_height((s32) ptr_60) < -PAL_SPEED(PER_SEC(50))) {
            cam_set_view_space_height((s32) ptr_60, (s32) ptr_60, -PAL_SPEED(PER_SEC(50)));
        }
        break;
    case HERO_STATE_FATAL_FALL:
        g_hero.item_use_locked = 1;
        ptr_2 = g_hero.motion.velocity;
        ApproachValue((s32) &g_hero.fatal_fall_roll_rate, g_hero.pivot_rot_x_target, PAL_ACCEL(DEG_PER_SEC_SQ(500)));
        ApproachValue((s32) &g_hero.fixed_pivot_rot_y, g_hero.fatal_fall_tumble_target_y, PAL_ACCEL(DEG_PER_SEC_SQ(500)));
        hero_start_pose_offset(g_hero.fatal_fall_roll_rate, g_hero.fixed_pivot_rot_y, 0.0f);
        clamp_vec_length_xy((s32) ptr_2, (s32) ptr_2, vec_length_xy((s32) ptr_2) * 0.88f);
        hero_apply_mode_transform((s32) ptr_2, (s32) ptr_2, g_hero.fall_state_gravity);
        if (cam_get_view_space_height((s32) ptr_2) < -PAL_SPEED(PER_SEC(50))) {
            cam_set_view_space_height((s32) ptr_2, (s32) ptr_2, -PAL_SPEED(PER_SEC(50)));
        }
        break;
    case HERO_STATE_LEVITATOR:
        snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        pulse_step = (f32) math_lerp_int(0x2D0, 0xB4, g_hero.levitator_power * 0.02f) * PAL_SPEED(DEG_PER_SEC(1));
        gauge_popup_show(2, math_update_angle_and_blend((s32) (&g_hero.levitator_gauge_angle), 0x60FFFFFF, 0x40FFC0A0, pulse_step), 0, 1.0f - (g_hero.levitator_power * 0.02f));
        boost_held = g_pad_state.held & PAD_CROSS;
        if (g_hero.levitator_power == 0.0f) {
            boost_held = 0;
        }
        if (boost_held != 0) {
            ApproachValue((s32) &g_hero.levitator_power, 0.0f, PAL_SPEED(0.1f));
            ptr_13 = g_hero.motion.velocity;
            cam_offset_point_in_view_space((s32) ptr_13, (s32) ptr_13, PAL_SPEED(0.03f));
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
        if ((g_hero.levitator_power > 25.0f) && (g_hero.levitator_low_frames < 0x4b) && (hover_vertical_speed < 0.0f) && (hover_clearance = g_hero.ground_distance, (hover_clearance < 1.2f))) {
            hover_damping = (hover_clearance - 0.25f) * 1.0526315f;
            g_hero.levitator_low_frames = (s16) ((u16) g_hero.levitator_low_frames + 1);
            if (hover_damping < 0.0f) {
                hover_damping = 0.0f;
            }
            cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, hover_vertical_speed * hover_damping);
            if (g_hero.ground_distance < 0.25f) {
                math_spring_float_to_goal((s32)&g_hero.motion.pos[2], (s32)&g_hero.levitator_power_vel, g_hero.ground_z + 0.25f, PAL_ACCEL(0.027f), PAL_ACCEL(0.3f), PAL_SPEED(PER_SEC(5)));
            }
        } else if (hover_vertical_speed > 0.0f) {
            g_hero.levitator_low_frames = 0;
        }
        (g_camera_l03.water_offset) = cam_get_view_space_height((s32)g_hero.motion.velocity);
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
            voice_slot_a = g_hero.sound_slots[4];
            if (voice_slot_a != -1) {
                voice_a = VOICE_ROW(voice_slot_a);
                if ((((s32)voice_a->voice.moby) == g_hero.moby) && (voice_a->voice.state != VOICE_FREE)) {
                    snd_stop_voice(voice_slot_a);
                }
            }
            g_hero.sound_slots[4] = -1;
            snd_update_slot_object(3, (s32) g_hero.moby, 2);
        } else {
            voice_slot_b = g_hero.sound_slots[3];
            if (voice_slot_b != -1) {
                voice_b = VOICE_ROW(voice_slot_b);
                if ((((s32)voice_b->voice.moby) == g_hero.moby) && (voice_b->voice.state != VOICE_FREE)) {
                    snd_stop_voice(voice_slot_b);
                }
            }
            g_hero.sound_slots[3] = -1;
            snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        }
        glide_speed = PAL_SPEED(0.05f);
        if (g_hero.items[3].item_id == ITEM_THRUSTER_PACK) {
            glide_speed = PAL_SPEED(PER_SEC(5));
        }
        glide_sink_ratio = 0.72f;
        sink_ratio_override = g_hero.glide_boost;
        if (g_hero.hover_active != 0) {
            glide_speed = 0.15400001f;
            glide_sink_ratio = 0.98640007f;
        }
        if (sink_ratio_override != 0.0f) {
            glide_sink_ratio = sink_ratio_override;
        }
        ptr_27 = g_hero.motion.velocity;
        glide_vertical_speed = cam_get_view_space_height((s32) ptr_27);
        hero_resolve_stick_direction(glide_speed, 0);
        hero_steer_heading(0, PAL_ACCEL(0.025f), PAL_ACCEL(0.3f), PAL_SPEED(PER_SEC(DEG(720))));
        hero_approach_speed(0.006f, PAL_ACCEL(PER_SEC_SQ(7)));
        hero_compute_push_direction(99999.0f);
        hero_apply_mode_pose_offsets_pal();
        cam_project_vector_onto_view_plane((s32) ptr_27, (s32) ptr_27);
        math_spring_float_to_goal((s32) &glide_vertical_speed, (s32) (&g_hero.glide_sink_vel), -glide_speed * glide_sink_ratio, PAL_SPEED(0.03f), PAL_ACCEL(0.3f), PAL_SPEED(PER_SEC(17)));
        hero_apply_mode_transform((s32) ptr_27, (s32) ptr_27, -glide_vertical_speed);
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
        val_10 = g_hero.takeoff_frame;
        val_25 = g_hero.state_timer;
        if (val_25 == val_10) {
            qcopy(g_hero.fall_look_point, g_hero.motion.pos);
        }
        if ((g_hero.frames_since_landing != 0) || ((val_25 < val_10) && (air_state = g_hero.state.current, (air_state != HERO_STATE_HIGH_JUMP)) && (air_state != HERO_STATE_PACK_LONG_JUMP) && (air_state != HERO_STATE_JUMP_12) && (air_state != HERO_STATE_WALL_JUMP) && (air_state != HERO_STATE_LEDGE_JUMP) && (air_state != HERO_STATE_JUMP_137) && (air_state != HERO_STATE_CLANK_LEDGE_JUMP))) {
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
                frames_state_9 = g_hero.state_timer;
                if (frames_state_9 < (g_hero.takeoff_frame + 3)) {
                    cam_offset_point_by_side_direction((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, (f32) frames_state_9 * PAL_ACCEL(PER_SEC_SQ(16)));
                }
            }
            if (g_hero.state.current == HERO_STATE_PACK_JUMP) {
                frames_state_a = g_hero.state_timer;
                if (frames_state_a < 0x1c) {
                    cam_offset_point_by_side_direction((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, (f32) frames_state_a * PAL_ACCEL(PER_SEC_SQ(53)));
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
            hero_update_hop_velocity_pal();
        }
        fval_55 = g_hero.ground_z;
        tracked_z = g_hero.smoothed_ground_z;
        if (tracked_z < fval_55) {
            raised_z = tracked_z + PAL_ACCEL(PER_SEC(5));
            g_hero.smoothed_ground_z = raised_z;
            if (fval_55 < raised_z) {
                g_hero.smoothed_ground_z = fval_55;
            }
        }
        position_z = g_hero.motion.pos[2];
        if (position_z < g_hero.smoothed_ground_z) {
            g_hero.smoothed_ground_z = position_z;
        }
        if ((g_hero.takeoff_frame < g_hero.state_timer) && (cam_get_view_space_height((s32) g_hero.motion.velocity) < 0.001f) && ((g_hero.velocity_keys_active == 0) || (g_hero.state_timer > g_hero.velocity_keys_end_frame)) && ((g_hero.state.current != HERO_STATE_DOUBLE_JUMP) || (g_hero.state_timer >= 0xf))) {
            override_value = g_hero.fall_gravity;
            g_hero.past_jump_apex = 1;
            if (override_value != 0.0f) {
                g_hero.jump_gravity = override_value;
            }
        }
        if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            hero_apply_mode_pose_offsets_pal();
        }
        if (g_hero.vehicle_mode == HERO_AS_CLANK) {
            UpdateHeroMotionResponseParameters_pal();
        }
        history_state = g_hero.state.current;
        if ((history_state == HERO_STATE_PACK_LONG_JUMP) || (history_state == HERO_STATE_THRUSTER_JUMP)) {
            moby_trail_update((s32) (&g_hero.trail), (g_hero.state_timer < 0xb) ? 0 : 2);
        }
        if (g_hero.state.current == HERO_STATE_BOUNCE_JUMP) {
            moby_trail_update((s32) (&g_hero.trail), (g_hero.state_timer < 0xc) ? 0 : 2);
        }
        if (g_hero.state.current == HERO_STATE_PACK_LONG_JUMP) {
            if (g_hero.state_timer >= 8) {
                if (g_hero.anim_frame < 28.0f) {
                    hero_build_relative_point((s32)((VecQuad*)vec0), 1, 0.8f, 0.0f, 0.3f);
                    slam_hit_count = coll_process_hit(0.9f, (s32)((VecQuad*)vec0), 0, (s32) g_hero.moby, 0);
                    if (slam_hit_count != 0) {
                        FastVecScale((s32) ((VecQuad*)vec10), (s32) g_hero.motion.displacement, 7.0f);
                        for (slam_hit_index = 0; slam_hit_index < slam_hit_count; slam_hit_index++) {
                            if (moby_is_in_special_class_range(((s32 *)g_nearby_mobys_l03)[slam_hit_index]) != 0) {
                                moby_queue_hit(((s32 *)g_nearby_mobys_l03)[slam_hit_index], (s32) g_hero.moby, 0x10000, (s32) g_hero.motion.pos, (s32) ((VecQuad*)vec10), 1.0f);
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
        friction = PAL_ACCEL(PER_SEC_SQ(4));
        if ((g_hero.air_frames == 0) && (g_hero.state_timer >= 0x9)) {
            friction = 0.004f;
        }
        slide_speed = slide_speed - friction;
        if (slide_speed < 0.0f) {
            slide_speed = 0.0f;
        }
        if (g_hero.on_magnet_ground != 0) {
            hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        }
        ptr_59 = g_hero.motion.velocity;
        cam_set_view_space_vector_length((s32) ptr_59, (s32) ptr_59, slide_speed);
        hero_apply_mode_transform((s32) ptr_59, (s32) ptr_59, 0.004f);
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
            if (goal_distance < g_hero_walk_speed_ranges_l03[0][2]) {
                g_hero.target_speed = g_hero_walk_speed_ranges_l03[0][1] * PAL_SPEED(PER_SEC(1));
            } else {
                g_hero.target_speed = g_hero_walk_speed_ranges_l03[1][1] * PAL_SPEED(PER_SEC(1));
            }
            if (g_hero.vehicle_mode == HERO_AS_CLANK) {
                g_hero.target_speed = PAL_SPEED(PER_SEC(0.9f));
            }
        } else {
            g_hero.stick_magnitude = 1.0f;
            g_hero.motion.move_yaw = (f32) g_hero.target_pose[3];
            g_hero.target_speed = 0.0f;
        }
        speed_scale = 1.0f;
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
        hero_approach_speed(speed_scale * PAL_ACCEL(0.005f), PAL_ACCEL(PER_SEC_SQ(20)));
        hero_compute_push_direction(99999.0f);
        if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            DeflectHeroOffSteepSurface_pal(1);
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
                m = ((s32 *)g_nearby_mobys_l03)[k];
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
        DeflectHeroOffSteepSurface_pal(0);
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
        vec_clear_128((s32)g_hero.motion.velocity);
        (*(f32*)((s8 *)((g_hero.motion.velocity)) + 8)) = -PAL_SPEED(PER_SEC(1));
        break;
    case HERO_STATE_CLANK_BURN_DEATH:
        vec_clear_128((s32)g_hero.motion.velocity);
        (*(f32*)((s8 *)((g_hero.motion.velocity)) + 8)) = -PAL_SPEED(PER_SEC_SQ(21));
        break;
    case HERO_STATE_CLANK_IDLE:
    case HERO_STATE_CLANK_DYING:
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        hero_resolve_stick_direction(1.0f, 0);
        g_hero.target_speed = 0.0f;
        hero_approach_speed(0.0f, PAL_ACCEL(0.0035f));
        vec_clear_128((s32)g_hero.motion.velocity);
        DeflectHeroOffSteepSurface_pal(0);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, PAL_ACCEL(PER_SEC_SQ(25)));
            hero_cancel_velocity_into_wall_pal();
            break;
        }
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0216f);
        break;
    case HERO_STATE_CLANK_ATTACK:
        g_hero.target_speed = 0.0f;
        attack_params_4d = &g_hero_state_params_l03[g_hero.attack_record];
        attack_kind_4d = (attack_params_4d->swing);
        switch (attack_kind_4d) {
        case 0:
            if (g_hero.anim_frame < 5.5f) {
                g_hero.target_speed = PAL_SPEED(PER_SEC(3.5f));
            }
            break;
        case 1:
            if (g_hero.anim_frame < 5.5f) {
                g_hero.target_speed = PAL_SPEED(PER_SEC(3.5f));
            }
            break;
        }
        if (g_hero.anim_changing == 0) {
            attack_frame_4d = g_hero.anim_frame;
            if ((f32) (attack_params_4d->hit_start_frame) <= attack_frame_4d) {
                if (attack_frame_4d <= (f32) (attack_params_4d->hit_end_frame)) {
                    joint_index = (((attack_params_4d->swing) ^ 1) == 0) ? 0 : 2;
                    moby_transform_joint_to_world((s32) g_hero.moby, joint_index, (s32) ((VecQuad*)vec10));
                    moby_transform_joint_to_world((s32) g_hero.moby, joint_index | 1, (s32) ((VecQuad*)vec20));
                    FastVecAdd((s32)((VecQuad*)vec0), (s32) ((VecQuad*)vec10), (s32) ((VecQuad*)vec20));
                    FastVecScale((s32)((VecQuad*)vec0), (s32)((VecQuad*)vec0), 0.5f);
                    coll_sweep_from_object((s32) g_hero.moby, (s32)((VecQuad*)vec0), 0x10000, 0.25f, 1.0f, 1.0f, 0, 1, 0);
                }
            }
        }
        ApproachValue((s32)&g_hero.anim_speed, 1.0f, 0.2f);
        if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
            g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
            hero_steer_heading(0, PAL_ACCEL(0.05f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(970)));
        } else {
            hero_select_aim_target_l00(5.0f, DEG(45), DEG(45));
        }
        hero_approach_speed(PAL_ACCEL(PER_SEC_SQ(37)), PAL_ACCEL(PER_SEC_SQ(28)));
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
            g_hero.motion.velocity[2] = (f32) (g_hero.motion.displacement[2] - PAL_ACCEL(PER_SEC_SQ(25)));
            hero_cancel_velocity_into_wall_pal();
        } else {
            g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - 0.0216f);
        }
        hero_try_surface_push_response(0.7f, 0.0f, 0.3f);
        break;
    case HERO_STATE_CLANK_GLIDE:
        hero_resolve_stick_direction(PAL_SPEED(PER_SEC(2)), 0);
        hero_steer_heading(0, PAL_ACCEL(0.04f), PAL_ACCEL(0.2f), 0.17453296f);
        hero_approach_speed(0.006f, PAL_ACCEL(PER_SEC_SQ(7)));
        hero_compute_push_direction(99999.0f);
        cam_project_vector_onto_view_plane((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity);
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, PAL_SPEED(0.024000002f));
        break;
    case HERO_STATE_CLANK_SLIP:
        g_hero.motion.move_yaw = (f32) g_hero.downhill_yaw;
        g_hero.target_speed = PAL_SPEED(PER_SEC(5.5f));
        hero_approach_velocity_pal(PAL_ACCEL(PER_SEC_SQ(25)));
        launch_accel = PAL_ACCEL(0.005f);
        ptr_3 = g_hero.motion.resolved_velocity_z;
        hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32) ptr_3, launch_accel);
        break;
    case HERO_STATE_CLANK_FALL:
        hero_resolve_stick_direction(0.060000002f, 0);
        if (g_hero.move_lock_timer == 0) {
            hero_update_hop_velocity_pal();
        }
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, PAL_ACCEL(0.0033333334f));
        if (g_hero.motion.velocity[2] < -PAL_SPEED(PER_SEC(10))) {
            g_hero.motion.velocity[2] = -PAL_SPEED(PER_SEC(10));
        }
        break;
    case 0x44:
        if (g_hero.motion.velocity[2] > 0.0f) {
            hero_start_pose_offset(0.0f, PAL_SPEED(PER_SEC(DEG(720))), 0.0f);
        }
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, PAL_ACCEL(PER_SEC_SQ(20)));
        break;
    case HERO_STATE_CLANK_RUN:
    case 0x4C:
        hero_resolve_stick_direction(0.060000002f, 0);
        fval_135 = 0.19896756f;
        turn_accel = 0.04752f;
        if (g_hero.run_quick_turn != 0) {
            fval_135 = PAL_SPEED(PER_SEC(DEG(670)));
            turn_accel = PAL_ACCEL(0.037f);
        }
        hero_steer_heading(0, turn_accel, PAL_ACCEL(0.15f), fval_135);
        hero_approach_speed(PAL_ACCEL(0.005f), PAL_ACCEL(PER_SEC_SQ(20)));
        if (g_hero.motion.flat_speed < PAL_SPEED(PER_SEC_SQ(42))) {
            g_hero.run_turning = 1;
            if ((math_fabs(g_hero.motion.yaw_error) > DEG(100)) && (g_hero.stick_magnitude > 0.8f)) {
                g_hero.run_quick_turn = 1;
            }
        }
        prior_stick_angle = ReadPadFloatHistory(0);
        if ((FastDiffRots(prior_stick_angle, ReadPadFloatHistory(2)) > DEG(150)) && (math_fabs(g_hero.motion.yaw_error) > DEG(70)) && (g_hero.stick_magnitude > 0.8f)) {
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
                air_skid_cap = PAL_SPEED(0.05f) - (math_fabs(g_hero.motion.yaw_error) * 0.025464792f);
                if (air_skid_cap < 0.0f) {
                    air_skid_cap = 0.0f;
                }
                if (air_skid_cap < g_hero.target_speed) {
                    g_hero.target_speed = air_skid_cap;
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
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, PAL_ACCEL(PER_SEC_SQ(25)));
            hero_cancel_velocity_into_wall_pal();
        } else {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0216f);
        }
        break;
    case HERO_STATE_CLANK_HURT:
        damped_speed = vec_length_xy((s32)g_hero.motion.velocity);
        if (g_hero.air_frames != 0) {
            damped_speed = damped_speed * 0.98800004f;
        } else {
            damped_speed = damped_speed * 0.90400004f;
        }
        clamp_vec_length_xy((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, damped_speed);
        hero_base = &g_hero;
        (*(s32 *)&hero_base->motion.velocity[2]) = 0;
        if ((hero_base->air_frames) != 0) {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.resolved_velocity, 0.0088f);
        } else {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.004f);
        }
        break;
    case HERO_STATE_CLANK_LEDGE_SHIMMY_YAW_PLUS_90:
    case HERO_STATE_CLANK_LEDGE_SHIMMY_YAW_MINUS_90:
        g_hero.anim_speed = 1.3f;
        FastVecSub((s32)g_hero.motion.move_dir, (s32)g_hero.ledge_hang_pos, (s32)g_hero.ledge_pull_pos);
        g_hero.motion.move_yaw = fast_arc_tan(g_hero.motion.move_dir[0], g_hero.motion.move_dir[1]);
        hero_steer_heading(0, PAL_ACCEL(0.02f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(270)));
        FastVecSub((s32) ((VecQuad*)vec60), (s32)g_hero.ledge_hang_pos, (s32)g_hero.ledge_pull_pos);
        vec_clear_128((s32) g_hero.motion.velocity);
        if (g_hero.state.current == HERO_STATE_CLANK_LEDGE_SHIMMY_YAW_PLUS_90) {
            FastVecCross((s32) vec40, (s32) g_hero.gravity_dir, (s32) ((VecQuad*)vec60));
        } else {
            FastVecCross((s32) vec40, (s32) ((VecQuad*)vec60), (s32) g_hero.gravity_dir);
        }
        vec_scale_to_length((s32) vec40, (s32) vec40, 0.2f);
        FastVecAdd((s32) vec50, (s32)g_hero.motion.pos, (s32) vec40);
        if ((hero_find_ledge_grab_pal((s32)g_hero.motion.pos, (s32)g_hero.motion.rot, 0) != 0) && (hero_find_ledge_grab_pal((s32) vec50, (s32)g_hero.motion.rot, (s32)((VecQuad*)vec0)) != 0)) {
            FastVecSub((s32)g_hero.motion.velocity, (s32)((VecQuad*)vec0), (s32)g_hero.motion.pos);
            vec_scale_to_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, g_hero_scale_table[FloatToInt(g_hero.anim_frame)] * 0.5f);
            break;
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
    if (entry_anim_id != ptr_21->next_seq) {
        g_hero.anim_seq_frames = 0;
    }
}
