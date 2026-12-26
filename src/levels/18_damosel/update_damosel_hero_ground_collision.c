#include "common.h"
#include "structs/hero.h"

/* Adapted from public OpenRAC/rac1-decomp hero_collision.c (GPL-3.0),
 * with the measured Going Commando fields and additional gravity probes. */
typedef union { float F; int I; } U32;
typedef union { short H; unsigned short U; } U16;
typedef union { float f[2]; int i[2]; } PAIR;
typedef union { float f[4]; int i[4]; } Vec4;
typedef struct {
    u8 pad0[136];
    float xF88;
    u8 pad8c[472];
    float xF234;
    u8 pad268[56];
    int xI270;
    int xI274;
    float xF278;
    u8 pad2ac[28];
    float xF298;
    u8 pad2cc[52];
    PAIR a2c0;
    PAIR a2c8;
    PAIR a2d0;
    U32 u2d8;
    float xF2dc;
    U32 u2e0;
    U32 u2e4;
    U32 u2e8;
    float xF2ec;
    float xF2f0;
    float xF2f4;
    int xI2f8;
    int xI2fc;
    int xI300;
    u8 pad344[6];
    short xH30a;
    U16 u30c;
    U16 u30e;
    u8 pad350[2240];
    int xIa80;
    u8 padc14[2172];
    short xH12e0;
    u8 pad1492[11];
    u8 xB12ed;
    u8 pad149e[1058];
    int field18c0;
    u8 pad18c4[2508];
    int xI2080;
    int xI2084;
    u8 pad2298[4];
    int xI208c;
    u8 pad22a0[35];
    u8 xB20b3;
} HeroGround;
typedef struct { u8 pad[24]; int i18, i1C; Vec4 v20; u8 pad30[16]; float f40, f44; } Hit;
extern Hit g_hero_ground_hit;
extern char g_ground_query_position[];
extern int g_current_map_index;
extern int g_hero_height_zone_active MACRO_ADDR;
extern int g_enemy_ai_frozen;
extern int hero_is_in_special_kind_or_mode(void);
extern void vec_clear_128(void *);
extern void BuildOffsetVectorPair(void *, void *, int, float, float);
extern int CollLine(void *, void *, int, int, int);
extern int func_L00_002E2048(void), GetCollHitMaterial(void);
extern float coll_get_ground_height_at_position(void *, void *);
extern int moby_is_in_special_class_range(int);
extern u8 *moby_get_private_value_0(int);
extern u8 *moby_get_private_value_2(int);
extern float gravity_get_center_distance(void *);
extern void vec_compute_flat_direction_from_point(void *, void *, int);
extern f32 ApproachValue(float *, float, float);
extern float fast_vec_dist(void *, void *);
extern void func_001290E0(void *, void *);
extern float cam_get_view_space_angle(void *), fast_arc_tan(float, float);
extern void FastVecSub(void *, void *, void *);
extern float FastVecDot(void *, void *);
extern void FastVecScale(void *, void *, float), vec_scale_to_length(void *, void *, float);
extern void hero_compute_angles_to_local_dir(void *, void *);
/* The EE integer and FP argument banks retain their original order. */
extern void hero_build_relative_offset(void *, float, float, float, int);
extern float math_fabs(float);

