#include "common.h"
#include "game/math.h"
#include "vector_math.h"

#include "pvars/elevator_platform.h"
#include "structs/moby.h"

extern void entity_apply_corrected_pos(char *e, void *v);
extern unsigned short *g_moby_group_lists_l14[];
extern Moby *g_moby_pool_start_l14 __attribute__((sda));
extern int g_moby_group_count_l14 __attribute__((sda));

/* For every entity of the owner's group (state word 0x68), other than the two states 0xFE and
   0xFD, that entity_is_flag_set accepts: takes its offset from the owner in the owner's frame;
   when that is beyond 1.0 on the first axis or 1.5 on the second it is pulled back to +-0.5 or
   +-1.25, and the entity is handed the corrected world position (entity_apply_corrected_pos). */
void lift_clamp_group_riders_pal(Moby *self) {
    float inverse_basis[16];
    float offset[4];
    ElevatorPlatformVars *vars = self->pvars;
    unsigned short *id_entry;
    Moby *entity;
    int clamped;

    matrix_from_basis_rows(inverse_basis, self->rot_rows);
    for (id_entry = g_moby_group_lists_l14[vars->group_list];
         (vars->group_list & 0xFF) != 0xFF && vars->group_list <= g_moby_group_count_l14 &&
         id_entry != 0 && ((id_entry != 0 && (short)id_entry[-1] >= 0) || id_entry == g_moby_group_lists_l14[vars->group_list]);
         id_entry++) {
        entity = &g_moby_pool_start_l14[*id_entry & 0x7FFF];
        if (entity == 0)
            break;
        if (entity->state != MOBY_FREE) {
            if (entity->state != MOBY_DELETED) {
                if (entity_is_flag_set(entity) != 0) {
                    FastVecSub(offset, entity->position, self->position);
                    clamped = 0;
                    vec_transform_by_object_or_given(self, offset, offset, inverse_basis);
                    if (math_fabs(offset[0]) > 1.0f) {
                        clamped = 1;
                        if (offset[0] > 0.5f)
                            offset[0] = 0.5f;
                        else if (offset[0] < -0.5f)
                            offset[0] = -0.5f;
                    }
                    if (math_fabs(offset[1]) > 1.5f) {
                        clamped = 1;
                        if (offset[1] > 1.25f)
                            offset[1] = 1.25f;
                        else if (offset[1] < -1.25f)
                            offset[1] = -1.25f;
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
