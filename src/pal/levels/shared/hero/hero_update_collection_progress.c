#include "common.h"
#include "globals/player_stats.h"
#include "game/ui.h"
#include "game/audio.h"
#include "game/gameplay.h"
/* hero_update_collection_progress_pal: the PAL copy of hero_update_collection_progress (src/levels/shared/hero/update_hero_held_object.c).
 * The same C with the 50 Hz duration 0x12C (300 frames) where v1.01 passes 0x168 (360), and
 * the callees that are the release's own functions:
 * help_show_message_for_id is help_show_message_for_id_pal,
 * module_l00_call_handler_with_arg_4 is module_l00_call_handler_with_arg_4_pal,
 * msg_box_show_short_text_id is value_set_entry_by_index_pal.
 */
#include "structs/weapon_row.h"
#include "structs/hero.h"

extern int g_level_frame_count_l00[] __attribute__((sda));
extern PlayerStats g_player_stats __attribute__((sda));
extern unsigned char g_collection_progress_flags[] MACRO_ADDR;
extern int g_scene_trigger_flag_l00;
extern unsigned short g_subtitle_history __attribute__((section(".data")));
extern int g_help_entry_state[];
extern int g_menu_choice_table[] MACRO_ADDR;
extern unsigned char g_item_owned_flags[] MACRO_ADDR;


extern int math_sum_table_entries_under_limit(int *, int *, int *);
extern void effect_controller_spawn(void);
extern void module_l00_call_handler_with_arg_4_pal(int);
extern void value_set_entry_by_index_pal(int, int);
extern void gfx_set_screen_pair_run_effect(int, int);
extern void menu_advance_chain_entry(int);
extern void help_show_message_for_id_pal(int);
extern int ref_PAL_L00_002D6408_00 __attribute__((sda));

static inline int special(int i)
{
    int r = 0;

    switch (i) {
    case 12:
    case 14:
    case 17:
    case 18:
    case 53:
        r = 1;
        break;
    }
    return r;
}

static inline int unlocked(WeaponRow *e, int i)
{
    if (e->level >= 2 || (e->level == 1 && special(i)))
        return 1;
    return 0;
}

static inline int owned(int i)
{
    if ((&g_weapon_table_l00[g_item_slot_to_record[i]])->is_weapon) {
        int n = menu_count_chain_entries_after_head(i);
        if (n >= 2 || (n == 1 && special(i)))
            return 1;
    }
    return 0;
}

/* Checks the player's weapons and gadgets each frame: updates the item count, plays the unlock effects, and gives the final reward once everything is collected (PAL: 50 Hz timings). */
void hero_update_collection_progress_pal(void)
{
    int count, i, j, ok;

    if ((g_level_frame_count_l00[0] & 15) == 1 && g_level_frame_count_l00[0] != 1)
        return;
    count = 4;
    {
        int *p = ((int *)&g_hero.level_experience);
        math_sum_table_entries_under_limit(p, p - 1, &count);
    }
    for (j = 0; j < 10; j++)
        if (g_collection_progress_flags[j])
            count++;
    if (*(int *)g_player_stats.unk_000 != count) {
        if (ref_PAL_L00_002D6408_00 >= 11 && *(int *)g_player_stats.unk_000 < count) {
            if (!g_subtitle_history)
                hud_queue_hint_message(0x9A9, 0);
            effect_controller_spawn();
            module_l00_call_handler_with_arg_4_pal(0x12C);
            value_set_entry_by_index_pal(0x1235, -1);
            snd_play_from_global_bank(6, 0, 0);
        }
        g_hero.health.hp = count;
        *(int *)g_player_stats.unk_000 = count;
    }

    for (i = 0; i < 56; i++) {
        if ((&g_weapon_table_l00[g_item_slot_to_record[i]])->level) {
            if (!flag_is_byte_set())
                continue;
            if (menu_count_chain_entries_after_head(i) == 1)
                continue;
        }
        {
            WeaponRow *e = (WeaponRow *)&g_weapon_table_l00[g_item_slot_to_record[i]];
            int sel = 0;
            if (e->is_weapon)
                sel = e->level == 3;
            if (sel)
                continue;
        }
        if (menu_count_chain_entries_after_head(i) <= 0)
            continue;
        {
            WeaponRow *e = (WeaponRow *)&g_weapon_table_l00[g_item_slot_to_record[i]];
            if ((g_help_entry_state[i] >> 5) < e->xp_next || e->xp_next <= 0)
                continue;
            if (i == 31 || i == 9 || i == 45) {
                gfx_set_screen_pair_run_effect(i, (&g_weapon_table_l00[g_item_slot_to_record[i]])->next_row);
                continue;
            }
            if (g_hero.items[0].item_id == i) {
                if (!g_hero.grounded_frames)
                    continue;
                if (g_menu_choice_table[e->slot] != i)
                    continue;
                gfx_set_screen_pair_run_effect(i, e->next_row);
                continue;
            }
        }
        if (flag_is_byte_set()) {
            WeaponRow *e = (WeaponRow *)&g_weapon_table_l00[g_item_slot_to_record[i]];
            if (!e->is_weapon)
                continue;
            if (unlocked(e, i)) {
                if (owned(i)) {
                    menu_advance_chain_entry(i);
                    help_show_message_for_id_pal(i);
                }
            }
        } else {
            menu_advance_chain_entry(i);
            help_show_message_for_id_pal(i);
        }
    }

    if ((g_level_frame_count_l00[0] & 127) || *(unsigned char *)((u8 *)&g_player_stats + 0x7A))
        return;
    ok = 1;
    for (i = 0; i < 56; i++) {
        int ex = (&g_weapon_table_l00[g_item_slot_to_record[i]])->is_weapon;
        if (ex && i == 10)
            continue;
        if (ex && i == 9)
            continue;
        if (ex) {
            if (!g_item_owned_flags[i]) {
                ok = 0;
                break;
            }
            if (i == 14 || i == 12 || i == 17 || i == 18 || i == 53)
                continue;
            if (menu_count_chain_entries_after_head(i) <= 0)
                continue;
            if (!(&g_weapon_table_l00[g_item_slot_to_record[i]])->level) {
                ok = 0;
                break;
            }
        }
    }
    if (ok && !*(unsigned char *)((u8 *)&g_player_stats + 0x7A)) {
        *(unsigned char *)((u8 *)&g_player_stats + 0x7A) = 1;
        snd_play_from_global_bank(1, 0, 0);
        value_set_entry_by_index_pal(0x1233, -1);
        g_scene_trigger_flag_l00 = 1;
    }
}
