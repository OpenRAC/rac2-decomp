#include "common.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "game/hero.h"
#include "game/gameplay.h"
#include "game/moby.h"
/* hero_record_death_pal, the PAL copy of hero_record_death: the same C. */

extern int g_play_frame_count_l00[] __attribute__((sda)), g_level_frame_count_l00[] __attribute__((sda));
/* calls three measured no-argument functions in sequence */
#define ITEM_DEF(id) (&D_L00_00262570[g_item_slot_to_record[id]])

/* Spawns the mobys for the hero's equipped item slots, releasing disabled slots. */
#undef ITEM_DEF

/* Read through its macro symbol: the copy reorg puts in a branch delay slot assembles
 * $gp-relative, the one in ordinary flow as lui/lw. */
extern int g_play_frame_count_l00[] __attribute__((sda));

/* Per-frame pass over the seven 80-byte slots at +0x1220: an empty slot is released; in
 * state 2 a slot counts a tick, is released and, for a flagged entry whose animation set
 * allows it, starts animation 1; in state 3 it counts a byte tick and slots 0 and 1 (or a
 * flagged entry) are reinstalled with the shared value plus 2.  The entry's update
 * callback then runs, except for slot 6, a 253/254 sentinel entry, or slot 0 while the
 * block's word at +0x1500 is set and its mode at +0x1248 is not 10. */
void UpdateHeroSlotCallbacks(void);

/* dispatch on the second integer argument: each arm runs a pair of sub-calls passing the first argument twice, the second call also forwarding the float argument */

extern int g_current_map_index[] __attribute__((sda));
extern int g_deaths[] __attribute__((sda));
extern int g_deaths_in_mission[] __attribute__((sda));
extern int g_deaths_by_level[];
extern unsigned char g_saved_mission_flags[][16];
extern int g_deaths_by_mission[][16];

/* Bumps the current level's counter and a global total, runs a helper, then for a valid slot at 0x22C6 bumps a
 * per-level per-slot counter (only once the counter at g_level_frame_count_l00 reaches 900, or 1800 in modes 0x74 and 0x79,
 * and while the slot's 0x80 flag is clear) and a 16-entry counter; always bumps the per-slot counter, calls
 * FadeToBlack(0x10) and sets the byte at 0x22C1. */
void hero_record_death_pal(void)
{
    int threshold;
    int mode;

    g_deaths_by_level[g_current_map_index[0]]++;
    g_deaths[0]++;
    level_clear_entry_top_bits();
    if (g_hero.last_area_mission != 0xFF) {
        mode = g_hero.state.current;
        if (mode == HERO_STATE_FATAL_FALL || mode == HERO_STATE_BURN_DEATH)
            threshold = 0x5dc;
        else
            threshold = 0x2ee;
        if (g_level_frame_count_l00[0] >= threshold) {
            int level = g_current_map_index[0];
            int slot = g_hero.last_area_mission;
            if ((g_saved_mission_flags[level][slot] & 0x80) == 0)
                g_deaths_by_mission[level][slot & 0xF]++;
        }
        g_deaths_in_mission[g_hero.last_area_mission & 0xF]++;
    }
    g_deaths_in_mission[g_hero.last_area_mission]++;
    FadeToBlack(0xd);
    g_hero.fall_fade_pending = 1;
}

/* clears the two floats at the head of the window block; the second store is the one the
   scheduler parks in the jr delay slot, so it is written second */
void hero_clear_speeds(void);