/* Probes the ground under the hero each frame and records floor height, slope and surface type. */
void UpdateDamoselHeroGroundCollision(void) {
    Vec4 probe_end, probe_start, edge_dir, side_start, side_end, side_tilt, side_normal;
    s32 flag;
    s32 i;
    f32 angle;
    u8 *hit_obj;
    Vec4 *ground_normal;
    HeroGround *hero;

    s32 probe_mode;
    f32 probe_length;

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
    *(int *)&g_hero.ground_moby = 0;
    if (g_hero.in_water_frames != 0) {
        (g_hero.in_water_frames)++;
    }
    probe_mode = 1;
    probe_length = g_hero.capsule_radius * 2.2f;
    if (g_hero.state.control_mode == HERO_MODE_FALL) {
        probe_length = g_hero.capsule_radius * 2.9f;
    }
    if (hero_is_in_special_kind_or_mode()) probe_length = 0.0f;
    BuildOffsetVectorPair(&probe_start, &probe_end, probe_mode, probe_length, -48.0f);
    if (CollLine(&probe_start, &probe_end, 2, (int)g_hero.moby, 0) == 0) {
        goto tail;
    }
    flag = func_L00_002E2048();

    g_hero.ground_sound_class = flag;
    if (g_hero_ground_hit.i18 != 0) g_hero.ground_sound_class = 0;
    if (g_current_map_index == 7 && g_hero_ground_hit.i18 != 0) g_hero.ground_sound_class = 1;
    g_hero.ground_type = GetCollHitMaterial();
    if (g_hero.ground_type == GROUND_WATER) {
        g_hero.water_surface_z = coll_get_ground_height_at_position(g_ground_query_position, g_hero.water_surface_normal);
        if (g_hero.motion.pos[2] < g_hero.water_surface_z && g_hero.in_water_frames <= 0) {
            g_hero.in_water_frames = 1;
        }
        if (CollLine(&probe_start, &probe_end, 0x24, (int)g_hero.moby, 0) == 0) {
            goto tail;
        }
        flag = func_L00_002E2048();
        g_hero.ground_sound_class = flag;
    }
    if (g_hero_ground_hit.i18 != 0) {
        if (moby_is_in_special_class_range(g_hero_ground_hit.i18)) {
            g_hero.on_no_walk_moby = 1;
        }
        hit_obj = moby_get_private_value_0(g_hero_ground_hit.i18);
        if (hit_obj != 0 && (*(u16 *)(hit_obj + 0x1E) & 8)) {
            g_hero.on_no_walk_moby = 1;
        }
        hit_obj = moby_get_private_value_2(g_hero_ground_hit.i18);
        if (hit_obj != 0 && (*(int *)(hit_obj + 0x3c) & 8)) g_hero.on_no_walk_moby = 1;
    }
    if (g_hero_ground_hit.i1C > 0) {
        qcopy(g_hero.ground_point, &g_hero_ground_hit.v20);
        g_hero.ground_z = g_hero_ground_hit.v20.f[2];
        if (g_hero_height_zone_active) g_hero.ground_z = gravity_get_center_distance(&g_hero_ground_hit.v20);
        g_hero.ground_distance = fast_vec_dist(g_hero.motion.pos, g_hero.ground_point);
        *(int *)&g_hero.ground_moby = g_hero_ground_hit.i18;
        func_001290E0(g_hero.ground_normal, (u8 *)&g_hero_ground_hit.f40);
        g_hero.ground_slope = cam_get_view_space_angle((u8 *)&g_hero_ground_hit.f40);
        g_hero.downhill_yaw = fast_arc_tan(g_hero_ground_hit.f40, g_hero_ground_hit.f44);
        FastVecSub(&edge_dir, g_hero.ground_point, g_hero.motion.pos);
        if (0.0f < FastVecDot(&edge_dir, g_hero.ground_normal)) {
            g_hero.ground_distance = -g_hero.ground_distance;
        }
        if (g_hero.ground_distance < 0.02f) {
            g_hero.frames_off_ground = 0;
            if (g_hero.ground_slope <= 0.87266469f || g_hero.gravity_mode != HERO_GRAVITY_WORLD_DOWN) {
                g_hero.air_frames = 0;
                *(int *)&g_hero.last_landed_moby = g_hero_ground_hit.i18;
            }
        }
    }
tail:
    if (g_hero.motion.pos[2] > g_hero.water_surface_z) g_hero.in_water_frames = 0;
    if (g_hero.air_frames != 0) g_hero.grounded_frames = 0;
    else {
        (g_hero.grounded_frames)++;
        qcopy(g_hero.last_ground_point, g_hero.ground_point);
    }
    ground_normal = (Vec4 *)g_hero.gravity_dir;
    vec_clear_128(ground_normal);
    hero = (HeroGround *)((u8 *)ground_normal - 0x2C0);
    switch (hero->xB20b3) {
    case 0:
        hero->xF298 = -1.0f;
        break;
    case 1:
        if (g_enemy_ai_frozen) vec_compute_flat_direction_from_point((u8 *)ground_normal - 0x240, ground_normal, 0);
        else if (*(float *)((u8 *)hero + 0x2fc) != 0.0f) {
            ApproachValue((float *)((u8 *)ground_normal + 0x3c), 0.0f, 1.0f);
            qcopy(ground_normal, (u8 *)ground_normal + 0x30);
        } else {
            qcopy(ground_normal, (u8 *)ground_normal - 0x20);
            FastVecScale(ground_normal, ground_normal, -1.0f);
        }
        break;
    case 2:
        angle = -1.0f;
        if (*(float *)((u8 *)hero + 0xbc) > 0.0f) angle = 1.0f;
        FastVecSub(ground_normal, (u8 *)ground_normal - 0x210, (u8 *)ground_normal - 0x240);
        vec_scale_to_length(ground_normal, ground_normal, angle);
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
    if (!(g_hero.state.control_mode == HERO_MODE_IDLE || g_hero.state.control_mode == HERO_MODE_CROUCH || g_hero.state.control_mode == HERO_MODE_NO_CONTROL || g_hero.state.control_mode == HERO_MODE_HURT || (g_hero.state.control_mode == HERO_MODE_JUMP && g_hero.frames_since_landing) || g_hero.state.control_mode == HERO_MODE_RUN)) {
        return;
    }
    hero_compute_angles_to_local_dir(g_hero.ground_normal, &edge_dir);
    if (-0.785398244f < edge_dir.f[1] && edge_dir.f[1] < 0.785398244f) {
        g_hero.ground_pitch = edge_dir.f[1];
    }
    if (-0.785398244f < edge_dir.f[0] && edge_dir.f[0] < 0.785398244f) {
        g_hero.ground_roll = edge_dir.f[0];
    }
    for (i = 0; i < 2; i++) {
        angle = 1.57079649f;
        if (i == 1) {
            angle = -angle;
        }
        hero_build_relative_offset(&side_start, 0.2f, angle, 0.45f, 1);
        hero_build_relative_offset(&side_end, 0.2f, angle, -0.45f, 1);
        if (CollLine(&side_start, &side_end, 0x22, (int)g_hero.moby, 0)) {
            if (g_hero_height_zone_active) (g_hero.foot_height)[i] = gravity_get_center_distance(&g_hero_ground_hit.v20) - gravity_get_center_distance(g_hero.ground_point);
            else (g_hero.foot_height)[i] = g_hero_ground_hit.v20.f[2] - g_hero.ground_z;
            if (0.4f < math_fabs((g_hero.foot_height)[i])) {
                (g_hero.foot_height)[i] = 0.0f;
            }
            func_001290E0(&side_normal, (u8 *)&g_hero_ground_hit.f40);
            hero_compute_angles_to_local_dir(&side_normal, &side_tilt);
            if (-0.785398244f < side_tilt.f[1] && side_tilt.f[1] < 0.785398244f) {
                (g_hero.foot_pitch)[i] = side_tilt.f[1];
            }
            if (-0.785398244f < side_tilt.f[0] && side_tilt.f[0] < 0.785398244f) {
                (g_hero.foot_roll)[i] = side_tilt.f[0];
            }
        } else {
            ((int *)g_hero.foot_height)[i] = 0;
            (g_hero.foot_pitch)[i] = g_hero.ground_pitch;
            (g_hero.foot_roll)[i] = g_hero.ground_roll;
        }
    }
}
