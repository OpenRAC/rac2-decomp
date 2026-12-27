#include "common.h"
#include "structs/pad.h"
#include "pvars/maktar_nebula_arena.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/moby.h"
#include "vector_math.h"

/* arena_command_group_attacks_pal, the PAL copy of arena_command_group_attacks: the same C. */

/* Watches the hero block's height (+0x88) against 420.0 and the copy of it the actor kept at
   +0x98. Crossing it downwards clears the byte at +0x24F0 and the global flag; crossing it upwards
   sets both when the flag is clear and the hero is within 150.0 of g_spherical_world_center_l02, and clears
   both when the flag is set and the hero is farther away. While the flag is set the hero's byte
   at +0x22C2 is raised, and the first time the actor's word at +0xDC is set and handed its two
   words at +0x1C and +0x20. The height is then kept at +0x98.

   The flag is a plain extern int: the assembler decides each access at its use, a gp-relative one
   inside a delay slot and the absolute lui/lw pair elsewhere, as retail has them. */
extern char *g_arena_challenge_table_2[] __attribute__((sda));

/* Whether the pair of table entries the object names still agree with its own four words. */
extern char *g_arena_challenge_table_2[2] __attribute__((sda));
extern Moby *g_moby_pool_start_l02[3] __attribute__((sda));
extern s32 g_moby_group_count_l02[] __attribute__((sda));
extern u32 g_moby_group_lists_l02[];
extern f32 g_cutscene_camera_time __attribute__((sda));
extern f32 g_cutscene_camera_angle __attribute__((sda));
extern s32 moby_is_state_one_cleared_vars(char *);
extern void teleporter_bind_captured_object(char *, char *, f32, f32);

