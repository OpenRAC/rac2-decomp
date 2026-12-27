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
#include "moby_classes.h"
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
extern f32 g_hero_speed_scale_table_l20[];
extern char g_drive_velocity_view[];
extern UsageStat g_progress_statistics[];
extern u8 g_hero_state_machine_word[];
extern u32 g_frame_counter MACRO_ADDR;
extern s32 g_current_map_index MACRO_ADDR;
extern u8 g_status_flag_b[0x40] MACRO_ADDR;
extern u8 g_hero_override_flag MACRO_ADDR;
extern f32 g_hero_walk_speed_ranges_l20[][4] MACRO_ADDR;
extern s32 g_spherical_world_l20 MACRO_ADDR;
extern u8 g_hero_state_machine_bytes[];
extern s32 g_level_frame_count_l20 MACRO_ADDR;
extern s32 g_ripple_surfaces_l20 MACRO_ADDR;
extern s32 g_ripple_surface_count_l20 MACRO_ADDR;
extern CameraSystem g_camera_l20;
extern u8 g_nearby_mobys_l20[];
extern HeroEase g_hero_joint_eases_l20[];
extern u8 g_hero_speed_blend_value[];
extern u8 g_hero_signed_scalar_l20[];
extern HeroAttack g_hero_state_params_l20[];
extern u8 g_hero_blend_table_l20[];
extern WeaponRow g_weapon_table_l20[];
extern s32 coll_process_hit(f32, s32, s32, s32, s32);
extern void refresh_moby_spatial_bounds(s32);
extern void make_hit_descriptor(s32, s32, s32, f32, s32);
extern int coll_sweep_from_object(s32, s32, s32, f32, f32, f32, s32, s32, s32);
extern void moby_queue_hit(s32, s32, s32, s32, s32, f32);
extern void part_spawn_white_flash_pal(s32, s32, s32, f32);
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
extern s32 hero_find_ledge_grab_pal(s32, s32, s32);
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
extern void ApproachHeroVelocity_pal(f32);
extern void ApplyHeroGravityAndJumpMotion_pal(void);
extern void hero_update_airborne_steering_pal(void);
extern void hero_select_aim_target_l00(f32, f32, f32);
extern void hero_apply_mode_pose_offsets_pal(void);
extern void UpdateHeroMotionResponseParameters_pal(void);
extern void UpdateHeroLeanAndSwayParameters(void);
extern void hero_apply_reference_tilt_rotation(s32, s32, s32, f32, f32, f32);
extern void hero_shrink_vector_by_amount(f32);
extern void hero_steer_reference_point_pal(void);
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
extern s32 hero_get_weapon_or_form_id(s32);
extern void DeflectHeroOffSteepSurface_pal(s32);
extern s32 g_level_chunks;
extern char g_impact_effect_data[] MACRO_ADDR;
extern void moby_raise_state_to_8_l00();
extern void moby_raise_state_to_eight_copy();

/* Per-frame update of the hero (Ratchet): reads the controller and runs the hero's state machine
   (walking, jumping, swimming, weapons and so on) for this level (PAL release). */
