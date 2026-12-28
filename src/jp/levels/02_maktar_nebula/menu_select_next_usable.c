#include "common.h"
#include "structs/arena.h"
#include "enums/progress_flag.h"
#include "structs/camera.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/pad.h"
#include "structs/music.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/camera.h"
#include "game/animation.h"
#include "game/ui.h"
#include "game/save.h"
#include "game/particles.h"
#include "game/hero.h"
#include "game/render.h"
#include "game/math.h"
#include "pvars/maktar_nebula_arena.h"
#include "pvars/camera_point_actor.h"

extern int hero_set_move_state_l00_jp(int action, int animate);
extern float g_actor_cycle_timer_rate __attribute__((sda));

extern int g_actor_shared_state;

extern char g_cutscene_camera_position[8] __attribute__((sda));

extern char g_cutscene_camera_rotation_l02[8] __attribute__((sda));

extern char g_cutscene_camera_pose_start[8] __attribute__((sda));

extern char g_cutscene_camera_pose_end[8] __attribute__((sda));

extern int g_cutscene_camera_mode_arg __attribute__((sda));

extern int g_spherical_world_alt;

/* Four bytes: cc1 then emits the address as a single `la`, which gas expands to an adjacent
   lui/addiu pair (an array of unknown size is split by cc1 itself). */
extern char g_spherical_world_center_l02[4];

extern void sky_shift_records_by_period(int, float);

/* Watches the hero block's height (+0x88) against 420.0 and the copy of it the actor kept at
   +0x98. Crossing it downwards clears the byte at +0x24F0 and the global flag; crossing it upwards
   sets both when the flag is clear and the hero is within 150.0 of g_spherical_world_center_l02, and clears
   both when the flag is set and the hero is farther away. While the flag is set the hero's byte
   at +0x22C2 is raised, and the first time the actor's word at +0xDC is set and handed its two
   words at +0x1C and +0x20. The height is then kept at +0x98.

   The flag is a plain extern int: the assembler decides each access at its use, a gp-relative one
   inside a delay slot and the absolute lui/lw pair elsewhere, as retail has them. */

extern MaktarChallenge *g_arena_challenge_table_2[] __attribute__((sda));

/* Whether the pair of table entries the object names still agree with its own four words. */

extern MaktarChallenge *g_arena_challenge_table_2[2] __attribute__((sda));
extern Moby *g_moby_pool_start_l02[3] __attribute__((sda));
extern s32 g_moby_group_count_l02[] __attribute__((sda));
extern u32 g_moby_group_lists_l02[];
extern f32 g_cutscene_camera_time __attribute__((sda));
extern f32 g_cutscene_camera_angle __attribute__((sda));

/* Leaves the function when the group is 0xFF or empty; the braces it opens close in END_IDS. */
#define FOR_EACH_ID(p, off) \
    if (state->off == 0xFF) \
        return; \
    { u16 *q = (u16 *)D_L02_001FC060[state->off]; \
    if (q == 0) \
        return; \
    for (p = q; (state->off & 0xFF) != 0xFF && state->off <= D_L02_001B35B8[0] && p != 0 && \
         ((p != 0 && (s16)p[-1] >= 0) || p == (u16 *)D_L02_001FC060[state->off]); \
         p++)
#define END_IDS }
/* One half: collect the entities of group OFF for which moby_is_state_six holds (counting the
   others in m), then, up to 1000 passes over group 0xCC while m is below the record's limit,
   hand one collected entity at a time to teleporter_bind_captured_object with an entity of 0xCC. */
#define HALF(limit, off) \
    { \
        s32 n, m, i, k; \
        if (rec->limit != 0) { \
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
                for (i = 0; i < 1000 && m < rec->limit; i++) { \
                    FOR_EACH_ID(p, teleporter_group) { \
                        e = (char *)D_L02_001B359C[0] + ((*p & 0x7FFF) << 8); \
                        if (e == 0) \
                            break; \
                        if (n <= 0) \
                            break; \
                        if (moby_is_state_one_cleared_vars(e) != 0 && math_random_int_below(6) == 0) { \
                            n--; \
                            teleporter_bind_captured_object(e, buf[n], g_cutscene_camera_time * PER_SEC(1), \
                                              g_cutscene_camera_angle * DEG_PER_SEC(1)); \
                            m++; \
                            break; \
                        } \
                    } END_IDS \
                } \
            } \
        } \
    }

extern s32 arena_is_entity_far_from_hero(char *);

extern unsigned char g_game_flag_table[0x100];

/* g_experience_points, written as the second word of an 8-byte object: cc1 then counts the store as two
   instructions and keeps it out of arena_get_prize's delay slot, and the assembler gives the
   absolute `lui $at ; sw`. */
extern int g_challenge_score_words[2];

extern int g_player_bolts;

extern int arena_get_challenge_save_index(int);

extern int arena_start_announcer_message(char *, int);

/* With a1 == 0 and no count yet for arena_get_challenge_save_index(MAKTAR_CHALLENGE_ELECTROLYZER), plays the hero's scene 7 with its
   word at +0x22C8 kept; otherwise picks the scene from a1 (6, 0xB or a random one), adds the
   two scores and starts ui_show_meter_l00(0x168). Then counts the entry. The unit is built with
   -frac2-gcse-unsplit-edges and -frac2-keep-block-order (config/cflags.txt): the high half of
   g_game_flag_table is computed in the entry block, and the switch keeps its `b default` with the
   default body last, as in retail. `+= 1` keeps the counter's address out of the call. */

