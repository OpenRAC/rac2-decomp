#include "common.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "structs/flight_motion.h"

extern int g_level_object_count __attribute__((sda));
extern Moby *g_moby_pool_start_l05;
extern int g_level_object_list[];
extern int g_moby_group_lists_l05[];
extern void moby_init_spawned_sub_object_pal(char *object, int flag);

/* Finds the free entry of the level list that belongs to id and spawns it there. */
char *SpawnFreeLevelObjectById_pal(int id, int flag)
{
    int i;
    char *spawned = 0;

    for (i = 0; i < g_level_object_count; i++) {
        Moby *obj = (char *)g_level_object_list[i];
        if (obj->oclass == id) {
            short *entry;
            int list = g_moby_group_lists_l05[obj->group];
            if (list == 0)
                return 0;
            entry = (short *)list;
            do {
                unsigned int offset = (*entry & 0x7FFF) << 8;
                FlightMotion *v = moby_get_motion_data((u8 *)g_moby_pool_start_l05 + offset);
                if (v != 0 && v->is_active == 0) {
                    spawned = (u8 *)g_moby_pool_start_l05 + offset;
                    moby_init_spawned_sub_object_pal(spawned, flag);
                    break;
                }
            } while (*entry++ >= 0);
            return spawned;
        }
    }
    return spawned;
}