void hero_update_state_machine_l13_pal(void) {
    f32 accel_scale;
    s32 bubble_divisor;
    s32 *cnt32;
    f32 v0[4] __attribute__((aligned(16)));
    f32 v10[4] __attribute__((aligned(16)));
    f32 v20[4] __attribute__((aligned(16)));
    f32 v30[4] __attribute__((aligned(16)));
    f32 v40[4] __attribute__((aligned(16)));
    f32 v50[4] __attribute__((aligned(16)));
    f32 v60[4] __attribute__((aligned(16)));
    f32 local_frame[16] __attribute__((aligned(16)));
    f32 push_vec[4] __attribute__((aligned(16)));
    f32 anchor_offset[4] __attribute__((aligned(16)));
    f32 side_offset[4] __attribute__((aligned(16)));
    f32 stick_turn;
    f32 cam_damping;
    f32 k30;
    s32 next_anim;
    s32 next_anim_blend;
    f32 speed_accel;
    void *pending_impulse;
    Moby *target_s23;
    void* i_val2;
    f32 rate_s4e;
    void* i_val3;
    s32 i_val4;
    void* i_val5;
    s32 i_val6;
    s32 i_val7;
    void* i_val8;
    s32 i_val9;
    void* i_val10;
    s32 lim;
    s32 trail_switch_frame;
    s32 gravity_start_frame;
    s32 trail_mode;
    f32 k02;
    s32 turn_hold_frames;

    f32 speed_s33;
    f32 speed_s67;
    f32 solve_root;
    f32 i_stack4;
    f32 clamped_speed;
    f32 swing_speed;
    f32 vertical_speed_s14;
    s32 probe_segment;
    f32 probe_segment_pos;
    s32 ahead_segment;
    f32 ahead_segment_pos;
    f32 tether_distance;
    f32 vertical_speed_s8;
    s32 prev_substate;
    s32 prev_anim;
    s32 rail_steer_enabled;
    f32 anim_rate;
    f32 side_angle;
    f32 side_offset_y;
    f32 planar_speed;
    f32 swing_dir_y;
    f32 target_distance;
    f32 swing_offset_y;
    f32 f_temp8;
    f32 swing_offset_y_2;
    f32 f_temp10;
    f32 swing_offset_y_3;
    f32 arm_lean_s7b;
    f32 slide_tilt_y;
    f32 falling_speed;
    f32 spray_vel_y;
    f32 slope_angle;
    f32 rail_speed;
    f32 rail_gap;
    f32 yaw_to_jump;
    f32 hit_angle;
    f32 raised_tracked_z;
    f32 arm_roll;
    f32 distance_to_goal;
    f32 velocity_y_s35;
    f32 anchor_distance;
    f32 hand_offset_y;
    f32 frames_to_anchor;
    f32 f_temp28;
    f32 push_y;
    f32 speed_now;
    f32 f_temp31;
    f32 look_yaw;
    f32 tether_limit;
    f32 vertical_velocity_s82;
    f32 hero_z_s8;
    f32 ground_speed_s42;
    f32 f_temp37;
    f32 f_temp38;
    f32 rail_direction;
    f32 hop_z;
    f32 sink_scale_override;
    f32 anim_frame_s12;
    f32 f_temp43;
    f32 hero_z;
    f32 landing_param;
    f32 anim_frame_s4d;
    f32 anim_frame_s32;
    f32 arm_lean;
    f32 anim_frame_s35;
    f32 target_distance_2d;
    f32 ground_height_s14;
    f32 anim_frame_s13;
    f32 turn_amount_s13;
    f32 f_temp54;
    f32 prev_pitch;
    f32 slide_tilt_x;
    f32 prev_yaw;
    f32 lean_amount;
    f32 spray_angle;
    f32 lookahead_distance;
    f32 prev_hop_fraction;
    f32 saved_speed;
    f32 f_temp63;
    f32 old_stick_angle_s40;
    f32 f_temp65;
    f32 swing_speed_s35;
    f32 drag_amount;
    f32 prev_rope_length;
    f32 rope_length_change;
    f32 swing_period_frames;
    f32 backward_yaw;
    f32 reach_error;
    f32 old_stick_angle;
    f32 swing_heading;
    f32 target_roll;
    f32 spray_speed;
    f32 pitch_delta;
    f32 swing_angle;
    f32 slide_angle;
    f32 prev_vertical_speed;
    f32 lean_angle;
    f32 abs_heading_error_s2;
    f32 abs_heading_error_2;
    f32 rail_z_snap;
    f32 rail_height;
    f32 ground_height_s82;
    f32 tracked_z;
    f32 z_snap;
    f32 f_val2;
    f32 vertical_scale_s82;
    f32 capped_speed;
    f32 forward_decel;
    f32 f_val6;
    f32 f_val7;
    f32 f_val8;
    f32 min_speed_scale;
    f32 turn_needed_other_way;
    f32 attack_reach;
    f32 turn_needed_s13;
    f32 heading_error_limit;
    f32 f_val14;
    f32 rail_arm_angle;
    f32 steer_offset;
    f32 ramp_scale;
    f32 f_val18;
    f32 f_val19;
    f32 target_gap;
    f32 f_val21;
    f32 lunge_scale;
    f32 wall_rate;
    f32 slope_speed_target;
    f32 glide_pitch;
    f32 approach_rate;
    f32 f_val27;
    f32 turn_accel_s40;
    f32 f_val29;
    f32 target_pitch_rate;
    f32 left_turn_scale;
    f32 right_turn_scale;
    f32 swing_speed_s32;
    f32 target_lean;
    f32 f_val35;
    f32 f_val36;
    f32 f_val37;
    f32 frames_to_stop;
    f32 skid_speed_scale;
    f32 turn_speed_scale;
    f32 f_val41;
    f32 f_val42;
    f32 decel;
    f32 rail_step;
    f32 rail_bank;
    f32 rail_arm_base;
    f32 forward_speed_s16;
    f32 yaw_to_target;
    f32 grapple_yaw;
    f32 push_strength;
    f32 max_fall_speed;
    f32 turn_needed;
    f32 accel_factor;
    f32 decel_s2;
    f32 clamped_heading_error;
    f32 rise_speed;
    f32 backward_push;
    f32 reach_window;
    f32 turn_input;
    f32 slide_tilt;
    f32 yaw_change;
    f32 rail_arm_scale;
    f32 max_lunge_scale;
    f32 stick_turn_scale;
    f32 sink_scale;
    f32 stick_speed_scale;
    f32 skid_speed_cap;
    f32 lean_from_turn;
    f32 skid_speed_cap_s40;
    f32 f_val70;
    s16 jump_start_frame;
    s32 i_temp2;
    s16 pending_swing;
    s32 full_turn_frames;
    s32 right_turn_frames;
    s32 attack_kind_s4d;
    s32 turn_anim;
    Moby *spawned_moby_pos;
    s32 effect_level_s32;
    s32 effect_level_s73;
    s32 effect_level_s35;
    Moby *target_s14;
    Moby *target_s14_air;
    Moby *attack_target;
    Moby *rail_look_target;
    s32 jump_state_frames;
    s32 voice_s34;
    s32 voice_s27;
    s32 voice_s8;
    s32 voice_s8_alt;
    s32 lookahead_result;
    s32 hit_joint;
    s32 item_has_rail_boost;
    Moby *spawned_moby;
    s32 hit_count;
    s32 rail_end_frames;
    s32 i_temp27;
    s32 next_rail_point;
    s32 hop_frames;
    s32 swing_hit_count;
    s32 water_frames;
    s32 frame_now;
    s32 state_frames_s67;
    s32 substate_s24;
    s32 state_frames_s14;
    s32 attack_kind;
    s32 attack_kind_2;
    s32 state_frames_s1f;
    s32 state_frames_air_s1f;
    s32 state_frames_hit_s1f;
    s32 map_index;
    s32 state_frames_s09;
    s32 state_frames_s10;
    Moby *spawned_moby_flags;
    s32 i_temp45;
    Moby *spawned_moby_alpha;
    s32 state_frames_s33;
    s32 substate_s32;
    s32 i_val11;
    s32 i_val12;
    s32 force_slide_fx;
    s32 button_held;
    s32 velocity_s3;
    s32 bubble_delay_min;
    s32 i_val17;
    s32 skip_aim;
    s32 should_aim;
    s32 bubble_delay_max;
    s32 force_rail_drop;
    s32 hit_index;
    s32 swing_hit_index;
    s32 bubble_index;
    s32 force_lunge_air;
    s32 turn_other_way;
    s32 below_anchor;
    s32 i_val28;
    s32 bubble_delay;
    s32 swinging_forward;
    s32 i_val31;
    s32 map_index_now;
    s32 i_val33;
    s32 table_offset;
    s32 i_val35;
    s32 force_lunge;
    s32 should_aim_s13;
    s32 speed_table;
    s32* i_val39;
    s32* i_val40;
    u16 i_temp49;
    u16 full_turn_stat;
    u16 i_temp51;
    u32 i_temp52;
    u32 state_s0;
    u32 state_s32;
    u32 state_s27;
    u32 state_s27_launch;
    u32 state_rail;
    u32 state_rail_blend;
    u32 state_rail_steer;
    u32 state_jump;
    u32 state_air;
    u32 state_walk;
    u32 i_val41;
    u8 anim_rail;
    u8 anim_s4;
    u8 anim_s2e;
    u8 i_val42;
    void* i_temp66;
    void* i_temp67;
    void* i_temp68;
    VoicePoolRow *voice_entry_s27;
    void* i_temp70;
    VoicePoolRow *voice_entry_s8;
    VoicePoolRow *voice_entry_s8_alt;
    Moby *moby_walk;
    VoicePoolRow *voice_entry_s34;
    Moby *hero_moby_s7c;
    Moby *vehicle_moby;
    void* i_temp77;
    Moby *hero_moby;
    f32 pitch_to_target;
    f32 gauge_angle;
    f32 min_swing_speed;
    Hero *hero_bubble;
    void* i_temp78;
    void* i_temp79;
    void* i_temp80;
    MobyTrail *trail_history;
    void* i_temp82;
    void* i_temp83;
    void* i_temp84;
    void* i_temp85;
    void* i_temp86;
    void* i_temp87;
    void* i_temp88;
    HeroMotion *position_s13;
    HeroMotion *position_s1f;
    HeroMotion *position_rail;
    void* i_temp92;
    Hero *hero_s67;
    HeroMotion *position_swing;
    HeroAttack *attack_entry;
    Moby *weapon_moby;
    HeroMotion *position_rail_snap;
    Moby *water_moby;
    void* i_temp99;
    HeroMotion *position_s2b;
    Moby *moby_swing_back;
    Moby *target_s24;
    void* i_temp103;
    Moby *grapple_moby_2;
    Moby *moby_swing_fwd;
    Moby *moby_s2f;
    Moby *grapple_moby;
    Hero *hero_rail;
    HeroAttack *attack_entry_s4d;
    Hero *hero_s42;
    void* i_temp111;
    void* i_val43;
    void* i_val44;
    void* i_val45;
    void* i_val46;
    void* i_val47;
    Moby *target_s8a;

    prev_substate = g_hero.state.step;
    hero_moby = g_hero.moby;
    prev_anim = (s32) hero_moby->next_seq;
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
        if (g_hero.on_ice_ground != 0) {
            hero_build_move_impulse(0.7f, 0.0f);
        } else {
            hero_build_move_impulse(0.5f, PAL_SPEED(PER_SEC(2)));
        }
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        hero_resolve_stick_direction(1.0f, 0);
        state_s0 = g_hero.state.current;
        if ((state_s0 == HERO_STATE_LOOK) || (state_s0 == HERO_STATE_LOOK_WITH_WEAPON)) {
            if (g_hero.hide_hero != 0) {
                (*(VecQuad*)v0) = 0;
                v0[0] = 1.0f;
                matrix_mul_vec3((s32) g_hero.motion.move_dir, (s32)((VecQuad*)v0), (s32)g_camera_l20.matrix[0]);
                g_hero.motion.move_yaw = g_camera_l20.rot[2];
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
            if ((g_hero.stick_magnitude > 0.2f) || (anim_s4 = g_hero.moby->next_seq, (anim_s4 == 0xE)) || (anim_s4 == 0xF)) {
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
            state_walk = g_hero.state.current;
            g_hero.target_speed = 0.0f;
            if (state_walk == HERO_STATE_STOP) {
                ramp_scale = g_hero.motion.move_slope + 1.0f;
                if (ramp_scale > 1.0f) {
                    ramp_scale = 1.0f;
                }
                moby_walk = g_hero.moby;
                decel = ramp_scale * 0.0108f;
                g_hero.stop_decel = decel;
                if (moby_walk->seq == moby_walk->next_seq) {
                    frames_to_stop = g_hero.motion.flat_speed / decel;
                    if ((frames_to_stop > 4.0f) && ((f32) moby_walk->next_frame < 5.5f)) {
                        AdjustHeroAnimationSpeedForTargetFrame(13.0f, frames_to_stop, 0.5f, -1.0f);
                        if (g_hero.anim_speed > 1.1f) {
                            g_hero.anim_speed = 1.1f;
                        }
                    } else if ((f32) g_hero.moby->next_frame > 6.5f) {
                        g_hero.anim_speed = 1.0f;
                    }
                }
            } else if (state_walk == HERO_STATE_CROUCH) {
                decel = 0.0108f;
                if (g_hero.on_ice_ground != 0) {
                    decel = PAL_ACCEL(0.00047222225f);
                }
            } else {
                decel = PAL_ACCEL(PER_SEC_SQ(17.7f));
            }
            hero_approach_speed(0.0f, decel);
            vec_clear_128((s32)g_hero.motion.velocity);
            hero_shrink_vector_by_amount(decel);
            if ((g_hero.on_magnet_ground != 0) && (g_status_flag_b[3] != 0)) {
                velocity_s3 = g_hero.motion.velocity;
                if (g_hero.ground_distance > 0.2f) {
                    hero_apply_mode_transform(velocity_s3, velocity_s3 + 0x30, 0.0088f);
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
    case HERO_STATE_FREEZE_IN_WATER:
        if (((s32)g_hero.freeze_moby) == 0) {
            spawned_moby = CreateMoby(MOBY_CLASS_ICE_CUBE);
            g_hero.freeze_moby = spawned_moby;
            if (((s32)g_hero.freeze_moby) != 0) {
            qcopy(spawned_moby->position, g_hero.motion.pos);
            qcopy(spawned_moby->rot, g_hero.motion.rot);
            spawned_moby->draw_dist = 0x40;
            g_hero.freeze_moby->in_view = 1;
            g_hero.freeze_moby->update_dist = 0;
            g_hero.freeze_moby->alpha = 0;
            spawned_moby_flags = ((s32)g_hero.freeze_moby);
            (spawned_moby_flags->flags) = (u16) ((spawned_moby_flags->flags) | 0x800);
            refresh_moby_spatial_bounds(((s32)g_hero.freeze_moby));
            PlayMobySound(0, 0, ((s32)g_hero.freeze_moby));
            }
        }
        if (((s32)g_hero.freeze_moby) != 0) {
        g_hero.freeze_moby->alpha += FloatToInt(PAL_SPEED(5.0f));
        spawned_moby_alpha = ((s32)g_hero.freeze_moby);
        if ((u8) (spawned_moby_alpha->alpha) >= 0x81) {
            (spawned_moby_alpha->alpha) = 0x80;
        }
        spawned_moby_pos = ((s32)g_hero.freeze_moby);
        hero_moby_s7c = g_hero.moby;
        qcopy(spawned_moby_pos->position, hero_moby_s7c->position);
        qcopy(spawned_moby_pos->rot, hero_moby_s7c->rot);
        refresh_moby_spatial_bounds((s32)spawned_moby_pos);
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
            voice_s34 = g_hero.sound_slots[5];
            if (voice_s34 != -1) {
                voice_entry_s34 = VOICE_ROW(voice_s34);
                if (((s32)voice_entry_s34->voice.moby) == g_hero.moby) {
                    if (voice_entry_s34->voice.state != VOICE_FREE) {
                        snd_stop_voice(voice_s34);
                    }
                }
            }
            g_hero.sound_slots[5] = -1;
        }
        if (g_hero.splash_effect_timer != 0) {
            FastDecTimer((s32) &g_hero.splash_effect_timer);
            effect_level_s32 = (s32) ((u16) g_hero.splash_effect_timer << 0x10) >> 0x12;
            EmitHeroRandomizedMotionEffects_pal((effect_level_s32 >= 9) ? 8 : effect_level_s32, 0, 0);
        }
        if ((g_hero.state.current == HERO_STATE_SWIM) && (g_hero.anim_changing == 0)) {
            anim_frame_s32 = g_hero.anim_frame;
            if (anim_frame_s32 > 0.0f) {
                if (anim_frame_s32 < 10.0f) {
                    EmitHeroRandomizedMotionEffects_pal(4, 1, 0);
                }
            }
        }
        if (g_hero.state.current == HERO_STATE_SWIM_IDLE) {
            if (g_hero.state.prev == HERO_STATE_HYDRO_PACK_DASH) {
                state_frames_s33 = g_hero.state_timer;
                if (state_frames_s33 < 0xc) {
                    EmitHeroRandomizedMotionEffects_pal(((s32) (0x11 - state_frames_s33) / 3) + 1, 1, 0);
                }
            }
        }
        substate_s32 = g_hero.state.step;
        if (substate_s32 == 1) {
            if (g_hero.state_timer == substate_s32) {
                part_emit_hero_dust_and_debris_pal(3, 0x10, 0);
                if (g_ripple_surfaces_l20 != 0) {
                    RippleDisturb(g_ripple_surfaces_l20, g_ripple_surface_count_l20, 0, g_hero.motion.pos[0], g_hero.motion.pos[1], 0.4f, -0.3f);
                }
                g_hero.splash_effect_timer = 0x3a;
            }
            water_frames = g_hero.swim_enter_frames + 1;
            g_hero.swim_enter_frames = water_frames;
            if (water_frames >= 0x22) {
                g_hero.state.step = 0;
            }
        }
        stick_turn = 0.013962637f;
        stick_turn += (g_pad_state.analog[11] > g_pad_state.analog[10] ? g_pad_state.analog[11] : g_pad_state.analog[10]) * 0.010471976f;
        target_pitch_rate = 0.0f;
        
        if ((((((PadDwords *)&g_pad_state)->held_pressed.l & (PAD_CROSS | PAD_SQUARE)) == 0x80)) || (g_hero.state.step == 1)) {
            right_turn_scale = g_pad_state.analog[11] * 1.5f;
            if (right_turn_scale > 1.0f) {
                right_turn_scale = 1.0f;
            }
            if (right_turn_scale < 0.2f) {
                right_turn_scale = 0.2f;
            }
            if (g_pad_state.model != 0x79) {
                right_turn_frames = g_hero.swim_square_hold_frames + 1;
                g_hero.swim_cross_hold_frames = 0;
                right_turn_scale = ((f32) (s16) right_turn_frames * 0.029411765f) + 0.5f;
                g_hero.swim_square_hold_frames = (u16) right_turn_frames;
                if (right_turn_scale > 1.0f) {
                    right_turn_scale = 1.0f;
                }
            }
            if ((g_hero.state.step == 1) && (right_turn_scale < 0.35f)) {
                right_turn_scale = 0.35f;
            }
            target_pitch_rate = right_turn_scale * DEG(78);
        } else if (g_pad_state.held & PAD_CROSS) {
            left_turn_scale = g_pad_state.analog[10] * 1.5f;
            if (left_turn_scale > 1.0f) {
                left_turn_scale = 1.0f;
            }
            if (left_turn_scale < 0.2f) {
                left_turn_scale = 0.2f;
            }
            if (g_pad_state.model != 0x79) {
                turn_hold_frames = g_hero.swim_cross_hold_frames + 1;
                g_hero.swim_square_hold_frames = 0;
                g_hero.swim_cross_hold_frames = turn_hold_frames;
                left_turn_scale = ((f32) (s16) turn_hold_frames * 0.029411765f) + 0.5f;
                if (left_turn_scale > 1.0f) {
                    left_turn_scale = 1.0f;
                }
            }
            if ((f32) g_hero.underwater_air < 1500.0f) {
                left_turn_scale = 1.0f;
            }
            target_pitch_rate = left_turn_scale * -DEG(78);
        } else {
            g_hero.swim_cross_hold_frames = 0;
            g_hero.swim_square_hold_frames = 0;
        }
        if (g_pad_state.held & PAD_CROSS) {
            g_hero.jump_button_frames = (u16) (g_hero.jump_button_frames + 1);
            if (g_pad_state.analog[10] > 0.75f) {
                full_turn_frames = g_hero.swim_hard_press_frames + 1;
                g_hero.swim_hard_press_frames = full_turn_frames;
                if ((s16) full_turn_frames >= 0x4c) {
                    full_turn_stat = g_progress_statistics[11].count;
                    if (full_turn_stat <= 0xFFFE) {
                        g_progress_statistics[11].count = (u16) (full_turn_stat + 1);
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
            if ((g_level_frame_count_l20 - g_hero.swim_last_tap_frame) < 0x3a) {
                g_hero.swim_cross_tap_count++;
            }
            g_hero.swim_last_tap_frame = g_level_frame_count_l20;
        }
        if ((s16) g_hero.jump_button_frames >= 0x3b) {
            g_hero.swim_cross_tap_count = 0;
        }
        if (g_pad_state.held & PAD_SQUARE) {
            g_hero.swim_cross_tap_count = 0;
        }
        if (g_hero.state.current == HERO_STATE_SWIM_IDLE) {
            target_pitch_rate = 0.0f;
        }
        prev_pitch = g_hero.motion.rot[1];
        math_approach_with_velocity((s32) &g_hero.motion.rot[1], target_pitch_rate, (s32) (&g_hero.swim_pitch_vel), 0.0216f, PAL_ACCEL(0.2f), stick_turn, 0);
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
        stick_speed_scale = g_hero.stick_magnitude;
        if ((g_pad_state.held & (PAD_CROSS | PAD_SQUARE)) || (g_hero.state.step == 1)) {
            if (stick_speed_scale < 1.0f) {
                stick_speed_scale = 1.0f;
            }
        }
        if (g_hero.stick_magnitude > 0.15f) {
            min_speed_scale = 0.35f;
            if (g_hero.state.current == HERO_STATE_HYDRO_PACK_DASH) {
                min_speed_scale = 0.4f;
            }
            if (stick_speed_scale < min_speed_scale) {
                stick_speed_scale = min_speed_scale;
            }
        }
        if ((g_hero.state.current != HERO_STATE_HYDRO_PACK_DASH) || !(g_pad_state.held & (PAD_R2 | PAD_R1))) {
            g_hero.target_speed = (f32) (g_hero.target_speed * stick_speed_scale);
        }
        if (fast_dec_word_timer((s32)&g_hero.puff_timer) != 0) {
            hero_bubble = &g_hero;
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
            hero_bubble->puff_timer = math_random_int_range(bubble_delay_min, bubble_delay_max);
        }
        if (g_hero.state.current == HERO_STATE_HYDRO_PACK_DASH) {
            if (FastDecTimer((s32) &g_hero.pack_particle_timer) != 0) {
                water_moby = g_hero.items[3].moby;
                if (water_moby != 0) {
                    if (water_moby->oclass == MOBY_CLASS_HYDRO_PACK) {
                        for (bubble_index = 0; bubble_index < 4; bubble_index++) {
                            moby_transform_joint_to_world((s32) water_moby, bubble_index % 2, (s32)((VecQuad*)v0));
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
        swing_heading = FastAddRotations(-g_hero.motion.rot[1], 0.0f);
        state_s32 = g_hero.state.current;
        if (state_s32 == HERO_STATE_HYDRO_PACK_DASH) {
            vec_build_spherical_offset((s32) g_hero.motion.velocity, g_hero.ground_speed, g_hero.motion.rot[2], swing_heading);
        } else if (state_s32 == HERO_STATE_SWIM) {
            swing_speed_s32 = g_hero.ground_speed * math_blend_table_entries_by_clock((s32)g_hero_blend_table_l20, 0x1E) * 5.0f;
            if ((g_hero.state.prev == HERO_STATE_HYDRO_PACK_DASH) && (g_hero.state_timer < 0xc) && (swing_speed_s32 < 0.09f)) {
                swing_speed_s32 = 0.09f;
            }
            vec_build_spherical_offset((s32)g_hero.motion.velocity, swing_speed_s32, g_hero.motion.rot[2], swing_heading);
        } else if (state_s32 == HERO_STATE_SWIM_IDLE) {
            speed_s33 = FastVecLength((s32) g_hero.motion.momentum);
            if (g_hero.state.prev == HERO_STATE_HYDRO_PACK_DASH) {
                ApproachValue((s32) &speed_s33, 0.0f, PAL_ACCEL(PER_SEC_SQ(8)));
            } else {
                ApproachValue((s32) &speed_s33, 0.0f, PAL_ACCEL(PER_SEC_SQ(4)));
            }
            vec_scale_to_length((s32)g_hero.motion.momentum, (s32)g_hero.motion.momentum, speed_s33);
            qcopy(g_hero.motion.velocity, g_hero.motion.momentum);
        }
        DeflectHeroOffSteepSurface_pal(0);
        target_roll = g_hero.swim_yaw_rate * FastCos(swing_heading) * -7.0f;
        math_approach_with_velocity((s32) g_hero.motion.rot, target_roll, (s32) (&g_hero.swim_roll_vel), 0.007f, 0.17f, 0.024434613f, 0);
        cam_set_limits_second(0.009f, 0.22f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        lean_angle = pitch_delta * 47.0f;
        g_hero_joint_eases_l20[HERO_JOINT_NECK].rot_target.f[1] = lean_angle;
        g_hero_joint_eases_l20[HERO_JOINT_NECK].rot_target.f[2] = (f32) (target_roll * 1.5f);
        g_hero_joint_eases_l20[HERO_JOINT_NECK].rot_target.f[0] = (f32) (target_roll * 1.4f);
        if (lean_angle > DEG(50)) {
            g_hero_joint_eases_l20[HERO_JOINT_NECK].rot_target.f[1] = DEG(50);
        } else if (lean_angle < -DEG(50)) {
            g_hero_joint_eases_l20[HERO_JOINT_NECK].rot_target.f[1] = -DEG(50);
        }
        arm_lean = pitch_delta * 40.0f;
        arm_roll = target_roll * 1.1f;
        g_hero_joint_eases_l20[HERO_JOINT_FOOT_1].accel = 0.03f;
        g_hero_joint_eases_l20[HERO_JOINT_FOOT_1].max_speed = 0.22f;
        g_hero_joint_eases_l20[HERO_JOINT_FOOT_1].rot_target.f[1] = arm_lean;
        g_hero_joint_eases_l20[HERO_JOINT_FOOT_1].rot_target.f[2] = arm_roll;
        g_hero_joint_eases_l20[HERO_JOINT_FOOT_2].accel = 0.03f;
        g_hero_joint_eases_l20[HERO_JOINT_FOOT_2].max_speed = 0.22f;
        g_hero_joint_eases_l20[HERO_JOINT_FOOT_2].rot_target.f[1] = arm_lean;
        g_hero_joint_eases_l20[HERO_JOINT_FOOT_2].rot_target.f[2] = arm_roll;
        break;
    case HERO_STATE_SWIM_HURT:
        effect_level_s73 = 0xA - ((s32) g_hero.state_timer / 3);
        i_temp85 = g_hero.motion.velocity;
        EmitHeroRandomizedMotionEffects_pal((effect_level_s73 >= 9) ? 8 : effect_level_s73, 0, 0);
        g_hero.motion.velocity[2] = 0.0f;
        clamp_vec_length_xy((s32) i_temp85, (s32) i_temp85, vec_length_xy((s32) i_temp85) * 0.90400004f);
        DeflectHeroOffSteepSurface_pal(0);
        break;
    case HERO_STATE_WATER_SURFACE_HURT:
        part_spawn_jittered_after_delay(0xF, 0x1E);
        g_hero.motion.velocity[2] = 0.0f;
        clamp_vec_length_xy((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, vec_length_xy((s32)g_hero.motion.velocity) * 0.90400004f);
        DeflectHeroOffSteepSurface_pal(0);
        hero_update_height_offset_pal();
        break;
    case HERO_STATE_DROWN:
    case HERO_STATE_DYING_UNDERWATER:
        speed_s67 = FastVecLength((s32)g_hero.motion.momentum);
        ApproachValue((s32) &speed_s67, 0.0f, PAL_ACCEL(PER_SEC_SQ(4)));
        vec_scale_to_length((s32)g_hero.motion.momentum, (s32)g_hero.motion.momentum, speed_s67);
        qcopy(g_hero.motion.velocity, g_hero.motion.momentum);
        if (fast_dec_word_timer((s32) (&g_hero.puff_timer)) == 2) {
            hero_s67 = &g_hero;
            moby_transform_joint_to_world(((s32)hero_s67->moby), 4, (s32)((VecQuad*)v0));
            (*(VecQuad*)v20) = 0;
            v20[0] = 0.4f;
            matrix_mul_vec3((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), hero_s67->moby->rot_rows[0]);
            FastVecAdd((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), (s32) ((VecQuad*)v20));
            qcopy(v10, g_hero.motion.displacement);
            vec_scale_to_length((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), 0.030000001f);
            FastVecAdd((s32) ((VecQuad*)v10), (s32) ((VecQuad*)v10), (s32) ((VecQuad*)v20));
            v10[2] += PAL_SPEED(PER_SEC(2));
            part_spawn_bubble_pal((s32)((VecQuad*)v0), (s32) ((VecQuad*)v10), 25200.0f, -1.0f);
            state_frames_s67 = (hero_s67->state_timer);
            if (state_frames_s67 < 0x21) {
                bubble_divisor = 5;
                bubble_delay = math_random_int_range(2, 4) + ((s32) (hero_s67->state_timer) / bubble_divisor);
                goto block_224;
            }
            if (state_frames_s67 >= 0x3b) {
                bubble_delay = math_random_int_range(0x8, 0x11);
block_224:
                (hero_s67->puff_timer) = bubble_delay;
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
            effect_level_s35 = g_hero.splash_effect_timer >> 3;
            EmitHeroRandomizedMotionEffects_pal((effect_level_s35 >= 7) ? 6 : effect_level_s35, 0, 0);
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
            swing_speed_s35 = g_hero.ground_speed * math_blend_table_entries_by_clock((s32)g_hero_blend_table_l20, 0x1E) * 5.5f;
            g_hero.motion.velocity[0] = (f32) (FastCos(g_hero.motion.rot[2]) * swing_speed_s35);
            velocity_y_s35 = FastSin(g_hero.motion.rot[2]) * swing_speed_s35;
            g_hero.motion.velocity[2] = 0.0f;
            g_hero.motion.velocity[1] = velocity_y_s35;
        } else {
            g_hero.ground_speed = 0.0f;
            vec_clear_128((s32)g_hero.motion.velocity);
        }
        if ((g_hero.state.current == HERO_STATE_WATER_SURFACE_MOVE) && (g_hero.anim_changing == 0)) {
            anim_frame_s35 = g_hero.anim_frame;
            if ((anim_frame_s35 > 0.0f) && (anim_frame_s35 < 10.0f)) {
                EmitHeroRandomizedMotionEffects_pal(4, 1, 0);
            }
        }
        hero_shrink_vector_by_amount(PAL_ACCEL(0.0011666666f));
        DeflectHeroOffSteepSurface_pal(0);
        hero_update_height_offset_pal();
        break;
    case HERO_STATE_BIKE_85:
        vehicle_moby = g_hero.ship_moby;
        qcopy(g_hero.motion.pos, vehicle_moby->position);
        qcopy(g_hero.motion.rot, vehicle_moby->rot);
        break;
    case HERO_STATE_BIKE_RACE:
        FastVecScale((s32)((VecQuad*)v0), (s32)g_hero.gravity_dir, -1.0f);
        target_lean = 0.0f;
        if (g_hero.stick_magnitude > 0.2f) {
            target_lean = -g_hero.stick_y * 0.75f;
        }
        math_spring_float_to_goal((s32)&g_hero.slip_lean, (s32)&g_hero.slip_lean_vel, target_lean, 0.01008f, PAL_ACCEL(0.3f), PAL_ACCEL(0.025f));
        FastVecScale((s32) ((VecQuad*)v10), (s32)((u8 *)&g_hero), g_hero.slip_lean);
        FastVecAdd((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), (s32) ((VecQuad*)v10));
        vec_scale_to_length((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), 1.0f);
        hero_apply_reference_tilt_rotation((s32)((VecQuad*)v0), (s32) ((VecQuad*)v30), 0, PAL_ACCEL(0.025f), PAL_ACCEL(0.4f), 0.0f);
        g_hero.ground_speed = PAL_SPEED(PER_SEC(13));
        vec_scale_to_length((s32)g_hero.motion.velocity, (s32)((u8 *)&g_hero), PAL_SPEED(PER_SEC(13)));
        cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0f);
        vec_clear_128((s32)((VecQuad*)v0));
        v0[1] = -g_hero.stick_x;
        matrix_mul_vec3((s32)g_hero.motion.move_dir, (s32)((VecQuad*)v0), (s32)g_camera_l20.matrix[0]);
        hero_steer_heading(0, PAL_ACCEL(0.02f), PAL_ACCEL(0.3f), 0.04188791f);
        break;
    case HERO_STATE_WAIT_FOR_ITEM_RELEASE_THEN_IDLE:
        next_anim = -1;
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
        if ((next_anim != -1) && (g_hero.moby->seq != HERO_ANIM_ITEM_RELEASE)) {
            set_hero_animation_pal(next_anim, 0, (f32) next_anim_blend);
        } else {
            moby_s2f = g_hero.moby;
            if ((moby_s2f->anim_flags & 2) && (moby_s2f->seq == 0x36)) {
                set_hero_animation_pal(hero_get_weapon_or_form_id(0), 0, 4.0f);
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
        target_s8a = g_hero.pull_target;
        if (target_s8a != 0) {
            g_hero.motion.move_yaw = fast_arc_tan(target_s8a->position[0] - hero_moby->position[0], target_s8a->position[1] - hero_moby->position[1]);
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
        target_s23 = g_hero.grapple_target;
        if (target_s23 != 0) {
            g_hero.motion.move_yaw = fast_arc_tan(target_s23->position[0] - hero_moby->position[0], target_s23->position[1] - hero_moby->position[1]);
            hero_steer_heading(0, PAL_ACCEL(0.02f), PAL_ACCEL(0.15f), PAL_SPEED(PER_SEC(DEG(360))));
        }
        break;
    case HERO_STATE_GRAPPLE_PULL:
        qcopy(v0, g_hero.grapple_target->position);
        anchor_distance = fast_vec_dist((s32) g_hero.motion.pos, (s32)((VecQuad*)v0));
        g_hero.grapple_distance = anchor_distance;
        g_hero.target_arrival_frames = 50.0f;
        if (g_hero.grapple_pull_speed > 0.0f) {
            g_hero.target_arrival_frames = (f32) (anchor_distance / g_hero.motion.full_speed);
        }
        substate_s24 = g_hero.state.step;
        if (substate_s24 == 0) {
            ApproachValue((s32) &g_hero.grapple_pull_speed, PAL_SPEED(PER_SEC(27)), PAL_ACCEL(PER_SEC_SQ(80)));
            target_s24 = g_hero.grapple_target;
            yaw_to_target = fast_arc_tan(target_s24->position[0] - hero_moby->position[0], target_s24->position[1] - hero_moby->position[1]);
            if (g_hero.platform_moby != 0) {
                if (FastDiffRots(g_hero.motion.rot[2], yaw_to_target) > (PI / 2)) {
                    yaw_to_target = FastAddRotations(yaw_to_target, PI);
                }
            }
            g_hero.motion.move_yaw = yaw_to_target;
            hero_steer_heading(0, PAL_ACCEL(0.03f), PAL_ACCEL(0.15f), 0.14660768f);
        } else if (substate_s24 == 1) {
            ApproachValue((s32) &g_hero.grapple_pull_speed, 0.0f, PAL_ACCEL(PER_SEC_SQ(42)));
        }
        if ((math_solve_quadratic((s32) &solve_root, (s32) &i_stack4, -PAL_SPEED(0.007f), g_hero.grapple_pull_speed, 1.9f - g_hero.grapple_distance) > 0) && (solve_root > 0.0f)) {
            g_hero.target_arrival_frames = solve_root;
            g_hero.state.step = 1;
        }
        g_hero.grapple_pull_timer = 3;
        if (g_hero.target_arrival_frames < 17.0f) {
            g_hero.grapple_pull_ending = 1;
        }
        if (g_hero.grapple_pull_ending != 0) {
            StepAngleTowardTarget((s32) &g_hero.motion.rot[1], 0, 0.0f, PAL_SPEED(DEG_PER_SEC(220)));
        } else {
            pitch_to_target = FastAddRotations(-fast_arc_tan(vec_distance_xy((s32) g_hero.motion.pos, (s32)((VecQuad*)v0)), v0[2] - g_hero.motion.pos[2]), DEG(90));
            StepAngleTowardTarget((s32) &g_hero.motion.rot[1], 0, pitch_to_target, PAL_SPEED(DEG_PER_SEC(370)));
        }
        v20[0] = FastCos(FastAddRotations(g_hero.motion.rot[2], -DEG(90))) * -0.57f;
        hand_offset_y = FastSin(FastAddRotations(g_hero.motion.rot[2], -DEG(90))) * -0.57f;
        v20[2] = 0;
        v20[1] = hand_offset_y;
        FastVecAdd((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), (s32) g_hero.motion.pos);
        FastVecSub((s32) ((VecQuad*)v10), (s32) g_hero.grapple_target->position, (s32) ((VecQuad*)v20));
        vec_scale_to_length((s32) g_hero.motion.velocity, (s32) ((VecQuad*)v10), g_hero.grapple_pull_speed);
        frames_to_anchor = g_hero.target_arrival_frames;
        if (frames_to_anchor < 25.0f) {
            g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - ((25.0f - frames_to_anchor) * PAL_ACCEL(PER_SEC_SQ(29))));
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
        grapple_moby = g_hero.swing_target_moby;
        prev_vertical_speed = g_hero.motion.velocity[2];
        if (grapple_moby != 0) {
            i_temp103 = grapple_moby->pvars;
            if ((i_temp103 != 0) && ((*(s32*)((s8 *)i_temp103 + 0x34)) != 0)) {
                grapple_yaw = grapple_moby->rot[2];
                if (FastDiffRots(grapple_yaw, g_hero.motion.rot[2]) > 90.0f) {
                    grapple_yaw = FastAddRotations(grapple_yaw, PI);
                }
                math_approach_with_velocity((s32) &g_hero.swing_yaw, grapple_yaw, (s32) &g_hero.swing_yaw_vel, PAL_ACCEL(0.02f), PAL_ACCEL(0.3f), 0.0f, 0);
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
        matrix_from_basis_rows((s32) ((VecQuad*)local_frame), (s32) ((VecQuad*)v20));
        transform_vector((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), (s32) ((VecQuad*)local_frame));
        v10[0] = -fast_arc_tan(square_root((v0[0] * v0[0]) + (v0[2] * v0[2])), v0[1]);
        f_temp28 = fast_arc_tan(v0[2], v0[0]);
        v10[1] = f_temp28;
        math_approach_with_velocity((s32) &g_hero.motion.rot[1], f_temp28, (s32) &g_hero.motion.rot_spring_vel[1], PAL_ACCEL(0.04f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(550)), 0);
        math_approach_with_velocity((s32) g_hero.motion.rot, v10[0], (s32) g_hero.motion.rot_spring_vel, PAL_ACCEL(0.04f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(550)), 0);
        below_anchor = g_hero.motion.pos[2] < g_hero.swing_target_moby->position[2];
        if (g_hero.swing_hooked != 0) {
            if ((below_anchor != 0) && (g_hero.state_timer >= 0x22) && (g_hero.stick_magnitude > 0.25f)) {
                hero_resolve_stick_direction(1.0f, 0);
                push_strength = g_hero.stick_magnitude * PAL_SPEED(0.0035f);
                if (push_strength > PER_SEC(6)) {
                    push_strength = PER_SEC(6);
                }
                push_vec[0] = FastCos(g_hero.motion.move_yaw) * push_strength;
                push_y = FastSin(g_hero.motion.move_yaw) * push_strength;
                i_temp66 = g_hero.motion.velocity;
                push_vec[2] = 0;
                push_vec[1] = push_y;
                FastVecAdd((s32) i_temp66, (s32) i_temp66, (s32) ((VecQuad*)push_vec));
            }
            if (g_hero.swing_hooked != 0) {
                position_swing = &g_hero.motion;
                if ((vec_distance_xy((s32)position_swing, (s32) g_hero.swing_target_moby->position) < (g_hero.swing_rest_length * 1.57f)) || (g_hero.ground_distance > 1.5f)) {
                    i_temp86 = g_hero.motion.velocity;
                    hero_apply_mode_transform((s32) i_temp86, (s32) g_hero.motion.displacement, 0.016f);
                    if ((g_hero.swing_entry_push != 0) && (cam_get_view_space_height((s32) i_temp86) > 0.0f)) {
                        FastVecSub((s32) ((VecQuad*)push_vec), (s32)position_swing, (s32) g_hero.swing_target_moby->position);
                        hero_apply_mode_transform((s32) i_temp86, (s32) i_temp86, 0.0228f);
                    }
                }
                drag_amount = FastVecLength((s32)g_hero.motion.velocity) * 0.0003f;
                FastVecScale((s32) ((VecQuad*)push_vec), (s32)g_hero.motion.velocity, -1.0f);
                vec_scale_to_length((s32) ((VecQuad*)push_vec), (s32) ((VecQuad*)push_vec), drag_amount);
                FastVecAdd((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, (s32) ((VecQuad*)push_vec));
            }
        }
        grapple_moby_2 = g_hero.swing_target_moby;
        if (grapple_moby_2 != 0) {
            i_temp78 = grapple_moby_2->pvars;
            i_temp87 = g_hero.motion.velocity;
            if (i_temp78 != 0) {
                speed_now = FastVecLength((s32) i_temp87);
                f_temp31 = (*(f32*)((s8 *)i_temp78 + 0xC));
                clamped_speed = speed_now;
                if (f_temp31 < speed_now) {
                    ApproachValue((s32) &clamped_speed, f_temp31, 0.006f);
                    vec_scale_to_length((s32) i_temp87, (s32) i_temp87, clamped_speed);
                }
            }
        }
        side_angle = FastAddRotations(g_hero.motion.rot[2], -DEG(90));
        position_s2b = &g_hero.motion;
        i_temp99 = g_hero.motion.velocity;
        side_offset[0] = FastCos(side_angle) * 0.15f;
        side_offset_y = FastSin(side_angle) * 0.15f;
        side_offset[2] = 0;
        side_offset[1] = side_offset_y;
        FastVecAdd((s32) side_offset, (s32) side_offset, (s32)position_s2b);
        FastVecAdd((s32) ((VecQuad*)push_vec), (s32) side_offset, (s32) i_temp99);
        FastVecSub((s32) ((VecQuad*)anchor_offset), (s32) ((VecQuad*)push_vec), (s32) g_hero.swing_target_moby->position);
        vec_scale_to_length((s32) ((VecQuad*)anchor_offset), (s32) ((VecQuad*)anchor_offset), g_hero.swing_length);
        FastVecAdd((s32) ((VecQuad*)push_vec), (s32) g_hero.swing_target_moby->position, (s32) ((VecQuad*)anchor_offset));
        FastVecSub((s32) i_temp99, (s32) ((VecQuad*)push_vec), (s32) side_offset);
        prev_rope_length = g_hero.swing_length;
        math_spring_float_to_goal((s32) &g_hero.swing_length, (s32) &g_hero.swing_length_vel, g_hero.swing_rest_length, g_hero.swing_rope_spring_k, g_hero.swing_rope_damping, g_hero.swing_rope_max_speed);
        rope_length_change = g_hero.swing_length - prev_rope_length;
        if (g_hero.swing_length < FastVecLength((s32) ((VecQuad*)anchor_offset))) {
            vec_scale_to_length((s32) ((VecQuad*)anchor_offset), (s32) ((VecQuad*)anchor_offset), rope_length_change);
            FastVecAdd((s32)position_s2b, (s32)position_s2b, (s32) ((VecQuad*)anchor_offset));
        }
        if ((g_hero.swing_entry_push != 0) && (below_anchor != 0)) {
            min_swing_speed = PAL_SPEED(PER_SEC(14));
            planar_speed = vec_length_xy((s32) i_temp99);
            swing_speed = planar_speed;
            if (planar_speed < min_swing_speed) {
                math_spring_float_to_goal((s32) &swing_speed, (s32) &g_hero.swing_push_speed, min_swing_speed, 0.06768f, PAL_ACCEL(0.3f), 0.0f);
                push_vec[0] = FastCos(g_hero.swing_yaw) * g_hero.swing_push_speed;
                swing_dir_y = FastSin(g_hero.swing_yaw);
                push_vec[2] = 0.0f;
                push_vec[1] = swing_dir_y * g_hero.swing_push_speed;
                FastVecAdd((s32) i_temp99, (s32) i_temp99, (s32) ((VecQuad*)push_vec));
            }
        }
        if ((g_hero.swing_hooked != 0) && (g_hero.air_frames != 0) && (((prev_vertical_speed < 0.0f) && (g_hero.motion.velocity[2] > 0.0f)) || (g_hero.swing_anim_dir != 0))) {
            g_hero.swing_entry_push = 0;
            swing_period_frames = square_root(g_hero.swing_rest_length / g_hero.swing_gravity) * PI;
            pending_swing = g_hero.swing_anim_dir;
            if (pending_swing != 0) {
                swinging_forward = pending_swing == 1;
            } else {
                (*(VecQuad*)push_vec) = *(VecQuad *)g_hero.motion.displacement;
                swinging_forward = hero_get_speed_along_forward((s32) ((VecQuad*)push_vec)) > 0.0f;
            }
            if (swinging_forward != 0) {
                if (hero_moby->next_seq != 0x35) {
                    set_hero_animation_pal(HERO_ANIM_SWING_ON, 6, 14.0f);
                    g_hero.swing_anim_dir = 1;
                } else {
                    moby_swing_fwd = g_hero.moby;
                    if (moby_swing_fwd->seq == moby_swing_fwd->next_seq) {
                        AdjustHeroAnimationSpeedForTargetFrame(42.0f, swing_period_frames, 0.5f, -1.0f);
                        g_hero.swing_anim_dir = 0;
                    }
                }
            } else if (hero_moby->next_seq != 0x35) {
                set_hero_animation_pal(HERO_ANIM_SWING_ON, 0x15, 7.0f);
                g_hero.swing_anim_dir = 2;
            } else {
                moby_swing_back = g_hero.moby;
                if (moby_swing_back->seq == moby_swing_back->next_seq) {
                    AdjustHeroAnimationSpeedForTargetFrame(12.0f, swing_period_frames, 0.5f, -1.0f);
                    g_hero.swing_anim_dir = 0;
                }
            }
        }
        break;
    case HERO_STATE_WRENCH_SLAM:
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_state_params_l20[g_hero.attack_record].end_frame)) {
            g_hero.items[0].timer = 2;
        }
        g_hero.target_speed = 0.0f;
        if (g_hero.on_ice_ground != 0) {
            target_s14 = g_hero.melee_target;
            if (target_s14 != 0) {
                target_distance_2d = vec_distance_xy((s32) g_hero.motion.pos, (int)target_s14->position);
                force_lunge = 0;
                if ((g_hero.on_quicksand != 0) || (g_hero.on_deadly_ground != 0) || (g_hero.on_burning_ground != 0)) {
                    force_lunge = 1;
                }
                if (((target_distance_2d > 2.0f) && (target_distance_2d < 5.0f)) || (force_lunge != 0)) {
                    g_hero.target_speed = PAL_SPEED(0.075f);
                }
                hero_approach_speed(PAL_ACCEL(PER_SEC_SQ(4)), PAL_ACCEL(PER_SEC_SQ(4)));
                g_hero.motion.velocity[0] = (f32) (FastCos(g_hero.motion.rot[2]) * g_hero.ground_speed);
                g_hero.motion.velocity[1] = (f32) (FastSin(g_hero.motion.rot[2]) * g_hero.ground_speed);
            } else {
                hero_approach_speed(PAL_ACCEL(PER_SEC_SQ(2)), PAL_ACCEL(PER_SEC_SQ(2)));
                i_temp67 = g_hero.motion.velocity;
                cam_set_view_space_vector_length((s32) i_temp67, (s32) i_temp67, g_hero.ground_speed);
            }
        } else {
            force_lunge_air = 0;
            if ((*(s64 *)&g_hero.ground_type & (0xFFFFULL << 40)) || (g_hero.on_deadly_ground != 0) || (g_hero.ground_distance > 4.0f)) {
                force_lunge_air = 1;
            }
            target_s14_air = g_hero.melee_target;
            if (target_s14_air != 0) {
                FastVecSub((s32)((VecQuad*)v0), (int)target_s14_air->position, (s32) g_hero.motion.pos);
                target_distance = cam_get_view_space_vector_length((s32)((VecQuad*)v0));
                if (((target_distance > 2.0f) && (target_distance < 5.0f)) || (force_lunge_air != 0)) {
                    g_hero.target_speed = PAL_SPEED(0.075f);
                }
                hero_approach_speed(PAL_ACCEL(PER_SEC_SQ(25)), PAL_ACCEL(PER_SEC_SQ(25)));
                vec_scale_to_length((s32) ((VecQuad*)v10), (s32)((u8 *)&g_hero), g_hero.ground_speed);
                cam_set_view_space_vector_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0f);
                FastVecAdd((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, (s32) ((VecQuad*)v10));
            } else {
                if ((force_lunge_air != 0) && (g_hero.state_timer < 0x3a)) {
                    g_hero.target_speed = PAL_SPEED(0.075f);
                }
                hero_approach_speed(0.006f, 0.006f);
                cam_set_view_space_vector_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, g_hero.ground_speed);
            }
        }
        if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
            g_hero.motion.move_yaw = g_hero.attack_target_yaw;
            qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
            hero_steer_heading(0, PAL_ACCEL(0.05f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(970)));
        } else if (g_hero.anim_frame < 25.0f) {
            hero_select_aim_target_l00(8.0f, DEG(60), DEG(60));
        }
        ground_height_s14 = g_hero.ground_distance;
        rise_speed = 0.15400001f;
        if (ground_height_s14 > 2.25f) {
            rise_speed = 0.07700001f;
        } else if (ground_height_s14 > 1.8f) {
            rise_speed = 0.10780001f;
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
                g_camera_l20.shake[2].amplitude = 0.1f;
                g_camera_l20.shake[2].frames = 0x19;
                g_hero.charge_hit_timer = 0x1d;
                g_camera_l20.shake[0].frames_max = 0;
            }
        }
        state_frames_s14 = g_hero.state_timer;
        gravity_start_frame = 0xc;
        if (state_frames_s14 < 7) {
            i_temp79 = g_hero.motion.velocity;
            vertical_speed_s14 = cam_get_view_space_height((s32) i_temp79);
            ApproachValue((s32) &vertical_speed_s14, rise_speed, PAL_SPEED(0.05f));
            cam_set_view_space_height((s32) i_temp79, (s32) i_temp79, vertical_speed_s14);
        } else if (state_frames_s14 > gravity_start_frame) {
            i_temp88 = g_hero.motion.velocity;
            hero_apply_mode_transform((s32) i_temp88, (s32) i_temp88, 0.052f);
            if (cam_get_view_space_height((s32) i_temp88) < 0.0f) {
                g_hero.slam_descending = 1.0f;
            }
            max_fall_speed = -0.74000007f;
            if (g_spherical_world_l20 != 0) {
                max_fall_speed = -PAL_SPEED(PER_SEC(70));
            }
            if (cam_get_view_space_height((s32) i_temp88) < max_fall_speed) {
                cam_set_view_space_height((s32) i_temp88, (s32) i_temp88, max_fall_speed);
            }
        }
        break;
    case HERO_STATE_WRENCH_THROW:
    case HERO_STATE_AIMED_ATTACK:
        g_hero.target_speed = 0.0f;
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_state_params_l20[g_hero.attack_record].end_frame)) {
            g_hero.items[0].timer = 2;
        }
        skip_aim = (g_hero.state.prev == HERO_STATE_LOOK) && (g_hero.state.prev_timer >= 0x12);
        if (skip_aim == 0) {
            if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
                turn_other_way = 0;
                if (g_hero.gravity_mode != HERO_GRAVITY_WORLD_DOWN) {
                    i_temp80 = g_hero.melee_target_dir;
                    turn_needed = hero_get_direction_angle_delta((s32) i_temp80, 0);
                    turn_needed_other_way = hero_get_direction_angle_delta((s32) i_temp80, 1);
                } else {
                    turn_needed = fast_subtract_rotations(g_hero.attack_target_yaw, g_hero.motion.rot[2]);
                    turn_needed_other_way = math_shortest_angle_delta(1, g_hero.attack_target_yaw, g_hero.motion.rot[2]);
                }
                if (turn_needed_other_way < DEG(250)) {
                    turn_other_way = 1;
                }
                if (turn_needed > 0.0f) {
                    g_hero.anim_speed = (f32) (1.0f / (turn_needed_other_way + 1.0f));
                }
                g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
                qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
                if (turn_other_way != 0) {
                    hero_steer_heading(1, PAL_ACCEL(0.057f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(970)));
                } else {
                    hero_steer_heading(0, PAL_ACCEL(0.057f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(970)));
                }
            } else {
                    should_aim = 1;
                    if ((g_hero.state.current == HERO_STATE_AIMED_ATTACK) && (g_hero.state_timer >= 0xa)) {
                        should_aim = 0;
                    } else if ((g_hero.anim_changing == 0) && (g_hero.anim_frame > 6.0f)) {
                        should_aim = 0;
                    }
                    if (should_aim != 0) {
                        if (g_hero.state.current == HERO_STATE_WRENCH_THROW) {
                            hero_select_aim_target_l00(14.0f, DEG(30), DEG(45));
                        } else {
                            UpdateHeroAimTarget(64.0f, DEG(10), DEG(20));
                        }
                    }
                }
        }
        if ((g_hero.anim_changing == 0) && (g_hero.moby->next_seq == HERO_ANIM_WRENCH_THROW) && (math_is_below_plane_within_depth(33.0f) != 0)) {
            if ((g_hero.on_ice_ground != 0) && (g_hero.motion.full_speed < PAL_SPEED(PER_SEC(2)))) {
                {
                    g_hero.motion.velocity[0] = (f32) (g_hero.motion.velocity[0] + (FastCos(g_hero.motion.rot[2]) * PAL_SPEED(PER_SEC_SQ(78))));
                    g_hero.motion.velocity[1] = (f32) (g_hero.motion.velocity[1] + (FastSin(g_hero.motion.rot[2]) * PAL_SPEED(PER_SEC_SQ(78))));
                    qcopy(g_hero.motion.resolved_velocity_xy, g_hero.motion.velocity);
                }
            }
            if (g_hero.state.current == HERO_STATE_WRENCH_THROW) {
                hero_setup_attached_object_transform_pal();
            }
        }
        if (g_hero.on_ice_ground != 0) {
            if (math_is_below_plane_within_depth(84.0f) != 0) {
                backward_push = PER_SEC(3);
                backward_yaw = FastAddRotations(g_hero.motion.rot[2], PI);
                if (g_pad_state.held & PAD_R1) {
                    backward_push = PAL_SPEED(0.05f);
                }
                g_hero.motion.velocity[0] = (f32) (g_hero.motion.velocity[0] + (FastCos(backward_yaw) * backward_push));
                g_hero.motion.velocity[1] = (f32) (g_hero.motion.velocity[1] + (FastSin(backward_yaw) * backward_push));
                qcopy(g_hero.motion.resolved_velocity_xy, g_hero.motion.velocity);
            }
            hero_steer_reference_point_pal();
        } else {
            hero_approach_speed(PAL_ACCEL(PER_SEC_SQ(37)), PAL_ACCEL(PER_SEC_SQ(28)));
            hero_compute_push_direction(99999.0f);
            if (g_hero.air_frames != 0) {
                hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, PAL_ACCEL(PER_SEC_SQ(25)));
            } else {
                hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0216f);
                break;
            }
        }
        break;
    case HERO_STATE_WRENCH_COMBO:
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_state_params_l20[g_hero.attack_record].hit_end_frame)) {
            g_hero.items[0].timer = 2;
        }
        if (g_hero.on_ice_ground != 0) {
            hero_steer_reference_point_pal();
            break;
        }
        attack_target = g_hero.melee_target;
        g_hero.target_speed = 0.0f;
        attack_entry = &g_hero_state_params_l20[g_hero.attack_record];
        if (((s32)attack_target != 0) && (g_hero.state_timer < 3)) {
            position_s13 = &g_hero.motion;
            target_gap = vec_distance_xy((int)attack_target->position, (s32)position_s13);
            if (g_spherical_world_l20 != 0) {
                target_gap = fast_vec_dist(g_hero.melee_target->position, (s32)position_s13);
            }
            target_gap = target_gap - 0.5f;
            if (target_gap < 0.0f) {
                target_gap = 0.0f;
            }
            attack_kind = (attack_entry->swing);
            if (attack_kind == 0) {
                attack_reach = 0.75f;
                reach_window = 0.8f;
                max_lunge_scale = 4.0f;
            } else if (attack_kind == 1) {
                attack_reach = 0.6f;
                reach_window = 1.7f;
                max_lunge_scale = 4.0f;
            } else {
                attack_reach = 1.3f;
                reach_window = 1.7f;
                max_lunge_scale = 1.9f;
            }
            reach_error = target_gap - attack_reach;
            if (math_fabs(reach_error) < (reach_window + 3.0f)) {
                lunge_scale = reach_error * PER_SEC_SQ(4000);
                if (max_lunge_scale < lunge_scale) {
                    lunge_scale = max_lunge_scale;
                }
                if (lunge_scale > 1.0f) {
                    g_hero.speed_scale = lunge_scale;
                }
            }
        }
        attack_kind_2 = (attack_entry->swing);
        switch (attack_kind_2) {
        case 0:
            if (g_hero.anim_frame < 18.0f) {
                g_hero.target_speed = g_hero.speed_scale * PAL_SPEED(PER_SEC(4.4f));
            }
            break;
        case 1:
            anim_frame_s13 = g_hero.anim_frame;
            if ((g_hero.anim_changing != 0) || (anim_frame_s13 < 9.0f)) {
                if (anim_frame_s13 > 8.0f) {
                    g_hero.target_speed = g_hero.speed_scale * 0.060000002f;
                } else if (anim_frame_s13 > 7.0f) {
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
            turn_needed_s13 = hero_get_direction_angle_delta((s32)g_hero.melee_target_dir, 0);
        } else {
            turn_needed_s13 = fast_subtract_rotations(g_hero.attack_target_yaw, g_hero.motion.rot[2]);
        }
        turn_amount_s13 = math_fabs(turn_needed_s13);
        if (((attack_entry->swing) == 1) && (turn_needed_s13 > 0.0f)) {
            g_hero.anim_speed = (f32) (1.0f / (turn_amount_s13 + 1.0f));
        }
        g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
        qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
        hero_steer_heading(0, PAL_ACCEL(0.05f), PAL_ACCEL(0.2f), PAL_SPEED(DEG_PER_SEC(970)));
    } else {
        should_aim_s13 = 1;
        if (((attack_entry->swing) == 1) && (g_hero.anim_changing == 0) && (g_hero.anim_frame > 7.0f)) {
            should_aim_s13 = 0;
        }
        if (should_aim_s13 != 0) {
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
            i_temp68 = g_hero.motion.velocity;
            hero_apply_mode_transform((s32) i_temp68, (s32) i_temp68, 0.0216f);
        }
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
            break;
    case HERO_STATE_WALL_BONK:
        ApproachValue((s32)&g_hero.ground_speed, 0.0f, PAL_ACCEL(0.006666667f));
        if (g_spherical_world_l20 != 0) {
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
        lim = 0x8;
        trail_switch_frame = 0xF;
        state_frames_s1f = g_hero.state_timer;
        g_hero.target_speed = 0.0f;
        if (state_frames_s1f > lim) {
            if (state_frames_s1f < 0xf) {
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
        trail_mode = (g_hero.state_timer > trail_switch_frame) ? 5 : 0;
        moby_trail_update((s32) (&g_hero.trail), trail_mode);
        if (g_hero.on_ice_ground != 0) {
            state_frames_air_s1f = g_hero.state_timer;
            if ((state_frames_air_s1f > lim) && (state_frames_air_s1f < 0xe) && (g_hero.motion.forward_speed < PAL_SPEED(PER_SEC(8.5f)))) {
                g_hero.motion.velocity[0] = (f32) (g_hero.motion.velocity[0] + (FastCos(g_hero.motion.rot[2]) * PAL_SPEED(PER_SEC(1.2f))));
                g_hero.motion.velocity[1] = (f32) (g_hero.motion.velocity[1] + (FastSin(g_hero.motion.rot[2]) * PAL_SPEED(PER_SEC(1.2f))));
                qcopy(g_hero.motion.resolved_velocity_xy, g_hero.motion.velocity);
            }
            hero_steer_reference_point_pal();
        } else {
            if (g_hero.state_timer > lim) {
                hero_approach_speed(PAL_ACCEL(PER_SEC_SQ(190)), PAL_ACCEL(0.025f));
            }
            if (g_hero.heading_locked != 0) {
                hero_compute_push_direction(g_hero.attack_target_yaw);
            } else {
                hero_compute_push_direction(99999.0f);
            }
        }
        if (g_hero.state.current == HERO_STATE_WALLOPER_ATTACK) {
            state_frames_hit_s1f = g_hero.state_timer;
            if ((state_frames_hit_s1f > lim) && (state_frames_hit_s1f < 0x12)) {
                weapon_moby = g_hero.items[0].moby;
                if (weapon_moby != 0) {
                    position_s1f = &g_hero.motion;
                    v30[0] = 2.0f * FastCos(g_hero.motion.rot[2]);
                    v30[1] = 2.0f * FastSin(g_hero.motion.rot[2]);
                    v30[2] = 1.3f;
                    make_hit_descriptor((s32)((VecQuad*)v0), (s32) g_hero.moby, 0x30000, 3.0f, (s32) ((VecQuad*)v30));
                    (*(u8*)((u8*)v10+9)) = 3;
                    v0[3] = HIT_PUSH_MARK;
                    (*(u8*)((u8*)v10+8)) = 0;
                    swing_angle = g_hero.motion.rot[2];
                    (*(u16*)((u8*)v10+0xA)) = ((u16)weapon_moby->oclass);
                    v40[0] = FastCos(swing_angle) * 0.8f;
                    swing_offset_y = FastSin(swing_angle) * 0.8f;
                    v40[2] = 0.55f;
                    v40[1] = swing_offset_y;
                    FastVecAdd((s32) v40, (s32) v40, (s32)position_s1f);
                    part_emit_effects_at_nearby_mobys_pal((s32) weapon_moby, coll_process_hit(0.8f, (s32) v40, 0, (s32) weapon_moby, (s32)((VecQuad*)v0)));
                    swing_angle = FastAddRotations(g_hero.motion.rot[2], -DEG(50));
                    v40[0] = FastCos(swing_angle) * 0.8f;
                    swing_offset_y_2 = FastSin(swing_angle) * 0.8f;
                    v40[2] = 0.55f;
                    v40[1] = swing_offset_y_2;
                    FastVecAdd((s32) v40, (s32) v40, (s32)position_s1f);
                    part_emit_effects_at_nearby_mobys_pal((s32) weapon_moby, coll_process_hit(0.8f, (s32) v40, 0, (s32) g_hero.moby, (s32)((VecQuad*)v0)));
                    swing_angle = FastAddRotations(g_hero.motion.rot[2], DEG(50));
                    v40[0] = FastCos(swing_angle) * 0.8f;
                    swing_offset_y_3 = FastSin(swing_angle) * 0.8f;
                    v40[2] = 0.55f;
                    v40[1] = swing_offset_y_3;
                    FastVecAdd((s32) v40, (s32) v40, (s32)position_s1f);
                    part_emit_effects_at_nearby_mobys_pal((s32) weapon_moby, coll_process_hit(0.8f, (s32) v40, 0, (s32) weapon_moby, (s32)((VecQuad*)v0)));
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
        force_slide_fx = 0;
        if ((g_hero.in_water != 0) && (g_hero.water_depth < 0.25f)) {
            force_slide_fx = 1;
        }
        if ((g_hero.wading != 0) || (force_slide_fx != 0)) {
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
            pending_impulse = g_hero.move_impulse;
            hero_build_move_impulse(0.7f, 0.0f);
            (*(VecQuad*)v0) = *(VecQuad *)g_hero.move_impulse;
            f_temp54 = g_hero.target_speed + hero_get_speed_along_forward((s32)((VecQuad*)v0));
            g_hero.target_speed = f_temp54;
            if (f_temp54 < 0.014f) {
                g_hero.target_speed = PAL_SPEED(PER_SEC_SQ(42));
            }
            vec_clear_128((s32) pending_impulse);
        }
        accel_factor = 1.0f;
        if (g_hero.locked_on != 0) {
            hero_update_turn_from_anim_pal();
        } else {
            g_hero.lock_yaw = (f32) g_hero.motion.rot[2];
            qcopy(g_hero.lock_dir, g_hero.rot_matrix);
            if ((g_hero.state.step == 1) && (g_hero.run_quick_turn == 0) && (g_hero.item_anim_held == 0)) {
                hero_steer_heading(0, PAL_ACCEL(0.02f), PAL_ACCEL(0.17f), 0.19896756f);
            } else {
                abs_heading_error_s2 = math_fabs(g_hero.motion.yaw_error);
                if (((g_hero.stick_magnitude < 0.9f) || ((g_hero.item_anim_held != 0) && (g_hero.run_quick_turn == 0))) && (abs_heading_error_s2 > DEG(45))) {
                    accel_factor = 0.0f;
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
        speed_accel = accel_factor * PAL_ACCEL(0.005f);
        decel_s2 = 0.008f;
        if (g_hero.run_quick_turn != 0) {
            skid_speed_scale = DEG(150) - g_hero.motion.yaw_error;
            if (skid_speed_scale > 1.0f) {
                skid_speed_scale = 1.0f;
            }
            if (skid_speed_scale < 0.2f) {
                skid_speed_scale = 0.2f;
            }
            decel_s2 = 0.0068000006f;
            g_hero.target_speed = (f32) (g_hero.target_speed * skid_speed_scale);
        }
        abs_heading_error_2 = math_fabs(g_hero.motion.yaw_error);
        if ((g_hero.stick_magnitude < 0.75f) && (abs_heading_error_2 > DEG(35))) {
            turn_speed_scale = 1.0f - (abs_heading_error_2 * 0.4f);
            if (turn_speed_scale < 0.0f) {
                turn_speed_scale = 0.0f;
            }
            g_hero.target_speed = (f32) (g_hero.target_speed * turn_speed_scale);
        }
        hero_approach_speed(speed_accel, decel_s2);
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
        pad_clamp_stick_to_unit_range((s32)((VecQuad*)v0), (s32) g_hero.swim_stick, PAL_ACCEL(0.17f));
        turn_input = (g_hero.stick_magnitude * 0.024434613f) * v0[0];
        if (g_spherical_world_l20 == 0) {
            if (g_hero.state_timer < 0x32) {
                turn_input *= 0.1f;
                g_hero.target_speed = PAL_SPEED(0.5f);
            }
        }
        if (g_hero.stick_magnitude > 0.2f) {
            hero_rotate_matrix(0.0f, 0.0f, turn_input);
        }
        hero_approach_speed(PAL_ACCEL(PER_SEC_SQ(100)), 0.006f);
        hero_compute_push_direction(99999.0f);
        if (g_spherical_world_l20 != 0) {
            qcopy(v10, g_hero.ground_point);
            hero_apply_mode_transform_reversed((s32) ((VecQuad*)v10), (s32) ((VecQuad*)v10), 0.17f);
            vec_spring_to_target((s32) g_hero.motion.pos, (s32) ((VecQuad*)v10), (s32) g_hero.swim_pos_vel, PAL_ACCEL(0.04f), PAL_ACCEL(0.3f), PAL_SPEED(0.125f));
        } else {
            math_spring_float_to_goal((s32) &g_hero.motion.pos[2], (s32) g_hero.swim_pos_vel, g_hero.ground_z + 0.17f, PAL_ACCEL(0.04f), PAL_ACCEL(0.3f), PAL_SPEED(0.125f));
        }
        FastVecScale((s32) ((VecQuad*)v10), (s32)g_hero.motion.displacement, 3.0f);
        FastVecAdd((s32) ((VecQuad*)v10), (s32) ((VecQuad*)v10), (s32)g_hero.motion.body_center);
        hit_count = coll_process_hit(0.57f, (s32) ((VecQuad*)v10), 0, (s32) g_hero.moby, 0);
        if (hit_count != 0) {
            FastVecScale((s32) ((VecQuad*)v20), (s32)g_hero.motion.displacement, 7.0f);
            for (hit_index = 0; hit_index < hit_count; hit_index++) {
                if (moby_is_in_special_class_range(((s32 *)g_nearby_mobys_l20)[hit_index]) != 0) {
                    moby_queue_hit(((s32 *)g_nearby_mobys_l20)[hit_index], (s32) g_hero.moby, 0x10000, (s32) g_hero.motion.pos, (s32) ((VecQuad*)v20), 1.0f);
                }
            }
        }
        cam_set_limits_first(PAL_ACCEL(0.017f), PAL_ACCEL(0.3f));
        cam_set_limits_third(PAL_ACCEL(0.025f), PAL_ACCEL(0.3f));
        cam_set_limits_fourth(PAL_ACCEL(0.03f), PAL_ACCEL(0.27f));
        lean_from_turn = turn_input * 27.0f;
        if (lean_from_turn > 1.7f) {
            lean_from_turn = 1.7f;
        } else if (lean_from_turn < -1.7f) {
            lean_from_turn = -1.7f;
        }
        arm_lean_s7b = lean_from_turn * 0.5f;
        g_hero_joint_eases_l20[HERO_JOINT_BASE].rot_target.f[0] = (f32) -lean_from_turn;
        g_hero_joint_eases_l20[HERO_JOINT_HEAD].rot_target.f[2] = arm_lean_s7b;
        g_hero_joint_eases_l20[HERO_JOINT_HEAD_BASE].rot_target.f[2] = arm_lean_s7b;
        break;
    case HERO_STATE_ICE_RUN:
        hero_steer_reference_point_pal();
        cam_set_limits_first(0.04f, 0.2f);
        cam_set_limits_second(0.04f, 0.2f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        anim_s2e = hero_moby->next_seq;
        if (anim_s2e == 0x37) {
            heading_error_limit = 1.4f;
            clamped_heading_error = g_hero.motion.yaw_error;
            if ((clamped_heading_error > 1.4f) || (heading_error_limit = -1.4f, (clamped_heading_error < -1.4f))) {
                clamped_heading_error = heading_error_limit;
            }
            g_hero_joint_eases_l20[HERO_JOINT_BASE].rot_target.f[0] = (f32) (clamped_heading_error * -0.14f);
            g_hero_joint_eases_l20[HERO_JOINT_NECK].rot_target.f[2] = (f32) (clamped_heading_error * 0.3f);
            g_hero_joint_eases_l20[HERO_JOINT_HEAD_BASE].rot_target.f[0] = (f32) (clamped_heading_error * -0.22f);
            g_hero_joint_eases_l20[HERO_JOINT_HEAD].rot_target.f[2] = (f32) (clamped_heading_error * 0.4f);
            g_hero_joint_eases_l20[HERO_JOINT_HEAD].rot_target.f[1] = (f32) (math_fabs(clamped_heading_error) * -0.09f);
            g_hero_joint_eases_l20[HERO_JOINT_HEAD].rot_target.f[0] = (f32) (math_fabs(clamped_heading_error) * 0.08f);
        } else if (anim_s2e == 0x66) {
            slide_angle = FastAddRotations(fast_subtract_rotations(fast_arc_tan(g_hero.motion.displacement[0], g_hero.motion.displacement[1]), g_hero.motion.rot[2]), PI);
            slide_tilt = g_hero.motion.flat_speed * 5.8177648f;
            if (slide_tilt > 0.43633235f) {
                slide_tilt = 0.43633235f;
            }
            slide_tilt_x = FastCos(slide_angle) * slide_tilt;
            slide_tilt_y = -FastSin(slide_angle);
            g_hero_joint_eases_l20[HERO_JOINT_NECK].rot_target.f[1] = slide_tilt_x;
            g_hero_joint_eases_l20[HERO_JOINT_NECK].rot_target.f[0] = (f32) (slide_tilt_y * slide_tilt);
        }
        if (g_hero.air_frames != 0) {
            wall_rate = PAL_ACCEL(PER_SEC_SQ(25));
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32) g_hero.motion.displacement, wall_rate);
        } else {
            g_hero.motion.velocity[2] = 0.0f;
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, PAL_ACCEL(PER_SEC(2.5f)));
            break;
        }
        break;
    case HERO_STATE_SLIDE:
        map_index = g_current_map_index;
        if (map_index == LEVEL_ARANOS_TUTORIAL || (map_index == LEVEL_OOZLA && g_level_chunks == 0)) {
            snd_update_slot_object(2, (s32) g_hero.moby, 0x13);
        }
        map_index_now = g_current_map_index;
        if ((u32) map_index_now < 2) {
            EmitHeroRandomizedMotionEffects_pal(4, 2, 1);
        } else {
            EmitHeroRandomizedMotionEffects_pal(4, 2, 0);
            v0[0] = g_hero.motion.pos[0] + math_random_float_range(-0.25f, 0.25f);
            v0[1] = g_hero.motion.pos[1] + math_random_float_range(-0.25f, 0.25f);
            v0[2] = g_hero.motion.pos[2] + math_random_float_range(-0.1f, 0.4f);
            FastVecScale((s32) ((VecQuad*)v10), (s32) g_hero.motion.displacement, 0.9f);
            v10[0] += math_random_float_range(-PAL_SPEED(PER_SEC_SQ(42)), PAL_SPEED(PER_SEC_SQ(42)));
            v10[1] += math_random_float_range(-PAL_SPEED(PER_SEC_SQ(42)), PAL_SPEED(PER_SEC_SQ(42)));
            v10[2] = M2C_BITWISE(f32, v10[2]) + math_random_float_range(PAL_SPEED(PER_SEC(1)), PAL_SPEED(PER_SEC(2)));
            part_spawn_two_point_effect((s32)((VecQuad*)v0), (s32) ((VecQuad*)v10), math_random_float_range(37800.0f, 75600.0f));
        }
        g_hero.motion.move_yaw = (f32) g_hero.slide_yaw;
        prev_yaw = g_hero.motion.rot[2];
        hero_steer_heading(0, PAL_ACCEL(0.033f), PAL_ACCEL(0.3f), 0.08377582f);
        yaw_change = FastDiffRots(g_hero.motion.rot[2], prev_yaw);
        vec_clear_128((s32) g_hero.motion.velocity);
        hero_shrink_vector_by_amount(PAL_ACCEL(PER_SEC_SQ(7)));
        falling_speed = g_hero.motion.displacement[2] - PAL_SPEED(PER_SEC(1));
        g_hero.motion.velocity[2] = falling_speed;
        if (falling_speed > -0.016f) {
            g_hero.motion.velocity[2] = -PAL_ACCEL(PER_SEC_SQ(40));
        }
        if (yaw_change > 0.027925273f) {
            yaw_change = 0.027925273f;
        }
        lean_amount = yaw_change * 9.0f;
        math_approach_with_velocity((s32) g_hero.motion.rot, lean_amount * 0.5f, (s32) &g_hero.roll_spring_velocity, 0.007f, 0.17f, 0.024434613f, 0);
        math_approach_with_velocity((s32) &g_hero.motion.rot[1], -g_hero.slide_pitch, (s32) &g_hero.slide_pitch_vel, PAL_ACCEL(0.035f), PAL_ACCEL(0.3f), PAL_SPEED(DEG_PER_SEC(110)), 0);
        cam_set_limits_second(0.009f, 0.22f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        g_hero_joint_eases_l20[HERO_JOINT_NECK].rot_target.f[2] = (f32) (lean_amount * 2.1f);
        g_hero_joint_eases_l20[HERO_JOINT_NECK].rot_target.f[0] = (f32) (lean_amount * 3.5f);
        break;
    case HERO_STATE_GRIND:
    case HERO_STATE_GRIND_JUMP:
    case HERO_STATE_GRIND_RAIL_TRANSFER:
    case HERO_STATE_GRIND_ATTACK:
    case HERO_STATE_GRIND_HURT:
        state_s27 = g_hero.state.current;
        if (((u32) (state_s27 - 0x28) >= 2) && (state_s27 != HERO_STATE_GRIND_HURT)) {
            snd_update_slot_object(0, (s32) g_hero.moby, 0);
        } else {
            voice_s27 = g_hero.sound_slots[0];
            if (voice_s27 != -1) {
                voice_entry_s27 = VOICE_ROW(voice_s27);
                if (((s32)voice_entry_s27->voice.moby) == g_hero.moby) {
                    if (voice_entry_s27->voice.state != VOICE_FREE) {
                        snd_stop_voice(voice_s27);
                    }
                }
            }
            g_hero.sound_slots[0] = -1;
        }
        state_s27_launch = g_hero.state.current;
        if ((state_s27_launch == HERO_STATE_GRIND) || (state_s27_launch == HERO_STATE_GRIND_ATTACK)) {
            qcopy(v0, g_hero.motion.pos);
            spray_angle = FastAddRotations(g_hero.rail_dir_yaw, math_random_signed_float_range(0.0f, DEG(30)));
            spray_speed = math_random_float_range(PAL_SPEED(PER_SEC(4)), PAL_SPEED(PER_SEC(7)));
            v10[0] = FastCos(spray_angle) * spray_speed;
            spray_vel_y = FastSin(spray_angle) * spray_speed;
            v10[2] = 0.0f;
            v10[1] = spray_vel_y;
            v10[2] = math_random_float_range(0.060000002f, PAL_SPEED(PER_SEC(5)));
            v10[3] = -0.012f;
            part_spawn_white_flash_pal((s32)((VecQuad*)v0), (s32) ((VecQuad*)v10), 0, -1.0f);
        }
        i_temp77 = g_hero.items[0].item_id;
        rail_steer_enabled = 0;
        item_has_rail_boost = ((&g_weapon_table_l20[g_item_slot_to_record[(s32)i_temp77]])->hold_type != 0);
        if ((s32)i_temp77 == 0xD) {
            item_has_rail_boost = 0;
        }
        if (item_has_rail_boost != 0) {
            rail_steer_enabled = g_hero.item_anim_held != 0;
        }
        position_rail = &g_hero.motion;
        find_nearest_path_point((s32)g_hero.rail_spline, (s32)position_rail, (s32) g_hero.rail_point, (s32) &g_hero.rail_segment, (s32) &g_hero.rail_seg_frac, g_hero.rail_spline_loops, 999.0f, 2.0f, 2.5f);
        if (g_hero.rail_switching != 0) {
            find_nearest_path_point((s32)g_hero.transfer_from_spline, (s32)position_rail, (s32) g_hero.prev_rail_point, (s32) &g_hero.prev_rail_segment, (s32) &g_hero.prev_rail_seg_frac, g_hero.transfer_from_loops, 999.0f, 2.0f, 2.5f);
        }
        force_rail_drop = 0;
        if (g_hero.ground_distance > 1.0699999f) {
            state_rail = g_hero.state.current;
            if ((state_rail != HERO_STATE_GRIND_JUMP) && (state_rail != HERO_STATE_GRIND_HURT) && (g_hero.rail_switching == 0)) {
                force_rail_drop = g_hero.control_mode_timer >= 0x1a;
            }
        }
        if (force_rail_drop != 0) {
            g_hero.rail_drop_frames = (s32) (g_hero.rail_drop_frames + 1);
        } else {
            g_hero.rail_drop_frames = 0;
        }
        rail_end_frames = g_hero.rail_off_frames;
        if (((rail_end_frames != 0) && ((g_hero.rail_off_frames = rail_end_frames + 1) != 0)) || (force_rail_drop != 0)) {
            qcopy(g_hero.motion.velocity, g_hero.motion.resolved_velocity);
            hero_rail = &g_hero;
            if ((u32) ((hero_rail->state.current) - 0x28) < 2) {
                ApplyHeroGravityAndJumpMotion_pal();
            } else {
                if (vec_length_xy((s32)g_hero.motion.velocity) < PER_SEC(3)) {
                    ApproachValue((s32)&g_hero.ground_speed, PAL_SPEED(PER_SEC(4)), 0.016f);
                    (hero_rail->motion.velocity[0]) = FastCos((hero_rail->rail_dir_yaw)) * (hero_rail->ground_speed);
                    (hero_rail->motion.velocity[1]) = FastSin((hero_rail->rail_dir_yaw)) * (hero_rail->ground_speed);
                }
                (hero_rail->motion.velocity[2]) = (f32) ((hero_rail->motion.velocity[2]) - 0.0088f);
            }
        } else {
            rail_direction = (f32) g_hero.grind_direction;
            rail_step = g_hero.grind_speed * rail_direction;
            if (g_hero.state.current == HERO_STATE_GRIND_HURT) {
                rail_step = g_hero.grind_recoil_speed * rail_direction;
            }
            Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32)((VecQuad*)v0), (s32) &g_hero.rail_segment, (s32) &g_hero.rail_seg_frac, g_hero.rail_spline_loops, rail_step);
            if (g_hero.rail_switching != 0) {
                Spline_AdvanceByDistance((s32)g_hero.transfer_from_spline, (s32) ((VecQuad*)v10), (s32) &g_hero.prev_rail_segment, (s32) &g_hero.prev_rail_seg_frac, g_hero.transfer_from_loops, rail_step);
            }
            if (g_hero.control_mode_timer >= 0x4c) {
                lookahead_distance = g_hero.motion.full_speed * 25.333334f;
                qcopy(v20, g_hero.motion.pos);
                probe_segment = g_hero.rail_segment;
                probe_segment_pos = g_hero.rail_seg_frac;
                lookahead_result = Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32) ((VecQuad*)v20), (s32) &probe_segment, (s32) &probe_segment_pos, g_hero.rail_spline_loops, lookahead_distance);
                qcopy(v30, g_hero.motion.pos);
                probe_segment = g_hero.rail_segment;
                probe_segment_pos = g_hero.rail_seg_frac;
                if ((((lookahead_result | Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32) ((VecQuad*)v30), (s32) &probe_segment, (s32) &probe_segment_pos, g_hero.rail_spline_loops, lookahead_distance + 0.1f)) == 0) || (g_hero.rail_spline_loops != 0)) && (g_hero.state.current == HERO_STATE_GRIND)) {
                    rail_bank = fast_subtract_rotations(g_hero.rail_dir_yaw, fast_arc_tan(v30[0] - v20[0], v30[1] - v20[1])) * 0.47f;
                    if (rail_bank > DEG(45)) {
                        rail_bank = DEG(45);
                    }
                    if (rail_bank < -DEG(45)) {
                        rail_bank = -DEG(45);
                    }
                    cam_set_limits_first(0.03f, 0.2f);
                    if (g_hero.grind_anim_variant != 0) {
                        (*(f32*)&g_hero_signed_scalar_l20) = -rail_bank;
                    } else {
                        (*(f32*)&g_hero_signed_scalar_l20) = rail_bank;
                    }
                }
            }
            state_rail_blend = g_hero.state.current;
            if ((state_rail_blend != HERO_STATE_GRIND_JUMP) && (state_rail_blend != HERO_STATE_GRIND_HURT) && (state_rail_blend != HERO_STATE_GRIND_RAIL_TRANSFER)) {
                (*(f32*)&g_hero_speed_blend_value) = fast_arc_tan(vec_length_xy((s32) g_hero.motion.displacement), g_hero.motion.displacement[2]);
            }
            if (item_has_rail_boost != 0) {
                cam_damping = PAL_ACCEL(0.3f);
                cam_set_limits_fourth(PAL_ACCEL(0.017f), cam_damping);
                cam_set_limits_second(0.03888f, cam_damping);
                cam_set_limits_third(0.03888f, cam_damping);
                rail_look_target = g_hero.grind_look_moby;
                if (rail_look_target != 0) {
                    FastVecSub((s32) ((VecQuad*)v20), (int)rail_look_target->position, (s32) g_hero.motion.pos);
                    matrix_mul_vec3((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), (s32) g_hero.inv_rot_matrix);
                    look_yaw = fast_arc_tan(v20[0], v20[1]);
                    if (g_hero.moby->seq == HERO_ANIM_GRIND) {
                        look_yaw = fast_subtract_rotations(look_yaw, DEG(90));
                        g_hero_joint_eases_l20[HERO_JOINT_HEAD].rot_target.f[2] = (f32) (look_yaw * 0.3f);
                        g_hero_joint_eases_l20[HERO_JOINT_HEAD_BASE].rot_target.f[2] = (f32) (look_yaw * 0.2f);
                    } else {
                        look_yaw = fast_subtract_rotations(look_yaw, -DEG(90));
                        g_hero_joint_eases_l20[HERO_JOINT_HEAD].rot_target.f[2] = (f32) (look_yaw * 0.3f);
                        g_hero_joint_eases_l20[HERO_JOINT_HEAD_BASE].rot_target.f[2] = (f32) (look_yaw * 0.5f);
                    }
                } else {
                    anim_rail = g_hero.moby->next_seq;
                    if (anim_rail == 0x31) {
                        rail_arm_scale = 0.58823526f;
                        rail_arm_angle = FastAddRotations(-DEG(47), g_hero.rail_lean);
                        rail_arm_base = PAL_SPEED(DEG(35));
                        g_hero_joint_eases_l20[HERO_JOINT_HEAD].rot_target.f[2] = rail_arm_angle;
                        g_hero_joint_eases_l20[HERO_JOINT_NECK].rot_target.f[2] = FastAddRotations(rail_arm_base, g_hero.rail_lean * rail_arm_scale);
                        g_hero_joint_eases_l20[HERO_JOINT_HEAD_BASE].rot_target.f[2] = FastAddRotations(rail_arm_base, g_hero.rail_lean * rail_arm_scale);
                    } else if (anim_rail == 0x48) {
                        rail_arm_scale = 0.5f;
                        rail_arm_angle = FastAddRotations(DEG(8), g_hero.rail_lean);
                        rail_arm_base = -DEG(4);
                        g_hero_joint_eases_l20[HERO_JOINT_HEAD].rot_target.f[2] = rail_arm_angle;
                        g_hero_joint_eases_l20[HERO_JOINT_NECK].rot_target.f[2] = FastAddRotations(rail_arm_base, g_hero.rail_lean * rail_arm_scale);
                        g_hero_joint_eases_l20[HERO_JOINT_HEAD_BASE].rot_target.f[2] = FastAddRotations(rail_arm_base, g_hero.rail_lean * rail_arm_scale);
                    } else if (anim_rail == 0x47) {
                        rail_arm_scale = 0.58823526f;
                        rail_arm_angle = FastAddRotations(-DEG(47), g_hero.rail_lean);
                        rail_arm_base = PAL_SPEED(DEG(35));
                        g_hero_joint_eases_l20[HERO_JOINT_HEAD].rot_target.f[2] = rail_arm_angle;
                        g_hero_joint_eases_l20[HERO_JOINT_NECK].rot_target.f[2] = FastAddRotations(rail_arm_base, g_hero.rail_lean * rail_arm_scale);
                        g_hero_joint_eases_l20[HERO_JOINT_HEAD_BASE].rot_target.f[2] = FastAddRotations(rail_arm_base, g_hero.rail_lean * rail_arm_scale);
                    }
                }
            }
            next_rail_point = path_advance_index((s32)g_hero.rail_spline, g_hero.rail_segment, g_hero.grind_direction, g_hero.rail_spline_loops);
            FastVecSub((s32) ((VecQuad*)v20), (s32) &((VecQuad *)g_hero.rail_spline)[next_rail_point + 1], (s32)((VecQuad*)v0));
            if (FastVecLength((s32) ((VecQuad*)v20)) < 0.001f) {
                if (g_hero.rail_segment == next_rail_point) {
                    g_hero.rail_off_frames = 1;
                } else {
                    goto block_807;
                }
            } else {
                g_hero.rail_dir_yaw = fast_arc_tan(v20[0], v20[1]);
                g_hero.rail_pitch = fast_arc_tan(vec_length_xy((s32) ((VecQuad*)v20)), M2C_BITWISE(f32, v20[2]));
block_807:
                g_hero.motion.move_yaw = FastAddRotations(g_hero.rail_dir_yaw, g_hero.grind_yaw_offset);
                hero_steer_heading(0, PAL_ACCEL(0.015f), PAL_ACCEL(0.15f), PAL_SPEED(PER_SEC(DEG(360))));
                state_rail_steer = g_hero.state.current;
                if ((((u32) (state_rail_steer - 0x28) < 2) && (g_hero.frames_since_landing == 0)) || (state_rail_steer == HERO_STATE_GRIND_HURT)) {
                    if (g_hero.rail_gap_jump != 0) {
                        yaw_to_jump = fast_arc_tan(g_hero.jump_target_pos[0] - g_hero.motion.pos[0], g_hero.jump_target_pos[1] - g_hero.motion.pos[1]);
                        if (FastDiffRots(g_hero.motion.rot[2], yaw_to_jump) < DEG(90)) {
                            g_hero.motion.move_yaw = yaw_to_jump;
                            hero_steer_heading(0, PAL_ACCEL(0.04f), PAL_ACCEL(0.2f), PAL_SPEED(PER_SEC(DEG(360))));
                        }
                    }
                    if ((g_hero.rail_switching != 0) && (g_hero.rail_transfer_frames < 0x29)) {
                        FastVecSub((s32) ((VecQuad*)v20), (s32)((VecQuad*)v0), (s32) ((VecQuad*)v10));
                        hop_frames = g_hero.rail_transfer_frames + 1;
                        g_hero.rail_transfer_frames = hop_frames;
                        FastVecScale((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), (f32) hop_frames * 0.025f);
                        prev_hop_fraction = (f32) (g_hero.rail_transfer_frames - 1) * 0.025f;
                        FastVecSub((s32) ((VecQuad*)v30), (s32)((VecQuad*)v0), (s32) ((VecQuad*)v10));
                        FastVecScale((s32) ((VecQuad*)v30), (s32) ((VecQuad*)v30), prev_hop_fraction);
                        g_hero.motion.pos[2] = (f32) (g_hero.motion.pos[2] + (M2C_BITWISE(f32, v20[2]) - v30[2]));
                        FastVecAdd((s32) ((VecQuad*)v30), (s32) ((VecQuad*)v10), (s32) ((VecQuad*)v20));
                        FastVecSub((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v30), (s32) g_hero.motion.pos);
                        g_hero.motion.velocity[0] = v20[0];
                        g_hero.motion.velocity[1] = v20[1];
                        FastVecSub((s32) ((VecQuad*)v20), (s32)((VecQuad*)v0), (s32) g_hero.rail_point);
                        rail_height = g_hero.rail_point[2];
                        hop_z = g_hero.motion.pos[2] + M2C_BITWISE(f32, v20[2]);
                        g_hero.motion.pos[2] = hop_z;
                        if (hop_z < rail_height) {
                            if (g_hero.rail_transfer_frames < 0x29) {
                                if (hop_z < rail_height) {
                                    g_hero.motion.pos[2] = rail_height;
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
                        if (FastVecLength((s32) ((VecQuad*)v30)) > PAL_SPEED(PER_SEC(1))) {
                            vec_scale_to_length((s32) ((VecQuad*)v30), (s32) ((VecQuad*)v30), PAL_SPEED(PER_SEC(1)));
                        }
                        g_hero.motion.pos[0] = (f32) (g_hero.motion.pos[0] + v30[0]);
                        g_hero.motion.pos[1] = (f32) (g_hero.motion.pos[1] + v30[1]);
                    }
                    if (g_hero.state.current == HERO_STATE_GRIND_HURT) {
                        g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - 0.0092f);
                    } else {
                        ApplyHeroGravityAndJumpMotion_pal();
                    }
                } else {
                    g_hero.rail_switching = 0;
                    steer_offset = 0.0f;
                    if ((g_hero.stick_magnitude > 0.2f) && (rail_steer_enabled != 0)) {
                        hero_resolve_stick_direction(1.0f, 0);
                        steer_offset = fast_subtract_rotations(g_hero.motion.move_yaw, g_hero.rail_dir_yaw);
                        if (steer_offset > DEG(45)) {
                            steer_offset = DEG(45);
                        } else if (steer_offset < -DEG(45)) {
                            steer_offset = -DEG(45);
                        }
                    }
                    math_approach_with_velocity((s32)&g_hero.rail_lean, steer_offset, (s32)&g_hero.grind_lean_vel, 0.0216f, PAL_ACCEL(0.3f), 0.0f, 0);
                    ApproachValue((s32)&g_hero.grind_base_speed, 0.24000001f, 0.006f);
                    ahead_segment = g_hero.rail_segment;
                    ahead_segment_pos = g_hero.rail_seg_frac;
                    k30 = 0.3f;
                    qcopy(v20, g_hero.motion.pos);
                    Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32) ((VecQuad*)v20), (s32) &ahead_segment, (s32) &ahead_segment_pos, g_hero.rail_spline_loops, k30);
                    slope_angle = fast_arc_tan(vec_distance_xy((s32)g_hero.rail_point, (s32) ((VecQuad*)v20)), M2C_BITWISE(f32, v20[2]) - g_hero.rail_point[2]);
                    if (slope_angle > 0.0f) {
                        slope_speed_target = slope_angle * -PAL_SPEED(0.07957746f);
                        if (slope_angle > DEG_PER_SEC(900)) {
                            g_hero.grind_pose = 0;
                        } else if ((slope_angle < DEG(8)) && (g_hero.grind_pose == 0)) {
                            g_hero.grind_pose = -1;
                        }
                    } else {
                        slope_speed_target = -slope_angle * 0.4583662f;
                        if (slope_angle < -DEG(11)) {
                            g_hero.grind_pose = 1;
                        } else if ((slope_angle > -DEG(7)) && (g_hero.grind_pose == 1)) {
                            g_hero.grind_pose = -1;
                        }
                    }
                    if (g_hero.grind_slope_speed < slope_speed_target) {
                        ApproachValue((s32) &g_hero.grind_slope_speed, slope_speed_target, PAL_ACCEL(PER_SEC_SQ(8)));
                    } else {
                        ApproachValue((s32) &g_hero.grind_slope_speed, slope_speed_target, PAL_ACCEL(PER_SEC_SQ(2)));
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
                    i_temp82 = g_hero.rail_point;
                    FastVecSub((s32) g_hero.motion.velocity, (s32)((VecQuad*)v0), (s32) i_temp82);
                    position_rail_snap = &g_hero.motion;
                    FastVecSub((s32) ((VecQuad*)v20), (s32) i_temp82, (s32)position_rail_snap);
                    tether_distance = -FastVecLength((s32) ((VecQuad*)v20));
                    math_spring_float_to_goal((s32) &tether_distance, (s32) &g_hero.rail_pull_speed, 0.0f, 0.0432f, PAL_ACCEL(0.3f), PAL_SPEED(PER_SEC(7)));
                    rail_gap = FastVecLength((s32) ((VecQuad*)v20));
                    if (rail_gap < g_hero.rail_pull_speed) {
                        g_hero.rail_pull_speed = rail_gap;
                    }
                    tether_limit = g_hero.rail_pull_speed;
                    if (tether_limit < rail_gap) {
                        vec_scale_to_length((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), tether_limit);
                    }
                    FastVecAdd((s32)position_rail_snap, (s32)position_rail_snap, (s32) ((VecQuad*)v20));
                    z_snap = g_hero.motion.pos[2];
                    rail_z_snap = g_hero.rail_point[2];
                    if (z_snap < rail_z_snap) {
                        if (g_hero.ground_distance < 1.0f) {
                            if (z_snap < rail_z_snap) {
                                g_hero.motion.pos[2] = rail_z_snap;
                            }
                        }
                    }
                }
                if (g_hero.state.current == HERO_STATE_GRIND_ATTACK) {
                    if (g_hero.state_timer < 0x11) {
                        hit_angle = FastAddRotations(g_hero.rail_dir_yaw, math_random_signed_float_range(DEG(20), DEG(35)));
                        v50[0] = FastCos(hit_angle);
                        v50[1] = FastSin(hit_angle);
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
        FastVecSub((s32) ((VecQuad*)v60), (s32)g_hero.ledge_hang_pos, (s32)g_hero.ledge_pull_pos);
        vec_clear_128((s32)g_hero.motion.velocity);
        if (g_hero.state.current == HERO_STATE_LEDGE_SHIMMY_POSITIVE_YAW) {
            FastVecCross((s32) v40, (s32)g_hero.gravity_dir, (s32) ((VecQuad*)v60));
        } else {
            FastVecCross((s32) v40, (s32) ((VecQuad*)v60), (s32)g_hero.gravity_dir);
        }
        vec_scale_to_length((s32) v40, (s32) v40, 0.2f);
        FastVecAdd((s32) v50, (s32)g_hero.motion.pos, (s32) v40);
        if ((hero_find_ledge_grab_pal((s32)g_hero.motion.pos, (s32)g_hero.motion.rot, 0) != 0) && (hero_find_ledge_grab_pal((s32) v50, (s32)g_hero.motion.rot, (s32)((VecQuad*)v0)) != 0)) {
            FastVecSub((s32)g_hero.motion.velocity, (s32)((VecQuad*)v0), (s32)g_hero.motion.pos);
            table_offset = FloatToInt(g_hero.anim_frame) * 4;
            speed_table = g_hero_state_machine_bytes;
            vec_scale_to_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, *(f32*)(table_offset + speed_table) * 0.5f);
        }
        break;
    case HERO_STATE_SLIP:
        g_hero.motion.move_yaw = g_hero.downhill_yaw;
        g_hero.target_speed = PAL_SPEED(PER_SEC(5.5f));
        ApproachHeroVelocity_pal(PAL_ACCEL(PER_SEC_SQ(25)));
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, PAL_ACCEL(0.005f));
        break;
    case HERO_STATE_FALL:
    case HERO_STATE_GRAPPLE_SWING_FALL:
        if (g_hero.state.current == HERO_STATE_GRAPPLE_SWING_FALL) {
            glide_pitch = 0.0f;
            if (g_hero.ground_distance > 4.0f) {
                glide_pitch = 0.43633235f;
            }
            qcopy(v0, g_hero.motion.rot);
            math_approach_with_velocity((s32) &v0[1], glide_pitch, (s32) &g_hero.motion.rot_spring_vel[1], PAL_ACCEL(0.02f), PAL_ACCEL(0.3f), PAL_SPEED(DEG_PER_SEC(150)), 0);
            math_approach_with_velocity((s32)((VecQuad*)v0), 0.0f, (s32) g_hero.motion.rot_spring_vel, PAL_ACCEL(0.02f), PAL_ACCEL(0.3f), PAL_SPEED(DEG_PER_SEC(150)), 0);
            hero_start_pose_offset(g_hero.motion.rot_spring_vel[0], g_hero.motion.rot_spring_vel[1], 0.0f);
            if (g_hero.ground_distance > 1.0f) {
                g_hero.state.step = 1;
            }
        }
        hero_update_target_speed_pal();
        if (g_hero.move_lock_timer == 0) {
            hero_update_airborne_steering_pal();
        }
        i_val47 = g_hero.motion.velocity;
        hero_apply_mode_pose_offsets_pal();
        hero_build_move_impulse(0.7f, 0.0f);
        hero_apply_mode_transform((s32) i_val47, (s32) i_val47, g_hero.fall_state_gravity);
        if (cam_get_view_space_height((s32) i_val47) < -PAL_SPEED(PER_SEC(50))) {
            cam_set_view_space_height((s32) i_val47, (s32) i_val47, -PAL_SPEED(PER_SEC(50)));
        }
        break;
    case HERO_STATE_FATAL_FALL:
        g_hero.item_use_locked = 1;
        i_val2 = g_hero.motion.velocity;
        ApproachValue((s32) &g_hero.fatal_fall_roll_rate, g_hero.pivot_rot_x_target, PAL_ACCEL(DEG_PER_SEC_SQ(500)));
        ApproachValue((s32) &g_hero.fixed_pivot_rot_y, g_hero.fatal_fall_tumble_target_y, PAL_ACCEL(DEG_PER_SEC_SQ(500)));
        hero_start_pose_offset(g_hero.fatal_fall_roll_rate, g_hero.fixed_pivot_rot_y, 0.0f);
        clamp_vec_length_xy((s32) i_val2, (s32) i_val2, vec_length_xy((s32) i_val2) * 0.88f);
        hero_apply_mode_transform((s32) i_val2, (s32) i_val2, g_hero.fall_state_gravity);
        if (cam_get_view_space_height((s32) i_val2) < -PAL_SPEED(PER_SEC(50))) {
            cam_set_view_space_height((s32) i_val2, (s32) i_val2, -PAL_SPEED(PER_SEC(50)));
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
            i_temp70 = g_hero.motion.velocity;
            cam_offset_point_in_view_space((s32) i_temp70, (s32) i_temp70, PAL_ACCEL(0.025f));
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
        vertical_velocity_s82 = cam_get_view_space_height((s32)g_hero.motion.velocity);
        if ((g_hero.levitator_power > 25.0f) && (g_hero.levitator_low_frames < 0x4b) && (vertical_velocity_s82 < 0.0f) && (ground_height_s82 = g_hero.ground_distance, (ground_height_s82 < 1.2f))) {
            vertical_scale_s82 = (ground_height_s82 - 0.25f) * 1.0526315f;
            g_hero.levitator_low_frames = (s16) ((u16) g_hero.levitator_low_frames + 1);
            if (vertical_scale_s82 < 0.0f) {
                vertical_scale_s82 = 0.0f;
            }
            cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, vertical_velocity_s82 * vertical_scale_s82);
            if (g_hero.ground_distance < 0.25f) {
                math_spring_float_to_goal((s32)&g_hero.motion.pos[2], (s32)&g_hero.levitator_power_vel, g_hero.ground_z + 0.25f, PAL_ACCEL(0.027f), PAL_ACCEL(0.3f), PAL_SPEED(PER_SEC(5)));
            }
        } else if (vertical_velocity_s82 > 0.0f) {
            g_hero.levitator_low_frames = 0;
        }
        (g_camera_l20.water_offset) = cam_get_view_space_height((s32)g_hero.motion.velocity);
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
        ApproachHeroVelocity_pal(approach_rate);
        break;
    case HERO_STATE_PACK_GLIDE:
        if (hero_slot_item_id(3) == ITEM_HELI_PACK) {
            voice_s8 = g_hero.sound_slots[4];
            if (voice_s8 != -1) {
                voice_entry_s8 = VOICE_ROW(voice_s8);
                if ((((s32)voice_entry_s8->voice.moby) == g_hero.moby) && (voice_entry_s8->voice.state != VOICE_FREE)) {
                    snd_stop_voice(voice_s8);
                }
            }
            g_hero.sound_slots[4] = -1;
            snd_update_slot_object(3, (s32) g_hero.moby, 2);
        } else {
            voice_s8_alt = g_hero.sound_slots[3];
            if (voice_s8_alt != -1) {
                voice_entry_s8_alt = VOICE_ROW(voice_s8_alt);
                if ((((s32)voice_entry_s8_alt->voice.moby) == g_hero.moby) && (voice_entry_s8_alt->voice.state != VOICE_FREE)) {
                    snd_stop_voice(voice_s8_alt);
                }
            }
            g_hero.sound_slots[3] = -1;
            snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        }
        stick_turn_scale = PAL_SPEED(0.05f);
        if (g_hero.items[3].item_id == ITEM_THRUSTER_PACK) {
            stick_turn_scale = PER_SEC(6);
        }
        sink_scale = 0.72f;
        sink_scale_override = g_hero.glide_boost;
        if (g_hero.hover_active != 0) {
            stick_turn_scale = 0.15400001f;
            sink_scale = 0.98640007f;
        }
        if (sink_scale_override != 0.0f) {
            sink_scale = sink_scale_override;
        }
        i_temp83 = g_hero.motion.velocity;
        vertical_speed_s8 = cam_get_view_space_height((s32) i_temp83);
        hero_resolve_stick_direction(stick_turn_scale, 0);
        hero_steer_heading(0, PAL_ACCEL(0.025f), PAL_ACCEL(0.3f), PAL_SPEED(PER_SEC(DEG(720))));
        hero_approach_speed(0.006f, PAL_ACCEL(PER_SEC_SQ(7)));
        hero_compute_push_direction(99999.0f);
        hero_apply_mode_pose_offsets_pal();
        cam_project_vector_onto_view_plane((s32) i_temp83, (s32) i_temp83);
        math_spring_float_to_goal((s32) &vertical_speed_s8, (s32) (&g_hero.glide_sink_vel), -stick_turn_scale * sink_scale, PAL_ACCEL(0.025f), PAL_ACCEL(0.3f), PAL_SPEED(PER_SEC(17)));
        hero_apply_mode_transform((s32) i_temp83, (s32) i_temp83, -vertical_speed_s8);
        hero_z_s8 = g_hero.motion.pos[2];
        if (hero_z_s8 < g_hero.smoothed_ground_z) {
            ApproachValue((s32) &g_hero.smoothed_ground_z, hero_z_s8, PAL_SPEED(PER_SEC(4)));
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
                if (g_ripple_surfaces_l20 != 0) {
                    RippleDisturb(g_ripple_surfaces_l20, g_ripple_surface_count_l20, 0, g_hero.motion.pos[0], g_hero.motion.pos[1], 0.4f, 0.35f);
                }
            }
            anim_frame_s12 = g_hero.anim_frame;
            if ((anim_frame_s12 >= 4.0f) && (anim_frame_s12 <= 7.0f)) {
                EmitHeroRandomizedMotionEffects_pal(7, 0, 0);
            }
        }
        jump_start_frame = g_hero.takeoff_frame;
        jump_state_frames = g_hero.state_timer;
        if (jump_state_frames == jump_start_frame) {
            qcopy(g_hero.fall_look_point, g_hero.motion.pos);
        }
        if ((g_hero.frames_since_landing != 0) || ((jump_state_frames < jump_start_frame) && (state_jump = g_hero.state.current, (state_jump != HERO_STATE_HIGH_JUMP)) && (state_jump != HERO_STATE_PACK_LONG_JUMP) && (state_jump != HERO_STATE_JUMP_12) && (state_jump != HERO_STATE_WALL_JUMP) && (state_jump != HERO_STATE_LEDGE_JUMP) && (state_jump != HERO_STATE_JUMP_137) && (state_jump != HERO_STATE_CLANK_LEDGE_JUMP))) {
            if (g_hero.jump_from_ice != 0) {
                hero_steer_reference_point_pal();
                if ((g_hero.state.current == HERO_STATE_PACK_JUMP) && (g_hero.state_timer < 0x8) && (g_hero.motion.forward_speed < PAL_SPEED(PER_SEC(7)))) {
                    g_hero.motion.velocity[0] = (f32) (g_hero.motion.velocity[0] + (FastCos(g_hero.motion.rot[2]) * PAL_SPEED(PER_SEC_SQ(42))));
                    g_hero.motion.velocity[1] = (f32) (g_hero.motion.velocity[1] + (FastSin(g_hero.motion.rot[2]) * PAL_SPEED(PER_SEC_SQ(42))));
                    qcopy(g_hero.motion.resolved_velocity_xy, g_hero.motion.velocity);
                }
            } else {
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
                    state_frames_s09 = g_hero.state_timer;
                    if (state_frames_s09 < (g_hero.takeoff_frame + 3)) {
                        cam_offset_point_by_side_direction((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, (f32) state_frames_s09 * PAL_ACCEL(PER_SEC_SQ(16)));
                    }
                }
                if (g_hero.state.current == HERO_STATE_PACK_JUMP) {
                    state_frames_s10 = g_hero.state_timer;
                    if (state_frames_s10 < 0x1c) {
                        cam_offset_point_by_side_direction((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, (f32) state_frames_s10 * PAL_ACCEL(PER_SEC_SQ(53)));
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
            }
        } else {
            hero_update_airborne_steering_pal();
            if (g_hero.state.current == HERO_STATE_WATER_JUMP) {
                i_temp84 = g_hero.motion.velocity;
                capped_speed = vec_length_xy((s32) i_temp84);
                if (capped_speed > PAL_SPEED(PER_SEC(3.7f))) {
                    capped_speed = PAL_SPEED(PER_SEC(3.7f));
                }
                vec_set_length_xy((s32) i_temp84, (s32) i_temp84, capped_speed);
            }
        }
        f_temp43 = g_hero.ground_z;
        tracked_z = g_hero.smoothed_ground_z;
        if (tracked_z < f_temp43) {
            raised_tracked_z = tracked_z + PAL_ACCEL(PER_SEC(5));
            g_hero.smoothed_ground_z = raised_tracked_z;
            if (f_temp43 < raised_tracked_z) {
                g_hero.smoothed_ground_z = f_temp43;
            }
        }
        hero_z = g_hero.motion.pos[2];
        if (hero_z < g_hero.smoothed_ground_z) {
            g_hero.smoothed_ground_z = hero_z;
        }
        if ((g_hero.takeoff_frame < g_hero.state_timer) && (cam_get_view_space_height((s32) g_hero.motion.velocity) < 0.001f) && ((g_hero.velocity_keys_active == 0) || (g_hero.state_timer > g_hero.velocity_keys_end_frame)) && ((g_hero.state.current != HERO_STATE_DOUBLE_JUMP) || (g_hero.state_timer >= 0xf))) {
            landing_param = g_hero.fall_gravity;
            g_hero.past_jump_apex = 1;
            if (landing_param != 0.0f) {
                g_hero.jump_gravity = landing_param;
            }
        }
        if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            hero_apply_mode_pose_offsets_pal();
        }
        if (g_hero.vehicle_mode == HERO_AS_CLANK) {
            UpdateHeroMotionResponseParameters_pal();
        }
        state_air = g_hero.state.current;
        if ((state_air == HERO_STATE_PACK_LONG_JUMP) || (state_air == HERO_STATE_THRUSTER_JUMP)) {
            moby_trail_update((s32) (&g_hero.trail), (g_hero.state_timer < 0xb) ? 0 : 2);
        }
        if (g_hero.state.current == HERO_STATE_BOUNCE_JUMP) {
            moby_trail_update((s32) (&g_hero.trail), (g_hero.state_timer < 0xc) ? 0 : 2);
        }
        if (g_hero.state.current == HERO_STATE_PACK_LONG_JUMP) {
            if (g_hero.state_timer >= 8) {
                if (g_hero.anim_frame < 28.0f) {
                    hero_build_relative_point((s32)((VecQuad*)v0), 1, 0.8f, 0.0f, 0.3f);
                    swing_hit_count = coll_process_hit(0.9f, (s32)((VecQuad*)v0), 0, (s32) g_hero.moby, 0);
                    if (swing_hit_count != 0) {
                        FastVecScale((s32) ((VecQuad*)v10), (s32) g_hero.motion.displacement, 7.0f);
                        for (swing_hit_index = 0; swing_hit_index < swing_hit_count; swing_hit_index++) {
                            if (moby_is_in_special_class_range(((s32 *)g_nearby_mobys_l20)[swing_hit_index]) != 0) {
                                moby_queue_hit(((s32 *)g_nearby_mobys_l20)[swing_hit_index], (s32) g_hero.moby, 0x10000, (s32) g_hero.motion.pos, (s32) ((VecQuad*)v10), 1.0f);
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
        forward_speed_s16 = cam_get_view_space_vector_length((s32)g_hero.motion.velocity);
        forward_decel = PAL_ACCEL(PER_SEC_SQ(4));
        if ((g_hero.air_frames == 0) && (g_hero.state_timer >= 0x9)) {
            forward_decel = 0.004f;
        }
        forward_speed_s16 = forward_speed_s16 - forward_decel;
        if (forward_speed_s16 < 0.0f) {
            forward_speed_s16 = 0.0f;
        }
        if (g_hero.on_magnet_ground != 0) {
            hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        }
        i_val46 = g_hero.motion.velocity;
        cam_set_view_space_vector_length((s32) i_val46, (s32) i_val46, forward_speed_s16);
        hero_apply_mode_transform((s32) i_val46, (s32) i_val46, 0.004f);
        break;
    case HERO_STATE_SURFACE_HURT:
        qzero(g_drive_velocity_view);
        g_hero.motion.velocity[2] = -PAL_SPEED(PER_SEC(23));
        break;
    case HERO_STATE_APPROACH_TARGET_POSE:
        FastVecSub((s32)((VecQuad*)v0), (s32)g_hero.target_pose, (s32)g_hero.motion.pos);
        g_hero.motion.move_yaw = fast_arc_tan(v0[0], v0[1]);
        distance_to_goal = vec_length_xy((s32)((VecQuad*)v0));
        if (distance_to_goal > 0.2f) {
            g_hero.stick_magnitude = 1.0f;
            g_hero.motion.move_yaw = fast_arc_tan(v0[0], v0[1]);
            g_hero.target_speed = distance_to_goal;
            if (distance_to_goal < g_hero_walk_speed_ranges_l20[0][2]) {
                g_hero.target_speed = g_hero_walk_speed_ranges_l20[0][1] * PAL_SPEED(PER_SEC(1));
            } else {
                g_hero.target_speed = g_hero_walk_speed_ranges_l20[1][1] * PAL_SPEED(PER_SEC(1));
            }
            if (g_hero.vehicle_mode == HERO_AS_CLANK) {
                g_hero.target_speed = PAL_SPEED(PER_SEC(0.9f));
            }
        } else {
            g_hero.stick_magnitude = 1.0f;
            g_hero.motion.move_yaw = (f32) g_hero.target_pose[3];
            g_hero.target_speed = 0.0f;
        }
        accel_scale = 1.0f;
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
        hero_approach_speed(accel_scale * PAL_ACCEL(0.005f), 0.008f);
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
            qcopy(v10, g_hero.motion.body_center);
            found = coll_process_hit(g_hero.capsule_radius + 0.2f, (s32)((VecQuad*)v10), 0, (s32) g_hero.moby, 0);
            for (k = 0; k < found; k++) {
                m = ((s32 *)g_nearby_mobys_l20)[k];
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
        attack_entry_s4d = &g_hero_state_params_l20[g_hero.attack_record];
        attack_kind_s4d = (attack_entry_s4d->swing);
        switch (attack_kind_s4d) {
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
            anim_frame_s4d = g_hero.anim_frame;
            if ((f32) (attack_entry_s4d->hit_start_frame) <= anim_frame_s4d) {
                if (anim_frame_s4d <= (f32) (attack_entry_s4d->hit_end_frame)) {
                    hit_joint = (((attack_entry_s4d->swing) ^ 1) == 0) ? 0 : 2;
                    moby_transform_joint_to_world((s32) g_hero.moby, hit_joint, (s32) ((VecQuad*)v10));
                    moby_transform_joint_to_world((s32) g_hero.moby, hit_joint | 1, (s32) ((VecQuad*)v20));
                    FastVecAdd((s32)((VecQuad*)v0), (s32) ((VecQuad*)v10), (s32) ((VecQuad*)v20));
                    FastVecScale((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), 0.5f);
                    coll_sweep_from_object((s32) g_hero.moby, (s32)((VecQuad*)v0), 0x10000, 0.25f, 1.0f, 1.0f, 0, 1, 0);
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
        ApproachHeroVelocity_pal(PAL_ACCEL(PER_SEC_SQ(25)));
        rate_s4e = PAL_ACCEL(0.005f);
        i_val3 = g_hero.motion.resolved_velocity_z;
        hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32) i_val3, rate_s4e);
        break;
    case HERO_STATE_CLANK_FALL:
        hero_resolve_stick_direction(0.060000002f, 0);
        if (g_hero.move_lock_timer == 0) {
            hero_update_airborne_steering_pal();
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
        f_val36 = 0.19896756f;
        turn_accel_s40 = 0.04752f;
        if (g_hero.run_quick_turn != 0) {
            f_val36 = PAL_SPEED(PER_SEC(DEG(670)));
            turn_accel_s40 = PAL_ACCEL(0.037f);
        }
        hero_steer_heading(0, turn_accel_s40, PAL_ACCEL(0.15f), f_val36);
        hero_approach_speed(PAL_ACCEL(0.005f), PAL_ACCEL(PER_SEC_SQ(20)));
        if (g_hero.motion.flat_speed < PAL_SPEED(PER_SEC_SQ(42))) {
            g_hero.run_turning = 1;
            if ((math_fabs(g_hero.motion.yaw_error) > DEG(100)) && (g_hero.stick_magnitude > 0.8f)) {
                g_hero.run_quick_turn = 1;
            }
        }
        old_stick_angle_s40 = ReadPadFloatHistory(0);
        if ((FastDiffRots(old_stick_angle_s40, ReadPadFloatHistory(2)) > DEG(150)) && (math_fabs(g_hero.motion.yaw_error) > DEG(70)) && (g_hero.stick_magnitude > 0.8f)) {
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
                skid_speed_cap_s40 = PAL_SPEED(0.05f) - (math_fabs(g_hero.motion.yaw_error) * 0.025464792f);
                if (skid_speed_cap_s40 < 0.0f) {
                    skid_speed_cap_s40 = 0.0f;
                }
                if (skid_speed_cap_s40 < g_hero.target_speed) {
                    g_hero.target_speed = skid_speed_cap_s40;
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
        ground_speed_s42 = vec_length_xy((s32)g_hero.motion.velocity);
        if (g_hero.air_frames != 0) {
            ground_speed_s42 = ground_speed_s42 * 0.98800004f;
        } else {
            ground_speed_s42 = ground_speed_s42 * 0.90400004f;
        }
        clamp_vec_length_xy((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, ground_speed_s42);
        hero_s42 = &g_hero;
        (*(s32 *)&hero_s42->motion.velocity[2]) = 0;
        if ((hero_s42->air_frames) != 0) {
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
        FastVecSub((s32) ((VecQuad*)v60), (s32)g_hero.ledge_hang_pos, (s32)g_hero.ledge_pull_pos);
        vec_clear_128((s32) g_hero.motion.velocity);
        if (g_hero.state.current == HERO_STATE_CLANK_LEDGE_SHIMMY_YAW_PLUS_90) {
            FastVecCross((s32) v40, (s32) g_hero.gravity_dir, (s32) ((VecQuad*)v60));
        } else {
            FastVecCross((s32) v40, (s32) ((VecQuad*)v60), (s32) g_hero.gravity_dir);
        }
        vec_scale_to_length((s32) v40, (s32) v40, 0.2f);
        FastVecAdd((s32) v50, (s32)g_hero.motion.pos, (s32) v40);
        if ((hero_find_ledge_grab_pal((s32)g_hero.motion.pos, (s32)g_hero.motion.rot, 0) != 0) && (hero_find_ledge_grab_pal((s32) v50, (s32)g_hero.motion.rot, (s32)((VecQuad*)v0)) != 0)) {
            FastVecSub((s32)g_hero.motion.velocity, (s32)((VecQuad*)v0), (s32)g_hero.motion.pos);
            vec_scale_to_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, g_hero_speed_scale_table_l20[FloatToInt(g_hero.anim_frame)] * 0.5f);
            break;
        }
        break;
    case HERO_STATE_CRANK:
        if (g_hero.moby->next_seq == HERO_ANIM_CRANK) {
            hero_steer_heading(0, PAL_ACCEL(0.137f), PAL_ACCEL(0.25f), PAL_SPEED(DEG_PER_SEC(700)));
        } else {
            hero_steer_heading(0, PAL_ACCEL(1.0f), PAL_ACCEL(0.1f), PAL_SPEED(DEG_PER_SEC(1400)));
        }
        break;
    case 0x60:
    case HERO_STATE_CUTSCENE:
        vec_clear_128((s32)g_hero.motion.velocity);
        break;
    }
    if (prev_substate != g_hero.state.step) {
        g_hero.step_frames = 0;
    }
    if (prev_anim != hero_moby->next_seq) {
        g_hero.anim_seq_frames = 0;
    }
}
