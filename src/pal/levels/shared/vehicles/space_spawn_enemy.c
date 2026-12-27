#include "common.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "structs/flight_motion.h"

extern int g_space_enemy_kind_count __attribute__((sda));
extern Moby *g_moby_pool_start_l05;
extern int g_space_enemy_kinds[];
extern int g_moby_group_lists_l05[];
extern void space_enemy_spawn_pal(char *object, int flag);

/* Spawns one enemy of that class that is not in use; returns it, or 0. */
char *space_spawn_enemy_pal(int id, int flag)
{
    int i;
    char *spawned = 0;

    for (i = 0; i < g_space_enemy_kind_count; i++) {
        Moby *obj = (char *)g_space_enemy_kinds[i];
        if (obj->oclass == id) {
            short *entry;
            int list = g_moby_group_lists_l05[obj->group];
            if (list == 0)
                return 0;
            entry = (short *)list;
            do {
                unsigned int offset = (*entry & 0x7FFF) << 8;
                FlightMotion *v = moby_get_flight_motion((u8 *)g_moby_pool_start_l05 + offset);
                if (v != 0 && v->is_active == 0) {
                    spawned = (u8 *)g_moby_pool_start_l05 + offset;
                    space_enemy_spawn_pal(spawned, flag);
                    break;
                }
            } while (*entry++ >= 0);
            return spawned;
        }
    }
    return spawned;
}
