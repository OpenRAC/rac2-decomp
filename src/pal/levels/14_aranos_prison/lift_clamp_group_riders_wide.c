#include "common.h"
#include "game/math.h"
#include "vector_math.h"

#include "moby_classes.h"
#include "pvars/aranos_prison_swing.h"
#include "structs/moby.h"

extern void entity_apply_corrected_pos(char *e, void *v);
extern unsigned short *g_moby_group_lists_l14[];
extern Moby *g_moby_pool_start_l14 __attribute__((sda));
extern int g_moby_group_count_l14 __attribute__((sda));
extern void entity_apply_corrected_pos(char *e, void *v);
extern unsigned short *g_moby_group_lists_l14[];
extern Moby *g_moby_pool_start_l14 __attribute__((sda));
extern int g_moby_group_count_l14 __attribute__((sda));

/* The twin of lift_clamp_group_riders for the group word at +0x64: the same pass over the entities
   of the owner's group (not the states 0xFE and 0xFD, not the class 0xA59, accepted by
   entity_is_flag_set), with the box centred at -2.0 on the first axis: beyond 0.8 of it the
   offset is pulled back to -1.5 or -2.5, beyond 0.8 on the second axis to +-0.5, and the entity
   is handed the corrected world position (entity_apply_corrected_pos). */
void lift_clamp_group_riders_wide_pal(Moby *self) {
    float inverse_basis[16];
    float offset[4];
    AranosPrisonSwingVars *vars = self->pvars;
    unsigned short *id_entry;
    Moby *entity;
    int clamped;

    matrix_from_basis_rows(inverse_basis, self->rot_rows);
    for (id_entry = g_moby_group_lists_l14[vars->group_index];
         (vars->group_index & 0xFF) != 0xFF && vars->group_index <= g_moby_group_count_l14 &&
         id_entry != 0 && ((id_entry != 0 && (short)id_entry[-1] >= 0) || id_entry == g_moby_group_lists_l14[vars->group_index]);
         id_entry++) {
        entity = &g_moby_pool_start_l14[*id_entry & 0x7FFF];
        if (entity == 0)
            break;
        if (entity->state != MOBY_FREE) {
            if (entity->state != MOBY_DELETED) {
                if (entity->oclass != MOBY_CLASS_BOT_2) {
                    if (entity_is_flag_set(entity) != 0) {
                        FastVecSub(offset, entity->position, self->position);
                        clamped = 0;
                        vec_transform_by_object_or_given(self, offset, offset, inverse_basis);
                        if (math_fabs(offset[0] + 2.0f) > 0.8f) {
                            clamped = 1;
                            if (offset[0] > -1.5f)
                                offset[0] = -1.5f;
                            else if (offset[0] < -2.5f)
                                offset[0] = -2.5f;
                        }
                        if (math_fabs(offset[1]) > 0.8f) {
                            clamped = 1;
                            if (offset[1] > 0.5f)
                                offset[1] = 0.5f;
                            else if (offset[1] < -0.5f)
                                offset[1] = -0.5f;
                        }
                        if (clamped) {
                            matrix_mul_vec3(offset, offset, self->rot_rows);
                            FastVecAdd(offset, offset, self->position);
                            entity_apply_corrected_pos((char *)entity, offset);
                        }
                    }
                }
            }
        }
    }
}
