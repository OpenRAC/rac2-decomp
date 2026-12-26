#include "structs/hero.h"
#include "names.h"
/* func_PAL_L00_002B3000, the PAL copy of func_L00_002B30E8: the same C. */

extern void UpdateHeroSlotCallbacks(void);
extern int g_pad_pressed_flags[];
#ifndef RAC2_T_ROW_F3392E4BC
#define RAC2_T_ROW_F3392E4BC
#endif

#ifndef RAC2_T_V4_FA012328C
#define RAC2_T_V4_FA012328C
#endif

extern void hero_clear_speeds(void);





#ifndef RAC2_T_V4_F6B9E759F
#define RAC2_T_V4_F6B9E759F
#endif

#ifndef RAC2_T_M4_F6B9E759F
#define RAC2_T_M4_F6B9E759F
#endif


#ifndef RAC2_T_V4S_F31E44309
#define RAC2_T_V4S_F31E44309
#endif


typedef struct {
    char pad0[6];
    unsigned char flag;
} HeroItemMobyClass;

typedef struct {
    char pad0[0x24];
    HeroItemMobyClass *cls;
    char pad28[9];
    unsigned char visible;
    short drawDistance;
    unsigned short flags;
    char pad36[2];
    long long spawnFrame;
    char pad40[0x23];
    unsigned char mode;
    void (*update)(char *);
} HeroItemMoby;


extern unsigned char g_item_slot_to_record[];
extern int g_ring_animation_counter[] __attribute__((sda)), g_frame_l00_counter[] __attribute__((sda));
typedef struct {
    char pad0[0x14];
    int object;
    int other;
    unsigned char flag;
    char pad1[0x71];
    unsigned short ammo;
    char pad2[0x50];
} HeroItemDefinition;
extern HeroItemDefinition g_weapon_l00_table[];
extern HeroItemMoby *CreateMoby(int);
/* calls three measured no-argument functions in sequence */
#define ITEM_DEF(id) (&D_L00_00262570[D_00139568[id]])

/* Spawns the mobys for the hero's equipped item slots, releasing disabled slots. */
#undef ITEM_DEF

/* Nested 3x3 sweep over two rows-of-four arrays: sums the results of calling the same routine with the difference of each of the nine element pairs, returns the sum. */
/* func_L00_002B0528 is in L00_002B0528-g8.c. */



/* The level's own dispatch table: 31 absolute code addresses, five of them (the cases
 * 14, 26, 27, 43 and 44) pointing at the arm that writes the two shorts and the rest at
 * the return.  It lives in the level's data, so it is named by its address. */
/* Dispatches on the argument through the level's table: the five listed cases write
 * 0x46 at +0x1FC and 3 at +0x24F4 of the resident block, the other twenty-six and every
 * argument out of the range only return. */
/* Read through its macro symbol: the copy reorg puts in a branch delay slot assembles
 * $gp-relative, the one in ordinary flow as lui/lw. */
extern int g_ring_animation_counter[] __attribute__((sda));

/* Per-frame pass over the seven 80-byte slots at +0x1220: an empty slot is released; in
 * state 2 a slot counts a tick, is released and, for a flagged entry whose animation set
 * allows it, starts animation 1; in state 3 it counts a byte tick and slots 0 and 1 (or a
 * flagged entry) are reinstalled with the shared value plus 2.  The entry's update
 * callback then runs, except for slot 6, a 253/254 sentinel entry, or slot 0 while the
 * block's word at +0x1500 is set and its mode at +0x1248 is not 10. */
void UpdateHeroSlotCallbacks(void);

/* func_L00_002B2200 is in L00_002B2200-g8.c. */

/* Reset the hero update state, install the requested mode and object, and update the mode-one counters. */
/* Zeroes a 16-byte global block, calls a setup helper, runs a per-slot reset helper over seven 16-byte units of a global table, then clears three word fields of a block 256 bytes below the table base. */
/* dispatch on the second integer argument: each arm runs a pair of sub-calls passing the first argument twice, the second call also forwarding the float argument */
/* func_L00_002B2CC8 is in L00_002B2CC8-interact.c. */


extern int g_current_map_index[] __attribute__((sda));
extern int g_play_counter_total[] __attribute__((sda));
extern int g_slot_play_counters[] __attribute__((sda));
extern int g_map_play_counts[];
extern unsigned char g_moby_group_flags[][16];
extern int g_play_counters[][16];
extern void level_clear_entry_top_bits(void);
extern void FadeToBlack(int);

/* Bumps the current level's counter and a global total, runs a helper, then for a valid slot at 0x22C6 bumps a
 * per-level per-slot counter (only once the counter at D_L00_001B19C8 reaches 900, or 1800 in modes 0x74 and 0x79,
 * and while the slot's 0x80 flag is clear) and a 16-entry counter; always bumps the per-slot counter, calls
 * func_0027D330(0x10) and sets the byte at 0x22C1. */
void hero_record_play_counters_pal(void)
{
    int threshold;
    int mode;

    g_map_play_counts[g_current_map_index[0]]++;
    g_play_counter_total[0]++;
    level_clear_entry_top_bits();
    if (g_hero.unk_22C6 != 0xFF) {
        mode = g_hero.state.current;
        if (mode == HERO_STATE_FATAL_FALL || mode == HERO_STATE_BURN_DEATH)
            threshold = 0x5dc;
        else
            threshold = 0x2ee;
        if (g_frame_l00_counter[0] >= threshold) {
            int level = g_current_map_index[0];
            int slot = g_hero.unk_22C6;
            if ((g_moby_group_flags[level][slot] & 0x80) == 0)
                g_play_counters[level][slot & 0xF]++;
        }
        g_slot_play_counters[g_hero.unk_22C6 & 0xF]++;
    }
    g_slot_play_counters[g_hero.unk_22C6]++;
    FadeToBlack(0xd);
    g_hero.fall_fade_pending = 1;
}

/* tests the signed short identifier at offset 0xaa of a nonnull object against 71 */
extern int g_pad_pressed_flags[];

/* func_L00_002B32F8 is in L00_002B32F8-hero.c. */

/* func_L00_002B35A0 is in L00_002B35A0.c. */

/* func_L00_002B36E0 is in L00_002B36E0-hero.c. */

/* Test whether a scalar lies below a plane within its configured depth, rejecting unordered values */
/* clears the two floats at the head of the window block; the second store is the one the
   scheduler parks in the jr delay slot, so it is written second */
void hero_clear_speeds(void);

/* builds one 64-byte block from a 3-float vector of the incoming scalars and another from a static table record one element in, combines them, then scales the result again from that record */
/* Fills a two-float scratch buffer from one region of a fixed global, passes it with three forwarded floats and an out-parameter to another callee, stores the returned float back into the global, then feeds that out value to a final callee. */
/* func_L00_002B3F68 is in L00_002B3F68.c. */

/* func_L00_002B4308 is in L00_002B4308.c. */

/* func_L00_002B4458 is in L00_002AFBC0-surface.c. */

/* func_L00_002B47A8 is in L00_002AFBC0-vectors.c. */

/* func_L00_002B5250 is in L00_002AFBC0-snap.c. */

/* func_L00_002B5B60 is in L00_002B5B60-motion.c. */

/* scales four 16-byte records of a static table in place by a scalar, then multiplies one float field of a later record by the same scalar */
/* func_L00_002B6198 is in L00_002AFBC0-velocity.c. */

/* func_L00_002B6560 is in L00_002B6560.c. */

/* func_L00_002B75A0 is in L00_002AFBC0-target.c. */

/* func_L00_002B7718 is in L00_002B7718-g8.c. */
