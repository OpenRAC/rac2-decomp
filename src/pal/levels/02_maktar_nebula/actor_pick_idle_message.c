#include "common.h"
#include "structs/music.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MaktarActorPickVars {
    /* 0x00 */ u8 pad_00[0xD0];
    /* 0xD0 */ s32 unk_D0;
    /* 0xD4 */ u8 pad_D4[0x10];
    /* 0xE4 */ s32 unk_E4;
    /* 0xE8 */ f32 unk_E8;
    /* 0xEC */ s32 unk_EC;
    /* 0xF0 */ u8 pad_F0[0x10];
    /* 0x100 */ s32 timer;
    /* 0x104 */ u8 pad_104[0x1C];
    /* 0x120 */ s16 unk_120;
    /* 0x122 */ s16 unk_122;
    /* 0x124 */ u8 pad_124[0xD0];
    /* 0x1F4 */ s16 unk_1F4;
    /* 0x1F6 */ s16 unk_1F6;
    /* 0x1F8 */ u8 pad_1F8[0x8];
    /* 0x200 */ s16 unk_200;
    /* 0x202 */ s16 unk_202;
    /* 0x204 */ u8 pad_204[0x12];
    /* 0x216 */ s16 unk_216;
    /* 0x218 */ s16 unk_218;
} MaktarActorPickVars;

/* func_PAL_L02_00405040, the PAL copy of func_L02_00400720: the same C, where scale D_L02_001B1530 + func_002A77E0(D_L02_001B1530). */



/* Watches the hero block's height (+0x88) against 420.0 and the copy of it the actor kept at
   +0x98. Crossing it downwards clears the byte at +0x24F0 and the global flag; crossing it upwards
   sets both when the flag is clear and the hero is within 150.0 of D_L02_001B3210, and clears
   both when the flag is set and the hero is farther away. While the flag is set the hero's byte
   at +0x22C2 is raised, and the first time the actor's word at +0xDC is set and handed its two
   words at +0x1C and +0x20. The height is then kept at +0x98.

   The flag is a plain extern int: the assembler decides each access at its use, a gp-relative one
   inside a delay slot and the absolute lui/lw pair elsewhere, as retail has them. */
extern char *g_arena_challenge_table_2[] __attribute__((sda));

/* Whether the pair of table entries the object names still agree with its own four words. */
/* func_L02_003FCBF0 is defined in L02_003FCBF0-g8.c. */


extern char *g_arena_challenge_table_2[2] __attribute__((sda));
extern s32 math_random_int_below(s32);
/* Leaves the function when the group is 0xFF or empty; the braces it opens close in END_IDS. */
/* One half: collect the entities of group OFF for which func_00312B58 holds (counting the
   others in m), then, up to 1000 passes over group 0xCC while m is below the record's limit,
   hand one collected entity at a time to func_L02_00416720 with an entity of 0xCC. */
/* Fills the slot of the list at +0xA8 that the counter at +0xD8 names. It goes on when that slot is
   empty, or when func_L02_003D77B8 returns 0 for the entity in it and the counter is below the
   table record's limit (byte +0x12 less one: the counter is then stepped). The entity group the
   object names (+0x44) is walked: the first entity for which func_L02_003FD000 and
   func_L02_003D77B8 both return non-zero goes into the slot; if the slot is still empty, the
   first one with func_L02_003D77B8 non-zero that is more than 30.0 away from g_hero_position. */
extern unsigned char g_game_flag_table[0x100];

/* D_001A7A0C, written as the second word of an 8-byte object: cc1 then counts the store as two
   instructions and keeps it out of func_L02_003FCDF8's delay slot, and the assembler gives the
   absolute `lui $at ; sw`. */
extern int arena_get_challenge_save_index(int);

extern int arena_start_announcer_message(char *, int);

