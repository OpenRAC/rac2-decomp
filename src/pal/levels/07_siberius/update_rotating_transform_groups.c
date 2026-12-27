#include "common.h"
#include "structs/level_chunks.h"
#include "game/moby.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/render.h"

#include "structs/moby.h"
#include "pvars/rotating_transform_groups.h"
#include "pal_units.h"

extern LevelChunks g_level_chunks_l07 __attribute__((nosda));
extern unsigned short **g_instance_groups_l07;
extern unsigned char *g_tie_matrix_table_l07;
extern float g_group_rotation_speeds[] SDATA(D_L07_001AEBF8);

/* Slowly spins the linked groups of level pieces around their own centers (PAL: 50 Hz timings). */
void UpdateRotatingTransformGroups_pal(Moby *moby)
{
    RotatingTransformGroupsVars *group_state = moby->pvars;
    int i;
    unsigned short *matrix_index_ptr;
    unsigned char *matrix_entry;
    float rotation[4];
    float loc[3];
    float *saved_pos;
    int axis_index;
    int axis_index2;
    float scale;
    float new_angle;

    switch (moby->state) {
    case 0:
        moby->update_dist = 0xFF;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (g_level_chunks_l07.current != 0)
            return;
        for (i = 0; i < 3; i++) {
            if (group_state->groups[i] == -1) {
                continue;
            }
            /* The transfer helper also preserves the original address recomputation. */
            qzero_nc(rotation);
            new_angle = FastAddRotations(group_state->angles[i], g_group_rotation_speeds[i] * PAL_SPEED(DEG_PER_SEC(1)));
            group_state->angles[i] = new_angle;
            rotation[2] = new_angle;
            for (matrix_index_ptr = g_instance_groups_l07[group_state->groups[i]];
                 matrix_index_ptr != 0 && ((short)matrix_index_ptr[-1] >= 0 || matrix_index_ptr == g_instance_groups_l07[group_state->groups[i]]);
                 matrix_index_ptr++) {
                matrix_entry = g_tie_matrix_table_l07 + ((*matrix_index_ptr & 0x7FFF) << 6);
                if (matrix_entry == 0)
                    break;
                saved_pos = loc;
                for (axis_index = 0; axis_index < 3; axis_index++)
                    saved_pos[axis_index] = *(float *)(matrix_entry + 0xC + axis_index * 16);
                scale = FastVecLength(matrix_entry);
                euler_rotation_basis(matrix_entry, rotation);
                vec_scale_to_length(matrix_entry, matrix_entry, scale);
                vec_scale_to_length(matrix_entry + 0x10, matrix_entry + 0x10, scale);
                for (axis_index2 = 0; axis_index2 < 3; axis_index2++)
                    *(float *)(matrix_entry + 0xC + axis_index2 * 16) = saved_pos[axis_index2];
                gfx_setup_scale_record(*matrix_index_ptr & 0x7FFF, 1);
            }
        }
        break;
    }
}
