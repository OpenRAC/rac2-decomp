#include "common.h"
#include "structs/collision.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/math.h"
#include "game/camera.h"
#include "game/gameplay.h"
#include "enums/hero_state.h"
#include "structs/hero.h"

extern void hero_resolve_stick_direction(int mode, float scale);

/* Sets and eases the three hero blend channel targets from the hero state; PAL copy of hero_update_blend_channels_l01: the same C with the step and rates at 50 Hz. */
void hero_update_blend_channels_l01_pal(void) {
    int previous_state;
    int hero_state;
    float dist;

    if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
        g_hero.capsule_top_target = 0.8f;
        g_hero.capsule_bottom_target = 0.7f;
        g_hero.capsule_radius_target = 0.45f;
    }

    previous_state = g_hero.state.control_mode;
    if (previous_state == HERO_MODE_JUMP) {
        if (g_hero.takeoff_frame < g_hero.state_timer) {
            if (g_hero.past_jump_apex == 0) {
                g_hero.capsule_bottom_target = g_hero.jump_capsule_bottom;
            }
        }
    } else {
        hero_state = g_hero.state.current;
        if (hero_state == HERO_STATE_FALL) {
            g_hero.capsule_bottom_target = 0.5f;
        } else if (hero_state == HERO_STATE_CROUCH) {
            g_hero.capsule_top_target = PER_SEC(21);
        } else if (hero_state == HERO_STATE_FREEZE_IN_WATER) {
            g_hero.capsule_radius_target = 0.8f;
        }
    }

    if (g_hero.wall_hit == 0 || g_hero.state.prev_control_mode == HERO_MODE_WATER_SURFACE || g_hero.state.prev2_control_mode == 0x12) goto slow;
    if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
        if (g_hero.capsule_bottom < 0.53f)
            goto slow;
    }
    if (g_hero.state.control_mode == HERO_MODE_SWIM || g_hero.in_water != 0) goto slow;

    dist = vec_distance_xy(g_hero.wall_contact_point, g_hero.motion.pos);
    if (dist > g_hero.capsule_radius * 0.5f)
        goto slow;
    return;

slow:
    {
        /* The channel block sits 0x250 into the runtime block; the block pointer
           is taken first and the runtime block is reached back from it. */
        u8 *channels = (unsigned char *)&g_hero.capsule_top;
        Hero *hero_base = channels - 0x250;
        float step = PAL_SPEED(0.02f);
        ApproachValue(channels, hero_base->capsule_top_target, step);
        ApproachValue((float *)(channels + 4), hero_base->capsule_bottom_target, step);
        math_spring_float_to_goal(
            (float *)(channels + 0x14),
            (float *)(channels + 0x18),
            hero_base->capsule_radius_target,
            PAL_ACCEL(0.02f),
            PAL_ACCEL(0.3f),
            PAL_SPEED(PER_SEC(4)));
    }
}

extern float g_hero_speed_params[] MACRO_ADDR;

/* Recomputes the hero speed from the timer while it is positive (PAL: 50 Hz). */
void hero_refresh_speed_from_timer_pal(void)
{
    hero_resolve_stick_direction(0, 1.0f);
    if (0.0f < g_hero.target_speed)
        g_hero.target_speed = g_hero_speed_params[4] * (g_hero.stick_magnitude * PAL_SPEED(PER_SEC(1)));
}

extern CollisionHit g_collision_hit_l01;
extern void hero_build_relative_point(void *, float, float, float, int);

/* Stops the hero against a wall: casts two rays along the movement direction (or the vector at
   the start of the hero's data when forced or nearly still), keeps the moby it hit and takes the
   velocity component into the wall's flattened normal away. */
void ClipHeroVelocityAgainstWall_pal(int force)
{
    float origin[4] __attribute__((aligned(16)));
    float endpoint[4] __attribute__((aligned(16)));
    float lowOrigin[4] __attribute__((aligned(16)));
    float farEndpoint[4] __attribute__((aligned(16)));
    float height, radius, slope;
    int material;
    char *base;
    char *velocity = (char *)g_hero.motion.velocity;

    if (cam_get_view_space_vector_length(velocity) < 0.002f)
        return;
    base = velocity - 0xF0;
    height = 0.37f;
    radius = 0.5f;
    if ((unsigned)(g_hero.state.control_mode - HERO_MODE_SWIM) < 2) {
        height = 0;
        radius = 0.7f;
    }
    hero_build_relative_point(origin, 0, 0, height, 1);
    hero_build_relative_point(lowOrigin, 0, 0, height * 0.3f, 1);
    if (force || vec_length_xy(velocity) < 0.01f) {
        vec_scale_to_length(endpoint, &g_hero, radius);
        vec_scale_to_length(farEndpoint, &g_hero, radius * 1.4f);
    } else {
        cam_set_view_space_height(endpoint, velocity, 0);
        vec_scale_to_length(endpoint, endpoint, radius);
        FastVecScale(farEndpoint, endpoint, 1.4f);
    }
    FastVecAdd(endpoint, endpoint, origin);
    material = -1;
    FastVecAdd(farEndpoint, farEndpoint, lowOrigin);
    {
        Hero *hero = &g_hero;

        if (CollLine(lowOrigin, farEndpoint, 2, hero->moby, 0) && g_collision_hit_l01.surface > 0)
            material = GetCollHitMaterial();
    }
    slope = 0;
    {
        Hero *hero = &g_hero;

        if (CollLine(origin, endpoint, 2, hero->moby, 0) && g_collision_hit_l01.surface > 0)
            slope = cam_get_view_space_angle(g_collision_hit_l01.normal.f);
    }
    if (slope >= DEG(50) || material == 8 || material == 12) {
        float dot;
        Hero *hero = &g_hero;

        hero->moby_ahead = g_collision_hit_l01.moby;
        cam_set_view_space_height(g_collision_hit_l01.normal.f, g_collision_hit_l01.normal.f, 0);
        vec_scale_to_length(g_collision_hit_l01.normal.f, g_collision_hit_l01.normal.f, 1);
        dot = FastVecDot(g_collision_hit_l01.normal.f, hero->motion.velocity);
        if (dot < 0) {
            FastVecScale(g_collision_hit_l01.normal.f, g_collision_hit_l01.normal.f, -dot);
            FastVecAdd(hero->motion.velocity, hero->motion.velocity, g_collision_hit_l01.normal.f);
        }
    }
}
