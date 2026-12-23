/* Steers the hero probe direction and samples vertical bounds with four rays. */
#include "common.h"
typedef struct {
    unsigned char pad0[0xC];
    float scale;
    float position[4];
    unsigned char pad20[0x14];
    unsigned short flags;
    unsigned char pad36[0x3A];
    float center, radius;
    unsigned char pad78[0x45];
    unsigned char opacity;
    unsigned char padbe[0x22];
    float up[4];
} HeroMoby;

typedef struct {
    unsigned char pad0[0x318];
    float ground_height;
    unsigned char pad31c[0x14];
    float f330;
    float f334;
    unsigned char pad338[0x16];
    short f34e;
    unsigned char pad350[0xB60];
    float probe_pitch;
    unsigned char padeb4[0x13DC];
    HeroMoby *f2290;
    int f2294;
    unsigned char pad2298[0x4];
    int f229c;
    unsigned char pad22a0[0x14];
    unsigned char f22b4;
} HeroHeightProbeState;
extern HeroHeightProbeState g_hero_state_base;

extern int g_hero_locked_flag __attribute__((sda));
extern float g_aim_offset_table[] SDATA(D_L00_001A7F48);
extern float g_aim_turn_table[] SDATA(D_L00_001A7F58);
extern char g_hero_l00_position[];
typedef struct { char pad[0x28]; float height; } HitResult;
extern HitResult g_collision_result;
extern char g_quad_copy_buffer[];
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern int CollLine(void *, void *, int, int, int);
extern void FastVecSub(void *, void *, void *);
extern float FastVecDot(void *, void *);
extern float fast_subtract_rotations(float, float);
extern float FastAddRotations(float, float);
extern void func_002A04E8(void *, void *);
extern float mat_fast_helper_a(float, float);
extern float math_fast_sin_or_cos_a(float);
extern float math_fast_sin_or_cos_b(float);
extern float math_fabs(float);
extern void vec_scale_to_length(void *, void *, float);
extern float math_fmin(float, float);
extern float math_max_float(float, float);
/* The bounds also have raw-word clear operations in the retail code. */
#define P g_hero_state_base.f2290
#define O(t, o) (*(t *)((char *)P + (o)))

/* Works out how tall and wide the hero counts as for collisions. It fires four short rays around the hero and uses what they hit. */
void UpdateHeroMobyProbedHeightBounds(void)
{
    float direction[4], ray_start[4], ray_end[4];
    float heading, heading_cos, heading_sin, ground_height;
    int i, near_vertical;

    if (g_hero_state_base.f229c == 18 || g_hero_state_base.f229c == 21 ||
        g_hero_state_base.f2294 == 122 || g_hero_state_base.f229c == 22 ||
        g_hero_state_base.f229c == 31) {
        if (g_hero_state_base.f229c == 18)
            g_hero_state_base.probe_pitch = 1.56f;
        P->flags &= 0xfbff;
        return;
    }
    if (g_hero_state_base.f22b4 == 4)
        return;
    P->flags |= 0x400;
    if (g_hero_locked_flag || (O(float, 0xe8) < 0.99f && g_hero_state_base.f229c != 17)) {
        P->opacity = 255;
        /* Locked to a surface or not upright: a single ray along the moby's up axis; the
           vertical center comes from the hit and the radius from the moby's scale. */
        FastVecScale(direction, P, 0.0009765625f);
        FastVecScale(ray_start, P->up, -16.0f);
        FastVecAdd(ray_start, direction, ray_start);
        if (CollLine(direction, ray_start, 34, 0, 0)) {
            FastVecSub(ray_end, g_hero_l00_position, P->position);
            O(float, 0x70) = FastVecDot(ray_end, P->up);
            O(float, 0x74) = O(float, 0xc) * 0.000244140625f;
        } else {
            O(int, 0x70) = 0;
            O(int, 0x74) = 0;
        }
        g_hero_state_base.probe_pitch = 1.56f;
        return;
    }

    P->opacity = 1;
    {
        float delta, target = 0.97f;
        if (g_hero_state_base.f34e || g_hero_state_base.f229c == 4)
            target = 1.56f;
        delta = fast_subtract_rotations(target, g_hero_state_base.probe_pitch);
        if (delta > 0.052f)
            delta = 0.052f;
        else if (delta < -0.052f)
            delta = -0.052f;
        g_hero_state_base.probe_pitch = FastAddRotations(g_hero_state_base.probe_pitch, delta);
    }
    func_002A04E8(P, direction);
    heading = mat_fast_helper_a(direction[0], direction[1]);
    heading_cos = math_fast_sin_or_cos_a(heading);
    heading_sin = math_fast_sin_or_cos_b(heading);
    {
        float cosine = math_fast_sin_or_cos_a(g_hero_state_base.probe_pitch);
        direction[0] = heading_cos * cosine;
        direction[1] = heading_sin * cosine;
    }
    direction[2] = -math_fast_sin_or_cos_b(g_hero_state_base.probe_pitch);
    qcopy(g_quad_copy_buffer, direction);
    ground_height = g_hero_state_base.ground_height;
    if (ground_height < 1.0f) {
        if (g_hero_state_base.f330 >= 1.0f)
            ground_height = g_hero_state_base.f330;
        else {
            if (g_hero_state_base.f334 > 1.0f)
                ground_height = g_hero_state_base.f334;
            else {
                O(int, 0x70) = 0;
                O(int, 0x74) = 0;
                return;
            }
        }
    }
    near_vertical = 0;
    if (math_fabs(g_hero_state_base.probe_pitch - 1.56f) < 0.1f)
        near_vertical = 1;
    if (!near_vertical) {
        float highest = ground_height, lowest = ground_height;
        float *probeStart = ray_start, *probeEnd = ray_end;
        float *ray_height_offset = g_aim_offset_table, *ray_turn_offset = g_aim_turn_table;

        for (i = 3; i >= 0; ray_height_offset++, i--, ray_turn_offset++) {
            float scale, ray_angle, step, cosine, distance;
            scale = O(float, 0xc) * 0.0009765625f;
            FastVecScale(probeStart, P, 0.0009765625f);
            ray_angle = FastAddRotations(heading, *ray_turn_offset);
            cosine = math_fast_sin_or_cos_a(ray_angle);
            step = scale * 0.35f;
            ray_start[0] += cosine * step;
            ray_start[1] += math_fast_sin_or_cos_b(ray_angle) * step;
            ray_start[2] += *ray_height_offset * scale;
            distance = ((ray_start[2] - ground_height + 0.5f) * 2.0f) / -direction[2];
            vec_scale_to_length(probeEnd, direction, distance);
            FastVecAdd(probeEnd, probeStart, probeEnd);
            if (CollLine(probeStart, probeEnd, 34, 0, 0)) {
                lowest = math_fmin(lowest, g_collision_result.height);
                highest = math_max_float(highest, g_collision_result.height);
            }
        }
        O(float, 0x70) = (lowest + highest) * 0.5f - O(float, 0x18);
        O(float, 0x74) = (highest - lowest) * 0.5f + 0.12f;
        {
            float radius = O(float, 0x74);
            if (radius > 1.0f) {
                O(float, 0x74) = 1.0f;
                O(float, 0x70) += (radius - 1.0f) * 0.5f;
            }
        }
    } else {
        O(float, 0x70) = ground_height - O(float, 0x18);
        O(float, 0x74) = 0.18f;
    }
}
