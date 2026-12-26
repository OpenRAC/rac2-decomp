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

/* Eases the hero's position toward its goal unless the lock at +0x34E is held: in vector
 * mode (+0x22C3) the vector at +0x80 follows the one at +0x2D0 while +0x31C is negative,
 * in scalar mode its z follows +0x318 while below it.  Within one step of the goal (the
 * difference below the step from +0xF0 plus 0.01) it snaps there instead when easing is
 * off (+0x287 clear) or the anchor at +0x240 is more than half of +0x264 away; with the
 * lock held or the goal passed, the easing rate at +0x344 is cleared. */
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
