#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct VehicleAlignVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ s32 unk_20;
} VehicleAlignVars;

/* func_00327380 needs -g (the division keeps its line label, retail's nop
   pair) on top of the -G8 small data, so it has a unit of its own. */

extern float g_vehicle_probe_vectors[8][4];
extern float g_vehicle_ground_points[8][4];
extern float g_gravity_direction[4] __attribute__((sda));
extern float g_coll_hit_position[4];
extern float g_coll_hit_normal[4] __attribute__((sda));
extern int g_ground_align_override;
extern float g_vehicle_probe_lift __attribute__((sda));
extern float g_vehicle_ground_angle_scale __attribute__((sda));
extern float g_vehicle_ground_lerp_rate __attribute__((sda));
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
   func_00300540 accepts sets states 9/10 instead; otherwise the hit point
   (D_001BAFA0) is kept when its normal (D_001BAFC0) passes the slope test
   or D_001B27C4 is set. Then turns the orientation matrix (+0xC0) so its
   third row (+0xE0) follows the mean normal of the kept points and eases
   the position (+0x10) toward their centre along D_001B27B0. Without any
   hit it sets state 4 and a velocity along the first row. */
void vehicle_align_to_ground_surface(Moby *object)
{
    float (*probes)[4] = g_vehicle_probe_vectors;
    float edge_normals[8][4];
    float probe_offset[4], centroid[4], mean_normal[4];
    VehicleAlignVars *pvars = object->pvars;
    int probe_order[8] = {0, 4, 1, 7, 3, 5, 2, 6};
    float a[4], b[4], c[4], axis[4], rotation[12];
    float target[4];
    int hit_count, any_hit, i;
    float (*hit_points)[4];
    float (*next_hit)[4];
    float inverse_count, angle;
    char *vehicle = object;

    vec_clear_128(centroid);
    any_hit = 0;
    vec_clear_128(mean_normal);
    vec_scale_to_length(probe_offset, g_gravity_direction, g_vehicle_probe_lift + g_vehicle_probe_lift);
    hit_points = g_vehicle_ground_points;
    next_hit = hit_points;
    hit_count = 0;
    for (i = 0; i < 8; i++) {
        float *probe_start = probes[probe_order[i]];
        FastVecAdd(a, probe_start, probe_offset);
        if (CollLine(probe_start, a, 18, object, 0)) {
            any_hit = 1;
            if (weapon_get_group(GetCollHitMaterial())) {
                object->state = 9;
                pvars->unk_20 = 10;
                continue;
            }
            FastVecScale(b, g_coll_hit_normal, 0.0009765625f);
            vec_scale_to_length(b, b, 1.0f);
            vec_scale_to_length(c, g_gravity_direction, -1.0f);
            if (subtract_integer_with_clamp(FastVecDot(b, c) > 0.5f) || g_ground_align_override) {
                qcopy(next_hit, g_coll_hit_position);
                ++next_hit;
                FastVecAdd(centroid, centroid, g_coll_hit_position);
                ++hit_count;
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
        char *vars = pvars;
        float (*hits)[4] = hit_points;
        int grounded = any_hit;

        if (hit_count) {
            inverse_count = 1.0f / IntToFloat(hit_count);
            for (i = 0; i < hit_count; ++i) {
                FastVecSub(a, hits[i], moby->position);
                FastVecSub(b, hits[i + 1 == hit_count ? 0 : i + 1], moby->position);
                vec_scale_to_length(a, a, 1.0f);
                vec_scale_to_length(b, b, 1.0f);
                FastVecCross(edge_normals[i], b, a);
                vec_scale_to_length(edge_normals[i], edge_normals[i], 1.0f);
                FastVecAdd(mean_normal, mean_normal, edge_normals[i]);
            }
            FastVecScale(mean_normal, mean_normal, inverse_count);
            vec_scale_to_length(a, mean_normal, 1.0f);
            vec_scale_to_length(c, moby->rot_rows[2], 1.0f);
            vec_scale_to_length(b, a, 1.0f);
            FastVecCross(axis, c, b);
            angle = FastVecDot(c, b) * (g_vehicle_ground_angle_scale * 0.5f);
            FastVecScale(b, axis, FastSin(angle));
            b[3] = FastCos(angle);
            quaternion_to_rotation_basis(b, rotation);
            multiply_matrix3x3(moby->rot_rows, rotation, moby->rot_rows);
            FastVecScale(centroid, centroid, inverse_count);
            FastVecSub(target, centroid, moby->position);
            FastVecScale(target, g_gravity_direction, FastVecDot(target, g_gravity_direction));
            FastVecAdd(target, target, moby->position);
            lerp_vector(moby->position, moby->position, target, g_vehicle_ground_lerp_rate);
        }
        vec_scale_to_length(a, moby->rot_rows[2], 0.15f);
        FastVecAdd(a, moby->position, a);
        if (!grounded) {
            moby->state = 4;
            vec_scale_to_length(vars, moby->rot_rows, *(float *)(vars + 0x18));
        }
    }
}
