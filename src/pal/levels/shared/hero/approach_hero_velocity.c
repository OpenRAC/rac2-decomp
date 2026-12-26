#include "include_asm.h"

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
void ApproachHeroVelocity_pal(float rate)
{
    float v[4] __attribute__((aligned(16)));
    float t[4] __attribute__((aligned(16)));
    float u[4] __attribute__((aligned(16)));
    float angle, speed, dot, len, velLen;

    switch (g_hero.gravity_mode) {
    case HERO_GRAVITY_WORLD_DOWN:
        angle = g_hero.motion.move_yaw;
        speed = g_hero.target_speed;
        if (g_hero.state.control_mode == HERO_MODE_JUMP && g_hero.jump_blocked_ahead && g_hero.wall_hit)
            speed = 0.10000001f;
        if (g_hero.on_no_walk_moby && g_hero.state.current == HERO_STATE_DOUBLE_JUMP && speed > 0.020000001f)
            speed = 0.020000001f;
        v[0] = FastCos(angle) * speed;
        v[1] = FastSin(angle) * speed;
        v[2] = g_hero.motion.velocity[2];
        dot = -(g_hero.motion.velocity[0] * v[0] + g_hero.motion.velocity[1] * v[1]);
        len = vec_length_xy(v);
        velLen = vec_length_xy((g_hero.motion.velocity));
        if (len == 0.0f || velLen == 0.0f) {
            dot = 0.0f;
        } else {
            dot /= len;
            dot /= velLen;
        }
        dot += 1.0f;
        dot *= 1.5f;
        if (dot > 3.0f)
            dot = 3.0f;
        if (dot < 1.0f)
            dot = 1.0f;
        rate *= dot;
        FastVecSub(v, v, (g_hero.motion.velocity));
        if (vec_length_xy(v) > rate)
            vec_set_length_xy(v, v, rate);
        FastVecAdd((g_hero.motion.velocity), (g_hero.motion.velocity), v);
        qcopy((g_hero.motion.resolved_velocity_xy), (g_hero.motion.velocity));
        *(Quad *)t = *(Quad *)(g_hero.move_impulse);
        g_hero.ground_speed = g_hero.motion.forward_speed - hero_get_speed_along_forward(t);
        if (g_hero.locked_on)
            g_hero.ground_speed = g_hero.motion.flat_speed;
        break;
    case HERO_GRAVITY_OPPOSITE_GROUND_NORMAL:
    case HERO_GRAVITY_TOWARD_REFERENCE_POINT:
        *(Quad *)t = *(Quad *)(g_hero.motion.move_dir);
        speed = g_hero.target_speed;
        cam_set_view_space_height(v, t, 0.0f);
        vec_scale_to_length(v, v, speed);
        cam_set_view_space_height(u, (g_hero.motion.velocity), 0.0f);
        dot = -FastVecDot(u, v);
        len = cam_get_view_space_vector_length(v);
        velLen = cam_get_view_space_vector_length((g_hero.motion.velocity));
        if (len == 0.0f || velLen == 0.0f) {
            dot = 0.0f;
        } else {
            dot /= len;
            dot /= velLen;
        }
        dot += 1.0f;
        dot *= 1.5f;
        if (dot > 3.0f)
            dot = 3.0f;
        if (dot < 1.0f)
            dot = 1.0f;
        rate *= dot;
        FastVecSub(v, v, (g_hero.motion.velocity));
        cam_set_view_space_height(v, v, 0.0f);
        if (cam_get_view_space_vector_length(v) > rate)
            cam_set_view_space_vector_length(v, v, rate);
        FastVecAdd((g_hero.motion.velocity), (g_hero.motion.velocity), v);
        g_hero.ground_speed = g_hero.motion.forward_speed;
        if (g_hero.locked_on)
            g_hero.ground_speed = g_hero.motion.flat_speed;
        break;
    }
}
