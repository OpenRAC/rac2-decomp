#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct OozlaMobyFollowVars {
    /* 0x00 */ u8 pad_00[0x198];
    /* 0x198 */ void *unk_198;
    /* 0x19C */ u8 pad_19C[0x1E8];
    /* 0x384 */ s32 unk_384;
} OozlaMobyFollowVars;

extern char *g_moby_l01_table MACRO_ADDR;
extern float vec_distance_xy(void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void clamp_vector_length(void *, void *, float);
extern void matrix_from_basis_rows(void *, void *);
extern void transform_vector(void *, void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);

/* Keeps the object near the thing it is attached to, easing it toward a spot beside that target each frame (PAL version). */
void moby_follow_attached_target_pal(Moby *moby)
{
    float position[4], offset[4], matrix[16];
    OozlaMobyFollowVars *state = moby->pvars;
    Moby *target;
    int index = state->unk_384;
    if (index != -1) {
        target = g_moby_l01_table + (index << 8);
        if (target == 0) return;
        if (target->oclass == 0xA56) {
            if (vec_distance_xy(moby->position, target->position) > 1.0f) {
                FastVecSub(offset, moby->position, target->position);
                vec_scale_to_length(offset, offset, 1.0f);
                FastVecAdd(position, target->position, offset);
            } else {
                qcopy(position, moby->position);
            }
            if (position[2] < target->position[2] + 0.01f)
                position[2] = target->position[2] + 0.011f;
        } else if (target->oclass == 0xA53) {
            matrix_from_basis_rows(matrix, target->rot_rows);
            FastVecSub(offset, moby->position, target->position);
            transform_vector(offset, offset, matrix);
            if (offset[0] > 2.0f) offset[0] = 2.0f;
            else if (offset[0] < -2.0f) offset[0] = -2.0f;
            if (offset[1] > 5.0f) offset[1] = 5.0f;
            else if (offset[1] < -5.0f) offset[1] = -5.0f;
            if (offset[2] < 0.01f) offset[2] = 0.01f;
            matrix_mul_vec3(offset, offset, target->rot_rows);
            FastVecAdd(position, target->position, offset);
        } else {
            qcopy(position, moby->position);
        }
        FastVecSub(offset, position, moby->position);
        clamp_vector_length(offset, offset, 0.120000005f);
        FastVecAdd(moby->position, moby->position, offset);
    } else {
        char *attached = state->unk_198;
        if (attached && (*(short *)(attached + 0xAA) == 0xA56 || *(short *)(attached + 0xAA) == 0xA53))
            state->unk_384 = (attached - g_moby_l01_table) >> 8;
    }
}
