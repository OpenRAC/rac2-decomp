#include "common.h"
#include "structs/collision.h"
#include "units.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/camera.h"
#include "game/math.h"


extern CollisionHit g_collision_hit_l00;

/* Solve the forward collision time for each of the resident movement modes. */
/* Works out how long the hero can keep moving before it hits the ground or a wall, for each way of moving. */
float hero_find_collision_time_l00(float time, float acceleration, float height)
{
    float end[4], direction[4], curve[4], start[4];
    float root0a, root0b, root1a, root1b, root2a, root2b;
    float speed, position;
    switch (g_hero.gravity_mode) {
    case HERO_GRAVITY_WORLD_DOWN: {
        float half;
        if (height < 0.0f) {
            HeroMotion *pos = &g_hero.motion;
            FastVecScale(end, g_hero.motion.velocity, time);
            end[2] -= (time * time + time) * (acceleration * 0.5f);
            FastVecAdd(end, end, pos);
            vec_copy(direction, &g_hero.motion);
            coll_push_vector_from_negative_axes(direction, end);
            qcopy(direction, pos);
            if (CollLine(direction, end, 0x22, 0, 0)) {
                if (cam_get_view_space_angle(g_collision_hit_l00.normal.i) <= DEG(50))
                    height = g_collision_hit_l00.point.f[2];
            }
        }
        if (height > 0.0f) {
            half = acceleration * -0.5f;
            if (math_solve_quadratic(&root0a, &root0b, half,
                    g_hero.motion.velocity[2] - half,
                    g_hero.motion.pos[2] - height) > 0
                    && root0a > 0.0f)
                return root0a;
        }
        break;
    } case HERO_GRAVITY_OPPOSITE_GROUND_NORMAL: {
        float half;
        char *velocity;
        char *pos;
        qcopy(direction, g_hero.ground_normal);
        velocity = g_hero.motion.velocity;
        vec_scale_to_length(direction, direction, acceleration);
        pos = &g_hero.motion;
        FastVecScale(direction, direction, -1.0f);
        FastVecScale(end, velocity, time);
        FastVecScale(curve, direction, (time * time + time) * (acceleration * 0.5f));
        FastVecAdd(end, curve, end);
        FastVecAdd(end, pos, end);
        vec_copy(start, (pos));
        coll_push_vector_from_negative_axes(start, end);
        if (CollLine(pos, end, 0x22, 0, 0)) {
            half = acceleration * -0.5f;
            speed = cam_get_view_space_height(velocity) - half;
            position = cam_get_view_space_height(pos);
            position -= cam_get_view_space_height(g_collision_hit_l00.point.i);
            if (math_solve_quadratic(&root1a, &root1b, half, speed, position) > 0
                    && root1a > 0.0f)
                return root1a;
        }
        break;
    } case HERO_GRAVITY_TOWARD_REFERENCE_POINT: {
        float half;
        char *velocity = g_hero.motion.velocity;
        char *pos = &g_hero.motion;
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
        if (CollLine(pos, end, 0x22, 0, 0)) {
            half = acceleration * -0.5f;
            speed = cam_get_view_space_height(velocity) - half;
            position = cam_get_view_space_height(pos);
            position -= cam_get_view_space_height(g_collision_hit_l00.point.i);
            if (math_solve_quadratic(&root2a, &root2b, half, speed, position) > 0
                    && root2a > 0.0f)
                return root2a;
        }
        break;
    } }
    return time;
}
