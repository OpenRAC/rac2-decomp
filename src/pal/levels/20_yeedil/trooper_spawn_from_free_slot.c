#include "include_asm.h"

#include "common.h"
#include "structs/vector.h"
#include "structs/moby.h"
extern unsigned short *g_group_l20_id_lists[];
extern int g_group_count;
extern Moby *g_group_l20_member_table;
extern struct {
    char reserved00[0x80];
    float position[4];
} g_hero;
extern int trooper_init_spawned_pal(void *, const void *, void *);
extern float fast_arc_tan(float, float);

/* Finds the first object of the group whose state is 6, makes parent its parent and
   sets it up at pos; returns it, or 0 if there is none or the setup fails. */
Moby *trooper_spawn_from_free_slot_pal(void *parent, int group, const float *pos) {
    Moby *found = 0;
    unsigned short *id_list = g_group_l20_id_lists[group];
    Moby *obj;

    if ((group & 0xFF) == 0xFF) {
        goto end;
    }
    if (g_group_count < group) {
        goto end;
    }
    if (id_list == 0) {
        goto end;
    }
    for (;;) {
        obj = &g_group_l20_member_table[*id_list & 0x7FFF];

        if (obj == 0) {
            goto end;
        }
        if (obj->state == 6) {
            found = obj;
            found->parent = parent;
            goto end;
        }
        id_list++;
        if ((group & 0xFF) == 0xFF) {
            goto end;
        }
        if (g_group_count < group) {
            goto end;
        }
        if (id_list == 0) {
            goto end;
        }
        if ((short)id_list[-1] >= 0) {
            continue;
        }
        if (id_list == g_group_l20_id_lists[group]) {
            continue;
        }
        break;
    }
end:
    if (found != 0) {
        VecQuad buf;

        qzero(&buf);

        ((float *)&buf)[2] = fast_arc_tan(g_hero.position[0] - pos[0],
                                           g_hero.position[1] - pos[1]);
        if (trooper_init_spawned_pal(found, pos, &buf) == 0) {
            found = 0;
        }
    }
    return found;
}
