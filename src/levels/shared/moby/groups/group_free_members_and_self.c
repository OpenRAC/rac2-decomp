#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "structs/flight_motion.h"


/* The list of ids each object holds, and the table of live objects the ids index. */
extern unsigned short *g_spawn_list_table[];

/* The table of live objects, in the address the game keeps it at. */
extern int g_feltzin_target_mobys;

/* The game's counters, of which the third counts the objects in flight. */
extern int g_feltzin_challenge_state[];


extern int moby_get_link_value(char *);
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

    if (g_spawn_list_table[obj->group] == 0)
        return;
    parent = moby_get_motion_data(obj);
    p = g_spawn_list_table[obj->group];
    do {
        off = (*p & 0x7FFF) << 8;
        child = moby_get_motion_data((char *)(g_feltzin_target_mobys + off));
        if (moby_is_in_use((char *)(g_feltzin_target_mobys + off)) != 0
            && moby_get_link_value((char *)(g_feltzin_target_mobys + off)) == 0
            && child->group_id == parent->group_id) {
            moby_clear_links((char *)(g_feltzin_target_mobys + off));
            follower_set_state((char *)(g_feltzin_target_mobys + off), 1);
        }
        t = *(short *)p;
        p++;
    } while (t >= 0);
    moby_clear_links(obj);
    follower_set_state(obj, 1);
    g_feltzin_challenge_state[2]--;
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
    if (g_spawn_list_table[obj->group] == 0)
        return;
    parent = moby_get_motion_data(obj);
    p = g_spawn_list_table[obj->group];
    do {
        off = (*p & 0x7FFF) << 8;
        child = moby_get_motion_data((char *)(g_feltzin_target_mobys + off));
        if (moby_is_in_use((char *)(g_feltzin_target_mobys + off)) != 0
            && moby_get_link_value((char *)(g_feltzin_target_mobys + off)) == 0
            && child->group_id == parent->group_id
            && child->formation_place == 1) {
            addr = g_feltzin_target_mobys + off;
            break;
        }
        t = *(short *)p;
        p++;
    } while (t >= 0);
    found = moby_get_motion_data((char *)addr);
    *(VecQuad *)parent = *(VecQuad *)found;
    vec_clear_128((int)found);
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
