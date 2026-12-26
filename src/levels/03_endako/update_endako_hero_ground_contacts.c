#include "names.h"
/* Endako's copy of the hero's ground probe. Adapted from OpenRAC/rac1-decomp
 * src/overlays/l05_rilgar/hero_collision.c, HeroL05_GroundProbe (GPL-3.0), and retail.
 * Field names follow the matched copy in L04_002D38E8-probe.c. */
#include "common.h"
#include "structs/hero.h"

extern float FastVecDot(void *, void *);
extern float ApproachValue(float *, float, float);
extern int g_hero_l03_block_flag MACRO_ADDR;
extern void vec_scale_to_length(void *, void *, float);
extern void vec_clear_128(void *);
extern int GetCollHitMaterial(void);
extern int CollLine(void *, void *, int, void *, void *);
extern void FastVecScale(void *, void *, float);
typedef int GroundQuad __attribute__((mode(TI)));
typedef struct { char prefix[0x18]; unsigned char *object; int count; float position[4]; char gap[16]; float normal[4]; } GroundCollision;
extern int g_current_map_index __attribute__((sda));
extern int g_hero_l03_lock_flag __attribute__((sda));
extern GroundCollision g_hero_ground_collision;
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

typedef struct ProbeHero {
    unsigned char pad0[128];
    struct {
        unsigned char pad80[8];
        float z;
        unsigned char tail[4];
    } position;
    unsigned char pad90[32];
    struct {
        unsigned char padb0[12];
        float w;
    } referencePoint;
    unsigned char padc0[420];
    float capsuleRadius;
    unsigned char pad268[56];
    struct {
        int x;
        int y;
        float z;
        unsigned char tail[4];
    } groundNormal;
    struct {
        unsigned char tail[16];
    } waterSurfaceNormal;
    struct {
        unsigned char pad2c0[8];
        float z;
        unsigned char tail[4];
    } gravityDir;
    struct {
        unsigned char tail[16];
    } groundPoint;
    struct {
        unsigned char tail[16];
    } lastGroundPoint;
    struct {
        unsigned char pad2f0[12];
        float w;
    } f2f0;
    float sideHeight[2];
    float sidePitch[2];
    float sideRoll[2];
    float groundZ;
    float groundDistance;
    float groundSlope;
    float groundPitch;
    float groundRoll;
    float downhillYaw;
    float waterSurfaceZ;
    float field_334;
    int inWaterFrames;
    int groundMoby;
    int groundedFrames;
    unsigned char pad344[6];
    short onFlaggedGroundMoby;
    short framesOffGround;
    short airFrames;
    unsigned char pad350[332];
    unsigned char f49c;
    unsigned char pad49d[1907];
    int lastLandedMoby;
    unsigned char padc14[2172];
    short groundType;
    unsigned char pad1492[11];
    unsigned char groundSoundClass;
    unsigned char pad149e[1058];
    int field_18c0;
    unsigned char pad18c4[2508];
    char * moby;
    int field_2294;
    unsigned char pad2298[4];
    int controlMode;
    unsigned char pad22a0[35];
    unsigned char gravityMode;
} ProbeHero;

