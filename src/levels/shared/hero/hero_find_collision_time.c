#include "common.h"
#include "structs/hero.h"

extern void FastVecScale(void *, const void *, float);
extern void FastVecAdd(void *, const void *, const void *);
extern void FastVecSub(void *, const void *, const void *);
extern void vec_scale_to_length(void *, const void *, float);
extern void coll_push_vector_from_negative_axes(void *, void *);
extern int CollLine(void *, void *, int, void *, int);
extern float cam_get_view_space_angle(void *);
extern float cam_get_view_space_height(void *);
extern int math_solve_quadratic(float *, float *, float, float, float);
extern char g_hero_l00_velocity[];

extern char g_hero_l00_position[];
typedef int MotionQuad __attribute__((mode(TI)));

/* Solve the forward collision time for each of the resident movement modes. */
/* Works out how long the hero can keep moving before it hits the ground or a wall, for each way of moving. */
float hero_find_collision_time(float time, float acceleration, float height)
{
    float end[4], direction[4], curve[4], start[4];
    float root0a, root0b, root1a, root1b, root2a, root2b;
    float speed, position;
    Hero *state = &g_hero;
    switch (state->gravity_mode) {
    case HERO_GRAVITY_WORLD_DOWN: {
        float half;
        if (height < 0.0f) {
            char *pos = &state->motion;
            FastVecScale(end, state->motion.velocity, time);
            end[2] -= (time * time + time) * (acceleration * 0.5f);
            FastVecAdd(end, end, pos);
            *(MotionQuad *)direction = *(MotionQuad *)&state->motion;
            coll_push_vector_from_negative_axes(direction, end);
            qcopy(direction, pos);
            if (CollLine(direction, end, 0x22, 0, 0)) {
                if (cam_get_view_space_angle(g_hero_l00_velocity) <= 0.8726647f)
                    height = *(float *)(g_hero_l00_velocity - 0x18);
            }
        }
        if (height > 0.0f) {
            Hero *root = &g_hero;
            half = acceleration * -0.5f;
            if (math_solve_quadratic(&root0a, &root0b, half,
                    root->motion.velocity[2] - half,
                    root->motion.pos[2] - height) > 0
                    && root0a > 0.0f)
                return root0a;
        }
        break;
    } case HERO_GRAVITY_OPPOSITE_GROUND_NORMAL: {
        float half;
        char *velocity;
        char *pos;
        qcopy(direction, state->ground_normal);
        velocity = state->motion.velocity;
        vec_scale_to_length(direction, direction, acceleration);
        pos = &state->motion;
        FastVecScale(direction, direction, -1.0f);
        FastVecScale(end, velocity, time);
        FastVecScale(curve, direction, (time * time + time) * (acceleration * 0.5f));
        FastVecAdd(end, curve, end);
        FastVecAdd(end, pos, end);
        *(MotionQuad *)start = *(MotionQuad *)(pos);
        coll_push_vector_from_negative_axes(start, end);
        if (CollLine(pos, end, 0x22, 0, 0)) {
            half = acceleration * -0.5f;
            speed = cam_get_view_space_height(velocity) - half;
            position = cam_get_view_space_height(pos);
            position -= cam_get_view_space_height(g_hero_l00_position);
            if (math_solve_quadratic(&root1a, &root1b, half, speed, position) > 0
                    && root1a > 0.0f)
                return root1a;
        }
        break;
    } case HERO_GRAVITY_TOWARD_REFERENCE_POINT: {
        float half;
        char *velocity = state->motion.velocity;
        char *pos = &state->motion;
        curve[2] = 100.0f;
        curve[1] = 100.0f;
        curve[0] = 100.0f;
        FastVecSub(direction, pos, curve);
        vec_scale_to_length(direction, direction, acceleration);
        FastVecScale(direction, direction, -1.0f);
        FastVecScale(end, velocity, time);
        FastVecScale(curve, direction, (time * time + time) * (acceleration * 0.5f));
        FastVecAdd(end, curve, end);
        FastVecAdd(end, pos, end);
        *(MotionQuad *)start = *(MotionQuad *)(pos);
        coll_push_vector_from_negative_axes(start, end);
        if (CollLine(pos, end, 0x22, 0, 0)) {
            half = acceleration * -0.5f;
            speed = cam_get_view_space_height(velocity) - half;
            position = cam_get_view_space_height(pos);
            position -= cam_get_view_space_height(g_hero_l00_position);
            if (math_solve_quadratic(&root2a, &root2b, half, speed, position) > 0
                    && root2a > 0.0f)
                return root2a;
        }
        break;
    } }
    return time;
}
