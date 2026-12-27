#include "common.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/gameplay.h"

extern Moby *g_moby_pool_start_l05;
extern int g_space_enemy_kinds[];
extern int g_space_enemy_kind_on_spawn[];
extern int g_moby_group_lists_l05[];

/* Spawns all enemies of the group that this moby leads. */
void space_spawn_enemy_group_pal(char *object, int handler)
{
    Moby *obj = (unsigned char *)object;
    int count;
    int i;
    unsigned short *p;
    int off;

    if (g_moby_group_lists_l05[obj->group] == 0)
        return;

    count = cam_is_look_skipped();
    for (i = 0; i < count; i++) {
        Moby *e = (char *)g_space_enemy_kinds[i];

        if (e->oclass == obj->oclass) {
            void (*fn)(char *) = (void (*)(char *))g_space_enemy_kind_on_spawn[i];

            if (fn != 0)
                fn(e);
        }
    }

    p = (unsigned short *)g_moby_group_lists_l05[obj->group];
    do {
        char *base;

        off = (p[0] & 0x7FFF) << 8;
        base = g_moby_pool_start_l05;
        if (moby_get_flight_motion(base + off) != 0) {
            base = g_moby_pool_start_l05;
            space_enemy_spawn(base + off, handler);
        }
    } while (*(short *)p++ >= 0);
}
