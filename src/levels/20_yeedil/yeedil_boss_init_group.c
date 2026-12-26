#include "common.h"
#include "structs/moby.h"
#include "pvars/yeedil_boss.h"
#include "game/moby.h"

/* Own -G8 unit: yeedil_boss_init_group reads g_group_count through $gp, and the -G8 sibling
   moby_set_motion_limits.c is built with -mno-split-addresses, which this function does not want. */

extern u16 *g_group_l20_id_lists[];
extern char *g_group_l20_member_table[] __attribute__((sda));
extern int g_group_count __attribute__((sda));


/* Runs moby_finish_release_child on every entity of the object's group (state word 0x218, the id
   list g_group_l20_id_lists[group], ids masked with 0x7FFF, 0x100-byte records at g_group_l20_member_table),
   after setting each entity's halfword at +0x36 to 0x7F80.  The loop is the usual group
   walk with its doubled p test (see arena_run_scenery_setup in sway_update_piece_mask.c): the second test
   leaves the exit test at the bottom of the loop, which gives retail's `b test` entry.
   The entity bank is an `sda` array of unknown size, which gives retail's absolute
   lui/lw load in this -G8 unit. */
/* Gets every object in this enemy group ready for the fight by setting a value on it and starting its setup. */
void yeedil_boss_init_group(Moby *moby) {
    YeedilBossVars *state = moby->pvars;
    u16 *p;
    Moby *e;

    for (p = g_group_l20_id_lists[state->wave_group];
         (state->wave_group & 0xFF) != 0xFF && state->wave_group <= g_group_count &&
         p != 0 &&
         ((p != 0 && (s16)p[-1] >= 0) || p == g_group_l20_id_lists[state->wave_group]);
         p++) {
        e = g_group_l20_member_table[0] + ((*p & 0x7FFF) << 8);
        if (e == 0)
            break;
        e->occlusion = 0x7F80;
        moby_finish_release_child(e);
    }
}
