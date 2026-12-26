#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/camera.h"
#include "game/hero.h"
#include "enums/hero_state.h"
#include "structs/camera.h"

extern f32 ApproachValue(void *value, float target, float step);
extern float FastDiffRots(float, float);
extern float fast_subtract_rotations(float, float);

#include "structs/hero.h"
#include "structs/vector.h"
extern int g_hero_l07_lock_flag MACRO_ADDR;
extern float g_hero_speed_scale MACRO_ADDR;
extern CameraSystem g_camera_l07_state;
extern void hero_approach_velocity_pal(float);
extern float math_approach_with_velocity(float *, float *, int, float, float, float, float);

/* Update directional movement, including the state-44 yaw spring.
 * Shares the resident views and locomotion arms with UpdateHeroVelocityForState. */
void UpdateHeroVelocityForStateWithYawSpring_pal(void)
{
    union { VecQuad q; float f[3]; } local;
    float smoothed;
    float old_heading;
    int state = g_hero.state.current;

    if (state == HERO_STATE_PACK_JUMP) {
        hero_build_move_impulse(0.7f, 0.0f);
        qcopy((VecQuad *)g_hero.motion.momentum, (VecQuad *)g_hero.move_impulse);
        g_hero.ground_speed = g_hero.motion.flat_speed;
    } else if (state == HERO_STATE_PACK_LONG_JUMP) {
        float speed;
        Hero *hero = &g_hero;
        if (g_hero.state_timer > 45) {
            ApproachValue(&g_hero.jump_gravity, PAL_ACCEL(PER_SEC_SQ(25)), PAL_ACCEL(PER_SEC_SQ(7)));
        }
        if (g_hero.state_timer <= 45) speed = g_hero.long_jump_speed;
        else speed = PAL_SPEED(PER_SEC(3.5f));
        hero->target_speed = speed;
        hero_approach_speed(0.0176f, PAL_ACCEL(0.0125f));
        cam_set_view_space_vector_length((VecQuad *)g_hero.motion.velocity, (VecQuad *)g_hero.motion.velocity, 0.0f);
        cam_offset_point_by_side_direction((VecQuad *)((VecQuad *)g_hero.motion.velocity), (VecQuad *)((VecQuad *)g_hero.motion.velocity), g_hero.ground_speed);
    } else if (state == HERO_STATE_LEDGE_JUMP) {
        if (g_hero.state_timer > 33) {
            hero_steer_heading(0, PAL_ACCEL(0.04f), PAL_ACCEL(0.2f), 0.30019668f);
            hero_approach_velocity_pal(PAL_ACCEL(PER_SEC_SQ(20)));
        }
        if (13.0f <= g_hero.anim_frame && g_hero.anim_frame <= 30.0f) {
            if (27.0f < g_hero.anim_frame)
                ApproachValue(&g_hero.ledge_jump_speed, 0.0f, PAL_ACCEL(PER_SEC_SQ(8)));
            else ApproachValue(&g_hero.ledge_jump_speed, PAL_SPEED(PER_SEC(2)), PAL_ACCEL(PER_SEC_SQ(8)));
        }
        local.f[0] = g_hero.ledge_jump_speed;
        local.f[1] = 0.0f;
        local.f[2] = FastVecDot((VecQuad *)g_hero.motion.velocity, &g_hero.rot_matrix[8]);
        matrix_mul_vec3((VecQuad *)g_hero.motion.velocity, &local, ((Hero *)&g_hero));
    } else if (state == HERO_STATE_HIGH_JUMP) {
        g_hero.motion.move_yaw = g_hero.takeoff_yaw;
        qcopy((VecQuad *)g_hero.motion.move_dir, (VecQuad *)g_hero.takeoff_forward);
        hero_steer_heading(0, PAL_ACCEL(0.04f), PAL_ACCEL(0.2f), 0.13962635f);
        if (g_hero.high_jump_dir != 3) g_hero.ground_speed = g_hero.air_target_speed;
        else g_hero.ground_speed = 0.0f;
        if (g_hero.high_jump_strafes != 0) {
            float rate = g_hero.stick_magnitude * PAL_SPEED(PER_SEC(5));
            if (rate < PAL_SPEED(PER_SEC(2))) rate = PAL_SPEED(PER_SEC(2));
            ApproachValue(&g_hero.high_jump_drift_speed, rate, PAL_ACCEL(PER_SEC_SQ(37)));
            g_hero.ground_speed = g_hero.motion.flat_speed;
        } else {
            if (g_hero.past_jump_apex != 0 && g_hero.past_apex_frames <= 9)
                ApproachValue(&g_hero.high_jump_drift_speed, 0.0f, PAL_ACCEL(PER_SEC_SQ(8)));
            else ApproachValue(&g_hero.high_jump_drift_speed, 0.084f, PAL_ACCEL(PER_SEC_SQ(8)));
        }
        if (g_hero.gravity_mode == HERO_GRAVITY_WORLD_DOWN) {
            ((float *)(VecQuad *)g_hero.motion.velocity)[0] = FastCos(g_hero.high_jump_drift_yaw);
            ((float *)(VecQuad *)g_hero.motion.velocity)[0] *= g_hero.high_jump_drift_speed;
            ((float *)(VecQuad *)g_hero.motion.velocity)[1] = FastSin(g_hero.high_jump_drift_yaw);
            ((float *)(VecQuad *)g_hero.motion.velocity)[1] *= g_hero.high_jump_drift_speed;
        } else {
            cam_set_view_space_vector_length(&local, (VecQuad *)g_hero.high_jump_dir_vec, g_hero.high_jump_drift_speed);
            cam_set_view_space_height(&local.q, &local.q, 0.0f);
            cam_set_view_space_vector_length((VecQuad *)g_hero.motion.velocity, (VecQuad *)g_hero.motion.velocity, 0.0f);
            FastVecAdd((VecQuad *)g_hero.motion.velocity, (VecQuad *)g_hero.motion.velocity, &local);
        }
        if (g_hero.gravity_mode == HERO_GRAVITY_WORLD_DOWN && g_hero.high_jump_strafes == 0) {
            float angle = FastDiffRots(g_hero.takeoff_yaw, g_hero.high_jump_drift_yaw);
            float cosine = FastSin(angle);
            float amount = g_hero.air_target_speed * cosine;
            float component = FastCos(g_hero.takeoff_yaw);
            ((float *)(VecQuad *)g_hero.motion.velocity)[0] += component * amount;
            component = FastSin(g_hero.takeoff_yaw);
            ((float *)(VecQuad *)g_hero.motion.velocity)[1] += component * amount;
        }
        hero_build_move_impulse(0.7f, 0.0f);
        qcopy((VecQuad *)g_hero.motion.momentum, (VecQuad *)g_hero.move_impulse);
    } else if (state == HERO_STATE_WALL_JUMP) {
        g_hero.motion.move_yaw = ((float *)(VecQuad *)g_hero.wall_jump_plane)[3];
        qcopy((VecQuad *)g_hero.motion.move_dir, (VecQuad *)g_hero.wall_jump_plane);
        if (g_hero.state_timer > 7) hero_steer_heading(-1, PAL_ACCEL(0.042f), PAL_ACCEL(0.2f), PAL_SPEED(PER_SEC(DEG(680))));
        if (g_hero.state_timer > 6) {
            if (g_hero.magnet_mode == 0) {
                ((float *)(VecQuad *)g_hero.motion.velocity)[0] = FastCos(g_hero.motion.move_yaw);
                ((float *)(VecQuad *)g_hero.motion.velocity)[0] *= PAL_SPEED(PER_SEC(4.9f));
                ((float *)(VecQuad *)g_hero.motion.velocity)[1] = FastSin(g_hero.motion.move_yaw);
                ((float *)(VecQuad *)g_hero.motion.velocity)[1] *= PAL_SPEED(PER_SEC(4.9f));
            } else {
                cam_set_view_space_vector_length((VecQuad *)g_hero.motion.velocity, (VecQuad *)g_hero.motion.velocity, 0.0f);
                vec_scale_to_length(&local, (VecQuad *)g_hero.motion.move_dir, PAL_SPEED(PER_SEC(4.9f)));
                FastVecAdd((VecQuad *)g_hero.motion.velocity, (VecQuad *)g_hero.motion.velocity, &local);
            }
        }
        g_hero.ground_speed = g_hero.motion.flat_speed;
    } else if (state == HERO_STATE_BOUNCE_JUMP && g_hero_l07_lock_flag == 0) {
        hero_steer_heading(0, PAL_ACCEL(0.04f), PAL_ACCEL(0.2f), g_hero.air_turn_rate);
        g_hero.ground_speed = 0.0f;
    } else {
        if (g_hero.state.current == HERO_STATE_GRAPPLE_SWING_FALL) {
            float angle = g_hero.motion.rot[2];
            float delta;
            g_hero.motion.yaw_error = math_approach_with_velocity(&angle, &g_hero.motion.yaw_rate, 0,
                g_hero.motion.move_yaw, 0.02592f, PAL_ACCEL(0.2f), 0.14660768f);
            delta = fast_subtract_rotations(angle, g_hero.motion.rot[2]);
            hero_start_pose_offset(0.0f, 0.0f, delta);
        } else {
            old_heading = g_hero.motion.move_yaw;
            qcopy(&local, (VecQuad *)g_hero.motion.move_dir);
            if (g_hero.locked_on != 0) {
                g_hero.motion.move_yaw = g_camera_l07_state.rot[2];
                qcopy((VecQuad *)g_hero.motion.move_dir, g_camera_l07_state.matrix[0]);
            }
            hero_steer_heading(0, PAL_ACCEL(0.04f), PAL_ACCEL(0.2f), g_hero.air_turn_rate);
            if (g_hero.locked_on != 0) {
                g_hero.lock_yaw = old_heading;
                qcopy((VecQuad *)g_hero.lock_dir, &local);
                g_hero.motion.move_yaw = old_heading;
                qcopy((VecQuad *)g_hero.motion.move_dir, (VecQuad *)g_hero.lock_dir);
            }
        }
        hero_build_move_impulse(0.7f, 0.0f);
        qcopy((VecQuad *)g_hero.motion.momentum, (VecQuad *)g_hero.move_impulse);
        {
            float damping = PAL_ACCEL(PER_SEC_SQ(20));
            if (g_hero.target_speed < g_hero_speed_scale * 0.004f) {
                if (g_hero.state.control_mode == HERO_MODE_FALL) {
                    float rate = g_hero.stickless_decel;
                    smoothed = cam_get_view_space_vector_length((char *)(VecQuad *)g_hero.motion.velocity);
                    ApproachValue(&smoothed, 0.0f, rate);
                    cam_set_view_space_vector_length((VecQuad *)g_hero.motion.velocity, (VecQuad *)g_hero.motion.velocity, smoothed);
                    return;
                }
                if (g_hero.on_no_walk_moby != 0) damping = 0.0044f;
                else if (g_hero.jump_blocked_ahead != 0) damping = PAL_ACCEL(PER_SEC_SQ(2));
                else damping = PAL_ACCEL(PER_SEC_SQ(8));
            }
            hero_approach_velocity_pal(damping);
        }
    }
}
