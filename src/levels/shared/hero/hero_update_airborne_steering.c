#include "common.h"
#include "enums/hero_state.h"
#include "units.h"
#include "structs/mob_list.h"
#include "structs/collision.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/pad.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/hero.h"
#include "game/camera.h"
#include "game/gameplay.h"
#include "game/collision.h"
#include "game/particles.h"
#include "globals/water_splash_table.h"
#include "structs/camera.h"

extern float g_disturb_grid_params_l04 MACRO_ADDR, g_surface_box_origin_y_l04 MACRO_ADDR;

extern int g_spherical_world_alt MACRO_ADDR;
extern float g_hero_airborne_speed_limit MACRO_ADDR;
extern CameraSystem g_camera_l00;
typedef struct {
    unsigned char pad0[0x158];
    float yaw;
    unsigned char pad15C[0x370 - 0x15C];
    Vec4 direction;
} HopSavedState;
#define HOP_SAVED (*(HopSavedState *)(unsigned char *)&D_L00_001B8C80)

/* Check the hero's surface contact and optionally apply its movement impulse. */

/* Per-state airborne steering; shares the hop-velocity state cases with
   rac1-decomp's hero_update_hop_velocity. */
void hero_update_airborne_steering(void) {
    float probe_start[4], probe_end[4], yaw, speed, rate;

    if (g_hero.state.current == HERO_STATE_PACK_JUMP) {
        hero_build_move_impulse(0.7f, 0.0f);
        qcopy(((float *)g_hero.motion.momentum), ((float *)g_hero.move_impulse));
        g_hero.ground_speed = g_hero.motion.flat_speed;
    } else if (g_hero.state.current == HERO_STATE_PACK_LONG_JUMP) {
        if (g_hero.state_timer >= 55) {
            ApproachValue(&g_hero.jump_gravity, PER_SEC_SQ(25), PER_SEC_SQ(7));
        }
        if (g_hero.state_timer < 55) {
            g_hero.target_speed = g_hero.long_jump_speed;
        } else {
            g_hero.target_speed = PER_SEC(3.5f);
        }
        hero_approach_speed(PER_SEC_SQ(44), 0.0125f);
        cam_set_view_space_vector_length(((float *)g_hero.motion.velocity), ((float *)g_hero.motion.velocity), 0.0f);
        cam_offset_point_by_side_direction(((float *)g_hero.motion.velocity), ((float *)g_hero.motion.velocity), g_hero.ground_speed);
    } else if (g_hero.state.current == HERO_STATE_LEDGE_JUMP) {
        if (g_hero.state_timer >= 41) {
            hero_steer_heading(0, 0.04f, 0.2f, PER_SEC(DEG(860)));
            ApproachHeroVelocity(PER_SEC_SQ(20));
        }
        if (g_hero.anim_frame >= 13.0f && g_hero.anim_frame <= 30.0f) {
            if (g_hero.anim_frame > 27.0f) {
                ApproachValue(&g_hero.ledge_jump_speed, 0.0f, PER_SEC_SQ(8));
            } else {
                ApproachValue(&g_hero.ledge_jump_speed, PER_SEC(2), PER_SEC_SQ(8));
            }
        }
        probe_start[1] = 0.0f;
        probe_start[0] = g_hero.ledge_jump_speed;
        probe_start[2] = FastVecDot(((float *)g_hero.motion.velocity), ((float *)&g_hero.rot_matrix[8]));
        matrix_mul_vec3(((float *)g_hero.motion.velocity), probe_start, &g_hero);
    } else if (g_hero.state.current == HERO_STATE_CLANK_LEDGE_JUMP) {
        if (g_hero.anim_frame >= 5.0f && g_hero.anim_frame <= 18.0f) {
            if (g_hero.anim_frame > 15.0f) {
                ApproachValue(&g_hero.ledge_jump_speed, 0.0f, PER_SEC_SQ(8));
            } else {
                ApproachValue(&g_hero.ledge_jump_speed, PER_SEC_SQ(75), PER_SEC_SQ(8));
            }
        }
        probe_start[1] = 0.0f;
        probe_start[0] = g_hero.ledge_jump_speed;
        probe_start[2] = FastVecDot(((float *)g_hero.motion.velocity), ((float *)&g_hero.rot_matrix[8]));
        matrix_mul_vec3(((float *)g_hero.motion.velocity), probe_start, &g_hero);
    } else if (g_hero.state.current == HERO_STATE_HIGH_JUMP) {
        g_hero.motion.move_yaw = g_hero.takeoff_yaw;
        qcopy(((float *)g_hero.motion.move_dir), ((float *)g_hero.takeoff_forward));
        hero_steer_heading(0, 0.04f, 0.2f, DEG_PER_SEC(400));
        if (g_hero.high_jump_dir != 3) {
            g_hero.ground_speed = g_hero.air_target_speed;
        } else {
            g_hero.ground_speed = 0.0f;
        }
        if (g_hero.high_jump_strafes) {
            float drift = g_hero.stick_magnitude * PER_SEC(5);

            if (drift < PER_SEC(2)) drift = PER_SEC(2);
            ApproachValue(&g_hero.high_jump_drift_speed, drift, PER_SEC_SQ(37));
            g_hero.ground_speed = g_hero.motion.flat_speed;
        } else if (g_hero.past_jump_apex && g_hero.past_apex_frames < 12) {
            ApproachValue(&g_hero.high_jump_drift_speed, 0.0f, PER_SEC_SQ(8));
        } else {
            ApproachValue(&g_hero.high_jump_drift_speed, 0.07f, PER_SEC_SQ(8));
        }
        if (!g_hero.gravity_mode) {
            g_hero.motion.velocity[0] = FastCos(g_hero.high_jump_drift_yaw) * g_hero.high_jump_drift_speed;
            g_hero.motion.velocity[1] = FastSin(g_hero.high_jump_drift_yaw) * g_hero.high_jump_drift_speed;
        } else {
            cam_set_view_space_vector_length(probe_start, ((float *)g_hero.high_jump_dir_vec), g_hero.high_jump_drift_speed);
            cam_set_view_space_height(probe_start, probe_start, 0.0f);
            cam_set_view_space_vector_length(((float *)g_hero.motion.velocity), ((float *)g_hero.motion.velocity), 0.0f);
            FastVecAdd(((float *)g_hero.motion.velocity), ((float *)g_hero.motion.velocity), probe_start);
        }
        if (!g_hero.gravity_mode && !g_hero.high_jump_strafes) {
            float drift = g_hero.air_target_speed * FastSin(FastDiffRots(g_hero.takeoff_yaw, g_hero.high_jump_drift_yaw));

            g_hero.motion.velocity[0] += FastCos(g_hero.takeoff_yaw) * drift;
            g_hero.motion.velocity[1] += FastSin(g_hero.takeoff_yaw) * drift;
        }
        hero_build_move_impulse(0.7f, 0.0f);
        qcopy(((float *)g_hero.motion.momentum), ((float *)g_hero.move_impulse));
    } else if (g_hero.state.current == HERO_STATE_WALL_JUMP) {
        g_hero.motion.move_yaw = g_hero.wall_jump_plane[3];
        qcopy(((float *)g_hero.motion.move_dir), ((float *)g_hero.wall_jump_plane));
        if (g_hero.state_timer >= 10) {
            hero_steer_heading(-1, 0.042f, 0.2f, PER_SEC(DEG(680)));
        }
        if (g_hero.state_timer >= 9) {
            if (!g_hero.magnet_mode) {
                g_hero.motion.velocity[0] = FastCos(g_hero.motion.move_yaw) * PER_SEC(4.9f);
                g_hero.motion.velocity[1] = FastSin(g_hero.motion.move_yaw) * PER_SEC(4.9f);
            } else {
                cam_set_view_space_vector_length(((float *)g_hero.motion.velocity), ((float *)g_hero.motion.velocity), 0.0f);
                vec_scale_to_length(probe_start, ((float *)g_hero.motion.move_dir), PER_SEC(4.9f));
                FastVecAdd(((float *)g_hero.motion.velocity), ((float *)g_hero.motion.velocity), probe_start);
            }
        }
        g_hero.ground_speed = g_hero.motion.flat_speed;
    } else if (g_hero.state.current == HERO_STATE_BOUNCE_JUMP && !g_spherical_world_alt) {
        hero_steer_heading(0, 0.04f, 0.2f, g_hero.air_turn_rate);
        g_hero.ground_speed = 0.0f;
    } else {
        if (g_hero.state.current == HERO_STATE_GRAPPLE_SWING_FALL) {
            yaw = g_hero.motion.rot[2];
            g_hero.motion.yaw_error = math_approach_with_velocity(&yaw, g_hero.motion.move_yaw, &g_hero.motion.yaw_rate,
                                      0.018f, 0.2f, PER_SEC(DEG(420)), 0);
            {
                float delta = fast_subtract_rotations(yaw, g_hero.motion.rot[2]);

                hero_start_pose_offset(0.0f, 0.0f, delta);
            }
        } else {
            float saved = g_hero.motion.move_yaw;

            qcopy(probe_start, ((float *)g_hero.motion.move_dir));
            if (g_hero.locked_on) {
                g_hero.motion.move_yaw = HOP_SAVED.yaw;
                qcopy(((float *)g_hero.motion.move_dir), HOP_SAVED.direction.f);
            }
            hero_steer_heading(0, 0.04f, 0.2f, g_hero.air_turn_rate);
            if (g_hero.locked_on) {
                g_hero.lock_yaw = saved;
                qcopy(((float *)g_hero.lock_dir), probe_start);
                g_hero.motion.move_yaw = saved;
                qcopy(((float *)g_hero.motion.move_dir), ((float *)g_hero.lock_dir));
            }
        }
        hero_build_move_impulse(0.7f, 0.0f);
        qcopy(((float *)g_hero.motion.momentum), ((float *)g_hero.move_impulse));
        rate = PER_SEC_SQ(20);
        if (g_hero.target_speed < g_hero_airborne_speed_limit * 0.0033333336f) {
            if (g_hero.state.control_mode == 2) {
                float decel = g_hero.stickless_decel;

                if (g_hero.on_ice_ground) decel = PER_SEC_SQ(0.17f);
                speed = cam_get_view_space_vector_length(((float *)g_hero.motion.velocity));
                ApproachValue(&speed, 0.0f, decel);
                cam_set_view_space_vector_length(((float *)g_hero.motion.velocity), ((float *)g_hero.motion.velocity), speed);
                return;
            }
            if (g_hero.on_no_walk_moby) {
                rate = PER_SEC_SQ(11);
            } else if (g_hero.jump_blocked_ahead) {
                rate = PER_SEC_SQ(2);
            } else {
                rate = PER_SEC_SQ(8);
            }
        }
        if (g_hero.jump_from_ice && g_hero.on_ice_ground) {
            rate = PER_SEC_SQ(0.5f);
            if (g_hero.stick_magnitude > 0.9f) {
                BuildOffsetVectorPair(probe_start, probe_end, 0, 0.5f, -1.5f);
                probe_start[0] += FastCos(g_hero.motion.move_yaw) * 0.7f;
                probe_start[1] += FastSin(g_hero.motion.move_yaw) * 0.7f;
                probe_end[0] += FastCos(g_hero.motion.move_yaw) * 0.7f;
                probe_end[1] += FastSin(g_hero.motion.move_yaw) * 0.7f;
                if (CollLine(probe_start, probe_end, 2, 0, 0) && GetCollHitMaterial() != 7) {
                    g_hero.target_speed = PER_SEC(5);
                    rate = PER_SEC_SQ(10);
                }
            }
            if (g_hero.state.current == HERO_STATE_HELI_JUMP) {
                hero_resolve_stick_direction(0, PER_SEC(2.5f));
                rate = PER_SEC_SQ(3);
            }
            if (g_hero.ground_slope > DEG_PER_SEC(900)) {
                g_hero.target_speed = 0.0f;
                rate = g_hero.ground_slope * 0.0031830983f;
            }
        }
        ApproachHeroVelocity(rate);
    }
}
#undef HOP_SAVED

