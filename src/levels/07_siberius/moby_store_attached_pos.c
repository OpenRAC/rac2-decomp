#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SiberiusMobyStoreVars {
    /* 0x00 */ u8 pad_00[0x400];
    /* 0x400 */ f32 unk_400[4];
    /* 0x410 */ u8 pad_410[0x8];
    /* 0x418 */ void *unk_418;
} SiberiusMobyStoreVars;

extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void vec_transform_by_object_or_given(char *, char *, char *, char *);

/* Stores a position for the object, adjusted by its parent part when it has one. */
void moby_store_attached_pos(Moby *moby, u8 *in_pos)
{
    SiberiusMobyStoreVars *vars = moby->pvars;

    if (moby->behavior == 0) {
        u8 *result = vars->unk_400;

        FastVecSub(result, in_pos, ((u8 *)vars->unk_418) + 0x10);
        vec_transform_by_object_or_given(vars->unk_418, result, result, 0);
        return;
    }
    qcopy(vars->unk_400, in_pos);
}