/* With a1 == 0 and no count yet for func_L02_003F9B70(0), plays the hero's scene 7 with its
   word at +0x22C8 kept; otherwise picks the scene from a1 (6, 0xB or a random one), adds the
   two scores and starts func_L00_0030C7F8(0x168). Then counts the entry. The unit is built with
   -frac2-gcse-unsplit-edges and -frac2-keep-block-order (config/cflags.txt): the high half of
   D_001395B8 is computed in the entry block, and the switch keeps its `b default` with the
   default body last, as in retail. `+= 1` keeps the counter's address out of the call. */
/* Two passes, over the two 16-byte vectors at D_L02_001B1730 in turn.  Each combines the vector
   with the object's vectors at +0xC0 and +0x10 (func_00283098, func_00282CC0) into v0, builds v1
   as a vector whose z is -func_002A7878(D_L02_001B1750, D_L02_001B1754) / 60, combines it with
   A1, and hands v0 and v1 twice to func_002BAE50 with colour words and a pick of func_002A7820:
   first with one of two sets chosen by bit 0 of D_L02_001B30C8, then with a third set. */
extern s32 arena_start_announcer_message(char *, s32);

/* Picks the message to ask for after the entity the object is attending to (state word 0xD0),
   for its kinds 0x9F8 and 0xA44: while g_request_enabled_flag is not positive, one of two at random (0x10 or
   0x11, 0x16 or 0x17), dropped when the state's flag for it is set; then 0x12 (0x18) when the
   entity's float at +0x20 is below its half-word at +0x24 scaled by D_L02_001B1534, unless the
   state's half-word at 0x1F4 (0x200) is set, and 0x13 (0x19) when that float is not above zero,
   unless the half-word at 0x1F6 (0x202) is set.  A positive pick is handed to func_L02_00400650. */
extern u8 g_game_flag_table[];

extern WeaponRow g_material_l02_table[];

extern s32 arena_get_challenge_save_index(s32);
/* Calls func_L00_002C42E0(0x6F, 1) unless g_hero_current_state already is 0x6F.  When the input test
   func_L00_0032EF10(0x40, 0x3C, 0) holds, the object changes state to 7 and its selection (state
   half-word 0x118) moves to the next entry of the table at D_L02_001B1190 that is usable: the flag
   of D_001395B8 at the index func_L02_003F9B70 gives for the entry's word at +8 is set, entries from
   12 on also pass func_00288D58, and entries 7 and 8 need the byte at +4 of the record of
   D_L02_00264A70 that D_00139568[0x1E] (0x2A) names.  The pick is kept in the state and in
   D_001395B8[0x3C].  Otherwise, when func_L00_0032EF10(0x10, 0x3C, 0) holds, func_L02_003FCA80
   runs; if neither test holds the callback func_L02_003FF6E8 is registered for the object. */
extern const float g_actor_idle_message_time_limit __attribute__((sda));
extern const s32 g_actor_idle_message_count_limit __attribute__((sda));
extern float g_actor_message_threshold __attribute__((sda));
extern float g_actor_message_hero_scale __attribute__((sda));
extern s32 g_actor_message_delay_base __attribute__((sda));
extern s32 g_player_stats;
extern MusicStreamState g_music_state;
extern s32 fast_dec_word_timer(void *);

/* Picks an idle message for the object. Nothing happens while the message system at D_001A63A8
   is busy (+0x68 set, +0x24 not -1) or while the countdown at +0xE4 of the state runs. A float
   (+0xE8, plus a2) and a count (+0xEC, plus a1) accumulate; when the float passes D_L02_001B1520
   or the count D_L02_001B1524, the messages 0x1D..0x22 not played yet (the half-words at
   +0x1D0 + id * 2; 0x1D only while +0xD0 is zero) become candidates and both restart. When
   func_00282948 reports the timer at +0x100 idle, both restart and the timer is set to 300. The
   messages 0x1A..0x1C join when a3 is above D_L02_001B1528, 0x23 when the hero block's int at
   +0x24CC is under D_001A7A00 * D_L02_001B152C and 0x24 when it is not positive. One candidate,
   picked at random, is started through func_L02_00400650 and the countdown is set to
   D_L02_001B1530 plus a random share of it.

   Each loop points lp at the list before it fills it. Set in two places, lp has no base the
   alias analysis knows (alias.c's record_set), so the stores of the second loop may reach the
   globals and the loads of D_001A7A00 and D_L02_001B152C stay below that loop, as in retail;
   with one lp, or with list[n++] in the loops, gcse's PRE hoists them above it. The thresholds
   are const (retail reads them ahead of the stores to the state); the hero block's address and
   the ids 0x23/0x24 each have a variable of their own, as retail rebuilds the address from its
   high half and loads each id next to its store. */
