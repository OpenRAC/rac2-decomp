#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SiberiusBeamGetVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ void *unk_20;
} SiberiusBeamGetVars;

extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void vec_transform_by_object_or_given(char *, char *, char *, char *);

/* Gets the world positions of the two ends of the beam, following its support object if it has one. */
void beam_get_end_points(Moby *moby, u8 *start, u8 *end)
{
    SiberiusBeamGetVars *vars = moby->pvars;

    if (vars->unk_20 != 0) {
        matrix_mul_vec3(start, vars, ((u8 *)vars->unk_20) + 0xC0);
        FastVecAdd(start, start, ((u8 *)vars->unk_20) + 0x10);
        matrix_mul_vec3(end, vars->unk_10, ((u8 *)vars->unk_20) + 0xC0);
        FastVecAdd(end, end, ((u8 *)vars->unk_20) + 0x10);
        return;
    }
    qcopy(start, vars);
    qcopy(end, vars->unk_10);
}