#define NOT_SDA __attribute__((section(".data")))

/* rac1-decomp src/core/00118A40.c: func_00118EC0 */

/* the level's pointer to the byte the record carries in its second flag byte */
extern u32 g_part_tex_sparkle;
extern u32 g_part_tex_streak;

/* the list of mobs: level 04 has it at 0x001BD380, every level at its own address */
extern MobList g_level_update_mob_list;

/* shared callee, named by its catalogue row (04:0031D3C8) */

/* Walks the list of mobs: the ones of type 0xE29 get the 0x800 flag, the ones of type
   0xD54 are handed to UpdateEquipmentPieces, and the ones of type 0xFA0 with a 0x68 pointer
   get that pointer's block (from +0xC) to math_store_angle_update_result. */

/* sched1 hoists the last statement of */

/* Copies the caller's matrix into a local one, takes the two aim angles off
   the target vector, springs one of them, and turns the copy by the three
   angles before handing its axes to the caller. */

/* Returns the float steps entries back from the head of a 30-entry history ring (steps capped
   at the ring's count); RAC1's read_pad_float_history. */

/* the level's pointer to the byte the record carries in its second flag byte */

/* the block at +0x20 of the record of kind 0x1A: what part_update_target_following reads to keep
   the effect on its target or on one of the target's joints */

