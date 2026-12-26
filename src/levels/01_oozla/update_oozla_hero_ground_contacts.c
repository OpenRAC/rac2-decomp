#include "common.h"
#include "structs/hero.h"

/* Adapted from public OpenRAC/rac1-decomp hero_collision.c (GPL-3.0), with the
 * Going Commando field offsets and its additional gravity modes. */
typedef union { float f[4]; int i[4]; } Vec4;


/* The result of the last collision query. */
typedef struct {
    u8 pad0[0x18];
    void *moby;                     /* 0x18: 0 for level geometry */
    int count;                      /* 0x1C */
    Vec4 point;                     /* 0x20 */
    u8 pad30[0x40 - 0x30];
    Vec4 normal;                    /* 0x40 */
} CollisionHit;
extern CollisionHit g_collision_l01_hit;

extern int g_current_map_index;
extern int g_hero_input_lock MACRO_ADDR;
extern int g_hero_input_lock_alt;

extern int hero_is_in_special_kind_or_mode(void);
extern void vec_clear_128(void *);
extern void BuildOffsetVectorPair(void *, void *, int, float, float);
extern int CollLine(void *, void *, int, void *, int);
extern int func_L00_002E2048(void);
extern int GetCollHitMaterial(void);
extern float coll_get_ground_height_at_position(void *, void *);
extern int moby_is_in_special_class_range(void *);
extern u8 *moby_get_private_value_0(void *);
extern u8 *moby_get_private_value_2(void *);
extern float gravity_get_center_distance(void *);
extern void vec_compute_flat_direction_from_point(void *, void *, int);
extern f32 ApproachValue(float *, float, float);
extern float fast_vec_dist(void *, void *);
extern void func_001290E0(void *, void *);
extern float cam_get_view_space_angle(void *);
extern float fast_arc_tan(float, float);
extern void FastVecSub(void *, void *, void *);
extern float FastVecDot(void *, void *);
extern void FastVecScale(void *, void *, float);
extern void vec_scale_to_length(void *, void *, float);
extern void hero_compute_angles_to_local_dir(void *, void *);
/* The EE integer and FP argument banks keep their own order. */
extern void hero_build_relative_offset(void *, float, float, float, int);
extern float math_fabs(float);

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
    u8 *info;
    s32 alongGravity;
    f32 height;

    g_hero.ground_normal[2] = 1.0f;
    ((unsigned short)g_hero.air_frames)++;
    ((unsigned short)g_hero.frames_off_ground)++;
    g_hero.ground_normal[0] = 0;
    g_hero.ground_normal[1] = 0;
    g_hero.ground_slope = 0;
    g_hero.ground_z = 0;
    vec_clear_128((Vec4 *)g_hero.ground_point);
    g_hero.on_no_walk_moby = 0;
    g_hero.ground_distance = 32.0f;
    g_hero.ground_moby = 0;
    if (g_hero.in_water_frames != 0)
        (g_hero.in_water_frames)++;

    /* Cast a ray down from above the hero. */
    alongGravity = 1;
    height = g_hero.capsule_radius * 2.2f;
    if (g_hero.state.control_mode == HERO_MODE_FALL)
        height = g_hero.capsule_radius * 2.9f;
    if (hero_is_in_special_kind_or_mode())
        height = 0.0f;
    BuildOffsetVectorPair(&rayStart, &rayEnd, alongGravity, height, -48.0f);
    if (CollLine(&rayStart, &rayEnd, 2, g_hero.moby, 0) == 0)
        goto probed;
    g_hero.ground_sound_class = func_L00_002E2048();
    if (g_collision_l01_hit.moby != 0)
        g_hero.ground_sound_class = 0;
    if (g_current_map_index == 7 && g_collision_l01_hit.moby != 0)
        g_hero.ground_sound_class = 1;
    g_hero.ground_type = GetCollHitMaterial();
    if (g_hero.ground_type == GROUND_WATER) {
        /* Water: note the surface, then look for the floor below it. */
        g_hero.water_surface_z = coll_get_ground_height_at_position(&g_collision_l01_hit.point, (Vec4 *)g_hero.water_surface_normal);
        if (g_hero.motion.pos[2] < g_hero.water_surface_z && g_hero.in_water_frames <= 0)
            g_hero.in_water_frames = 1;
        if (CollLine(&rayStart, &rayEnd, 0x24, g_hero.moby, 0) == 0)
            goto probed;
        g_hero.ground_sound_class = func_L00_002E2048();
    }
    if (g_hero.ground_type == GROUND_QUICKSAND) {
        g_hero.sink_surface_z = g_collision_l01_hit.point.f[2];
        rayStart.f[2] = g_collision_l01_hit.point.f[2] - 0.01f;
        if (CollLine(&rayStart, &rayEnd, 4, g_hero.moby, 0) == 0)
            goto probed;
    }
    if (g_hero.ground_type == GROUND_DEADLY) {
        g_hero.sink_surface_z = g_collision_l01_hit.point.f[2];
        goto probed;
    }
    if (g_collision_l01_hit.moby != 0) {
        if (moby_is_in_special_class_range(g_collision_l01_hit.moby))
            g_hero.on_no_walk_moby = 1;
        info = moby_get_private_value_0(g_collision_l01_hit.moby);
        if (info != 0 && (*(u16 *)(info + 0x1E) & 8))
            g_hero.on_no_walk_moby = 1;
        info = moby_get_private_value_2(g_collision_l01_hit.moby);
        if (info != 0 && (*(int *)(info + 0x3C) & 8))
            g_hero.on_no_walk_moby = 1;
    }
    if (g_collision_l01_hit.count > 0) {
        qcopy((Vec4 *)g_hero.ground_point, &g_collision_l01_hit.point);
        g_hero.ground_z = g_collision_l01_hit.point.f[2];
        if (g_hero_input_lock)
            g_hero.ground_z = gravity_get_center_distance(&g_collision_l01_hit.point);
        g_hero.ground_distance = fast_vec_dist((Vec4 *)g_hero.motion.pos, (Vec4 *)g_hero.ground_point);
        g_hero.ground_moby = g_collision_l01_hit.moby;
        func_001290E0((Vec4 *)g_hero.ground_normal, &g_collision_l01_hit.normal);
        g_hero.ground_slope = cam_get_view_space_angle(&g_collision_l01_hit.normal);
        g_hero.downhill_yaw = fast_arc_tan(g_collision_l01_hit.normal.f[0], g_collision_l01_hit.normal.f[1]);
        FastVecSub(&work, (Vec4 *)g_hero.ground_point, (Vec4 *)g_hero.motion.pos);
        if (0.0f < FastVecDot(&work, (Vec4 *)g_hero.ground_normal))
            g_hero.ground_distance = -g_hero.ground_distance;
        if (g_hero.ground_distance < 0.02f) {
            g_hero.frames_off_ground = 0;
            if (g_hero.ground_slope <= 0.87266469f || g_hero.gravity_mode != HERO_GRAVITY_WORLD_DOWN) {
                g_hero.air_frames = 0;
                g_hero.last_landed_moby = g_collision_l01_hit.moby;
            }
        }
    }
