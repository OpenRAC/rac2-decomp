#include "common.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/gameplay.h"

extern Moby *g_moby_pool_start_l05;
extern int g_level_object_list[];
extern int g_level_object_data[];
extern int g_moby_group_lists_l05[];

/* Offers the entry to every registered object with the same id, then walks the entry's list
   and offers each object it names to the handler. */
void entry_spawn_list_objects_with_flag_pal(char *object, int handler)
{
    Moby *obj = (unsigned char *)object;
    int count;
    int i;
    unsigned short *p;
    int off;

    if (g_moby_group_lists_l05[obj->group] == 0)
        return;

    count = level_get_saved_value();
    for (i = 0; i < count; i++) {
        char *e = (char *)g_level_object_list[i];

        if (*(short *)(e + 0xAA) == obj->oclass) {
            void (*fn)(char *) = (void (*)(char *))g_level_object_data[i];

            if (fn != 0)
                fn(e);
        }
    }

    p = (unsigned short *)g_moby_group_lists_l05[obj->group];
    do {
        char *base;

        off = (p[0] & 0x7FFF) << 8;
        base = g_moby_pool_start_l05;
        if (moby_get_motion_data(base + off) != 0) {
            base = g_moby_pool_start_l05;
            moby_init_spawned_sub_object(base + off, handler);
        }
    } while (*(short *)p++ >= 0);
}
