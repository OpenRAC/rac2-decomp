#include "include_asm.h"

#include "common.h"
#include "pvars/electric_orb.h"
#include "structs/moby.h"
#include "structs/vector.h"
extern void set_identity_rotation_rows(void *);
extern void vec_scale_to_length(void *, const void *, float);
extern void FastVecAdd(void *, const void *, const void *);
extern void FastVecSub(void *, const void *, const void *);
extern void FastVecCross(void *, const void *, const void *);
extern unsigned int g_electric_orb_state_color[] __attribute__((sda));
extern float g_electric_basis_length __attribute__((sda));
extern int g_orb_trail_counts[] __attribute__((sda));
extern int g_orb_trail_state[] __attribute__((sda));
extern short g_orb_arm_numerators[] __attribute__((sda));
extern float g_orb_alpha_scale[] __attribute__((sda));
extern Vec4 g_orb_arm_vectors[8][25];
extern Vec4 g_electric_orb_basis_vectors[8];

/* Creates the electric orb at a position and sets up the directions of its eight arms. */
unsigned char *electric_orb_spawn_pal(unsigned char *owner, const Vec4 *position) {
    Moby *object = CreateMoby(0x1316);
    ElectricOrbVars *state;
    Vec4 *x, *y, *z;
    int i, j, k;
    if (object) {
        qcopy(object->position, position);
        set_identity_rotation_rows(object->rot_rows);
        state = object->pvars;
        object->update_dist = 255;
        object->parent = owner;
        state->unk_00 = 4;
        state->rgb = g_electric_orb_state_color[0] & 0xFFFFFF;
        state->alpha_bits = 0;
        state->intensity = 0;
        for (i = 7; i >= 0; --i) g_orb_trail_counts[i] = 0;
        x = (Vec4 *)object->rot_rows;
        z = (Vec4 *)object->rot_rows[2];
        y = (Vec4 *)object->rot_rows[1];
        vec_scale_to_length(g_orb_arm_vectors[0], x, g_electric_basis_length);
        g_electric_orb_basis_vectors[0].q = (VecQuad)z->q;
        vec_scale_to_length(g_orb_arm_vectors[1], y, g_electric_basis_length);
        g_electric_orb_basis_vectors[1].q = (VecQuad)x->q;
        vec_scale_to_length(g_orb_arm_vectors[2], z, g_electric_basis_length);
        g_electric_orb_basis_vectors[2].q = (VecQuad)y->q;
        FastVecAdd(g_orb_arm_vectors[3], x, z);
        vec_scale_to_length(g_orb_arm_vectors[3], g_orb_arm_vectors[3], g_electric_basis_length);
        FastVecCross(&g_electric_orb_basis_vectors[3], g_orb_arm_vectors[3], y);
        vec_scale_to_length(&g_electric_orb_basis_vectors[3], &g_electric_orb_basis_vectors[3], 1.0f);
        FastVecAdd(g_orb_arm_vectors[4], x, y);
        vec_scale_to_length(g_orb_arm_vectors[4], g_orb_arm_vectors[4], g_electric_basis_length);
        FastVecCross(&g_electric_orb_basis_vectors[4], g_orb_arm_vectors[4], z);
        vec_scale_to_length(&g_electric_orb_basis_vectors[4], &g_electric_orb_basis_vectors[4], 1.0f);
        FastVecSub(g_orb_arm_vectors[5], y, z);
        vec_scale_to_length(g_orb_arm_vectors[5], g_orb_arm_vectors[5], g_electric_basis_length);
        FastVecCross(&g_electric_orb_basis_vectors[5], g_orb_arm_vectors[5], x);
        vec_scale_to_length(&g_electric_orb_basis_vectors[5], &g_electric_orb_basis_vectors[5], 1.0f);
        FastVecSub(g_orb_arm_vectors[6], x, z);
        vec_scale_to_length(g_orb_arm_vectors[6], g_orb_arm_vectors[6], g_electric_basis_length);
        FastVecCross(&g_electric_orb_basis_vectors[6], g_orb_arm_vectors[6], y);
        vec_scale_to_length(&g_electric_orb_basis_vectors[6], &g_electric_orb_basis_vectors[6], 1.0f);
        FastVecSub(g_orb_arm_vectors[7], x, y);
        vec_scale_to_length(g_orb_arm_vectors[7], g_orb_arm_vectors[7], g_electric_basis_length);
        FastVecCross(&g_electric_orb_basis_vectors[7], g_orb_arm_vectors[7], z);
        vec_scale_to_length(&g_electric_orb_basis_vectors[7], &g_electric_orb_basis_vectors[7], 1.0f);
        for (j = 7; j >= 0; --j) g_orb_trail_state[j] = 0;
        for (k = 9; k >= 0; --k) g_orb_arm_numerators[k] = 0;
        g_orb_alpha_scale[0] = 1.0f;
    }
    return object;
}
