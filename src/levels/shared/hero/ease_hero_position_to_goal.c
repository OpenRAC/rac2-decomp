#include "common.h"
#include "units.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/camera.h"

extern float vec_spring_to_target(Vec4f *, Vec4f *, float *, float, float, float);
/* Declared with the EE's independent bank order (a0, f12, a1, f13-f15), as in
 * src/game/enemies/robot_update.c: the value, the target, the rate, then the three gains. */
extern float math_spring_float_to_goal(float *, float, float *, float, float, float);

/* Slides the hero smoothly to its wanted spot, or jumps straight there when it is very close. */
void EaseHeroPositionToGoal(void)
{
    float d;

    if (g_hero.gravity_mode != HERO_GRAVITY_WORLD_DOWN) {
        if (g_hero.air_frames == 0 && g_hero.ground_distance < 0.0f) {
            d = math_fabs(g_hero.ground_distance);
            if (d < math_fabs(cam_get_view_space_height((Vec4f *)g_hero.motion.velocity)) + 0.01f) {
                if (g_hero.wall_hit == 0
                    || vec_distance_xy((Vec4f *)g_hero.wall_contact_point, (Vec4f *)g_hero.motion.pos) > g_hero.capsule_radius * 0.5f) {
                    qcopy((Vec4f *)g_hero.motion.pos, (Vec4f *)g_hero.ground_point);
                    return;
                }
                vec_spring_to_target((Vec4f *)g_hero.motion.pos, (Vec4f *)g_hero.ground_point, &g_hero.ground_spring_velocity,
                              0.05f, 0.21f, PER_SEC(5));
            } else {
                vec_spring_to_target((Vec4f *)g_hero.motion.pos, (Vec4f *)g_hero.ground_point, &g_hero.ground_spring_velocity,
                              0.05f, 0.21f, PER_SEC(5));
            }
        } else {
            g_hero.ground_spring_velocity = 0.0f;
        }
    } else {
        if (g_hero.air_frames == 0 && g_hero.motion.pos[2] < g_hero.ground_z) {
            d = math_fabs(g_hero.motion.pos[2] - g_hero.ground_z);
            if (d < math_fabs(g_hero.motion.velocity[2]) + 0.01f) {
                if (g_hero.wall_hit == 0
                    || vec_distance_xy((Vec4f *)g_hero.wall_contact_point, (Vec4f *)g_hero.motion.pos) > g_hero.capsule_radius * 0.5f) {
                    g_hero.motion.pos[2] = g_hero.ground_z;
                    return;
                }
                math_spring_float_to_goal(&g_hero.motion.pos[2], g_hero.ground_z, &g_hero.ground_spring_velocity,
                              0.05f, 0.17f, PER_SEC(5));
            } else {
                if (g_hero.motion.resolved_velocity[2] < 0.0f) {
                    g_hero.motion.pos[2] -= g_hero.motion.resolved_velocity[2];
                    if (g_hero.ground_z < g_hero.motion.pos[2])
                        g_hero.motion.pos[2] = g_hero.ground_z;
                }
                math_spring_float_to_goal(&g_hero.motion.pos[2], g_hero.ground_z, &g_hero.ground_spring_velocity,
                              0.05f, 0.17f, PER_SEC(5));
            }
        } else {
            g_hero.ground_spring_velocity = 0.0f;
        }
    }
}