#define GROUP(off) (*(s32 *)((u8 *)state + (off)))
/* Leaves the function when the group is 0xFF or empty; the braces it opens close in END_IDS. */
#define FOR_EACH_ID(p, off) \
    if (GROUP(off) == 0xFF) \
        return; \
    { u16 *q = (u16 *)D_L02_001FC060[GROUP(off)]; \
    if (q == 0) \
        return; \
    for (p = q; (GROUP(off) & 0xFF) != 0xFF && GROUP(off) <= D_L02_001B35B8[0] && p != 0 && \
         ((p != 0 && (s16)p[-1] >= 0) || p == (u16 *)D_L02_001FC060[GROUP(off)]); \
         p++)
#define END_IDS }
/* One half: collect the entities of group OFF for which moby_is_state_six holds (counting the
   others in m), then, up to 1000 passes over group 0xCC while m is below the record's limit,
   hand one collected entity at a time to teleporter_bind_captured_object with an entity of 0xCC. */
#define HALF(limit, off) \
    { \
        s32 n, m, i, k; \
        if (*(s16 *)(rec + (limit)) != 0) { \
            m = 0; \
            n = 0; \
            for (k = 15; k >= 0; k--) \
                buf[k] = 0; \
            FOR_EACH_ID(p, off) { \
                e = (char *)D_L02_001B359C[0] + ((*p & 0x7FFF) << 8); \
                if (e == 0) \
                    break; \
                if (moby_is_state_six(e) == 0) { \
                    m++; \
                } else { \
                    buf[n] = e; \
                    n++; \
                } \
            } END_IDS \
            if (n != 0) { \
                for (i = 0; i < 1000 && m < *(s16 *)(rec + (limit)); i++) { \
                    FOR_EACH_ID(p, 0xCC) { \
                        e = (char *)D_L02_001B359C[0] + ((*p & 0x7FFF) << 8); \
                        if (e == 0) \
                            break; \
                        if (n <= 0) \
                            break; \
                        if (moby_is_state_one_cleared_vars(e) != 0 && math_random_int_below(6) == 0) { \
                            n--; \
                            teleporter_bind_captured_object(e, buf[n], g_cutscene_camera_time * 0.020000001f, \
                                              g_cutscene_camera_angle * 0.0003490659f); \
                            m++; \
                            break; \
                        } \
                    } END_IDS \
                } \
            } \
        } \
    }

/* Tells the arena fighters to attack: for each of two groups of entities, collects those that can
   still fight and hands them out one at a time to idle attackers, until the challenge record's
   limit of attackers is reached (PAL copy). */
void arena_command_group_attacks_pal(Moby *moby) {
    MaktarNebulaArenaVars *state = moby->pvars;
    char *rec = *(char **)(g_arena_challenge_table_2[state->challenge] + 4)
                + state->wave * 0x14;
    char *buf[16];
    u16 *p;
    char *e;

    HALF(0xC, 0xC8)
    HALF(0xE, 0xC4)
}

/* Fills the slot of the list at +0xA8 that the counter at +0xD8 names. It goes on when that slot is
   empty, or when moby_has_free_child_slot_state2 returns 0 for the entity in it and the counter is below the
   table record's limit (byte +0x12 less one: the counter is then stepped). The entity group the
   object names (+0x44) is walked: the first entity for which arena_is_entity_far_from_hero and
   moby_has_free_child_slot_state2 both return non-zero goes into the slot; if the slot is still empty, the
   first one with moby_has_free_child_slot_state2 non-zero that is more than 30.0 away from g_hero_position. */
extern unsigned char g_game_flag_table[0x100];

/* g_experience_points, written as the second word of an 8-byte object: cc1 then counts the store as two
   instructions and keeps it out of moby_compute_scaled_entry_value's delay slot, and the assembler gives the
   absolute `lui $at ; sw`. */
extern int arena_get_challenge_save_index(int);

extern int arena_start_announcer_message(char *, int);

/* With a1 == 0 and no count yet for arena_get_challenge_save_index(0), plays the hero's scene 7 with its
   word at +0x22C8 kept; otherwise picks the scene from a1 (6, 0xB or a random one), adds the
   two scores and starts module_l00_call_handler_with_arg_4(0x168). Then counts the entry. The unit is built with
   -frac2-gcse-unsplit-edges and -frac2-keep-block-order (config/cflags.txt): the high half of
   g_game_flag_table is computed in the entry block, and the switch keeps its `b default` with the
   default body last, as in retail. `+= 1` keeps the counter's address out of the call. */
/* Two passes, over the two 16-byte vectors at g_spark_burst_vectors in turn.  Each combines the vector
   with the object's vectors at +0xC0 and +0x10 (matrix_mul_vec3, FastVecAdd) into v0, builds v1
   as a vector whose z is -math_random_float_range(g_spark_burst_speed_min, g_spark_burst_speed_max) / 60, combines it with
   A1, and hands v0 and v1 twice to part_spawn_scaling with colour words and a pick of math_random_int_range:
   first with one of two sets chosen by bit 0 of g_level_frame_count_l02, then with a third set. */
extern s32 arena_start_announcer_message(char *, s32);

/* Picks the message to ask for after the entity the object is attending to (state word 0xD0),
   for its kinds 0x9F8 and 0xA44: while g_request_enabled_flag is not positive, one of two at random (0x10 or
   0x11, 0x16 or 0x17), dropped when the state's flag for it is set; then 0x12 (0x18) when the
   entity's float at +0x20 is below its half-word at +0x24 scaled by g_actor_health_fraction_scale, unless the
   state's half-word at 0x1F4 (0x200) is set, and 0x13 (0x19) when that float is not above zero,
   unless the half-word at 0x1F6 (0x202) is set.  A positive pick is handed to arena_start_announcer_message. */
extern u8 g_game_flag_table[];

extern WeaponRow g_weapon_table_l02[];

extern s32 arena_get_challenge_save_index(s32);
/* Calls hero_l00_set_move_state(0x6F, 1) unless g_hero_current_state already is 0x6F.  When the input test
   PadPressedWithin(PAD_CROSS, 0x3C, 0) holds, the object changes state to 7 and its selection (state
   half-word 0x118) moves to the next entry of the table at g_arena_challenge_table_2 that is usable: the flag
   of g_game_flag_table at the index arena_get_challenge_save_index gives for the entry's word at +8 is set, entries from
   12 on also pass flag_is_byte_set, and entries 7 and 8 need the byte at +4 of the record of
   g_weapon_table_l02 that g_item_slot_to_record[0x1E] (0x2A) names.  The pick is kept in the state and in
   g_game_flag_table[0x3C].  Otherwise, when PadPressedWithin(PAD_TRIANGLE, 0x3C, 0) holds, arena_cancel_challenge_menu
   runs; if neither test holds the callback arena_draw_info_panel is registered for the object. */
/* Picks an idle message for the object. Nothing happens while the message system at g_music_state
   is busy (+0x68 set, +0x24 not -1) or while the countdown at +0xE4 of the state runs. A float
   (+0xE8, plus a2) and a count (+0xEC, plus a1) accumulate; when the float passes g_actor_idle_message_time_limit
   or the count g_actor_idle_message_count_limit, the messages 0x1D..0x22 not played yet (the half-words at
   +0x1D0 + id * 2; 0x1D only while +0xD0 is zero) become candidates and both restart. When
   fast_dec_word_timer reports the timer at +0x100 idle, both restart and the timer is set to 300. The
   messages 0x1A..0x1C join when a3 is above g_actor_message_threshold, 0x23 when the hero block's int at
   +0x24CC is under g_player_stats * g_actor_message_hero_scale and 0x24 when it is not positive. One candidate,
   picked at random, is started through arena_start_announcer_message and the countdown is set to
   g_actor_message_delay_base plus a random share of it.

   Each loop points lp at the list before it fills it. Set in two places, lp has no base the
   alias analysis knows (alias.c's record_set), so the stores of the second loop may reach the
   globals and the loads of g_player_stats and g_actor_message_hero_scale stay below that loop, as in retail;
   with one lp, or with list[n++] in the loops, gcse's PRE hoists them above it. The thresholds
   are const (retail reads them ahead of the stores to the state); the hero block's address and
   the ids 0x23/0x24 each have a variable of their own, as retail rebuilds the address from its
   high half and loads each id next to its store. */
/* In state 8 the actor's 0xC0 object is created through cam_alloc_override_slot(5) when missing,
   otherwise it gets one of three float triples: by the class (+0xAA, 0x9F8 or 0xA44) of the
   0xD0 object, or the default one when there is none. In any other state the object is
   released through cam_end_override and the slot cleared.
   Each branch writes its own triple; the y and z stores (re-reading 0xC0) come out as one tail
   through cross-jumping after reload, which is why z keeps its own register ($f2). The stores
   are struct fields so the sda loads are not ordered behind them. */
