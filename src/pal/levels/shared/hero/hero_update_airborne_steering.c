#include "common.h"
#include "enums/hero_state.h"
#include "pal_units.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/hero.h"
#include "game/camera.h"
#include "game/gameplay.h"
#include "game/collision.h"
#include "structs/camera.h"
#include "pal_frames.h"

#define HOP_SAVED (*(HopSavedState *)(unsigned char *)&D_L00_001B8C80)
typedef struct {
    unsigned char pad0[0x158];
    float yaw;
    unsigned char pad15C[0x370 - 0x15C];
    Vec4 direction;
} HopSavedState;

/* hero_update_airborne_steering_pal, the PAL copy of hero_update_airborne_steering: the same C, where speeds become x6/5,
   accelerations x36/25 and frame counts x5/6 for 50 Hz. */

extern int g_spherical_world_alt MACRO_ADDR;
extern float g_hero_airborne_speed_limit MACRO_ADDR;
extern CameraSystem g_camera_l00;

/* Per-state airborne steering; shares the hop-velocity state cases with
   rac1-decomp's hero_update_hop_velocity. */
void hero_update_airborne_steering_pal(void) {
    float probe_start[4], probe_end[4], yaw, speed, rate;

    if (g_hero.state.current == HERO_STATE_PACK_JUMP) {
        hero_build_move_impulse(0.7f, 0.0f);
        qcopy(((float *)g_hero.motion.momentum), ((float *)g_hero.move_impulse));
        g_hero.ground_speed = g_hero.motion.flat_speed;
    } else if (g_hero.state.current == HERO_STATE_PACK_LONG_JUMP) {
        if (g_hero.state_timer >= 46) {
            ApproachValue(&g_hero.jump_gravity, PAL_ACCEL(PER_SEC_SQ(25)), PAL_ACCEL(PER_SEC_SQ(7)));
        }
        if (g_hero.state_timer < PAL_FRAMES(55)) {
            g_hero.target_speed = g_hero.long_jump_speed;
        } else {
            g_hero.target_speed = PAL_SPEED(PER_SEC(3.5f));
        }
        hero_approach_speed(0.0176f, PAL_ACCEL(0.0125f));
        cam_set_view_space_vector_length(((float *)g_hero.motion.velocity), ((float *)g_hero.motion.velocity), 0.0f);
        cam_offset_point_by_side_direction(((float *)g_hero.motion.velocity), ((float *)g_hero.motion.velocity), g_hero.ground_speed);
    } else if (g_hero.state.current == HERO_STATE_LEDGE_JUMP) {
        if (g_hero.state_timer >= 34) {
            hero_steer_heading(0, PAL_ACCEL(0.04f), PAL_ACCEL(0.2f), 0.30019668f);
            ApproachHeroVelocity(PAL_ACCEL(PER_SEC_SQ(20)));
        }
        if (g_hero.anim_frame >= 13.0f && g_hero.anim_frame <= 30.0f) {
            if (g_hero.anim_frame > 27.0f) {
                ApproachValue(&g_hero.ledge_jump_speed, PAL_SPEED(0.0f), PAL_ACCEL(PER_SEC_SQ(8)));
            } else {
                ApproachValue(&g_hero.ledge_jump_speed, PAL_SPEED(PER_SEC(2)), PAL_ACCEL(PER_SEC_SQ(8)));
            }
        }
        probe_start[1] = 0.0f;
        probe_start[0] = g_hero.ledge_jump_speed;
        probe_start[2] = FastVecDot(((float *)g_hero.motion.velocity), ((float *)&g_hero.rot_matrix[8]));
        matrix_mul_vec3(((float *)g_hero.motion.velocity), probe_start, &g_hero);
    } else if (g_hero.state.current == HERO_STATE_CLANK_LEDGE_JUMP) {
        if (g_hero.anim_frame >= 5.0f && g_hero.anim_frame <= 18.0f) {
            if (g_hero.anim_frame > 15.0f) {
                ApproachValue(&g_hero.ledge_jump_speed, PAL_SPEED(0.0f), PAL_ACCEL(PER_SEC_SQ(8)));
            } else {
                ApproachValue(&g_hero.ledge_jump_speed, PAL_SPEED(PER_SEC_SQ(75)), PAL_ACCEL(PER_SEC_SQ(8)));
            }
        }
        probe_start[1] = 0.0f;
        probe_start[0] = g_hero.ledge_jump_speed;
        probe_start[2] = FastVecDot(((float *)g_hero.motion.velocity), ((float *)&g_hero.rot_matrix[8]));
        matrix_mul_vec3(((float *)g_hero.motion.velocity), probe_start, &g_hero);
    } else if (g_hero.state.current == HERO_STATE_HIGH_JUMP) {
        g_hero.motion.move_yaw = g_hero.takeoff_yaw;
        qcopy(((float *)g_hero.motion.move_dir), ((float *)g_hero.takeoff_forward));
        hero_steer_heading(0, PAL_ACCEL(0.04f), PAL_ACCEL(0.2f), 0.13962635f);
        if (g_hero.high_jump_dir != 3) {
            g_hero.ground_speed = g_hero.air_target_speed;
        } else {
            g_hero.ground_speed = 0.0f;
        }
        if (g_hero.high_jump_strafes) {
            float drift = g_hero.stick_magnitude * PAL_SPEED(PER_SEC(5));

            if (drift < PAL_SPEED(PER_SEC(2))) drift = PAL_SPEED(PER_SEC(2));
            ApproachValue(&g_hero.high_jump_drift_speed, drift, PAL_ACCEL(PER_SEC_SQ(37)));
            g_hero.ground_speed = g_hero.motion.flat_speed;
        } else if (g_hero.past_jump_apex && g_hero.past_apex_frames < 10) {
            ApproachValue(&g_hero.high_jump_drift_speed, 0.0f, PAL_ACCEL(PER_SEC_SQ(8)));
        } else {
            ApproachValue(&g_hero.high_jump_drift_speed, 0.084f, PAL_ACCEL(PER_SEC_SQ(8)));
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
        if (g_hero.state_timer >= 8) {
            hero_steer_heading(-1, PAL_ACCEL(0.042f), PAL_ACCEL(0.2f), PAL_SPEED(PER_SEC(DEG(680))));
        }
        if (g_hero.state_timer >= 7) {
            if (!g_hero.magnet_mode) {
                g_hero.motion.velocity[0] = FastCos(g_hero.motion.move_yaw) * PAL_SPEED(PER_SEC(4.9f));
                g_hero.motion.velocity[1] = FastSin(g_hero.motion.move_yaw) * PAL_SPEED(PER_SEC(4.9f));
            } else {
                cam_set_view_space_vector_length(((float *)g_hero.motion.velocity), ((float *)g_hero.motion.velocity), 0.0f);
                vec_scale_to_length(probe_start, ((float *)g_hero.motion.move_dir), PAL_SPEED(PER_SEC(4.9f)));
                FastVecAdd(((float *)g_hero.motion.velocity), ((float *)g_hero.motion.velocity), probe_start);
            }
        }
        g_hero.ground_speed = g_hero.motion.flat_speed;
    } else if (g_hero.state.current == HERO_STATE_BOUNCE_JUMP && !g_spherical_world_alt) {
        hero_steer_heading(0, PAL_ACCEL(0.04f), PAL_ACCEL(0.2f), g_hero.air_turn_rate);
        g_hero.ground_speed = 0.0f;
    } else {
        if (g_hero.state.current == HERO_STATE_GRAPPLE_SWING_FALL) {
            yaw = g_hero.motion.rot[2];
            g_hero.motion.yaw_error = math_approach_with_velocity(&yaw, g_hero.motion.move_yaw, &g_hero.motion.yaw_rate,
                                      PAL_ACCEL(0.018f), PAL_ACCEL(0.2f), 0.14660768f, 0);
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
            hero_steer_heading(0, PAL_ACCEL(0.04f), PAL_ACCEL(0.2f), g_hero.air_turn_rate);
            if (g_hero.locked_on) {
                g_hero.lock_yaw = saved;
                qcopy(((float *)g_hero.lock_dir), probe_start);
                g_hero.motion.move_yaw = saved;
                qcopy(((float *)g_hero.motion.move_dir), ((float *)g_hero.lock_dir));
            }
        }
        hero_build_move_impulse(0.7f, 0.0f);
        qcopy(((float *)g_hero.motion.momentum), ((float *)g_hero.move_impulse));
        rate = PAL_ACCEL(PER_SEC_SQ(20));
        if (g_hero.target_speed < g_hero_airborne_speed_limit * 0.004f) {
            if (g_hero.state.control_mode == 2) {
                float decel = g_hero.stickless_decel;

                if (g_hero.on_ice_ground) decel = PAL_ACCEL(PER_SEC_SQ(0.17f));
                speed = cam_get_view_space_vector_length(((float *)g_hero.motion.velocity));
                ApproachValue(&speed, 0.0f, decel);
                cam_set_view_space_vector_length(((float *)g_hero.motion.velocity), ((float *)g_hero.motion.velocity), speed);
                return;
            }
            if (g_hero.on_no_walk_moby) {
                rate = 0.0044f;
            } else if (g_hero.jump_blocked_ahead) {
                rate = PAL_ACCEL(PER_SEC_SQ(2));
            } else {
                rate = PAL_ACCEL(PER_SEC_SQ(8));
            }
        }
        if (g_hero.jump_from_ice && g_hero.on_ice_ground) {
            rate = PAL_ACCEL(PER_SEC_SQ(0.5f));
            if (g_hero.stick_magnitude > 0.9f) {
                BuildOffsetVectorPair(probe_start, probe_end, 0, 0.5f, -1.5f);
                probe_start[0] += FastCos(g_hero.motion.move_yaw) * 0.7f;
                probe_start[1] += FastSin(g_hero.motion.move_yaw) * 0.7f;
                probe_end[0] += FastCos(g_hero.motion.move_yaw) * 0.7f;
                probe_end[1] += FastSin(g_hero.motion.move_yaw) * 0.7f;
                if (CollLine(probe_start, probe_end, 2, 0, 0) && GetCollHitMaterial() != 7) {
                    g_hero.target_speed = PAL_SPEED(PER_SEC(5));
                    rate = PAL_ACCEL(PER_SEC_SQ(10));
                }
            }
            if (g_hero.state.current == HERO_STATE_HELI_JUMP) {
                hero_resolve_stick_direction(0, PAL_SPEED(PER_SEC(2.5f)));
                rate = PAL_ACCEL(PER_SEC_SQ(3));
            }
            if (g_hero.ground_slope > DEG_PER_SEC(900)) {
                g_hero.target_speed = 0.0f;
                rate = g_hero.ground_slope * PAL_ACCEL(0.0031830983f);
            }
        }
        ApproachHeroVelocity(rate);
    }
}
