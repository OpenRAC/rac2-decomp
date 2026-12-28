#include "common.h"
#include "enums/text_id_kr.h"
#include "globals/player_stats.h"
#include "structs/camera.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/hero.h"
#include "vector_math.h"
#include "game/ui.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/collision.h"
#include "game/camera.h"
#include "game/particles.h"
#include "enums/skill_point.h"

extern void ui_show_meter_l00_jp(int argument);
extern void msg_box_show_short_text_id_jp(int first, int second);
extern void item_show_message_jp(int help_id);

extern int g_level_frame_count_l00[] __attribute__((sda));

/* hero_update_collection_progress_jp */
extern PlayerStats g_player_stats __attribute__((sda));
extern unsigned char g_collection_progress_flags[] MACRO_ADDR;
extern int g_scene_trigger_flag_l00;
extern unsigned short g_subtitle_history __attribute__((section(".data")));
extern int g_weapon_experience[];
extern int g_chosen_items[] MACRO_ADDR;
extern unsigned char g_item_owned_flags[] MACRO_ADDR;

extern int g_frame_counter_sda_l00 __attribute__((sda));

/* Returns 1 for item ids 12, 14, 17, 18 and 53, which count as unlocked or owned one step
   earlier than other items. */
static inline int special(int item)
{
    int is_special = 0;

    switch (item) {
    case 12:
    case 14:
    case 17:
    case 18:
    case 53:
        is_special = 1;
        break;
    }
    return is_special;
}

/* Returns 1 if the item's table entry is in state 2 or higher, or in state 1 for one of the
   special ids. */
static inline int unlocked(WeaponRow *entry, int item)
{
    if (entry->level >= 2 || (entry->level == 1 && special(item)))
        return 1;
    return 0;
}

/* Returns 1 if the item exists and counts at least two chain entries after the head, or one for
   the special ids. */
static inline int owned(int item)
{
    if ((&g_weapon_table_l00[g_item_slot_to_record[item]])->is_weapon) {
        int chain_count = weapon_count_levels(item);
        if (chain_count >= 2 || (chain_count == 1 && special(item)))
            return 1;
    }
    return 0;
}

/* Checks the player's weapons and gadgets each frame: updates the item count, plays the unlock effects, and gives the final reward once everything is collected. */
void hero_update_collection_progress_jp(void)
{
    int count, item, j, all_complete;

    if ((g_level_frame_count_l00[0] & 15) == 1 && g_level_frame_count_l00[0] != 1)
        return;
    count = 4;
    {
        int *progress_table = ((int *)&g_hero.level_experience);
        nanotech_from_experience(progress_table, progress_table - 1, &count);
    }
    for (j = 0; j < 10; j++)
        if (g_collection_progress_flags[j])
            count++;
    if (g_player_stats.max_health != count) {
        if (g_frame_counter_sda_l00 >= 11 && g_player_stats.max_health < count) {
            if (!g_subtitle_history)
                hud_queue_hint_message(TEXT_NANOTECH_INCREASED_HELP, 0);
            effect_controller_spawn();
            ui_show_meter_l00_jp(0x168);
            msg_box_show_short_text_id_jp(TEXT_YOUR_MAXIMUM_NANOTECH_JUST_INCREASED, -1);
            snd_play_from_global_bank(6, 0, 0);
        }
        g_hero.health.hp = count;
        g_player_stats.max_health = count;
    }

    for (item = 0; item < 56; item++) {
        if ((&g_weapon_table_l00[g_item_slot_to_record[item]])->level) {
            if (!is_challenge_mode())
                continue;
            if (weapon_count_levels(item) == 1)
                continue;
        }
        {
            WeaponRow *entry = (WeaponRow *)&g_weapon_table_l00[g_item_slot_to_record[item]];
            int is_state_3 = 0;
            if (entry->is_weapon)
                is_state_3 = entry->level == 3;
            if (is_state_3)
                continue;
        }
        if (weapon_count_levels(item) <= 0)
            continue;
        {
            WeaponRow *entry = (WeaponRow *)&g_weapon_table_l00[g_item_slot_to_record[item]];
            if ((g_weapon_experience[item] >> 5) < entry->xp_next || entry->xp_next <= 0)
                continue;
            if (item == 31 || item == 9 || item == 45) {
                weapon_upgrade_begin(item, (&g_weapon_table_l00[g_item_slot_to_record[item]])->next_row);
                continue;
            }
            if (g_hero.items[0].item_id == item) {
                if (!g_hero.grounded_frames)
                    continue;
                if (g_chosen_items[entry->slot] != item)
                    continue;
                weapon_upgrade_begin(item, entry->next_row);
                continue;
            }
        }
        if (is_challenge_mode()) {
            WeaponRow *entry = (WeaponRow *)&g_weapon_table_l00[g_item_slot_to_record[item]];
            if (!entry->is_weapon)
                continue;
            if (unlocked(entry, item)) {
                if (owned(item)) {
                    weapon_next_level(item);
                    item_show_message_jp(item);
                }
            }
        } else {
            weapon_next_level(item);
            item_show_message_jp(item);
        }
    }

    if ((g_level_frame_count_l00[0] & 127) || g_player_stats.skill_points[SKILL_POINT_WEAPON_ENVY])
        return;
    all_complete = 1;
    for (item = 0; item < 56; item++) {
        int exists = (&g_weapon_table_l00[g_item_slot_to_record[item]])->is_weapon;
        if (exists && item == 10)
            continue;
        if (exists && item == 9)
            continue;
        if (exists) {
            if (!g_item_owned_flags[item]) {
                all_complete = 0;
                break;
            }
            if (item == 14 || item == 12 || item == 17 || item == 18 || item == 53)
                continue;
            if (weapon_count_levels(item) <= 0)
                continue;
            if (!(&g_weapon_table_l00[g_item_slot_to_record[item]])->level) {
                all_complete = 0;
                break;
            }
        }
    }
    if (all_complete && !g_player_stats.skill_points[SKILL_POINT_WEAPON_ENVY]) {
        g_player_stats.skill_points[SKILL_POINT_WEAPON_ENVY] = 1;
        snd_play_from_global_bank(1, 0, 0);
        msg_box_show_short_text_id_jp(TEXT_YOU_GOT_A_SKILL_POINT, -1);
        g_scene_trigger_flag_l00 = 1;
    }
}
