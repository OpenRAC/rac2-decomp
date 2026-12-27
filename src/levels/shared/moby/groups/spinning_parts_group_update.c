#include "common.h"
#include "units.h"
#include "pvars/spinning_parts_group.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/math.h"
#include "globals/sky_entry.h"

/* spinning_parts_group_update is a unit of its own: it reads g_spinning_parts_timer_rate through $gp (hence -G8) and
   needs two opt-in profiles (docs/build/compiler-notes.md). -frac2-no-annulled-wide-stores keeps
   reorg from copying the 16-byte clear at the top of the second loop into the annulled slot of
   a `bnel` that closes the loop: retail keeps the clear under the loop label and ends with a
   plain `bnez` whose slot is the fall-through's `lwc1`. -frac2-zero-ti-barrier schedules
   that clear as the quadword-clear macro: the `swc1` of the vector's z then stays before the
   first `jal`, and `p++` fills its slot.  The pool bases and the group table are plain extern
   pointers (in this unit the bare `lw $r,sym` macro, a scalar MEM that loop.c and gcse hoist
   out of the first loop); only the $gp float carries `sda`. At level 26 the D_L02_ symbols are
   where its bytes read. */

extern unsigned short **g_instance_groups_l02;

extern SkyEntry *g_tie_table_l02;

extern u8 *g_tie_matrix_table_l02;

extern u8 *g_actor_shared_state;

extern float g_spinning_parts_timer_rate __attribute__((sda));

/* Sets up a linked group of parts once, then turns them a little every frame and advances a shared 0 to 1 timer. */
void spinning_parts_group_update(Moby *object) {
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
            angles[2] = DEG_PER_SEC(27);
            euler_rotation_basis(rotationMatrix, angles);
            multiply_matrix3x3(e, e, rotationMatrix);
        }
        sharedState = g_actor_shared_state;
        timer = *(float *)(sharedState + 0x74) + g_spinning_parts_timer_rate * PER_SEC(1);
        *(float *)(sharedState + 0x74) = timer;
        if (timer > 1.0f)
            *(float *)(sharedState + 0x74) = timer - 1.0f;
        break;
    }
    }
}
