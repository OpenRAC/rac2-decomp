#include "common.h"
#include "vector_math.h"
#include "structs/hero.h"

#include "structs/vector.h"
#include "structs/moby.h"
extern unsigned short *g_moby_group_lists_l20[];
extern int g_moby_group_count_l20;
extern Moby *g_moby_pool_start_l20;
extern int trooper_init_spawned_pal(void *, const void *, void *);

/* Finds the first object of the group whose state is 6, makes parent its parent and
   sets it up at pos; returns it, or 0 if there is none or the setup fails. */
Moby *trooper_spawn_from_free_slot_pal(void *parent, int group, const float *pos) {
    Moby *found = 0;
    unsigned short *id_list = g_moby_group_lists_l20[group];
    Moby *obj;

    if ((group & 0xFF) == 0xFF || g_moby_group_count_l20 < group || id_list == 0) goto end;
    for (;;) {
        obj = &g_moby_pool_start_l20[*id_list & 0x7FFF];

        if (obj == 0) {
            goto end;
        }
        if (obj->state == 6) {
            found = obj;
            found->parent = parent;
            goto end;
        }
        id_list++;
        if ((group & 0xFF) == 0xFF || g_moby_group_count_l20 < group || id_list == 0) goto end;
        if ((short)id_list[-1] >= 0) {
            continue;
        }
        if (id_list == g_moby_group_lists_l20[group]) {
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
        if (trooper_init_spawned_pal(found, pos, &buf) == 0) {
            found = 0;
        }
    }
    return found;
}