probed:
    if (g_hero.motion.pos[2] > g_hero.water_surface_z)
        g_hero.in_water_frames = 0;
    if (g_hero.air_frames != 0) {
        g_hero.grounded_frames = 0;
    } else {
        (g_hero.grounded_frames)++;
        qcopy((Vec4 *)g_hero.last_ground_point, (Vec4 *)g_hero.ground_point);
        if (g_hero.state.current != HERO_STATE_BURN_JUMP)
            g_hero.sink_jump_count = 0;
    }

    /* Gravity direction. */
    vec_clear_128((Vec4 *)g_hero.gravity_dir);
    switch (g_hero.gravity_mode) {
    case HERO_GRAVITY_WORLD_DOWN:
        g_hero.gravity_dir[2] = -1.0f;
        break;
    case HERO_GRAVITY_OPPOSITE_GROUND_NORMAL:
        if (g_hero_input_lock_alt) {
            vec_compute_flat_direction_from_point((Vec4 *)g_hero.motion.pos, (Vec4 *)g_hero.gravity_dir, 0);
        } else if (g_hero.gravity_override[3] != 0.0f) {
            ApproachValue(&g_hero.gravity_override[3], 0.0f, 1.0f);
            qcopy((Vec4 *)g_hero.gravity_dir, (Vec4 *)g_hero.gravity_override);
        } else {
            qcopy((Vec4 *)g_hero.gravity_dir, (Vec4 *)g_hero.ground_normal);
            FastVecScale((Vec4 *)g_hero.gravity_dir, (Vec4 *)g_hero.gravity_dir, -1.0f);
        }
        break;
    case HERO_GRAVITY_TOWARD_REFERENCE_POINT:
        sign = -1.0f;
        if (g_hero.motion.gravity_point[3] > 0.0f)
            sign = 1.0f;
        FastVecSub((Vec4 *)g_hero.gravity_dir, (Vec4 *)g_hero.motion.gravity_point, (Vec4 *)g_hero.motion.pos);
        vec_scale_to_length((Vec4 *)g_hero.gravity_dir, (Vec4 *)g_hero.gravity_dir, sign);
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
    hero_compute_angles_to_local_dir((Vec4 *)g_hero.ground_normal, &work);
    if (-0.785398244f < work.f[1] && work.f[1] < 0.785398244f)
        g_hero.ground_pitch = work.f[1];
    if (-0.785398244f < work.f[0] && work.f[0] < 0.785398244f)
        g_hero.ground_roll = work.f[0];
    for (side = 0; side < 2; side++) {
        angle = 1.57079649f;
        if (side == 1)
            angle = -angle;
        hero_build_relative_offset(&sideStart, 0.2f, angle, 0.45f, 1);
        hero_build_relative_offset(&sideEnd, 0.2f, angle, -0.45f, 1);
        if (CollLine(&sideStart, &sideEnd, 0x22, g_hero.moby, 0)) {
            if (g_hero_input_lock)
                (g_hero.foot_height)[side] = gravity_get_center_distance(&g_collision_l01_hit.point) -
                                                gravity_get_center_distance((Vec4 *)g_hero.ground_point);
            else
                (g_hero.foot_height)[side] = g_collision_l01_hit.point.f[2] - g_hero.ground_z;
            if (0.4f < math_fabs((g_hero.foot_height)[side]))
                (g_hero.foot_height)[side] = 0.0f;
            func_001290E0(&sideNormal, &g_collision_l01_hit.normal);
            hero_compute_angles_to_local_dir(&sideNormal, &sideAngles);
            if (-0.785398244f < sideAngles.f[1] && sideAngles.f[1] < 0.785398244f)
                (g_hero.foot_pitch)[side] = sideAngles.f[1];
            if (-0.785398244f < sideAngles.f[0] && sideAngles.f[0] < 0.785398244f)
                (g_hero.foot_roll)[side] = sideAngles.f[0];
        } else {
            ((int *)g_hero.foot_height)[side] = 0;
            (g_hero.foot_pitch)[side] = g_hero.ground_pitch;
            (g_hero.foot_roll)[side] = g_hero.ground_roll;
        }
    }
}
