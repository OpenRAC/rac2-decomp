#include "names.h"
/* func_PAL_00332038, the PAL copy of func_003304D8: the same C. */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct VehicleSettleVars {
    /* 0x00 */ u8 pad_00[0x60];
    /* 0x60 */ s32 unk_60;
} VehicleSettleVars;

/* func_PAL_00332038 needs -g (the division keeps its line label, retail's nop
   pair) on top of the -G8 small data, so it has a unit of its own. */

extern float g_vehicle_probe_vectors_b[8][4];
extern float g_vehicle_ground_points_b[8][4];
extern float g_vehicle_gravity_direction[4] __attribute__((sda));
extern float g_coll_hit_position[4];
extern float g_coll_hit_normal[4] __attribute__((sda));
extern int g_vehicle_align_override;
extern float g_ridden_vehicle_probe_lift __attribute__((sda));
extern float g_ridden_vehicle_ground_angle_scale __attribute__((sda));
extern float g_ridden_vehicle_ground_lerp_rate __attribute__((sda));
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
extern float FastSin(float), FastCos(float);
extern void quaternion_to_rotation_basis(void *, void *);
extern void multiply_matrix3x3(void *, void *, void *);

/* Casts the eight ground probes in a fixed order. A hit on a surface that
   func_00300540 accepts sets object state 9 and the state word at +0x60 to 10 instead; otherwise the hit point
   (D_001BAFA0) is kept when its normal (D_001BAFC0) passes the slope test
   or D_001B2844 is set. Then turns the orientation matrix (+0xC0) so its
   third row (+0xE0) follows the mean normal of the kept points and eases
   the position (+0x10) toward their centre along D_001B2830. Without any
   hit it sets state 4 and a velocity along the first row. */
void vehicle_settle_on_ground_pal(Moby *object)
{
    float (*probes)[4] = g_vehicle_probe_vectors_b;
    float edges[8][4];
    float offset[4], center[4], normal[4];
    VehicleSettleVars *state = object->pvars;
    int order[8] = {0, 4, 1, 7, 3, 5, 2, 6};
    float a[4], b[4], c[4], axis[4], matrix[12];
    float target[4];
    int count, hit, i;
    float (*points)[4];
    float (*out)[4];
    float inv, angle;
    char *vehicle = object;

    vec_clear_128(center);
    hit = 0;
    vec_clear_128(normal);
    vec_scale_to_length(offset, g_vehicle_gravity_direction, g_ridden_vehicle_probe_lift + g_ridden_vehicle_probe_lift);
    points = g_vehicle_ground_points_b;
    out = points;
    count = 0;
    for (i = 0; i < 8; i++) {
        float *probe = probes[order[i]];
        FastVecAdd(a, probe, offset);
        if (CollLine(probe, a, 18, object, 0)) {
            hit = 1;
            if (weapon_get_group(GetCollHitMaterial())) {
                object->state = 9;
                state->unk_60 = 8;
                continue;
            }
            FastVecScale(b, g_coll_hit_normal, 0.0009765625f);
            vec_scale_to_length(b, b, 1.0f);
            vec_scale_to_length(c, g_vehicle_gravity_direction, -1.0f);
            if (subtract_integer_with_clamp(FastVecDot(b, c) > 0.5f) || g_vehicle_align_override) {
                qcopy(out, g_coll_hit_position);
                ++out;
                FastVecAdd(center, center, g_coll_hit_position);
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
        Moby *moby = vehicle;
        char *vars = state;
        float (*hits)[4] = points;
        int grounded = hit;

        if (count) {
            inv = 1.0f / IntToFloat(count);
            for (i = 0; i < count; ++i) {
                FastVecSub(a, hits[i], moby->position);
                FastVecSub(b, hits[i + 1 == count ? 0 : i + 1], moby->position);
                vec_scale_to_length(a, a, 1.0f);
                vec_scale_to_length(b, b, 1.0f);
                FastVecCross(edges[i], b, a);
                vec_scale_to_length(edges[i], edges[i], 1.0f);
                FastVecAdd(normal, normal, edges[i]);
            }
            FastVecScale(normal, normal, inv);
            vec_scale_to_length(a, normal, 1.0f);
            vec_scale_to_length(c, moby->rot_rows[2], 1.0f);
            vec_scale_to_length(b, a, 1.0f);
            FastVecCross(axis, c, b);
            angle = FastVecDot(c, b) * (g_ridden_vehicle_ground_angle_scale * 0.5f);
            FastVecScale(b, axis, FastSin(angle));
            b[3] = FastCos(angle);
            quaternion_to_rotation_basis(b, matrix);
            multiply_matrix3x3(moby->rot_rows, matrix, moby->rot_rows);
            FastVecScale(center, center, inv);
            FastVecSub(target, center, moby->position);
            FastVecScale(target, g_vehicle_gravity_direction, FastVecDot(target, g_vehicle_gravity_direction));
            FastVecAdd(target, target, moby->position);
            lerp_vector(moby->position, moby->position, target, g_ridden_vehicle_ground_lerp_rate);
        }
        vec_scale_to_length(a, moby->rot_rows[2], 0.15f);
        FastVecAdd(a, moby->position, a);
        if (!grounded) {
            moby->state = 4;
            vec_scale_to_length(vars, moby->rot_rows, *(float *)(vars + 0x58));
        }
    }
}
