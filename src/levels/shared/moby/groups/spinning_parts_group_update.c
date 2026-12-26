#include "common.h"
#include "pvars/spinning_parts_group.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* func_L02_0042EDD0 is a unit of its own: it reads D_L02_001B2434 through $gp (hence -G8) and
   needs two opt-in profiles (docs/build/compiler-notes.md). -frac2-no-annulled-wide-stores keeps
   reorg from copying the 16-byte clear at the top of the second loop into the annulled slot of
   a `bnel` that closes the loop: retail keeps the clear under the loop label and ends with a
   plain `bnez` whose slot is the fall-through's `lwc1`. -frac2-zero-ti-barrier schedules
   that clear as the quadword-clear macro: the `swc1` of the vector's z then stays before the
   first `jal`, and `p++` fills its slot.  The pool bases and the group table are plain extern
   pointers (in this unit the bare `lw $r,sym` macro, a scalar MEM that loop.c and gcse hoist
   out of the first loop); only the $gp float carries `sda`. At level 26 the D_L02_ symbols are
   where its bytes read. */



typedef struct {
    float x, y, z, w;
    float pad[4];
} Rec32;

extern unsigned short **g_record_lists;

extern Rec32 *g_sky_records;

extern u8 *g_record_table;

extern u8 *g_actor_shared_state;

extern float g_spinning_parts_timer_rate __attribute__((sda));

extern void euler_rotation_basis(void *, void *);
extern void multiply_matrix3x3(void *, void *, void *);

/* Sets up a linked group of parts once, then turns them a little every frame and advances a shared 0 to 1 timer. */
void spinning_parts_group_update(Moby *object) {
    SpinningPartsGroupVars *vars = object->pvars;

    switch (object->state) {
    case 0: {
        unsigned short *p;
        Rec32 *e;
        u8 none = 0xFF;

        if (vars->unk_00 == -1)
            break;
        object->update_dist = none;
        for (p = g_record_lists[vars->unk_00];
             p != 0 && ((p != 0 && (short)p[-1] >= 0) || p == g_record_lists[vars->unk_00]) &&
             (e = g_sky_records + (*p & 0x7FFF)) != 0;
             p++)
            e->w = e->w + e->w;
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

        for (p = g_record_lists[vars->unk_00];
             p != 0 && ((p != 0 && (short)p[-1] >= 0) || p == g_record_lists[vars->unk_00]) &&
             (e = g_record_table + ((*p & 0x7FFF) << 6)) != 0;
             p++) {
            *(VecQuad *)angles = 0;
            angles[2] = 0.00785398297f;
            euler_rotation_basis(rotationMatrix, angles);
            multiply_matrix3x3(e, e, rotationMatrix);
        }
        sharedState = g_actor_shared_state;
        timer = *(float *)(sharedState + 0x74) + g_spinning_parts_timer_rate * 0.016666668f;
        *(float *)(sharedState + 0x74) = timer;
        if (timer > 1.0f)
            *(float *)(sharedState + 0x74) = timer - 1.0f;
        break;
    }
    }
}