/* Picks an idle announcer message for the actor: timers and counters accumulate, and when they
   run out, one of the messages not yet played is chosen at random and started (PAL: 50 Hz timings). */
void actor_pick_idle_message_pal(Moby *moby, s32 count_step, float time_step, float threshold) {
    MaktarActorPickVars *state = moby->pvars;
    MusicStreamState *music = &g_music_state;
    Hero *hero;
    Hero *hero_again;
    s32 id23;
    s32 id24;
    s32 list[12];
    s32 *list_ptr;
    s32 candidate_count;
    s32 i;
    s32 j;
    s32 count;
    float time_total;

    if (music->secondary.handle != 0)
        return;
    if (music->queued_secondary_track != -1)
        return;
    if (state->unk_E4 != 0)
        return;
    candidate_count = 0;
    time_total = state->unk_E8 + time_step;
    count = state->unk_EC + count_step;
    state->unk_EC = count;
    state->unk_E8 = time_total;
    if (g_actor_idle_message_time_limit < time_total || g_actor_idle_message_count_limit < count) {
        list_ptr = list;
        for (i = 0; i < 6; i++) {
            s32 id;

            if (i == 0 && state->unk_D0 != 0)
                continue;
            id = i + 0x1D;
            if (*(s16 *)((char *)state + 0x1D0 + id * 2) == 0)
                list_ptr[candidate_count++] = id;
        }
        state->unk_EC = 0;
        state->unk_E8 = 0;
    }
    if (fast_dec_word_timer((char *)state + 0x100) != 0) {
        state->unk_EC = 0;
        state->timer = 250;
        state->unk_E8 = 0;
    }
    if (g_actor_message_threshold < threshold) {
        list_ptr = list;
        for (j = 0; j < 3; j++) {
            s32 id = j + 0x1A;

            if (*(s16 *)((char *)state + 0x1D0 + id * 2) == 0)
                list_ptr[candidate_count++] = id;
        }
    }
    hero = &g_hero;
    if ((float)hero->health.hp < (float)g_player_stats * g_actor_message_hero_scale) {
        id23 = 0x23;
        if (state->unk_216 == 0)
            list[candidate_count++] = id23;
    }
    hero_again = &g_hero;
    if (hero_again->health.hp <= 0) {
        id24 = 0x24;
        if (state->unk_218 == 0)
            list[candidate_count++] = id24;
    }
    if (candidate_count != 0) {
        arena_start_announcer_message(moby, list[math_random_int_below(candidate_count)]);
        state->unk_E4 = (((int)(g_actor_message_delay_base + math_random_int_below(g_actor_message_delay_base)) * 5 + 2) / 6);
    }
}

/* In state 8 the actor's 0xC0 object is created through func_L00_002D70A0(5) when missing,
   otherwise it gets one of three float triples: by the class (+0xAA, 0x9F8 or 0xA44) of the
   0xD0 object, or the default one when there is none. In any other state the object is
   released through func_L00_002D7140 and the slot cleared.
   Each branch writes its own triple; the y and z stores (re-reading 0xC0) come out as one tail
   through cross-jumping after reload, which is why z keeps its own register ($f2). The stores
   are struct fields so the sda loads are not ordered behind them. */
