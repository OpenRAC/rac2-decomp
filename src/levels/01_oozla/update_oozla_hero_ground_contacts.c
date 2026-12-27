#include "common.h"
#include "units.h"
#include "enums/level.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/hero.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/camera.h"
#include "structs/vector.h"
#include "structs/collision.h"

/* Adapted from public OpenRAC/rac1-decomp hero_collision.c (GPL-3.0), with the
 * Going Commando field offsets and its additional gravity modes. */
extern CollisionHit g_collision_hit_l01;

extern int g_current_map_index;
extern int g_spherical_world_l01 MACRO_ADDR;
extern int g_hollow_world_l01;

/* The EE integer and FP argument banks keep their own order. */
extern void hero_build_relative_offset(void *, float, float, float, int);

typedef struct {
    /* 0x00 */ u8 pad_00[0x1E];
    /* 0x1E */ u16 unk_1E;
    /* 0x20 */ u8 pad_20[0x1C];
    /* 0x3C */ s32 unk_3C;
} UpdateOozlaHeroGroundContactsInfo;

/* Probe the ground under the hero: surface type and height, slope, gravity direction and side tilts. */
void UpdateOozlaHeroGroundContacts(void)
{
    Vec4 rayEnd;
    Vec4 rayStart;
    Vec4 work;                      /* hero-to-ground offset, then the ground normal's angles */
    Vec4 sideStart;
    Vec4 sideEnd;
    Vec4 sideAngles;
    Vec4 sideNormal;
    s32 side;
    f32 angle;
    f32 sign;
    UpdateOozlaHeroGroundContactsInfo *info;
    s32 alongGravity;
    f32 height;

    g_hero.ground_normal[2] = 1.0f;
    ((unsigned short)g_hero.air_frames)++;
    ((unsigned short)g_hero.frames_off_ground)++;
    g_hero.ground_normal[0] = 0;
    g_hero.ground_normal[1] = 0;
    g_hero.ground_slope = 0;
    g_hero.ground_z = 0;
    vec_clear_128(g_hero.ground_point);
    g_hero.on_no_walk_moby = 0;
    g_hero.ground_distance = 32.0f;
    g_hero.ground_moby = 0;
    if (g_hero.in_water_frames != 0)
        g_hero.in_water_frames++;

    /* Cast a ray down from above the hero. */
    alongGravity = 1;
    height = g_hero.capsule_radius * 2.2f;
    if (g_hero.state.control_mode == HERO_MODE_FALL)
        height = g_hero.capsule_radius * 2.9f;
    if (hero_is_in_water())
        height = 0.0f;
    BuildOffsetVectorPair(&rayStart, &rayEnd, alongGravity, height, -48.0f);
    if (CollLine(&rayStart, &rayEnd, 2, g_hero.moby, 0) == 0)
        goto probed;
    g_hero.ground_sound_class = get_coll_hit_surface_kind();
    if (g_collision_hit_l01.moby != 0)
        g_hero.ground_sound_class = 0;
    if (g_current_map_index == LEVEL_SIBERIUS && g_collision_hit_l01.moby != 0)
        g_hero.ground_sound_class = 1;
    g_hero.ground_type = GetCollHitMaterial();
    if (g_hero.ground_type == GROUND_WATER) {
        /* Water: note the surface, then look for the floor below it. */
        g_hero.water_surface_z = coll_get_ground_height_at_position(&g_collision_hit_l01.point, g_hero.water_surface_normal);
        if (g_hero.motion.pos[2] < g_hero.water_surface_z && g_hero.in_water_frames <= 0)
            g_hero.in_water_frames = 1;
        if (CollLine(&rayStart, &rayEnd, 0x24, g_hero.moby, 0) == 0)
            goto probed;
        g_hero.ground_sound_class = get_coll_hit_surface_kind();
    }
    if (g_hero.ground_type == GROUND_QUICKSAND) {
        g_hero.sink_surface_z = g_collision_hit_l01.point.f[2];
        rayStart.f[2] = g_collision_hit_l01.point.f[2] - 0.01f;
        if (CollLine(&rayStart, &rayEnd, 4, g_hero.moby, 0) == 0)
            goto probed;
    }
    if (g_hero.ground_type == GROUND_DEADLY) {
        g_hero.sink_surface_z = g_collision_hit_l01.point.f[2];
        goto probed;
    }
    if (g_collision_hit_l01.moby != 0) {
        if (moby_is_in_special_class_range(g_collision_hit_l01.moby))
            g_hero.on_no_walk_moby = 1;
        info = moby_get_target_info(g_collision_hit_l01.moby);
        if (info != 0 && (info->unk_1E & 8))
            g_hero.on_no_walk_moby = 1;
        info = moby_get_ride(g_collision_hit_l01.moby);
        if (info != 0 && (info->unk_3C & 8))
            g_hero.on_no_walk_moby = 1;
    }
    if (g_collision_hit_l01.surface > 0) {
        qcopy(g_hero.ground_point, &g_collision_hit_l01.point);
        g_hero.ground_z = g_collision_hit_l01.point.f[2];
        if (g_spherical_world_l01)
            g_hero.ground_z = gravity_get_center_distance(&g_collision_hit_l01.point);
        g_hero.ground_distance = fast_vec_dist(g_hero.motion.pos, g_hero.ground_point);
        g_hero.ground_moby = g_collision_hit_l01.moby;
        sceVu0Normalize(g_hero.ground_normal, &g_collision_hit_l01.normal);
        g_hero.ground_slope = cam_get_view_space_angle(&g_collision_hit_l01.normal);
        g_hero.downhill_yaw = fast_arc_tan(g_collision_hit_l01.normal.f[0], g_collision_hit_l01.normal.f[1]);
        FastVecSub(&work, g_hero.ground_point, g_hero.motion.pos);
        if (0.0f < FastVecDot(&work, g_hero.ground_normal))
            g_hero.ground_distance = -g_hero.ground_distance;
        if (g_hero.ground_distance < 0.02f) {
            g_hero.frames_off_ground = 0;
            if (g_hero.ground_slope <= DEG(50) || g_hero.gravity_mode != HERO_GRAVITY_WORLD_DOWN) {
                g_hero.air_frames = 0;
                g_hero.last_landed_moby = g_collision_hit_l01.moby;
            }
        }
    }
probed:
    if (g_hero.motion.pos[2] > g_hero.water_surface_z)
        g_hero.in_water_frames = 0;
    if (g_hero.air_frames != 0) {
        g_hero.grounded_frames = 0;
    } else {
        g_hero.grounded_frames++;
        qcopy(g_hero.last_ground_point, g_hero.ground_point);
        if (g_hero.state.current != HERO_STATE_BURN_JUMP)
            g_hero.sink_jump_count = 0;
    }

    /* Gravity direction. */
    vec_clear_128(g_hero.gravity_dir);
    switch (g_hero.gravity_mode) {
    case HERO_GRAVITY_WORLD_DOWN:
        g_hero.gravity_dir[2] = -1.0f;
        break;
    case HERO_GRAVITY_OPPOSITE_GROUND_NORMAL:
        if (g_hollow_world_l01) {
            vec_compute_flat_direction_from_point(g_hero.motion.pos, g_hero.gravity_dir, 0);
        } else if (g_hero.gravity_override[3] != 0.0f) {
            ApproachValue(&g_hero.gravity_override[3], 0.0f, 1.0f);
            qcopy(g_hero.gravity_dir, g_hero.gravity_override);
        } else {
            qcopy(g_hero.gravity_dir, g_hero.ground_normal);
            FastVecScale(g_hero.gravity_dir, g_hero.gravity_dir, -1.0f);
        }
        break;
    case HERO_GRAVITY_TOWARD_REFERENCE_POINT:
        sign = -1.0f;
        if (g_hero.motion.gravity_point[3] > 0.0f)
            sign = 1.0f;
        FastVecSub(g_hero.gravity_dir, g_hero.motion.gravity_point, g_hero.motion.pos);
        vec_scale_to_length(g_hero.gravity_dir, g_hero.gravity_dir, sign);
        break;
    }

    /* Ground and side tilts, only close to the ground in the listed control modes. */
    g_hero.ground_pitch = 0;
    g_hero.ground_roll = 0;
    g_hero.foot_roll[0] = 0;
    g_hero.foot_roll[1] = 0;
    g_hero.foot_pitch[0] = 0;
    g_hero.foot_pitch[1] = 0;
    g_hero.foot_height[0] = 0;
    g_hero.foot_height[1] = 0;
    if (!(g_hero.ground_distance < 0.25f))
        return;
    if (!(g_hero.state.control_mode == HERO_MODE_IDLE || g_hero.state.control_mode == HERO_MODE_CROUCH ||
          g_hero.state.control_mode == HERO_MODE_NO_CONTROL || g_hero.state.control_mode == HERO_MODE_HURT ||
          (g_hero.state.control_mode == HERO_MODE_JUMP && g_hero.frames_since_landing) ||
          g_hero.state.control_mode == HERO_MODE_RUN))
        return;
    hero_compute_angles_to_local_dir(g_hero.ground_normal, &work);
    if (-DEG(45) < work.f[1] && work.f[1] < DEG(45))
        g_hero.ground_pitch = work.f[1];
    if (-DEG(45) < work.f[0] && work.f[0] < DEG(45))
        g_hero.ground_roll = work.f[0];
    for (side = 0; side < 2; side++) {
        angle = DEG(90);
        if (side == 1)
            angle = -angle;
        hero_build_relative_offset(&sideStart, 0.2f, angle, 0.45f, 1);
        hero_build_relative_offset(&sideEnd, 0.2f, angle, -0.45f, 1);
        if (CollLine(&sideStart, &sideEnd, 0x22, g_hero.moby, 0)) {
            if (g_spherical_world_l01)
                g_hero.foot_height[side] = gravity_get_center_distance(&g_collision_hit_l01.point) -
                                                gravity_get_center_distance(g_hero.ground_point);
            else
                g_hero.foot_height[side] = g_collision_hit_l01.point.f[2] - g_hero.ground_z;
            if (0.4f < math_fabs(g_hero.foot_height[side]))
                g_hero.foot_height[side] = 0.0f;
            sceVu0Normalize(&sideNormal, &g_collision_hit_l01.normal);
            hero_compute_angles_to_local_dir(&sideNormal, &sideAngles);
            if (-DEG(45) < sideAngles.f[1] && sideAngles.f[1] < DEG(45))
                g_hero.foot_pitch[side] = sideAngles.f[1];
            if (-DEG(45) < sideAngles.f[0] && sideAngles.f[0] < DEG(45))
                g_hero.foot_roll[side] = sideAngles.f[0];
        } else {
            ((int *)g_hero.foot_height)[side] = 0;
            g_hero.foot_pitch[side] = g_hero.ground_pitch;
            g_hero.foot_roll[side] = g_hero.ground_roll;
        }
    }
}
