#include "common.h"
#include "structs/hero.h"

extern float FastVecDot(void *, void *);
extern float ApproachValue(float *, float, float);
extern int g_hero_l07_lock_flag MACRO_ADDR;
extern void vec_scale_to_length(void *, void *, float);
extern void vec_clear_128(void *);
extern int GetCollHitMaterial(void);
extern int CollLine(void *, void *, int, void *, void *);
extern void FastVecScale(void *, void *, float);
typedef int GroundQuad __attribute__((mode(TI)));
typedef struct { char prefix[0x18]; unsigned char *object; int count; float position[4]; char gap[16]; float normal[4]; } GroundCollision;
extern int g_current_map_index __attribute__((sda));
extern int g_hero_l07_busy_flag __attribute__((sda));
extern GroundCollision g_collision_l07_result;
extern int hero_is_in_special_kind_or_mode(void);
extern void BuildOffsetVectorPair(void *, void *, int, float, float);
extern int func_L00_002E2048(void);
extern float coll_get_ground_height_at_position(float *, void *);
extern int moby_is_in_special_class_range(char *);
extern char *moby_get_private_value_0(unsigned char *);
extern char *moby_get_private_value_2(unsigned char *);
extern float gravity_get_center_distance(char *);
extern float fast_vec_dist(void *, void *);
extern void func_001290E0(void *, void *);
extern float cam_get_view_space_angle(void *);
extern float fast_arc_tan(float, float);
extern void FastVecSub(void *, void *, void *);
extern void vec_compute_flat_direction_from_point(char *, char *, int);
extern void hero_compute_angles_to_local_dir(void *, float *);
extern void hero_build_relative_offset(float *, float, float, int, float);
extern float math_fabs(float);
/* This entry is +0x24 inside the catalogued ASM extent, not a new function identity. */

typedef struct GroundView {
    unsigned char pad0[128];
    struct {
        unsigned char pad80[8];
        float field_88;
        unsigned char tail[4];
    } vector_80;
    unsigned char pad90[32];
    struct {
        unsigned char padb0[12];
        float field_bc;
    } vector_b0;
    unsigned char padc0[420];
    float field_264;
    unsigned char pad268[56];
    struct {
        int field_2a0;
        int field_2a4;
        float field_2a8;
        unsigned char tail[4];
    } vector_2a0;
    struct {
        unsigned char tail[16];
    } vector_2b0;
    struct {
        unsigned char pad2c0[8];
        float field_2c8;
        unsigned char tail[4];
    } vector_2c0;
    struct {
        unsigned char tail[16];
    } vector_2d0;
    struct {
        unsigned char tail[16];
    } vector_2e0;
    struct {
        unsigned char pad2f0[12];
        float field_2fc;
    } vector_2f0;
    float footHeight[2];
    float footYaw[2];
    float footPitch[2];
    float ground_height; /* 0x318 */
    float ground_distance; /* 0x31C */
    float slope_angle; /* 0x320 */
    float field_324;
    float field_328;
    float slope_direction; /* 0x32C */
    float field_330;
    float field_334;
    int field_338;
    int ground_object; /* 0x33C */
    int field_340;
    unsigned char pad344[6];
    short field_34a;
    short field_34c;
    short field_34e;
    unsigned char pad350[332];
    unsigned char field_49c;
    unsigned char pad49d[1907];
    int field_c10;
    unsigned char padc14[2172];
    short field_1490;
    unsigned char pad1492[11];
    unsigned char field_149d;
    unsigned char pad149e[1058];
    int field_18c0;
    unsigned char pad18c4[2508];
    char * field_2290;
    int field_2294;
    unsigned char pad2298[4];
    int field_229c;
    unsigned char pad22a0[35];
    unsigned char field_22c3;
} GroundView;

