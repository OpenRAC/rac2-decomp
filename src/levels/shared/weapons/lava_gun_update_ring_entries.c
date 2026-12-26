#include "names.h"
/* Per-frame step over a ring of 35 entries of 0x40 bytes: now and then hands one entry to a
   helper, and now and then fires a second helper on it. */
#include "common.h"
#include "pvars/damosel_lava_gun.h"
#include "structs/moby.h"

extern char *g_lava_gun_ring_entries __attribute__((sda));
extern int func_001163B0(void);
extern void lava_gun_spawn_entry_effect(char *object, void *entry);
extern void part_spawn_white_flash(void *entry, void *next, int zero, float scale);

/* Each frame, about one time in seven starts a small effect at one live entry of the Lava Gun's
   35-entry ring, and about one time in 22 spawns a white flash there. The entry is picked from
   near the tail of the live ones. */
void lava_gun_update_ring_entries(Moby *moby)
{
    DamoselLavaGunVars *vars = moby->pvars;
    int ring_head = vars->ring_head;
    int ring_count = vars->ring_count;
    int head_plus_two;
    int entry_index;
    int random;
    head_plus_two = ring_head + 2;
    entry_index = head_plus_two - ring_count;
    if (entry_index <= -1)
        entry_index += 0x23;

    random = func_001163B0();
    if (random % 7 == 0)
        lava_gun_spawn_entry_effect(moby, g_lava_gun_ring_entries + (entry_index << 6));

    random = func_001163B0();
    if (random % 0x16 == 0) {
        char *entry = g_lava_gun_ring_entries + (entry_index << 6);
        part_spawn_white_flash(entry, entry + 0x10, 0, -1.0f);
    }
}
