#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/math.h"
#include "game/camera.h"
#include "game/gameplay.h"
#include "enums/hero_state.h"
#include "structs/hero.h"

extern void hero_resolve_stick_direction(int mode, float scale);

#include "structs/collision.h"

/* Sets and eases the three hero blend channel targets from the hero state; PAL copy of hero_l01_update_blend_channels: the same C with the step and rates at 50 Hz. */
void hero_l01_update_blend_channels_pal(void) {
    int mode;
    int state;
    float distance;

    if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
        g_hero.capsule_top_target = 0.8f;
        g_hero.capsule_bottom_target = 0.7f;
        g_hero.capsule_radius_target = 0.45f;
    }

    mode = g_hero.state.control_mode;
    if (mode == HERO_MODE_JUMP) {
        if (g_hero.takeoff_frame < g_hero.state_timer) {
            if (g_hero.past_jump_apex == 0) {
                g_hero.capsule_bottom_target = g_hero.jump_capsule_bottom;
            }
        }
    } else {
        state = g_hero.state.current;
        if (state == HERO_STATE_FALL) {
            g_hero.capsule_bottom_target = 0.5f;
        } else if (state == HERO_STATE_CROUCH) {
            g_hero.capsule_top_target = PER_SEC(21);
        } else if (state == HERO_STATE_FREEZE_IN_WATER) {
            g_hero.capsule_radius_target = 0.8f;
        }
    }

    if (g_hero.wall_hit == 0 || g_hero.state.prev_control_mode == HERO_MODE_WATER_SURFACE || g_hero.state.prev2_control_mode == 0x12) goto slow;
    if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
        if (g_hero.capsule_bottom < 0.53f)
            goto slow;
    }
    if (g_hero.state.control_mode == HERO_MODE_SWIM || g_hero.in_water != 0) goto slow;

    distance = vec_distance_xy((u8 *)&g_hero + 0x240, (u8 *)&g_hero + 0x80);
    if (distance > g_hero.capsule_radius * 0.5f)
        goto slow;
    return;

slow:
    {
        /* The channel block sits 0x250 into the runtime block; the block pointer
           is taken first and the runtime block is reached back from it. */
        u8 *channels = (u8 *)&g_hero + 0x250;
        u8 *hero = channels - 0x250;
        float step = PAL_SPEED(0.02f);
        ApproachValue((float *)channels, *(float *)(hero + 0x258), step);
        ApproachValue((float *)(channels + 4), *(float *)(hero + 0x25C), step);
        math_spring_float_to_goal(
            (float *)(channels + 0x14),
            (float *)(channels + 0x18),
            *(float *)(hero + 0x260),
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

extern char g_hero_l01_state_block[];
extern char g_hero_l01_state_block[];
extern CollisionHit g_collision_l01_hit;
extern char g_hero_l01_velocity[];
extern int g_collision_hit_count;
extern void hero_build_relative_point(void *, float, float, float, int);

/* Stops the hero against a wall: casts two rays along the movement direction (or the vector at
   the start of the hero's data when forced or nearly still), keeps the moby it hit and takes the
   velocity component into the wall's flattened normal away. */
void ClipHeroVelocityAgainstWall_pal(int force)
{
    float origin[4] __attribute__((aligned(16)));
    float endpoint[4] __attribute__((aligned(16)));
    float low_origin[4] __attribute__((aligned(16)));
    float far_endpoint[4] __attribute__((aligned(16)));
    float height, radius, slope;
    int material;
    char *base;
    char *velocity = g_hero_l01_velocity;

    if (cam_get_view_space_vector_length(velocity) < 0.002f)
        return;
    base = velocity - 0xF0;
    height = 0.37f;
    radius = 0.5f;
    if ((unsigned)(*(int *)(base + 0x229C) - 17) < 2) {
        height = 0;
        radius = 0.7f;
    }
    hero_build_relative_point(origin, 0, 0, height, 1);
    hero_build_relative_point(low_origin, 0, 0, height * 0.3f, 1);
    if (force || vec_length_xy(velocity) < 0.01f) {
        vec_scale_to_length(endpoint, base, radius);
        vec_scale_to_length(far_endpoint, base, radius * 1.4f);
    } else {
        cam_set_view_space_height(endpoint, velocity, 0);
        vec_scale_to_length(endpoint, endpoint, radius);
        FastVecScale(far_endpoint, endpoint, 1.4f);
    }
    FastVecAdd(endpoint, endpoint, origin);
    material = -1;
    FastVecAdd(far_endpoint, far_endpoint, low_origin);
    {
        char *hero = g_hero_l01_state_block;

        if (CollLine(low_origin, far_endpoint, 2, ((Hero *)hero)->moby, 0) && g_collision_hit_count > 0)
            material = GetCollHitMaterial();
    }
    slope = 0;
    {
        char *hero = g_hero_l01_state_block;

        if (CollLine(origin, endpoint, 2, ((Hero *)hero)->moby, 0) && g_collision_l01_hit.surface > 0)
            slope = cam_get_view_space_angle(g_collision_l01_hit.normal.f);
    }
    if (slope >= DEG(50) || material == 8 || material == 12) {
        float dot;
        char *hero = g_hero_l01_state_block;

        *(void **)(hero + 0x270) = (void *)g_collision_l01_hit.moby;
        cam_set_view_space_height(g_collision_l01_hit.normal.f, g_collision_l01_hit.normal.f, 0);
        vec_scale_to_length(g_collision_l01_hit.normal.f, g_collision_l01_hit.normal.f, 1);
        dot = FastVecDot(g_collision_l01_hit.normal.f, hero + 0xF0);
        if (dot < 0) {
            FastVecScale(g_collision_l01_hit.normal.f, g_collision_l01_hit.normal.f, -dot);
            FastVecAdd(hero + 0xF0, hero + 0xF0, g_collision_l01_hit.normal.f);
        }
    }
}
