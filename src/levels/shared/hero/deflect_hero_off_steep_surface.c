#include "common.h"
#include "units.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/collision.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/camera.h"
#include "game/gameplay.h"

extern CollisionHit g_collision_hit_l00;
/* Called as (vector, flag, x, y, z); declared with the flag last so the EE passes the
 * floats in f12-f14 and the flag in a1. */
extern void hero_build_relative_point(Vec4f *, float, float, float, int);
/* While the hero moves, casts two short rays ahead of it (along its velocity, or along
 * the direction at +0x0 when nearly still or when forced): one from a point at the mode's
 * height, one from 0.3 of it reaching 1.4 times as far.  A slope of at least 50 degrees
 * under the first ray, or collision type 8 or 12 under the second, records the hit's word
 * at +0x18 in +0x270 and removes the part of the velocity at +0xF0 that runs into the
 * flattened surface normal. */
/* Looks ahead of the moving hero for a steep wall and removes the speed that would push into it. */
void DeflectHeroOffSteepSurface(int force)
{
    Vec4f upper;
    Vec4f upperEnd;
    Vec4f lower;
    Vec4f lowerEnd;
    float height;
    float reach;
    float slope;
    float dot;
    int type;
    if (cam_get_view_space_vector_length((Vec4f *)g_hero.motion.velocity) < 0.0016666668f)
        return;
    height = 0.37f;
    reach = 0.5f;
    if ((unsigned int)(g_hero.state.control_mode - 17) < 2) {
        height = 0.0f;
        reach = 0.7f;
    } else if (g_hero.vehicle_mode == HERO_AS_CLANK) {
        height = 0.35f;
        reach = 0.27f;
    }
    hero_build_relative_point(&upper, 0.0f, 0.0f, height, 1);
    hero_build_relative_point(&lower, 0.0f, 0.0f, height * 0.3f, 1);
    if (force || vec_length_xy((Vec4f *)g_hero.motion.velocity) < 0.01f) {
        vec_scale_to_length(&upperEnd, (Vec4f *)g_hero.rot_matrix, reach);
        vec_scale_to_length(&lowerEnd, (Vec4f *)g_hero.rot_matrix, reach * 1.4f);
    } else {
        cam_set_view_space_height(&upperEnd, (Vec4f *)g_hero.motion.velocity, 0.0f);
        vec_scale_to_length(&upperEnd, &upperEnd, reach);
        FastVecScale(&lowerEnd, &upperEnd, 1.4f);
    }
    type = -1;
    FastVecAdd(&upperEnd, &upperEnd, &upper);
    FastVecAdd(&lowerEnd, &lowerEnd, &lower);
    if (CollLine(&lower, &lowerEnd, 2, (s32)g_hero.moby, 0) && g_collision_hit_l00.surface > 0)
        type = GetCollHitMaterial();
    slope = 0.0f;
    if (CollLine(&upper, &upperEnd, 2, (s32)g_hero.moby, 0) && g_collision_hit_l00.surface > 0)
        slope = cam_get_view_space_angle((Vec4f *)&g_collision_hit_l00.normal);
    if (slope >= DEG(50) || type == 8 || type == 12) {
        g_hero.moby_ahead = g_collision_hit_l00.moby;
        cam_set_view_space_height((Vec4f *)&g_collision_hit_l00.normal, (Vec4f *)&g_collision_hit_l00.normal, 0.0f);
        vec_scale_to_length((Vec4f *)&g_collision_hit_l00.normal, (Vec4f *)&g_collision_hit_l00.normal, 1.0f);
        dot = FastVecDot((Vec4f *)&g_collision_hit_l00.normal, (Vec4f *)g_hero.motion.velocity);
        if (dot < 0.0f) {
            FastVecScale((Vec4f *)&g_collision_hit_l00.normal, (Vec4f *)&g_collision_hit_l00.normal, -dot);
            FastVecAdd((Vec4f *)g_hero.motion.velocity, (Vec4f *)g_hero.motion.velocity, (Vec4f *)&g_collision_hit_l00.normal);
        }
    }
}