/* Builds the record of kind 0x1A that follows TARGET for DURATION frames, with COLOR
   and its alpha byte: it starts at the target, or at its joint JOINT moved 0.4 toward
   g_camera_eye_l04 when JOINT is not -1. */

/* Same body as part_update_stretched_streak, with this function's own callees. */

/* clears the three grids of every ripple patch and sets the patch's header fields */

/* Cull a water grid tile against the near and far clip volumes, then submit it.
 * Adapted from RAC1 cull_and_submit_water_grid_tile (GPL-3.0), itself adapted
 * from Lombyte src/overlays/shared/gameplay/entities/002b8c08.c. */

/* Build the eight cardinal and diagonal neighbor indices for each water tile. */

/* Record the neighboring cells of the 16-unit grid. */

/* returns the packed header's signed rounded sixteen-byte block count in word units */

/* Toggle the water controller, animate its height, and disturb its ripple tiles. */

extern WaterSplashTable g_water_splash_table;

extern unsigned char g_bouncing_weapon_index;
extern int g_debris_model_id_l04 __attribute__((sda));
extern CollisionHit g_collision_hit_l04;

/* A sixteen-byte record per spawn slot: three floats the level fills in. */

extern Vec4f g_particle_positions[];
extern f32 g_particle_speeds[];
extern f32 g_particle_sizes[];
extern f32 g_particle_uv_offsets[];
extern f32 g_particle_life_rates[];
extern u8 g_particle_sprite_flags[];
extern u16 g_particle_fade_in_timers[];
extern u16 g_particle_fade_out_timers[];
extern u16 g_particle_delay_timers[];
#ifndef MACRO_ADDR
#define MACRO_ADDR __attribute__((section(".sdata")))
#endif
extern s32 g_particle_life_step MACRO_ADDR;
extern u16 g_particle_life_reload MACRO_ADDR;

/* A sixteen-byte record per spawn slot (L04SpawnRecord, above). */

extern Vec4f g_particle_positions[];
extern f32 g_particle_speeds[];
extern f32 g_particle_sizes[];
extern f32 g_particle_uv_offsets[];
extern f32 g_particle_life_rates[];
extern u8 g_particle_sprite_flags[];
extern u16 g_particle_fade_in_timers[];
extern u16 g_particle_fade_out_timers[];
extern u16 g_particle_delay_timers[];
extern s32 g_particle_life_step;
extern u16 g_particle_life_reload;

extern u32 g_running_total __attribute__((sda));

/* adds VALUE to the running total and returns the total as it was before */
