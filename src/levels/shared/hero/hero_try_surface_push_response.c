#include "common.h"
#include "units.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/camera.h"
#include "game/collision.h"
#include "structs/collision.h"

/* The resident block, as far as hero_try_surface_push_response reads it. */

extern CollisionHit g_collision_hit_l00;

extern void hero_scale_saved_vectors(float);

/* Scale the hero's velocity into a push (at least minimum long), probe for a surface along it, and trigger the response unless the surface is too steep. */
void hero_try_surface_push_response(float amount, float minimum)
{
    /* The resident block is viewed from three symbols (velocity, block, hero). */
    char *vel = g_hero.motion.velocity;
    Hero *state;
    Hero *hero;
    float push[4], probe[4];
    char *origin;
    float enabled;

    if (cam_get_view_space_vector_length(vel) == 0.0f)
        return;
    state = (Hero *)((unsigned)vel - 0xF0);
    if (0.5f < state->stick_magnitude && state->state.control_mode != 6 && state->carried_timer == 0 && state->on_magnet_ground == 0)
        return;
    if (g_hero.air_frames != 0)
        return;
    if (g_hero.state.current == HERO_STATE_WALLOPER_ATTACK)
        amount = 2.0f;

    FastVecScale(push, g_hero.motion.velocity, amount);
    if (minimum > 0.0f && cam_get_view_space_vector_length(push) < minimum) {
        cam_set_view_space_vector_length(push, push, 0.0f);
        cam_offset_point_by_side_direction(push, push, minimum);
    }
    cam_set_view_space_height(push, push, 0.0f);

    origin = &g_hero.motion;
    FastVecAdd(push, push, origin);
    qcopy(probe, push);
    cam_offset_point_in_view_space(push, push, 0.3f);
    hero = (Hero *)(origin - 0x80);
    cam_offset_point_in_view_space(probe, probe, hero->vehicle_mode == 2 ? -0.7f : -0.35f);

    enabled = 1.0f;
    if (CollLine(push, probe, 4, (int)hero->moby, 0)) {
        if (g_collision_hit_l00.surface > 0 &&
            cam_get_view_space_angle(g_collision_hit_l00.normal.f) <= DEG(50))
            enabled = 0.0f;
    }
    if (enabled != 0.0f)
        hero_scale_saved_vectors(0.0f);
}