extern char g_spark_burst_vectors[8] __attribute__((sda));
extern float g_spark_burst_speed_min __attribute__((sda));
extern float g_spark_burst_speed_max;
extern u32 g_spark_burst_a_word0 __attribute__((sda));
extern u32 g_spark_burst_a_word1;
extern u32 g_spark_burst_b_word0;
extern u32 g_spark_burst_b_word1;
extern u32 g_spark_burst_c_word0;
extern u32 g_spark_burst_c_word1;
extern u32 g_spark_burst_a_color __attribute__((sda));
extern u32 g_spark_burst_b_color;
extern u32 g_spark_burst_c_color;
extern s32 g_level_frame_count_l02;

extern float g_actor_health_fraction_scale __attribute__((sda));
extern s32 arena_start_announcer_message(char *, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
} ActorPickWatchedMessageVars;

typedef struct {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
} ActorPickWatchedMessageVars2;

extern u8 g_game_flag_table[];

extern WeaponRow g_weapon_table_l02[];

extern s32 arena_get_challenge_save_index(s32);
extern void arena_cancel_challenge_menu(char *);
extern void arena_draw_info_panel_jp(char *);

/* Calls hero_set_move_state_l00_jp(0x6F, 1) unless g_hero_current_state already is 0x6F.  When the input test
   PadPressedWithin(PAD_CROSS, 0x3C, 0) holds, the object changes state to 7 and its selection (state
   half-word 0x118) moves to the next entry of the table at g_arena_challenge_table_2 that is usable: the flag
   of g_game_flag_table at the index arena_get_challenge_save_index gives for the entry's word at +8 is set, entries from
   12 on also pass is_challenge_mode, and entries 7 and 8 need the byte at +4 of the record of
   g_weapon_table_l02 that g_item_slot_to_record[0x1E] (0x2A) names.  The pick is kept in the state and in
   g_game_flag_table[PROGRESS_MAKTAR_ARENA_CHOICE].  Otherwise, when PadPressedWithin(PAD_TRIANGLE, 0x3C, 0) holds, arena_cancel_challenge_menu
   runs; if neither test holds the callback arena_draw_info_panel_jp is registered for the object. */
/* Handles the menu input that picks the next usable entry, or hands off to other actions. */
void menu_select_next_usable_jp(Moby *moby) {
    MaktarNebulaArenaVars *state = moby->pvars;
    s32 i;
    WeaponRow *record;

    if (g_hero.state.current != HERO_STATE_STAND_STILL)
        hero_set_move_state_l00_jp(HERO_STATE_STAND_STILL, 1);
    if (PadPressedWithin((PAD_CROSS | PAD_CIRCLE), 0x3C, 0) != 0) {
        moby_set_state(moby, 7, -1);
        for (i = state->selected_challenge + 1; i < 0xE; i++) {
            if (g_game_flag_table[arena_get_challenge_save_index(g_arena_challenge_table_2[i]->needs)] == 0)
                continue;
            if (i >= 0xC && is_challenge_mode() == 0)
                continue;
            if (i == 7) {
                record = &g_weapon_table_l02[g_item_slot_to_record[ITEM_LANCER]].is_weapon;
                if (record->level == 0)
                    continue;
            }
            if (i == 8) {
                record = (WeaponRow *)&g_weapon_table_l02[g_item_slot_to_record[ITEM_GRAVITY_BOMB]].is_weapon;
                if (record->level == 0)
                    continue;
            }
            state->selected_challenge = i;
            g_game_flag_table[PROGRESS_MAKTAR_ARENA_CHOICE] = state->selected_challenge;
            return;
        }
    } else if (PadPressedWithin(PAD_TRIANGLE, 0x3C, 0) != 0) {
        arena_cancel_challenge_menu(moby);
    } else {
        gfx_add_draw_callback_first(arena_draw_info_panel_jp, moby);
    }
}

extern const float g_actor_idle_message_time_limit __attribute__((sda));
extern const s32 g_actor_idle_message_count_limit __attribute__((sda));
extern float g_actor_message_threshold __attribute__((sda));
extern float g_actor_message_hero_scale __attribute__((sda));
extern s32 g_actor_message_delay_base __attribute__((sda));
extern s32 g_player_stats;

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

extern f32 g_maktar_arena_cam_a_dist __attribute__((sda));
extern f32 g_maktar_arena_cam_a_height __attribute__((sda));
extern f32 g_maktar_arena_cam_a_z_ofs __attribute__((sda));
extern f32 g_maktar_arena_cam_b_dist __attribute__((sda));
extern f32 g_maktar_arena_cam_b_height __attribute__((sda));
extern f32 g_maktar_arena_cam_b_z_ofs __attribute__((sda));
extern f32 g_maktar_arena_cam_c_dist __attribute__((sda));
extern f32 g_maktar_arena_cam_c_height __attribute__((sda));
extern f32 g_maktar_arena_cam_c_z_ofs __attribute__((sda));

/* In state 8 the actor's 0xC0 object is created through cam_alloc_override_slot(5) when missing,
   otherwise it gets one of three float triples: by the class (+0xAA, 0x9F8 or 0xA44) of the
   0xD0 object, or the default one when there is none. In any other state the object is
   released through cam_end_override and the slot cleared.
   Each branch writes its own triple; the y and z stores (re-reading 0xC0) come out as one tail
   through cross-jumping after reload, which is why z keeps its own register ($f2). The stores
   are struct fields so the sda loads are not ordered behind them. */
