#include "common.h"
#include "structs/space_mission.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "structs/flight_motion.h"

/* The list of ids each object holds, and the table of live objects the ids index. */
extern unsigned short *g_moby_group_lists_l05[];

/* The table of live objects, in the address the game keeps it at. */
extern Moby *g_moby_pool_start_l05;

/* The game's counters, of which the third counts the objects in flight. */
extern SpaceMissionState g_space_mission_state_l05;

extern void moby_clear_links(char *);

/* Walks the list of ids the object holds, and frees every id whose object is still free and
   belongs to the same group. */
void group_free_members_and_self(Moby *obj)
{
    unsigned short *p;
    FlightMotion *child;
    FlightMotion *parent;
    int off;
    short t;

    if (g_moby_group_lists_l05[obj->group] == 0)
        return;
    parent = moby_get_flight_motion(obj);
    p = g_moby_group_lists_l05[obj->group];
    do {
        off = (*p & 0x7FFF) << 8;
        child = moby_get_flight_motion((char *)((u8 *)g_moby_pool_start_l05 + off));
        if (moby_is_in_use((char *)((u8 *)g_moby_pool_start_l05 + off)) != 0
            && moby_is_flight_leader((char *)((u8 *)g_moby_pool_start_l05 + off)) == 0
            && child->group_id == parent->group_id) {
            moby_clear_links((char *)((u8 *)g_moby_pool_start_l05 + off));
            follower_set_state((char *)((u8 *)g_moby_pool_start_l05 + off), 1);
        }
        t = *(short *)p;
        p++;
    } while (t >= 0);
    moby_clear_links(obj);
    follower_set_state(obj, 1);
    g_space_mission_state_l05.formations--;
}

/* Finds the object the list of ids names, and hands the object its place: the two objects
   swap their first two words, and the found one is emptied while the other is filled in. */
void group_swap_with_free_member(Moby *obj)
{
    unsigned short *p;
    FlightMotion *child;
    FlightMotion *parent;
    FlightMotion *found;
    int addr;
    int off;
    short t;

    addr = 0;
    if (g_moby_group_lists_l05[obj->group] == 0)
        return;
    parent = moby_get_flight_motion(obj);
    p = g_moby_group_lists_l05[obj->group];
    do {
        off = (*p & 0x7FFF) << 8;
        child = moby_get_flight_motion((char *)((u8 *)g_moby_pool_start_l05 + off));
        if (moby_is_in_use((char *)((u8 *)g_moby_pool_start_l05 + off)) != 0
            && moby_is_flight_leader((char *)((u8 *)g_moby_pool_start_l05 + off)) == 0
            && child->group_id == parent->group_id
            && child->formation_place == 1) {
            addr = (u8 *)g_moby_pool_start_l05 + off;
            break;
        }
        t = *(short *)p;
        p++;
    } while (t >= 0);
    found = moby_get_flight_motion(addr);
    vec_copy(parent, found);
    vec_clear_128(found);
    found->formation_place = 0;
    parent->formation_place = 1;
    found->leader = 0;
    parent->leader = addr;
    found->is_leader = 1;
    parent->is_leader = 0;
    found->member_count = parent->member_count;
    parent->member_count = -1;
    follower_set_state((char *)addr, 1);
}
