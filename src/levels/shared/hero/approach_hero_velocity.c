#include "common.h"
#include "structs/hero.h"

typedef int Quad __attribute__((mode(TI)));



extern float FastCos(float);
extern float FastSin(float);
extern float vec_length_xy(void *);
extern float cam_get_view_space_vector_length(void *);
extern float FastVecDot(void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void vec_set_length_xy(void *, void *, float);
extern void vec_scale_to_length(void *, void *, float);
extern void cam_set_view_space_height(void *, void *, float);
extern void cam_set_view_space_vector_length(void *, void *, float);
extern float hero_get_speed_along_forward(void *);

/* Moves the hero's velocity toward the requested one, accelerating harder when reversing. */
void ApproachHeroVelocity(float rate)
{
    float wanted_vel[4] __attribute__((aligned(16)));
    float target_copy[4] __attribute__((aligned(16)));
    float flat_vel[4] __attribute__((aligned(16)));
    float angle, speed, dot, wanted_len, current_len;

    switch (g_hero.gravity_mode) {
    case HERO_GRAVITY_WORLD_DOWN:
        angle = g_hero.motion.move_yaw;
        speed = g_hero.target_speed;
        if (g_hero.state.control_mode == HERO_MODE_JUMP && g_hero.jump_blocked_ahead && g_hero.wall_hit)
            speed = 0.0833333358f;
        if (g_hero.on_no_walk_moby && g_hero.state.current == HERO_STATE_DOUBLE_JUMP && speed > 0.0166666675f)
            speed = 0.0166666675f;
        wanted_vel[0] = FastCos(angle) * speed;
        wanted_vel[1] = FastSin(angle) * speed;
        wanted_vel[2] = g_hero.motion.velocity[2];
        dot = -(g_hero.motion.velocity[0] * wanted_vel[0] + g_hero.motion.velocity[1] * wanted_vel[1]);
        wanted_len = vec_length_xy(wanted_vel);
        current_len = vec_length_xy(g_hero.motion.velocity);
        if (wanted_len == 0.0f || current_len == 0.0f) {
            dot = 0.0f;
        } else {
            dot /= wanted_len;
            dot /= current_len;
        }
        dot += 1.0f;
        dot *= 1.5f;
        if (dot > 3.0f)
            dot = 3.0f;
        if (dot < 1.0f)
            dot = 1.0f;
        rate *= dot;
        FastVecSub(wanted_vel, wanted_vel, g_hero.motion.velocity);
        if (vec_length_xy(wanted_vel) > rate)
            vec_set_length_xy(wanted_vel, wanted_vel, rate);
        FastVecAdd(g_hero.motion.velocity, g_hero.motion.velocity, wanted_vel);
        qcopy(g_hero.motion.resolved_velocity_xy, g_hero.motion.velocity);
        *(Quad *)target_copy = *(Quad *)g_hero.move_impulse;
        g_hero.ground_speed = g_hero.motion.forward_speed - hero_get_speed_along_forward(target_copy);
        if (g_hero.locked_on)
            g_hero.ground_speed = g_hero.motion.flat_speed;
        break;
    case HERO_GRAVITY_OPPOSITE_GROUND_NORMAL:
    case HERO_GRAVITY_TOWARD_REFERENCE_POINT:
        *(Quad *)target_copy = *(Quad *)g_hero.motion.move_dir;
        speed = g_hero.target_speed;
        cam_set_view_space_height(wanted_vel, target_copy, 0.0f);
        vec_scale_to_length(wanted_vel, wanted_vel, speed);
        cam_set_view_space_height(flat_vel, g_hero.motion.velocity, 0.0f);
        dot = -FastVecDot(flat_vel, wanted_vel);
        wanted_len = cam_get_view_space_vector_length(wanted_vel);
        current_len = cam_get_view_space_vector_length(g_hero.motion.velocity);
        if (wanted_len == 0.0f || current_len == 0.0f) {
            dot = 0.0f;
        } else {
            dot /= wanted_len;
            dot /= current_len;
        }
        dot += 1.0f;
        dot *= 1.5f;
        if (dot > 3.0f)
            dot = 3.0f;
        if (dot < 1.0f)
            dot = 1.0f;
        rate *= dot;
        FastVecSub(wanted_vel, wanted_vel, g_hero.motion.velocity);
        cam_set_view_space_height(wanted_vel, wanted_vel, 0.0f);
        if (cam_get_view_space_vector_length(wanted_vel) > rate)
            cam_set_view_space_vector_length(wanted_vel, wanted_vel, rate);
        FastVecAdd(g_hero.motion.velocity, g_hero.motion.velocity, wanted_vel);
        g_hero.ground_speed = g_hero.motion.forward_speed;
        if (g_hero.locked_on)
            g_hero.ground_speed = g_hero.motion.flat_speed;
        break;
    }
}
