#include "include_asm.h"
#include "common.h"

/* func_L00_003DE950 needs -g (the division keeps its line label, retail's nop
   pair) on top of the -G8 small data, so it has a unit of its own. */

/* Retail copies the probe order {0, 4, 1, 7, 3, 5, 2, 6} to its stack. */
typedef struct { int index[8]; } GroundProbeOrder;
extern const GroundProbeOrder g_ground_probe_order;

extern float g_ground_probe_offsets[8][4];
extern float g_ground_probe_points[8][4];
extern float g_spider_bot_vector[4] __attribute__((sda));
extern float g_hero_l00_position[4];
extern float g_hero_l00_velocity[4] __attribute__((sda));
extern int g_tracked_moby_flag;
extern float g_ground_probe_distance __attribute__((sda));
extern float g_angle_scale __attribute__((sda));
extern float g_moby_lerp_factor __attribute__((sda));
extern void vec_clear_128(void *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void FastVecCross(void *, void *, void *);
extern void lerp_vector(void *, void *, void *, float);
extern void FastVecScale(void *, void *, float);
extern void vec_scale_to_length(void *, void *, float);
extern float FastVecDot(void *, void *);
extern int CollLine(void *, void *, int, void *, int);
extern int GetCollHitMaterial(void);
extern int weapon_get_group(int);
extern int subtract_integer_with_clamp(int);
extern float IntToFloat(int);
extern float math_fast_sin_or_cos_b(float), math_fast_sin_or_cos_a(float);
extern void quaternion_to_rotation_basis(void *, void *);
extern void multiply_matrix3x3(void *, void *, void *);

/* Casts the eight ground probes in a fixed order. A hit on a surface that
   func_00300540 accepts sets states 9/10 instead; otherwise the hit point
   (D_L00_001BF220) is kept when its normal (D_L00_001BF240) passes the slope test
   or D_L00_001B2B44 is set. Then turns the orientation matrix (+0xC0) so its
   third row (+0xE0) follows the mean normal of the kept points and eases
   the position (+0x10) toward their centre along D_L00_001B2B30. Without any
   hit it sets state 4 and a velocity along the first row. */
void AlignObjectToGroundProbes(char *object)
{
    float (*probes)[4] = g_ground_probe_offsets;
    float edges[8][4];
    float offset[4], center[4], normal[4];
    char *state = *(char **)(object + 0x68);
    GroundProbeOrder order = g_ground_probe_order;
    float scratch_a[4], scratch_b[4], scratch_c[4], axis[4], matrix[12];
    float target[4];
    int count, hit, i;
    float (*points)[4];
    float (*out)[4];
    float inv, angle;
    char *vehicle = object;

    vec_clear_128(center);
    hit = 0;
    vec_clear_128(normal);
    vec_scale_to_length(offset, g_spider_bot_vector, g_ground_probe_distance + g_ground_probe_distance);
    points = g_ground_probe_points;
    out = points;
    count = 0;
    for (i = 0; i < 8; i++) {
        float *probe = probes[order.index[i]];
        FastVecAdd(scratch_a, probe, offset);
        if (CollLine(probe, scratch_a, 18, object, 0)) {
            hit = 1;
            if (weapon_get_group(GetCollHitMaterial())) {
                object[0x20] = 9;
                *(int *)(state + 0x20) = 10;
                continue;
            }
            FastVecScale(scratch_b, g_hero_l00_velocity, 0.0009765625f);
            vec_scale_to_length(scratch_b, scratch_b, 1.0f);
            vec_scale_to_length(scratch_c, g_spider_bot_vector, -1.0f);
            if (subtract_integer_with_clamp(FastVecDot(scratch_b, scratch_c) > 0.5f) || g_tracked_moby_flag) {
                qcopy(out, g_hero_l00_position);
                ++out;
                FastVecAdd(center, center, g_hero_l00_position);
                ++count;
            }
        }
    }

    /* The settling step reads its inputs through local copies. GCSE copy
       propagation goes one copy deep per pass, so PRE still sees moby's
       offsets based on vehicle, and the copies set the size of PRE's hash
       table; together they give the order of the registers PRE creates, which
       is the order of the six spill slots at 0x158..0x16C. */
    {
        char *moby = vehicle;
        char *vars = state;
        float (*hits)[4] = points;
        int grounded = hit;

        if (count) {
            inv = 1.0f / IntToFloat(count);
            for (i = 0; i < count; ++i) {
                FastVecSub(scratch_a, hits[i], moby + 0x10);
                FastVecSub(scratch_b, hits[i + 1 == count ? 0 : i + 1], moby + 0x10);
                vec_scale_to_length(scratch_a, scratch_a, 1.0f);
                vec_scale_to_length(scratch_b, scratch_b, 1.0f);
                FastVecCross(edges[i], scratch_b, scratch_a);
                vec_scale_to_length(edges[i], edges[i], 1.0f);
                FastVecAdd(normal, normal, edges[i]);
            }
            FastVecScale(normal, normal, inv);
            vec_scale_to_length(scratch_a, normal, 1.0f);
            vec_scale_to_length(scratch_c, moby + 0xE0, 1.0f);
            vec_scale_to_length(scratch_b, scratch_a, 1.0f);
            FastVecCross(axis, scratch_c, scratch_b);
            angle = FastVecDot(scratch_c, scratch_b) * (g_angle_scale * 0.5f);
            FastVecScale(scratch_b, axis, math_fast_sin_or_cos_b(angle));
            scratch_b[3] = math_fast_sin_or_cos_a(angle);
            quaternion_to_rotation_basis(scratch_b, matrix);
            multiply_matrix3x3(moby + 0xC0, matrix, moby + 0xC0);
            FastVecScale(center, center, inv);
            FastVecSub(target, center, moby + 0x10);
            FastVecScale(target, g_spider_bot_vector, FastVecDot(target, g_spider_bot_vector));
            FastVecAdd(target, target, moby + 0x10);
            lerp_vector(moby + 0x10, moby + 0x10, target, g_moby_lerp_factor);
        }
        vec_scale_to_length(scratch_a, moby + 0xE0, 0.15f);
        FastVecAdd(scratch_a, moby + 0x10, scratch_a);
        if (!grounded) {
            moby[0x20] = 4;
            vec_scale_to_length(vars, moby + 0xC0, *(float *)(vars + 0x18));
        }
    }
}
