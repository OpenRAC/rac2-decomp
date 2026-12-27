#include "common.h"
#include "pal_units.h"
#include "pvars/spinning_parts_group.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/math.h"
#include "globals/sky_entry.h"

extern unsigned short **g_instance_groups_l02;
extern SkyEntry *g_tie_table_l02;
extern u8 *g_tie_matrix_table_l02;
extern u8 *g_actor_shared_state;
extern float g_spinning_parts_timer_rate __attribute__((sda));

/* Spins a group of parts: doubles their weight at the start, then turns them every frame. */
void spinning_parts_group_update_pal(Moby *object) {
    SpinningPartsGroupVars *vars = object->pvars;

    switch (object->state) {
    case 0: {
        unsigned short *p;
        SkyEntry *e;
        u8 none = 0xFF;

        if (vars->group == -1)
            break;
        object->update_dist = none;
        for (p = g_instance_groups_l02[vars->group];
             p != 0 && ((p != 0 && (short)p[-1] >= 0) || p == g_instance_groups_l02[vars->group]) &&
             (e = g_tie_table_l02 + (*p & 0x7FFF)) != 0;
             p++)
            e->unk_00C = e->unk_00C + e->unk_00C;
        object->state = 1;
        break;
    }
    case 1: {
        unsigned short *p;
        u8 *e;
        float angles[4];
        float rotationMatrix[12];
        float timer;
        u8 *sharedState;

        for (p = g_instance_groups_l02[vars->group];
             p != 0 && ((p != 0 && (short)p[-1] >= 0) || p == g_instance_groups_l02[vars->group]) &&
             (e = g_tie_matrix_table_l02 + ((*p & 0x7FFF) << 6)) != 0;
             p++) {
            *(VecQuad *)angles = 0;
            angles[2] = PAL_SPEED(DEG_PER_SEC(27));
            euler_rotation_basis(rotationMatrix, angles);
            multiply_matrix3x3(e, e, rotationMatrix);
        }
        sharedState = g_actor_shared_state;
        timer = *(float *)(sharedState + 0x74) + g_spinning_parts_timer_rate * PAL_SPEED(PER_SEC(1));
        *(float *)(sharedState + 0x74) = timer;
        if (timer > 1.0f)
            *(float *)(sharedState + 0x74) = timer - 1.0f;
        break;
    }
    }
}
