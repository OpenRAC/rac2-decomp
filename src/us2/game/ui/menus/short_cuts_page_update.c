#include "common.h"
#include "enums/level.h"
#include "structs/music.h"
#include "structs/menu.h"
#include "structs/pad.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "globals/eight_entry_flag_targets.h"

/* short_cuts_page_update_us2, the v2.00 copy of short_cuts_page_update: the same C, where entry 7 also sets g_arena_state_flag and
 * saves g_current_map_index in a word v2.00 added, unless it is already 21. */

extern int g_eight_entry_cursor __attribute__((sda));
extern unsigned char g_special_item_collected_flags[8] __attribute__((sda));
extern int g_arena_state_flag __attribute__((sda));
extern int g_saved_map_index;
extern int g_current_map_index;

extern EightEntryFlagTargets *g_eight_entry_flag_targets[];
extern MenuGrid g_eight_entry_menu_fields;

int short_cuts_page_update_us2(void)
{
    int flags = (int)g_pad_state.pressed_unmasked;
    int old = g_eight_entry_cursor;
    int result = 0;

    if (flags & PAD_TRIANGLE) {
        g_eight_entry_cursor = 0;
        return menu_go_back();
    }
    if (flags & 0x900) {
        g_eight_entry_cursor = 0;
        result = 1;
    } else {
        if (flags & 0x1000) {
            snd_play_from_global_bank(3, 0, 0);
            if (--g_eight_entry_cursor < 0)
                g_eight_entry_cursor = 7;
        } else if (flags & 0x4000) {
            snd_play_from_global_bank(3, 0, 0);
            if (++g_eight_entry_cursor >= 8)
                g_eight_entry_cursor = 0;
        }
        if (g_pad_state.pressed_unmasked & PAD_CROSS) {
            if (g_special_item_collected_flags[g_eight_entry_cursor] != 0) {
                snd_play_from_global_bank(4, 0, 0);
                switch (g_eight_entry_cursor) {
case 0:            g_arena_state_flag = 2; level_leave_for(LEVEL_MAKTAR_NEBULA, 1); break;
case 1:            g_arena_state_flag = 3; level_leave_for(LEVEL_BARLOW, 1); break;
case 2:            g_arena_state_flag = 3; level_leave_for(LEVEL_JOBA, 1); break;
case 3:            g_arena_state_flag = 2; level_leave_for(LEVEL_JOBA, 1); break;
case 4:            g_arena_state_flag = 1; level_leave_for(LEVEL_JAMMING_ARRAY, 1); break;
case 5:            g_arena_state_flag = 1; level_leave_for(LEVEL_DOBBO_ORBIT, 1); break;
case 6:            g_arena_state_flag = 1; level_leave_for(LEVEL_DAMOSEL_ORBIT, 1); break;
case 7:            g_arena_state_flag = 1; if (g_current_map_index != 21) g_saved_map_index = g_current_map_index; level_leave_for(21, 1); break;
    }
} else {
                snd_play_from_global_bank(5, 0, 0);
            }
        }
cont:
        {
            MenuGrid *menu = &g_eight_entry_menu_fields;
            menu->right = g_eight_entry_cursor;
            if (g_special_item_collected_flags[g_eight_entry_cursor] != 0) {
                if (old == g_eight_entry_cursor) {
                    if (g_music_state.read_state == 0) {
                        if (menu->down == old && menu->cols == 2) {
                            g_eight_entry_flag_targets[0]->flags &= -5;
                        } else if (menu->left == old && menu->cols == 4) {
                            g_eight_entry_flag_targets[0]->flags &= -5;
                        }
                    }
                }
            } else {
                g_eight_entry_flag_targets[0]->flags |= 4;
            }
        }
    }
    return result;
}
