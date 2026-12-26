#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct LiftVars {
    /* 0x00 */ u8 pad_00[0x64];
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ s32 unk_68;
} LiftVars;

extern float math_fabs(float a);
extern void matrix_from_basis_rows(void *dst, void *src);
extern void FastVecSub(void *dst, void *a, void *b);
extern void vec_transform_by_object_or_given(void *a, void *b, void *c, void *d);
extern void matrix_mul_vec3(void *dst, void *a, void *mtx);
extern void FastVecAdd(void *dst, void *a, void *b);
extern void entity_apply_corrected_pos(char *e, void *v);
extern unsigned short *g_group_entity_lists[];
extern unsigned char *g_moby_l14_pool __attribute__((sda));
extern int g_group_link_limit __attribute__((sda));

/* For every entity of the owner's group (state word 0x68), other than the two states 0xFE and
   0xFD, that func_L14_003C9548 accepts: takes its offset from the owner in the owner's frame;
   when that is beyond 1.0 on the first axis or 1.5 on the second it is pulled back to +-0.5 or
   +-1.25, and the entity is handed the corrected world position (func_L14_003C9658). */
void lift_clamp_group_riders_pal(Moby *self) {
    float mtx[16];
    float off[4];
    LiftVars *state = self->pvars;
    unsigned short *p;
    unsigned char *e;
    int clamped;

    matrix_from_basis_rows(mtx, self->rot_rows);
    for (p = g_group_entity_lists[state->unk_68];
         (state->unk_68 & 0xFF) != 0xFF && state->unk_68 <= g_group_link_limit &&
         p != 0 && ((p != 0 && (short)p[-1] >= 0) || p == g_group_entity_lists[state->unk_68]);
         p++) {
        e = g_moby_l14_pool + ((*p & 0x7FFF) << 8);
        if (e == 0)
            break;
        if (e[0x20] != 0xFE) {
            if (e[0x20] != 0xFD) {
                if (entity_is_flag_set((char *)e) != 0) {
                    FastVecSub(off, e + 0x10, self->position);
                    clamped = 0;
                    vec_transform_by_object_or_given(self, off, off, mtx);
                    if (math_fabs(off[0]) > 1.0f) {
                        clamped = 1;
                        if (off[0] > 0.5f)
                            off[0] = 0.5f;
                        else if (off[0] < -0.5f)
                            off[0] = -0.5f;
                    }
                    if (math_fabs(off[1]) > 1.5f) {
                        clamped = 1;
                        if (off[1] > 1.25f)
                            off[1] = 1.25f;
                        else if (off[1] < -1.25f)
                            off[1] = -1.25f;
                    }
                    if (clamped) {
                        matrix_mul_vec3(off, off, self->rot_rows);
                        FastVecAdd(off, off, self->position);
                        entity_apply_corrected_pos((char *)e, off);
                    }
                }
            }
        }
    }
}

