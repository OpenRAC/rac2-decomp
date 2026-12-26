/* hero_update_collision_capsule_pal, the PAL copy of hero_update_collision_capsule: the same C, where lit 0.024f becomes 0.0288f. */
#include "common.h"
#include "pal_units.h"
#include "structs/hero.h"
#include "game/math.h"
#include "vector_math.h"


/* Selects and eases the hero collision capsule dimensions for the movement mode. */
void hero_update_collision_capsule_pal(void)
{
    switch (g_hero.vehicle_mode) {
    case HERO_AS_RATCHET:
        g_hero.capsule_top_target = 0.8f;
        g_hero.capsule_bottom_target = 0.7f;
        g_hero.capsule_radius_target = 0.45f;
        break;
    case HERO_AS_CLANK:
        g_hero.capsule_top_target = 0.59999996f;
        g_hero.capsule_bottom_target = PER_SEC(27);
        g_hero.capsule_radius_target = 0.3f;
        break;
    }
    if (g_hero.state.control_mode == HERO_MODE_JUMP) {
        if (g_hero.takeoff_frame < g_hero.state_timer && !g_hero.past_jump_apex)
            g_hero.capsule_bottom_target = g_hero.jump_capsule_bottom;
    } else if (g_hero.state.current == HERO_STATE_FALL) {
        g_hero.capsule_bottom_target = 0.5f;
    } else if (g_hero.state.current == HERO_STATE_CROUCH) {
        g_hero.capsule_top_target = PER_SEC(21);
    } else if ((unsigned)(g_hero.state.control_mode - 17) < 2) {
        g_hero.capsule_top_target = 0.0f;
        g_hero.capsule_bottom_target = 0.0f;
    } else if (g_hero.on_ice_ground && g_hero.grounded_frames) {
        g_hero.capsule_top_target = 0.8f;
        g_hero.capsule_bottom_target = 0.9f;
    } else if (g_hero.state.current == HERO_STATE_FREEZE_IN_WATER) {
        g_hero.capsule_radius_target = 0.8f;
    }
    if (!g_hero.wall_hit || g_hero.state.prev_control_mode == HERO_MODE_WATER_SURFACE ||
        g_hero.state.prev2_control_mode == HERO_MODE_WATER_SURFACE ||
        (g_hero.vehicle_mode == HERO_AS_RATCHET && g_hero.capsule_bottom < 0.53f) ||
        g_hero.state.control_mode == HERO_MODE_SWIM || g_hero.in_water ||
        vec_distance_xy(g_hero.wall_contact_point, g_hero.motion.pos) >
            g_hero.capsule_radius * 0.5f) {
        ApproachValue(&g_hero.capsule_top, g_hero.capsule_top_target, PAL_SPEED(0.02f));
        ApproachValue(&g_hero.capsule_bottom, g_hero.capsule_bottom_target, PAL_SPEED(0.02f));
        math_spring_float_to_goal(&g_hero.capsule_radius, &g_hero.capsule_radius_velocity,
                     g_hero.capsule_radius_target, PAL_ACCEL(0.02f), PAL_ACCEL(0.3f), PAL_SPEED(PER_SEC(4)));
    }
}
