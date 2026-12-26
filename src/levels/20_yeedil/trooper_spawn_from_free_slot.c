#include "common.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"

/* This unit is built with -G8: trooper_spawn_from_free_slot needs the -G8 profile. In a -G0 unit
   the loop's copies of the group index and the entry address are allocated to other
   registers (as in trooper_legs_destroy_group). It does not share moby_set_scaled_speed_capped.c, which
   declares g_group_l20_id_lists and g_group_l20_member_table as char tables.

   The objects are typed as a struct, so the store to found->parent cannot alias the
   scalar globals: loop.c hoists the table-base load and the in-loop re-test of
   g_group_count, and cse2 folds the hoisted re-test into the retail's
   `daddu $t1,$zero,$zero` + `bnez $t1`. The clear of the 16-byte buffer is qzero, which
   puts the `sq $zero` first after the found test, as in the retail. */


/* The level's object table: 0x100 bytes per object. */

extern unsigned short *g_group_l20_id_lists[];

extern int g_group_count;

extern Moby *g_group_l20_member_table;


extern int trooper_init_spawned(void *, const void *, void *);


/* Finds the first object of the group whose state is 6, makes parent its parent and
   sets it up at pos; returns it, or 0 if there is none or the setup fails. */
Moby *trooper_spawn_from_free_slot(void *parent, int group, const float *pos) {
    Moby *found = 0;
    unsigned short *p = g_group_l20_id_lists[group];
    Moby *obj;

    if ((group & 0xFF) == 0xFF || g_group_count < group || p == 0) goto end;
    for (;;) {
        obj = &g_group_l20_member_table[*p & 0x7FFF];

        if (obj == 0) {
            goto end;
        }
        if (obj->state == 6) {
            found = obj;
            found->parent = parent;
            goto end;
        }
        p++;
        if ((group & 0xFF) == 0xFF || g_group_count < group || p == 0) goto end;
        if ((short)p[-1] >= 0) {
            continue;
        }
        if (p == g_group_l20_id_lists[group]) {
            continue;
        }
        break;
    }
end:
    if (found != 0) {
        VecQuad buf;

        qzero(&buf);

        ((float *)&buf)[2] = fast_arc_tan(g_hero.motion.pos[0] - pos[0],
                                           g_hero.motion.pos[1] - pos[1]);
        if (trooper_init_spawned(found, pos, &buf) == 0) {
            found = 0;
        }
    }
    return found;
}