/* Checks the ground under the hero each frame: finds the floor height and slope, and works out how his feet should tilt. */
void hero_l07_update_ground_contact(void)
{
    float end[4];
    float start[4];
    float difference[4];
    float left[4];
    float right[4];
    float angles[2];
    float normal[4];
    float reach, scale;
    int side;
    ++g_hero.air_frames;
    g_hero.ground_normal[2] = 1.0f;
    ++g_hero.frames_off_ground;
    g_hero.ground_normal[0] = 0;
    g_hero.ground_normal[1] = 0;
    g_hero.ground_slope = 0.0f;
    g_hero.ground_z = 0.0f;
    vec_clear_128((GroundQuad *)(&((GroundView *)&g_hero)->vector_2d0));
    g_hero.on_no_walk_moby = 0;
    g_hero.ground_distance = 32.0f;
    *(int *)&g_hero.ground_moby = 0;
    scale = 2.2f;
    if (g_hero.in_water_frames)
        ++g_hero.in_water_frames;
    reach = g_hero.capsule_radius * scale;
    if (g_hero.state.control_mode == HERO_MODE_FALL)
        reach = g_hero.capsule_radius * 2.9f;
    if (hero_is_in_special_kind_or_mode())
        reach = 0.0f;
    BuildOffsetVectorPair(start, end, 1, reach, -48.0f);
    if (CollLine(start, end, 2, g_hero.moby, 0)) {
        g_hero.ground_sound_class = func_L00_002E2048();
        if (g_collision_l07_result.object)
            g_hero.ground_sound_class = 0;
        if (g_current_map_index == 7 && g_collision_l07_result.object)
            g_hero.ground_sound_class = 1;
        g_hero.ground_type = GetCollHitMaterial();
        if (!g_hero.ground_type) {
            g_hero.water_surface_z = coll_get_ground_height_at_position(g_collision_l07_result.position, &((GroundView *)&g_hero)->vector_2b0);
            if (g_hero.motion.pos[2] < g_hero.water_surface_z && g_hero.in_water_frames < 1)
                g_hero.in_water_frames = 1;
            if (!CollLine(start, end, 0x24, g_hero.moby, 0))
                goto contacts_done;
            g_hero.ground_sound_class = func_L00_002E2048();
        }
        if (g_hero.ground_type == GROUND_ICE_WATER) {
            start[2] = g_collision_l07_result.position[2] - 0.01f;
            g_hero.water_surface_z = g_collision_l07_result.position[2];
            if (!CollLine(start, end, 4, g_hero.moby, 0))
                goto contacts_done;
        }
        if (g_hero.ground_type == GROUND_QUICKSAND) {
            start[2] = g_collision_l07_result.position[2] - 0.01f;
            g_hero.sink_surface_z = g_collision_l07_result.position[2];
            if (!CollLine(start, end, 4, g_hero.moby, 0))
                goto contacts_done;
        }
        if (g_hero.ground_type == GROUND_DEADLY) {
            g_hero.sink_surface_z = g_collision_l07_result.position[2];
        } else {
            if (g_collision_l07_result.object) {
                unsigned char *record;
                if (moby_is_in_special_class_range((char *)g_collision_l07_result.object))
                    g_hero.on_no_walk_moby = 1;
                record = (unsigned char *)moby_get_private_value_0(g_collision_l07_result.object);
                if (record && (*(unsigned short *)(record + 0x1e) & 8))
                    g_hero.on_no_walk_moby = 1;
                record = (unsigned char *)moby_get_private_value_2(g_collision_l07_result.object);
                if (record && (*(unsigned int *)(record + 0x3c) & 8))
                    g_hero.on_no_walk_moby = 1;
            }
            if (g_collision_l07_result.count > 0) {
                qcopy(&((GroundView *)&g_hero)->vector_2d0, g_collision_l07_result.position);
                g_hero.ground_z = g_collision_l07_result.position[2];
                if (g_hero_l07_lock_flag)
                    g_hero.ground_z = gravity_get_center_distance((char *)g_collision_l07_result.position);
                g_hero.ground_distance = fast_vec_dist(&((GroundView *)&g_hero)->vector_80, &((GroundView *)&g_hero)->vector_2d0);
                *(int *)&g_hero.ground_moby = (int)g_collision_l07_result.object;
                func_001290E0(&((GroundView *)&g_hero)->vector_2a0, g_collision_l07_result.normal);
                g_hero.ground_slope = cam_get_view_space_angle(g_collision_l07_result.normal);
                g_hero.downhill_yaw = fast_arc_tan(g_collision_l07_result.normal[0], g_collision_l07_result.normal[1]);
                FastVecSub(difference, &((GroundView *)&g_hero)->vector_2d0, &((GroundView *)&g_hero)->vector_80);
                if (FastVecDot(difference, &((GroundView *)&g_hero)->vector_2a0) > 0.0f)
                    g_hero.ground_distance = -g_hero.ground_distance;
                if (g_hero.ground_distance < 0.02f) {
                    g_hero.frames_off_ground = 0;
                    if (g_hero.ground_slope <= 0.8726646900177002f || g_hero.gravity_mode) {
                        g_hero.air_frames = 0;
                        *(int *)&g_hero.last_landed_moby = (int)g_collision_l07_result.object;
                    }
                }
            }
        }
    }
contacts_done:
    if (g_hero.motion.pos[2] > g_hero.water_surface_z)
        g_hero.in_water_frames = 0;
    if (g_hero.air_frames) {
        g_hero.grounded_frames = 0;
    } else {
        ++g_hero.grounded_frames;
        qcopy(&((GroundView *)&g_hero)->vector_2e0, &((GroundView *)&g_hero)->vector_2d0);
        if (g_hero.state.current != HERO_STATE_BURN_JUMP)
            g_hero.sink_jump_count = 0;
    }
    vec_clear_128((GroundQuad *)(&((GroundView *)&g_hero)->vector_2c0));
    switch (g_hero.gravity_mode) {
    case HERO_GRAVITY_WORLD_DOWN:
        g_hero.gravity_dir[2] = -1.0f;
        break;
    case HERO_GRAVITY_OPPOSITE_GROUND_NORMAL:
        if (g_hero_l07_busy_flag) {
            vec_compute_flat_direction_from_point((char *)&((GroundView *)&g_hero)->vector_80, (char *)&((GroundView *)&g_hero)->vector_2c0, 0);
        } else {
            if (g_hero.gravity_override[3] != 0.0f) {
                ApproachValue(&g_hero.gravity_override[3], 0.0f, 1.0f);
                qcopy(&((GroundView *)&g_hero)->vector_2c0, &((GroundView *)&g_hero)->vector_2f0);
            } else {
                qcopy(&((GroundView *)&g_hero)->vector_2c0, &((GroundView *)&g_hero)->vector_2a0);
                FastVecScale(&((GroundView *)&g_hero)->vector_2c0, &((GroundView *)&g_hero)->vector_2c0, -1.0f);
            }
        }
        break;
    case HERO_GRAVITY_TOWARD_REFERENCE_POINT:
        {
            float sign = -1.0f;
            if (g_hero.motion.gravity_point[3] > 0.0f)
                sign = 1.0f;
            FastVecSub(&((GroundView *)&g_hero)->vector_2c0, &((GroundView *)&g_hero)->vector_b0, &((GroundView *)&g_hero)->vector_80);
            vec_scale_to_length(&((GroundView *)&g_hero)->vector_2c0, &((GroundView *)&g_hero)->vector_2c0, sign);
        }
        break;
    }
    g_hero.ground_pitch = 0.0f;
    g_hero.ground_roll = 0.0f;
    g_hero.foot_roll[0] = 0;
    g_hero.foot_roll[1] = 0;
    g_hero.foot_pitch[0] = 0;
    g_hero.foot_pitch[1] = 0;
    g_hero.foot_height[0] = 0;
    g_hero.foot_height[1] = 0;
    if (g_hero.ground_distance < 0.25f &&
        (g_hero.state.control_mode == HERO_MODE_IDLE || g_hero.state.control_mode == HERO_MODE_CROUCH || g_hero.state.control_mode == HERO_MODE_NO_CONTROL || g_hero.state.control_mode == HERO_MODE_HURT ||
         (g_hero.state.control_mode == HERO_MODE_JUMP && g_hero.frames_since_landing) || g_hero.state.control_mode == HERO_MODE_RUN)) {
        hero_compute_angles_to_local_dir(&((GroundView *)&g_hero)->vector_2a0, difference);
        if (difference[1] > -0.7853982448577881f && difference[1] < 0.7853982448577881f)
            g_hero.ground_pitch = difference[1];
        if (difference[0] > -0.7853982448577881f && difference[0] < 0.7853982448577881f)
            g_hero.ground_roll = difference[0];
        for (side = 0; side < 2; ++side) {
            float angle = 1.5707964897155762f;
            if (side == 1)
                angle = -angle;
            hero_build_relative_offset(left, 0.2f, angle, 1, 0.44999998807907104f);
            hero_build_relative_offset(right, 0.2f, angle, 1, -0.44999998807907104f);
            if (CollLine(left, right, 0x22, g_hero.moby, 0)) {
                if (g_hero_l07_lock_flag) {
                    float firstHeight = gravity_get_center_distance((char *)g_collision_l07_result.position);
                    (g_hero.foot_height)[side] = firstHeight - gravity_get_center_distance((char *)&((GroundView *)&g_hero)->vector_2d0);
                } else {
                    (g_hero.foot_height)[side] = g_collision_l07_result.position[2] - g_hero.ground_z;
                }
                if (math_fabs((g_hero.foot_height)[side]) > 0.4f)
                    (g_hero.foot_height)[side] = 0.0f;
                func_001290E0(normal, g_collision_l07_result.normal);
                hero_compute_angles_to_local_dir(normal, angles);
                if (angles[1] > -0.7853982448577881f && angles[1] < 0.7853982448577881f)
                    (g_hero.foot_pitch)[side] = angles[1];
                if (angles[0] > -0.7853982448577881f && angles[0] < 0.7853982448577881f)
                    (g_hero.foot_roll)[side] = angles[0];
            } else {
                (g_hero.foot_height)[side] = 0.0f;
                (g_hero.foot_pitch)[side] = g_hero.ground_pitch;
                (g_hero.foot_roll)[side] = g_hero.ground_roll;
            }
        }
    }
}
