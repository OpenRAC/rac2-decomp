#include "common.h"
#include "structs/moby.h"
#include "structs/flight_motion.h"
#include "structs/space_mission.h"

extern FlightMotion *moby_get_flight_motion(struct Moby *);
extern void space_enemy_spawn(struct Moby *object, int flag);
extern void space_enemy_reset(struct Moby *moby);

/* Built with -G8: the spawn counter at 0x1AC4D8 and the object table base at 0x1B251C are
   reached through $gp in retail, so those two bodies live here. */

extern int g_space_enemy_kind_count __attribute__((sda));

extern Moby *g_moby_pool_start_l05;

extern int g_space_enemy_kinds[];

extern int g_space_enemy_kind_on_spawn[];

extern int g_space_enemy_kind_on_reset[];

extern SpaceMissionState g_space_mission_state_l05;

extern int g_moby_group_lists_l05[];

extern int cam_is_look_skipped(void);

extern /* Sets up one effect entry: calls the callbacks of matching registered objects, then spawns each object in its list. */
void space_reset_enemy_group(int entry);

extern void effect_remove_family_mobys(void);

/* Puts every enemy of the level away and starts to count from zero. */
void space_reset_enemy_kinds(void)
{
    int i;

    for (i = 0; i < g_space_enemy_kind_count; i++)
        space_reset_enemy_group(g_space_enemy_kinds[i]);
    g_space_mission_state_l05.enemies = 0;
    g_space_mission_state_l05.attackers = 0;
    effect_remove_family_mobys();
}

/* Puts away all enemies of the group that this moby leads. */
void space_reset_enemy_group(int entry)
{
    Moby *obj = entry;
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
            void (*fn)(char *) = (void (*)(char *))g_space_enemy_kind_on_reset[i];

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
            space_enemy_reset(base + off);
        }
    } while (*(short *)p++ >= 0);
}

/* Spawns all enemies of the group that this moby leads. */
void space_spawn_enemy_group(char *object, int handler)
{
    Moby *obj = object;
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

/* Walks the live-object list and hands the objects of the listed ids to the shared handler. */
extern void effect_remove_family_mobys(void);

/* Spawns one enemy of that class that is not in use; returns it, or 0. */
char *space_spawn_enemy(int id, int flag)
{
    int i;
    char *spawned = 0;

    for (i = 0; i < g_space_enemy_kind_count; i++) {
        Moby *obj = g_space_enemy_kinds[i];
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
                    space_enemy_spawn(spawned, flag);
                    break;
                }
            } while (*entry++ >= 0);
            return spawned;
        }
    }
    return spawned;
}
