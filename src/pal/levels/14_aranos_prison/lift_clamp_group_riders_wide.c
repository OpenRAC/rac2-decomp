#include "common.h"
#include "game/math.h"
#include "vector_math.h"

#include "pvars/aranos_prison_swing.h"
#include "structs/moby.h"

extern void vec_transform_by_object_or_given(void *a, void *b, void *c, void *d);
extern void entity_apply_corrected_pos(char *e, void *v);
extern unsigned short *g_group_entity_lists[];
extern unsigned char *g_moby_l14_pool __attribute__((sda));
extern int g_group_link_limit __attribute__((sda));
extern void vec_transform_by_object_or_given(void *a, void *b, void *c, void *d);
extern void entity_apply_corrected_pos(char *e, void *v);
extern unsigned short *g_group_entity_lists[];
extern unsigned char *g_moby_l14_pool __attribute__((sda));
extern int g_group_link_limit __attribute__((sda));

/* The twin of func_L14_003DF200 for the group word at +0x64: the same pass over the entities
   of the owner's group (not the states 0xFE and 0xFD, not the class 0xA59, accepted by
   func_L14_003C9548), with the box centred at -2.0 on the first axis: beyond 0.8 of it the
   offset is pulled back to -1.5 or -2.5, beyond 0.8 on the second axis to +-0.5, and the entity
   is handed the corrected world position (func_L14_003C9658). */
void lift_clamp_group_riders_wide_pal(Moby *self) {
    float mtx[16];
    float off[4];
    AranosPrisonSwingVars *state = self->pvars;
    unsigned short *list;
    Moby *rider;
    int clamped;

    matrix_from_basis_rows(mtx, self->rot_rows);
    for (list = g_group_entity_lists[state->unk_64];
         (state->unk_64 & 0xFF) != 0xFF && state->unk_64 <= g_group_link_limit &&
         list != 0 && ((list != 0 && (short)list[-1] >= 0) || list == g_group_entity_lists[state->unk_64]);
         list++) {
        rider = g_moby_l14_pool + ((*list & 0x7FFF) << 8);
        if (rider == 0)
            break;
        if ((rider->state) != 0xFE) {
            if ((rider->state) != 0xFD) {
                if (rider->oclass != 0xA59) {
                    if (entity_is_flag_set((char *)rider) != 0) {
                        FastVecSub(off, rider->position, self->position);
                        clamped = 0;
                        vec_transform_by_object_or_given(self, off, off, mtx);
                        if (math_fabs(off[0] + 2.0f) > 0.8f) {
                            clamped = 1;
                            if (off[0] > -1.5f)
                                off[0] = -1.5f;
                            else if (off[0] < -2.5f)
                                off[0] = -2.5f;
                        }
                        if (math_fabs(off[1]) > 0.8f) {
                            clamped = 1;
                            if (off[1] > 0.5f)
                                off[1] = 0.5f;
                            else if (off[1] < -0.5f)
                                off[1] = -0.5f;
                        }
                        if (clamped) {
                            matrix_mul_vec3(off, off, self->rot_rows);
                            FastVecAdd(off, off, self->position);
                            entity_apply_corrected_pos((char *)rider, off);
                        }
                    }
                }
            }
        }
    }
}

