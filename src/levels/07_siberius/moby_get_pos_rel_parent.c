#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SiberiusMobyGetVars {
    /* 0x00 */ u8 pad_00[0x400];
    /* 0x400 */ f32 unk_400[4];
    /* 0x410 */ u8 pad_410[0x8];
    /* 0x418 */ void *unk_418;
} SiberiusMobyGetVars;

extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void vec_transform_by_object_or_given(char *, char *, char *, char *);

/* Turns the stored position into one relative to the parent part, or copies it directly when there is no parent. */
void moby_get_pos_rel_parent(Moby *moby, u8 *out_pos)
{
    SiberiusMobyGetVars *vars = moby->pvars;

    if (moby->behavior == 0) {
        matrix_mul_vec3(out_pos, vars->unk_400, ((u8 *)vars->unk_418) + 0xC0);
        FastVecAdd(out_pos, out_pos, ((u8 *)vars->unk_418) + 0x10);
        return;
    }
    qcopy(out_pos, vars->unk_400);
}
