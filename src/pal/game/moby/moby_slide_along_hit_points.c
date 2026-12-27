#include "common.h"
#include "game/math.h"
#include "game/collision.h"
#include "vector_math.h"

#include "structs/moby.h"
#include "game/gameplay.h"
extern void coll_clamp_movement_vector_pal(char *o, float *p, float *v);

void moby_slide_along_hit_points_pal(Moby *moby)
{
    float contact_local[4] __attribute__((aligned(16)));
    float contact_before[4] __attribute__((aligned(16)));
    float contact_after[4] __attribute__((aligned(16)));
    float drift[4] __attribute__((aligned(16)));
    float edge_axis[4] __attribute__((aligned(16)));
    float down_dir[4] __attribute__((aligned(16)));
    float lever[4] __attribute__((aligned(16)));
    float torque[4] __attribute__((aligned(16)));
    float spin_matrix[3][4] __attribute__((aligned(16)));
    unsigned char *m = moby->pvars;
    float *rotation;

    if (m[0x5C] >= 2) {
        lerp_vector(contact_local, (float *)(*(char **)(m + 0x30) + m[0x59] * 16), (float *)(*(char **)(m + 0x30) + m[0x5A] * 16), 0.5f);
        FastVecSub(edge_axis, (float *)(*(char **)(m + 0x30) + m[0x59] * 16), (float *)(*(char **)(m + 0x30) + m[0x5A] * 16));
        matrix_mul_vec3(edge_axis, edge_axis, (float *)moby->rot_rows);
        rotation = (float *)moby->rot_rows;
    } else {
        qcopy(contact_local, *(char **)(m + 0x30) + m[0x59] * 16);
        rotation = (float *)moby->rot_rows;
    }
    matrix_mul_vec3(contact_before, contact_local, rotation);
    gravity_get_up_direction((float *)moby->position, down_dir, 1);
    FastVecSub(lever, contact_local, (float *)(m + 0x20));
    matrix_mul_vec3(lever, lever, rotation);
    vec_scale_to_length(lever, lever, 1.0f);
    FastVecCross(torque, lever, down_dir);
    vec_scale_to_length(torque, torque, *(float *)(m + 0x4C));
    coll_clamp_movement_vector_pal(moby, (float *)(m + 0x10), torque);
    if (m[0x5C] >= 2)
        vec_scale_by_direction(moby, (float *)(m + 0x10), edge_axis);
    quaternion_to_rotation_basis((float *)(m + 0x10), spin_matrix[0]);
    multiply_matrix3x3(rotation, spin_matrix[0], rotation);
    matrix_mul_vec3(contact_after, contact_local, rotation);
    FastVecSub(drift, contact_after, contact_before);
    FastVecSub((float *)moby->position, (float *)moby->position, drift);
}
