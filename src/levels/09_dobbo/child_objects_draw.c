#include "common.h"
#include "pvars/patrol_drone.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/math.h"
#include "vector_math.h"

extern int g_track_entry_ids[];
extern void gfx_draw_spinning_layered_quads(void *);
extern void light_ring_draw(void *);
extern void *track_find_farthest_entry(int index, int *table);

/* Unit of its own for -fno-gcse: with gcse, PRE keeps the table's high half in a saved
   register across the clear loop (324 bytes).

   Resets the 20-entry screen table to -1, then for each of the sub-object's 0x424 entries
   takes the next candidate from track_find_farthest_entry, records its 0xB2 id in the table and,
   when its sphere passes the test, runs its draws: gfx_draw_spinning_layered_quads for flag 8 of its
   sub-object's 0x42C word, light_ring_draw for flag 2. */
void child_objects_draw(unsigned char *moby)
{
    Moby *moby_bytes = moby;
    PatrolDroneVars *vars = moby_bytes->pvars;
    int clear_value = -1;
    int i;
    Vec4 sphere;

    for (i = 19; i >= 0; i--) {
        g_track_entry_ids[i] = clear_value;
    }
    i = 0;
    if (vars->entry_count > 0) {
        int *table = g_track_entry_ids;
        int none_id = -1;
        int *table_slot = table;
        do {
            Moby *child = (char *)track_find_farthest_entry(moby_bytes->group, table);
            PatrolDroneVars *child_vars;
            *table_slot = child->uid;
            table_slot++;
            qcopy(&sphere, child->position);
            sphere.f[3] = 4.0f;
            if (fast_bsphere_check(&sphere, IntToFloat(child->draw_dist)) != none_id) {
                child_vars = child->pvars;
                if (child_vars->drone_flags & 8)
                    gfx_draw_spinning_layered_quads(child);
                if (child_vars->drone_flags & 2)
                    light_ring_draw(child);
            }
            i++;
        } while (i < vars->entry_count);
    }
}
