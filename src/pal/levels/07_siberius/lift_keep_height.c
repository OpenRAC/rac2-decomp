#include "common.h"
#include "structs/cuboid.h"
#include "structs/moby_blocks.h"
#include "structs/camera.h"
#include "game/moby.h"
#include "game/math.h"
#include "vector_math.h"
#include "globals/shooter_mount_entry.h"

#include "pvars/simple_platform.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern Moby *g_moby_pool_start_l07[] __attribute__((sda));
extern Cuboid *g_cuboids_l07[] __attribute__((sda));
extern CameraSystem g_camera_l07;
extern f32 g_platform_height_tolerance __attribute__((sda));
extern f32 g_lift_height_offset __attribute__((sda));
extern void hero_reset_position_and_direction_pal(void *, void *, s32, s32);

/* Nudges the object up or down in small steps to stay level with the lift beside it. It also turns the player to face it when the player stands on the lift. */
void lift_keep_height_pal(Moby *moby)
{
    SimplePlatformVars *state = moby->pvars;
    Moby *lift = &g_moby_pool_start_l07[0][state->linked_moby];
    f32 height_diff = moby->position[1] - g_cuboids_l07[0][state->cuboid_index].position[1];
    f32 step, saved_yaw;
    f32 max_step = 0.20000002f;
    MobyRide *lift_parent;
    if (lift->position[2] < 218.5f) {
        step = height_diff + 4.0f;
        if (math_fabs(step) < g_platform_height_tolerance) {
            if (step < 0.0f) step = -(step + g_platform_height_tolerance);
            else step = g_platform_height_tolerance - step;
            if (step > max_step) step = 0.20000002f;
            else if (step < -max_step) step = -max_step;
            moby->position[1] += step;
            state->push.velocity[1] = 0.0f;
            state->push.position[1] += step;
        }
    }
    if (lift->position[2] > 199.7f) {
        step = height_diff - 4.0f;
        if (math_fabs(step) < g_platform_height_tolerance) {
            if (step < 0.0f) step = -(step + g_platform_height_tolerance);
            else step = g_platform_height_tolerance - step;
            if (step > max_step) step = 0.20000002f;
            else if (step < -max_step) step = -max_step;
            moby->position[1] += step;
            state->push.velocity[1] = 0.0f;
            state->push.position[1] += step;
        }
    }
    if (lift->position[2] > 202.0f && lift->position[2] < 204.0f && g_hero.ground_moby == lift) {
        lift_parent = moby_get_ride(lift);
        if ((unsigned char *)lift_parent != 0 && lift_parent->step[2] > 0.0f && !IsPointInCuboid((unsigned char *)g_camera_l07.pos, state->cuboid_index)) {
            saved_yaw = g_hero.motion.rot[2];
            g_hero.motion.rot[2] = fast_arc_tan(g_hero.motion.pos[0] - lift->position[0], g_hero.motion.pos[1] - lift->position[1]);
            hero_reset_position_and_direction_pal(g_hero.motion.pos, g_hero.motion.rot, 0x6F, 1);
            g_hero.motion.rot[2] = saved_yaw;
            hero_reset_position_and_direction_pal(g_hero.motion.pos, g_hero.motion.rot, 0, 0);
        }
    }
    if (IsPointInCuboid(moby->position, state->cuboid_index)) {
        moby->position[2] = lift->position[2] + g_lift_height_offset;
        state->push.position[2] = moby->position[2];
        state->push.velocity[2] = 0.0f;
    }
}
