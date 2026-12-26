#include "common.h"
#include "structs/hero.h"

/* Barlow's copy of the hero's ground probe. Adapted from OpenRAC/rac1-decomp
 * src/overlays/l12_hoven/hero_movement.c, Hero_ProbeGround (GPL-3.0), and retail. */


typedef struct {
    unsigned char pad0[0x18];
    void *moby;
    int count;
    float point[4];
    unsigned char pad30[0x10];
    float normal[4];
} ProbeHit;

extern unsigned char g_probe_hit[];
#define hit ((ProbeHit *)D_L04_001BFAC0)
extern int g_current_map_index __attribute__((sda));
extern int g_hero_l04_lock_flag_a __attribute__((sda));
extern int g_hero_l04_lock_flag_b __attribute__((sda));
extern int D_L04_001A8FF0_gp SDATA(D_L04_001A8FF0);

extern float math_fabs(float);
extern void vec_clear_128(void *);
extern int hero_is_in_special_kind_or_mode(void);
extern void BuildOffsetVectorPair(void *, void *, int, float, float);
extern int CollLine(void *, void *, int, int, int);
extern int func_L00_002E2048(void);
extern short GetCollHitMaterial(void);
extern float coll_get_ground_height_at_position(void *, void *);
extern int moby_is_in_special_class_range(void *);
extern unsigned char *moby_get_private_value_0(void *);
extern unsigned char *moby_get_private_value_2(void *);
extern float gravity_get_center_distance(void *);
extern float fast_vec_dist(void *, void *);
extern void func_001290E0(void *, void *);
extern float cam_get_view_space_angle(void *);
extern float fast_arc_tan(float, float);
extern void FastVecSub(void *, void *, void *);
extern float FastVecDot(void *, void *);
extern void vec_compute_flat_direction_from_point(void *, void *, int);
extern f32 ApproachValue(void *, float, float);
extern void FastVecScale(void *, void *, float);
extern void vec_scale_to_length(void *, void *, float);
extern void hero_compute_angles_to_local_dir(void *, void *);
extern void hero_build_relative_offset(void *, float, float, float, int);