/* Checks the ground under the hero each frame and records its height, slope, tilt and type. Also updates the gravity direction and water state. */
void UpdateEndakoHeroGroundContacts(void)
{
    float end[4];
    float start[4];
    float difference[4];
    float left[4];
    float right[4];
    float angles[2];
    float normal[4];
    float reach;
    float scale;
    int side;
    ++g_hero.air_frames;
    g_hero.ground_normal[2] = 1.0f;
    ++g_hero.frames_off_ground;
    g_hero.ground_normal[0] = 0;
    g_hero.ground_normal[1] = 0;
    g_hero.ground_slope = 0.0f;
    g_hero.ground_z = 0.0f;
    vec_clear_128((GroundQuad *)(&((ProbeHero *)&g_hero)->groundPoint));
    g_hero.on_no_walk_moby = 0;
    g_hero.ground_distance = 32.0f;
    *(int *)&g_hero.ground_moby = 0;
    /* A constant set once and used once in a later block: update_equiv_regs
     * sinks it after sched1, which gives the mode test's constant and load
     * retail's registers (local-alloc's three-qty sort). */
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
        if (g_hero_ground_collision.object)
            g_hero.ground_sound_class = 0;
        if (g_current_map_index == 7 && g_hero_ground_collision.object)
            g_hero.ground_sound_class = 1;
        g_hero.ground_type = GetCollHitMaterial();
        if (!g_hero.ground_type) {
            g_hero.water_surface_z = coll_get_ground_height_at_position(g_hero_ground_collision.position, &((ProbeHero *)&g_hero)->waterSurfaceNormal);
            if (g_hero.motion.pos[2] < g_hero.water_surface_z && g_hero.in_water_frames < 1)
                g_hero.in_water_frames = 1;
            if (!CollLine(start, end, 0x24, g_hero.moby, 0))
                goto contacts_done;
            g_hero.ground_sound_class = func_L00_002E2048();
        }
        if (g_hero.ground_type != GROUND_BURNING || (unsigned int)(g_hero.state.current - 0x79) > 1) {
            if (g_hero_ground_collision.object) {
                unsigned char *record;
                if (moby_is_in_special_class_range((char *)g_hero_ground_collision.object))
                    g_hero.on_no_walk_moby = 1;
                record = (unsigned char *)moby_get_private_value_0(g_hero_ground_collision.object);
                if (record && (*(unsigned short *)(record + 0x1e) & 8))
                    g_hero.on_no_walk_moby = 1;
                record = (unsigned char *)moby_get_private_value_2(g_hero_ground_collision.object);
                if (record && (*(unsigned int *)(record + 0x3c) & 8))
                    g_hero.on_no_walk_moby = 1;
            }
            if (g_hero_ground_collision.count > 0) {
                qcopy(&((ProbeHero *)&g_hero)->groundPoint, g_hero_ground_collision.position);
                g_hero.ground_z = g_hero_ground_collision.position[2];
                if (g_hero_l03_block_flag)
                    g_hero.ground_z = gravity_get_center_distance((char *)g_hero_ground_collision.position);
                g_hero.ground_distance = fast_vec_dist(&((ProbeHero *)&g_hero)->position, &((ProbeHero *)&g_hero)->groundPoint);
                *(int *)&g_hero.ground_moby = (int)g_hero_ground_collision.object;
                func_001290E0(&((ProbeHero *)&g_hero)->groundNormal, g_hero_ground_collision.normal);
                g_hero.ground_slope = cam_get_view_space_angle(g_hero_ground_collision.normal);
                g_hero.downhill_yaw = fast_arc_tan(g_hero_ground_collision.normal[0], g_hero_ground_collision.normal[1]);
                FastVecSub(difference, &((ProbeHero *)&g_hero)->groundPoint, &((ProbeHero *)&g_hero)->position);
                if (FastVecDot(difference, &((ProbeHero *)&g_hero)->groundNormal) > 0.0f)
                    g_hero.ground_distance = -g_hero.ground_distance;
                if (g_hero.ground_distance < 0.02f) {
                    g_hero.frames_off_ground = 0;
                    if (g_hero.ground_slope <= 0.8726646900177002f || g_hero.gravity_mode) {
                        g_hero.air_frames = 0;
                        *(int *)&g_hero.last_landed_moby = (int)g_hero_ground_collision.object;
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
        qcopy(&((ProbeHero *)&g_hero)->lastGroundPoint, &((ProbeHero *)&g_hero)->groundPoint);
    }
    vec_clear_128((GroundQuad *)(&((ProbeHero *)&g_hero)->gravityDir));
    switch (g_hero.gravity_mode) {
    case HERO_GRAVITY_WORLD_DOWN:
        g_hero.gravity_dir[2] = -1.0f;
        break;
    case HERO_GRAVITY_OPPOSITE_GROUND_NORMAL:
        if (g_hero_l03_lock_flag) {
            vec_compute_flat_direction_from_point((char *)&((ProbeHero *)&g_hero)->position, (char *)&((ProbeHero *)&g_hero)->gravityDir, 0);
        } else {
            if (g_hero.gravity_override[3] != 0.0f) {
                ApproachValue(&g_hero.gravity_override[3], 0.0f, 1.0f);
                qcopy(&((ProbeHero *)&g_hero)->gravityDir, &((ProbeHero *)&g_hero)->f2f0);
            } else {
                qcopy(&((ProbeHero *)&g_hero)->gravityDir, &((ProbeHero *)&g_hero)->groundNormal);
                FastVecScale(&((ProbeHero *)&g_hero)->gravityDir, &((ProbeHero *)&g_hero)->gravityDir, -1.0f);
            }
        }
        break;
    case HERO_GRAVITY_TOWARD_REFERENCE_POINT:
        {
            float sign = -1.0f;
            if (g_hero.motion.gravity_point[3] > 0.0f)
                sign = 1.0f;
            FastVecSub(&((ProbeHero *)&g_hero)->gravityDir, &((ProbeHero *)&g_hero)->referencePoint, &((ProbeHero *)&g_hero)->position);
            vec_scale_to_length(&((ProbeHero *)&g_hero)->gravityDir, &((ProbeHero *)&g_hero)->gravityDir, sign);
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
        hero_compute_angles_to_local_dir(&((ProbeHero *)&g_hero)->groundNormal, difference);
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
                if (g_hero_l03_block_flag) {
                    float firstHeight = gravity_get_center_distance((char *)g_hero_ground_collision.position);
                    (g_hero.foot_height)[side] = firstHeight - gravity_get_center_distance((char *)&((ProbeHero *)&g_hero)->groundPoint);
                } else {
                    (g_hero.foot_height)[side] = g_hero_ground_collision.position[2] - g_hero.ground_z;
                }
                if (math_fabs((g_hero.foot_height)[side]) > 0.4f)
                    (g_hero.foot_height)[side] = 0.0f;
                func_001290E0(normal, g_hero_ground_collision.normal);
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
