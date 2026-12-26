#include "common.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/hero.h"
#include "game/camera.h"
#include "game/math.h"
#include "structs/camera.h"

extern int g_hero_input_lock MACRO_ADDR;
extern float g_hero_l01_speed_threshold MACRO_ADDR;
extern CameraSystem g_camera_l01_state;

/* Update directional movement for the active player locomotion state. */
void UpdateHeroVelocityForState(void)
{
    union { VecQuad q; float f[4]; } local;
    float smoothed;
    float oldHeading;
    int state = g_hero.state.current;

    if (state == 10) {
        hero_build_move_impulse(0.7f, 0.0f);
        qcopy((VecQuad *)g_hero.motion.momentum, (VecQuad *)g_hero.move_impulse);
        g_hero.ground_speed = g_hero.motion.flat_speed;
    } else if (state == 16) {
        float speed;
        Hero *hero = &g_hero;
        if (g_hero.state_timer > 54) {
            ApproachValue((float *)(&g_hero.jump_gravity), 0.0069444445f, 0.0019444445f);
        }
        if (g_hero.state_timer <= 54) speed = g_hero.long_jump_speed;
        else speed = 0.058333337f;
        hero->target_speed = speed;
        hero_approach_speed(0.012222223f, 0.0125f);
        cam_set_view_space_vector_length((VecQuad *)g_hero.motion.velocity, (VecQuad *)g_hero.motion.velocity, 0.0f);
        cam_offset_point_by_side_direction((VecQuad *)((VecQuad *)g_hero.motion.velocity), (VecQuad *)((VecQuad *)g_hero.motion.velocity), g_hero.ground_speed);
    } else if (state == 27) {
        if (g_hero.state_timer > 40) {
            hero_steer_heading(0, 0.04f, 0.2f, 0.250163913f);
            hero_approach_velocity(0.0055555557f);
        }
        if (13.0f <= g_hero.anim_frame && g_hero.anim_frame <= 30.0f) {
            if (27.0f < g_hero.anim_frame)
                ApproachValue((float *)(&g_hero.ledge_jump_speed), 0.0f, 0.0022222223f);
            else ApproachValue((float *)(&g_hero.ledge_jump_speed), 0.033333335f, 0.0022222223f);
        }
        local.f[0] = g_hero.ledge_jump_speed;
        local.f[1] = 0.0f;
        local.f[2] = FastVecDot((VecQuad *)g_hero.motion.velocity, &g_hero.rot_matrix[8]);
        matrix_mul_vec3((VecQuad *)g_hero.motion.velocity, &local, ((Hero *)&g_hero));
    } else if (state == 11) {
        g_hero.motion.move_yaw = g_hero.takeoff_yaw;
        qcopy((VecQuad *)g_hero.motion.move_dir, (VecQuad *)g_hero.takeoff_forward);
        hero_steer_heading(0, 0.04f, 0.2f, 0.11635530f);
        if (g_hero.high_jump_dir != 3) g_hero.ground_speed = g_hero.air_target_speed;
        else g_hero.ground_speed = 0.0f;
        if (g_hero.high_jump_strafes != 0) {
            float rate = g_hero.stick_magnitude * 0.083333336f;
            if (rate < 0.033333335f) rate = 0.033333335f;
            ApproachValue((float *)(&g_hero.high_jump_drift_speed), rate, 0.010277778f);
            g_hero.ground_speed = g_hero.motion.flat_speed;
        } else {
            if (g_hero.past_jump_apex != 0 && g_hero.past_apex_frames <= 11)
                ApproachValue((float *)(&g_hero.high_jump_drift_speed), 0.0f, 0.0022222223f);
            else ApproachValue((float *)(&g_hero.high_jump_drift_speed), 0.07f, 0.0022222223f);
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
    } else if (state == 17) {
        g_hero.motion.move_yaw = ((float *)(VecQuad *)g_hero.wall_jump_plane)[3];
        qcopy((VecQuad *)g_hero.motion.move_dir, (VecQuad *)g_hero.wall_jump_plane);
        if (g_hero.state_timer > 9) hero_steer_heading(-1, 0.042f, 0.2f, 0.19780402f);
        if (g_hero.state_timer > 8) {
            if (g_hero.magnet_mode == 0) {
                ((float *)(VecQuad *)g_hero.motion.velocity)[0] = FastCos(g_hero.motion.move_yaw);
                ((float *)(VecQuad *)g_hero.motion.velocity)[0] *= 0.08166667f;
                ((float *)(VecQuad *)g_hero.motion.velocity)[1] = FastSin(g_hero.motion.move_yaw);
                ((float *)(VecQuad *)g_hero.motion.velocity)[1] *= 0.08166667f;
            } else {
                cam_set_view_space_vector_length((VecQuad *)g_hero.motion.velocity, (VecQuad *)g_hero.motion.velocity, 0.0f);
                vec_scale_to_length(&local, (VecQuad *)g_hero.motion.move_dir, 0.08166667f);
                FastVecAdd((VecQuad *)g_hero.motion.velocity, (VecQuad *)g_hero.motion.velocity, &local);
            }
        }
        g_hero.ground_speed = g_hero.motion.flat_speed;
    } else if (state == 129 && g_hero_input_lock == 0) {
        hero_steer_heading(0, 0.04f, 0.2f, g_hero.air_turn_rate);
        g_hero.ground_speed = 0.0f;
    } else {
        oldHeading = g_hero.motion.move_yaw;
        qcopy(&local, (VecQuad *)g_hero.motion.move_dir);
        if (g_hero.locked_on != 0) {
            g_hero.motion.move_yaw = g_camera_l01_state.rot[2];
            qcopy((VecQuad *)g_hero.motion.move_dir, g_camera_l01_state.matrix[0]);
        }
        hero_steer_heading(0, 0.04f, 0.2f, g_hero.air_turn_rate);
        if (g_hero.locked_on != 0) {
            g_hero.lock_yaw = oldHeading;
            qcopy((VecQuad *)g_hero.lock_dir, &local);
            g_hero.motion.move_yaw = oldHeading;
            qcopy((VecQuad *)g_hero.motion.move_dir, (VecQuad *)g_hero.lock_dir);
        }
        hero_build_move_impulse(0.7f, 0.0f);
        qcopy((VecQuad *)g_hero.motion.momentum, (VecQuad *)g_hero.move_impulse);
        {
            float damping = 0.0055555557f;
            if (g_hero.target_speed < g_hero_l01_speed_threshold * 0.00333333365f) {
                if (g_hero.state.control_mode == HERO_MODE_FALL) {
                    float rate = g_hero.stickless_decel;
                    smoothed = cam_get_view_space_vector_length((char *)(VecQuad *)g_hero.motion.velocity);
                    ApproachValue(&smoothed, 0.0f, rate);
                    cam_set_view_space_vector_length((VecQuad *)g_hero.motion.velocity, (VecQuad *)g_hero.motion.velocity, smoothed);
                    return;
                }
                if (g_hero.on_no_walk_moby != 0) damping = 0.00305555575f;
                else if (g_hero.jump_blocked_ahead != 0) damping = 0.00055555557f;
                else damping = 0.0022222223f;
            }
            hero_approach_velocity(damping);
        }
    }
}