/* Looks for the ground under the hero each frame, records its slope and type, and sets the gravity direction. */
void Hero_ProbeGround(void)
{
    float end[4] __attribute__((aligned(16)));
    float start[4] __attribute__((aligned(16)));
    float geom[4] __attribute__((aligned(16)));
    float probe1[4] __attribute__((aligned(16)));
    float probe2[4] __attribute__((aligned(16)));
    float angles[4] __attribute__((aligned(16)));
    float normal[4] __attribute__((aligned(16)));
    float distance, angle, sign, scale;
    int i;
    unsigned char *flags;

    g_hero.ground_normal[2] = 1.0f;
    (g_hero.air_frames)++;
    (g_hero.frames_off_ground)++;
    g_hero.ground_normal[0] = 0;
    g_hero.ground_normal[1] = 0;
    g_hero.ground_slope = 0;
    g_hero.ground_z = 0;
    vec_clear_128((g_hero.ground_point));
    g_hero.on_no_walk_moby = 0;
    g_hero.ground_distance = 32.0f;
    *(int *)&g_hero.ground_moby = 0;
    /* A constant set once and used once in a later block: update_equiv_regs
     * sinks it after sched1, which gives the mode test's constant and load
     * retail's registers (local-alloc's three-qty sort). */
    scale = 2.2f;
    if (g_hero.in_water_frames) {
        (g_hero.in_water_frames)++;
    }
    distance = g_hero.capsule_radius * scale;
    if (HERO_MODE_FALL == g_hero.state.control_mode) {
        distance = g_hero.capsule_radius * 2.9f;
    }
    if (hero_is_in_special_kind_or_mode()) {
        distance = 0;
    }
    BuildOffsetVectorPair(start, end, 1, distance, -48.0f);
    if (!CollLine(start, end, 2, (int)g_hero.moby, 0)) {
        goto tail;
    }
    g_hero.ground_sound_class = func_L00_002E2048();
    if (hit->moby) {
        g_hero.ground_sound_class = 0;
    }
    if (g_current_map_index == 7 && hit->moby) {
        g_hero.ground_sound_class = 1;
    }
    g_hero.ground_type = GetCollHitMaterial();
    if (g_hero.ground_type == GROUND_WATER) {
        g_hero.water_surface_z = coll_get_ground_height_at_position(hit->point, (g_hero.water_surface_normal));
        if (g_hero.motion.pos[2] < g_hero.water_surface_z && g_hero.in_water_frames <= 0) {
            g_hero.in_water_frames = 1;
        }
        if (!CollLine(start, end, 0x24, (int)g_hero.moby, 0)) {
            goto tail;
        }
        g_hero.ground_sound_class = func_L00_002E2048();
    }
    if (g_hero.ground_type == GROUND_ICE_WATER) {
        g_hero.water_surface_z = hit->point[2];
        start[2] = hit->point[2] - 0.01f;
        if (!CollLine(start, end, 4, (int)g_hero.moby, 0)) {
            goto tail;
        }
    }
    if (hit->moby) {
        if (moby_is_in_special_class_range(hit->moby)) {
            g_hero.on_no_walk_moby = 1;
        }
        flags = moby_get_private_value_0(hit->moby);
        if (flags && (*(unsigned short *)(flags + 0x1E) & 8)) {
            g_hero.on_no_walk_moby = 1;
        }
        flags = moby_get_private_value_2(hit->moby);
        if (flags && (*(int *)(flags + 0x3C) & 8)) {
            g_hero.on_no_walk_moby = 1;
        }
    }
    if (hit->count > 0) {
        qcopy((g_hero.ground_point), hit->point);
        g_hero.ground_z = hit->point[2];
        if (g_hero_l04_lock_flag_a) {
            g_hero.ground_z = gravity_get_center_distance(hit->point);
        }
        g_hero.ground_distance = fast_vec_dist((&g_hero.motion), (g_hero.ground_point));
        *(int *)&g_hero.ground_moby = (int)hit->moby;
        func_001290E0((g_hero.ground_normal), hit->normal);
        g_hero.ground_slope = cam_get_view_space_angle(hit->normal);
        g_hero.downhill_yaw = fast_arc_tan(hit->normal[0], hit->normal[1]);
        FastVecSub(geom, (g_hero.ground_point), (&g_hero.motion));
        if (FastVecDot(geom, (g_hero.ground_normal)) > 0.0f) {
            g_hero.ground_distance = -g_hero.ground_distance;
        }
        if (g_hero.ground_distance < 0.02f) {
            g_hero.frames_off_ground = 0;
            if (g_hero.ground_slope <= 0.87266469f || g_hero.gravity_mode) {
                g_hero.air_frames = 0;
                *(int *)&g_hero.last_landed_moby = (int)hit->moby;
            }
        }
    }
tail:
    if (g_hero.motion.pos[2] > g_hero.water_surface_z) {
        g_hero.in_water_frames = 0;
    }
    if (g_hero.air_frames) {
        g_hero.grounded_frames = 0;
    } else {
        (g_hero.grounded_frames)++;
        qcopy((g_hero.last_ground_point), (g_hero.ground_point));
    }
    vec_clear_128((g_hero.gravity_dir));
    switch (g_hero.gravity_mode) {
    case HERO_GRAVITY_WORLD_DOWN:
        g_hero.gravity_dir[2] = -1;
        break;
    case HERO_GRAVITY_OPPOSITE_GROUND_NORMAL:
        if (g_hero_l04_lock_flag_b) {
            vec_compute_flat_direction_from_point((&g_hero.motion), (g_hero.gravity_dir), 0);
        } else if (g_hero.gravity_override[3] != 0.0f) {
            ApproachValue(&g_hero.gravity_override[3], 0.0f, 1.0f);
            qcopy((g_hero.gravity_dir), (g_hero.gravity_override));
        } else {
            qcopy((g_hero.gravity_dir), (g_hero.ground_normal));
            FastVecScale((g_hero.gravity_dir), (g_hero.gravity_dir), -1.0f);
        }
        break;
    case HERO_GRAVITY_TOWARD_REFERENCE_POINT:
        sign = -1.0f;
        if (g_hero.motion.gravity_point[3] > 0) {
            sign = 1.0f;
        }
        FastVecSub((g_hero.gravity_dir), (g_hero.motion.gravity_point), (&g_hero.motion));
        vec_scale_to_length((g_hero.gravity_dir), (g_hero.gravity_dir), sign);
        break;
    }
    g_hero.ground_pitch = 0;
    g_hero.ground_roll = 0;
    g_hero.foot_roll[0] = 0;
    g_hero.foot_roll[1] = 0;
    g_hero.foot_pitch[0] = 0;
    g_hero.foot_pitch[1] = 0;
    g_hero.foot_height[0] = 0;
    g_hero.foot_height[1] = 0;
    if (!(g_hero.ground_distance < 0.25f)) {
        return;
    }
    if (g_hero.state.control_mode != HERO_MODE_IDLE && g_hero.state.control_mode != HERO_MODE_CROUCH && g_hero.state.control_mode != HERO_MODE_NO_CONTROL &&
        g_hero.state.control_mode != HERO_MODE_HURT && !(g_hero.state.control_mode == HERO_MODE_JUMP && g_hero.frames_since_landing) &&
        g_hero.state.control_mode != HERO_MODE_RUN) {
        return;
    }
    hero_compute_angles_to_local_dir((g_hero.ground_normal), geom);
    if (-0.78539824f < geom[1] && geom[1] < 0.78539824f) {
        g_hero.ground_pitch = geom[1];
    }
    if (-0.78539824f < geom[0] && geom[0] < 0.78539824f) {
        g_hero.ground_roll = geom[0];
    }
    for (i = 0; i < 2; i++) {
        angle = 1.57079649f;
        if (i == 1) {
            angle = -angle;
        }
        hero_build_relative_offset(probe1, 0.2f, angle, 0.45f, 1);
        hero_build_relative_offset(probe2, 0.2f, angle, -0.45f, 1);
        if (CollLine(probe1, probe2, 0x22, (int)g_hero.moby, 0)) {
            if (D_L04_001A8FF0_gp) {
                (g_hero.foot_height)[i] = gravity_get_center_distance(hit->point) - gravity_get_center_distance((g_hero.ground_point));
            } else {
                (g_hero.foot_height)[i] = hit->point[2] - g_hero.ground_z;
            }
            if (math_fabs((g_hero.foot_height)[i]) > 0.4f) {
                ((int *)g_hero.foot_height)[i] = 0;
            }
            func_001290E0(normal, hit->normal);
            hero_compute_angles_to_local_dir(normal, angles);
            if (-0.78539824f < angles[1] && angles[1] < 0.78539824f) {
                (g_hero.foot_pitch)[i] = angles[1];
            }
            if (-0.78539824f < angles[0] && angles[0] < 0.78539824f) {
                (g_hero.foot_roll)[i] = angles[0];
            }
        } else {
            ((int *)g_hero.foot_height)[i] = 0;
            (g_hero.foot_pitch)[i] = g_hero.ground_pitch;
            (g_hero.foot_roll)[i] = g_hero.ground_roll;
        }
    }
}
