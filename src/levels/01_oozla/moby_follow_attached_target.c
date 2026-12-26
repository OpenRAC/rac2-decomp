#include "names.h"
/* Follows the attached target (two target kinds) and eases the object toward the computed position. */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct OozlaMobyFollowVars {
    /* 0x00 */ u8 pad_00[0x198];
    /* 0x198 */ void *unk_198;
    /* 0x19C */ u8 pad_19C[0x1E8];
    /* 0x384 */ s32 unk_384;
} OozlaMobyFollowVars;

typedef int OozlaQuad __attribute__((mode(TI)));
/* The object table pointer: $gp-relative in delay slots, lui/lw in ordinary flow. */
extern char *g_moby_l01_table MACRO_ADDR;
extern float vec_distance_xy(void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void clamp_vector_length(void *, void *, float);
extern void matrix_from_basis_rows(void *, void *);
extern void transform_vector(void *, void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
/* Keeps the object near the thing it is attached to, easing it toward a spot beside that target each frame. */
void moby_follow_attached_target(Moby *object)
{
    float position[4], offset[4], matrix[16];
    OozlaMobyFollowVars *state = object->pvars;
    Moby *target;
    int index = state->unk_384;
    if (index != -1) {
        target = g_moby_l01_table + (index << 8);
        if (target == 0) return;
        if (target->oclass == 0xA56 /* moby class 2646 */) {
            if (vec_distance_xy(object->position, target->position) > 1.0f) {
                FastVecSub(offset, object->position, target->position);
                vec_scale_to_length(offset, offset, 1.0f);
                FastVecAdd(position, target->position, offset);
            } else {
                qcopy(position, object->position);
            }
            if (position[2] < target->position[2] + 0.01f)
                position[2] = target->position[2] + 0.011f;
        } else if (target->oclass == 0xA53 /* moby class 2643 */) {
            matrix_from_basis_rows(matrix, target->rot_rows);
            FastVecSub(offset, object->position, target->position);
            transform_vector(offset, offset, matrix);
            if (offset[0] > 2.0f) offset[0] = 2.0f;
            else if (offset[0] < -2.0f) offset[0] = -2.0f;
            if (offset[1] > 5.0f) offset[1] = 5.0f;
            else if (offset[1] < -5.0f) offset[1] = -5.0f;
            if (offset[2] < 0.01f) offset[2] = 0.01f;
            matrix_mul_vec3(offset, offset, target->rot_rows);
            FastVecAdd(position, target->position, offset);
        } else {
            qcopy(position, object->position);
        }
        FastVecSub(offset, position, object->position);
        clamp_vector_length(offset, offset, 0.10000001f);
        FastVecAdd(object->position, object->position, offset);
    } else {
        char *attached = state->unk_198;
        if (attached && (*(short *)(attached + 0xAA) == 0xA56 /* moby class 2646 */ || *(short *)(attached + 0xAA) == 0xA53 /* moby class 2643 */))
            state->unk_384 = (attached - g_moby_l01_table) >> 8;
    }
}
