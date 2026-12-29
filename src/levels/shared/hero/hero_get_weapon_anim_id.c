#include "common.h"
#include "structs/hero.h"
#include "structs/weapon_row.h"
#include "structs/usage_stat.h"

/* The weapon animation id without the hero's 0x1492 alternative. Own unit:
   -frac2-gcse-unsplit-edges lets PRE hoist the hero's high half above the first test,
   while each block forms its own low half. */

extern u8 g_item_slot_to_record[];
extern WeaponRow g_weapon_table_l01[];
extern int hero_slot_item_id(int);

/* Returns the animation id from the held item's weapon table entry when a0 is non-null and two
   hero fields allow it. Otherwise returns 0x51 if the hero word at 0x24CC is 1, and 0 if not. */
int hero_get_weapon_anim_id(char *weapon)
{
    if (weapon != 0 && g_hero.item_anim_held != 0 && g_hero.item_near_wall == 0) {
        int item_id = hero_slot_item_id(0);
        return (g_weapon_table_l01 + g_item_slot_to_record[item_id])->fire_anim;
    }
    if (g_hero.health.hp != 1)
        return 0;
    return 0x51;
}


extern UsageStat g_subtitle_history[];
extern unsigned int g_frame_counter[] __attribute__((sda));
extern int g_current_map_index[] __attribute__((sda));
extern char g_hero_position[];
extern int IsPointInCuboid(void *, int);
extern int subtitle_request_voice_line(int, int);

/* Subtitle trigger: when the hero stands in area (and not in exclude), queue the subtitle
   selection by mode: 0 once, 1 again after 1080 frames, 2 first only recorded then like 1,
   3 unless already shown. Own unit, like hero_get_weapon_anim_id. The cases index the history table
   again instead of reusing entry: sharing the pointer changes the compiled code. */
void TriggerSubtitleInCuboid(int key, int selection, int mode, int area, int exclude)
{
    int limit = mode == 0 ? 1 : 65535;
    UsageStat *entry = &g_subtitle_history[selection];

    if (entry->count < limit) {
        if (exclude != -1 && IsPointInCuboid(g_hero_position, exclude)) {
            entry->count = 65535;
            return;
        }
        if (IsPointInCuboid(g_hero_position, area)) {
            switch (mode) {
            case 0:
                subtitle_request_voice_line(key, selection);
                break;
            case 1:
                if (g_frame_counter[0] - g_subtitle_history[selection].last_time > 1080 || g_subtitle_history[selection].last_time == 0)
                    subtitle_request_voice_line(key, selection);
                else if (g_subtitle_history[selection].last_time < g_frame_counter[0])
                    g_subtitle_history[selection].last_time = g_frame_counter[0];
                break;
            case 2:
                if (g_subtitle_history[selection].count != 0) {
                    if (g_frame_counter[0] - g_subtitle_history[selection].last_time > 1080 || g_subtitle_history[selection].last_time == 0)
                        subtitle_request_voice_line(key, selection);
                    else if (g_subtitle_history[selection].last_time < g_frame_counter[0])
                        g_subtitle_history[selection].last_time = g_frame_counter[0];
                    break;
                }
                g_subtitle_history[selection].count++;
                if (g_subtitle_history[selection].last_time < g_frame_counter[0])
                    g_subtitle_history[selection].last_time = g_frame_counter[0];
                g_subtitle_history[selection].level_mask = (g_subtitle_history[selection].level_mask | (1 << g_current_map_index[0])) | 0x80000000;
                break;
            case 3:
                if ((s32)g_subtitle_history[selection].level_mask >= 0)
                    subtitle_request_voice_line(key, selection);
                break;
            }
        }
    }
}
