#include "common.h"
#include "structs/collision.h"
#include "structs/hero.h"
#include "units.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/camera.h"
#include "game/math.h"


extern CollisionHit g_collision_hit_l01;

/* Solve the forward collision time for each of the resident movement modes. */
float hero_solve_fall_collision_time(float time, float acceleration, float height)
{
    float end[4], direction[4], curve[4], start[4];
    float root0a, root0b, root1a, root1b, root2a, root2b;
    float speed, position;
    Hero *state = (char *)&g_hero;
    switch (state->gravity_mode) {
    case 0: {
        float half;
        if (height < 0.0f) {
            char *pos = (u8 *)state + 0x80;
            FastVecScale(end, state->motion.velocity, time);
            end[2] -= (time * time + time) * (acceleration * 0.5f);
            FastVecAdd(end, end, pos);
            vec_copy(direction, state->motion.pos);
            coll_push_vector_from_negative_axes(direction, end);
            qcopy(direction, pos);
            if (CollLine(direction, end, 0x322, 0, 0)) {
                if (cam_get_view_space_angle((char *)g_collision_hit_l01.normal.i) <= DEG(50))
                    height = g_collision_hit_l01.point.f[2];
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
    } case 1: {
        float half;
        char *velocity;
        char *pos;
        qcopy(direction, state->ground_normal);
        velocity = (u8 *)state + 0xF0;
        vec_scale_to_length(direction, direction, acceleration);
        pos = (u8 *)state + 0x80;
        FastVecScale(direction, direction, -1.0f);
        FastVecScale(end, velocity, time);
        FastVecScale(curve, direction, (time * time + time) * (acceleration * 0.5f));
        FastVecAdd(end, curve, end);
        FastVecAdd(end, pos, end);
        vec_copy(start, (pos));
        coll_push_vector_from_negative_axes(start, end);
        if (CollLine(pos, end, 0x322, 0, 0)) {
            half = acceleration * -0.5f;
            speed = cam_get_view_space_height(velocity) - half;
            position = cam_get_view_space_height(pos);
            position -= cam_get_view_space_height((char *)g_collision_hit_l01.point.i);
            if (math_solve_quadratic(&root1a, &root1b, half, speed, position) > 0
                    && root1a > 0.0f)
                return root1a;
        }
        break;
    } case 2: {
        float half;
        char *velocity = (u8 *)state + 0xF0;
        char *pos = (u8 *)state + 0x80;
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
        vec_copy(start, (pos));
        coll_push_vector_from_negative_axes(start, end);
        if (CollLine(pos, end, 0x322, 0, 0)) {
            half = acceleration * -0.5f;
            speed = cam_get_view_space_height(velocity) - half;
            position = cam_get_view_space_height(pos);
            position -= cam_get_view_space_height((char *)g_collision_hit_l01.point.i);
            if (math_solve_quadratic(&root2a, &root2b, half, speed, position) > 0
                    && root2a > 0.0f)
                return root2a;
        }
        break;
    } }
    return time;
}
