#include "include_asm.h"
#include "names.h"
#include "structs/moby.h"

extern char *g_moby_l02_pool __attribute__((sda));
extern char *g_entity_group_lists[];
extern int g_group_max_index __attribute__((sda));
typedef int L02Word;
extern L02Word g_group_max_index __attribute__((sda));
extern int g_group_max_index __attribute__((sda));

/* Sets every entity of the object's group to state 1 with a 0xB4 timer. */
void moby_set_group_state_timer_pal(unsigned char *owner) {
    unsigned short *q;
    char *e;

    if (owner[0x21] == 0xFF)
        return;
    q = (unsigned short *)g_entity_group_lists[owner[0x21]];
    while (owner[0x21] != 0xFF && owner[0x21] <= g_group_max_index && q != 0 &&
           ((q != 0 && (short)q[-1] >= 0) || q == (unsigned short *)g_entity_group_lists[owner[0x21]])) {
        char *o;

        e = g_moby_l02_pool + ((*q & 0x7FFF) << 8);
        if (e == 0)
            break;
        o = *(char **)(e + 0x68);
        *(unsigned short *)(o + 0x382) = 1;
        *(unsigned short *)(o + 0x386) = 0x96;
        q++;
    }
}

#include "common.h"
extern int moby_aim_at_target_offset(char *, char *);
extern int moby_l01_turn_toward_target(char *, char *);
extern int moby_turn_toward_target_and_step(char *, float *, float);
extern int g_tether_lock_active __attribute__((sda));

/* Runs the kind's entry hook: the first when the level flag is set, the second when the third
   argument is clear, the third with the object's own angle otherwise. */
int moby_run_entry_hook_by_mode_pal(Moby *a0, char *a1, int a2) {
    char *p = a0->pvars;
    int result;

    if (g_tether_lock_active)
        result = moby_aim_at_target_offset(a0, a1);
    else if (a2 == 0)
        result = moby_l01_turn_toward_target(a0, a1);
    else
        result = moby_turn_toward_target_and_step(a0, (float *)a1, *(float *)(p + 0x31C));
    return result;
}

