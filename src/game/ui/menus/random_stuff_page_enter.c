#include "common.h"
#include "enums/level.h"
#include "structs/music.h"
#include "structs/menu.h"
#include "structs/ui.h"
#include "structs/pad.h"
#include "game/audio.h"
#include "game/ui.h"
#include "game/gameplay.h"
#include "globals/eight_entry_flag_targets.h"

extern UiState *g_ui;

extern volatile unsigned char g_challenge_mode_count;

extern int g_extras_entry3_enabled;

extern int g_extras_entry2_enabled;

extern int g_extras_entry1_earned __attribute__((sda));

extern int g_extras_entry1_enabled;

extern int g_extras_entry4_earned __attribute__((sda));

extern int g_extras_entry4_enabled;

extern int g_extras_entry0_earned __attribute__((sda));

extern int g_extras_entry0_enabled __attribute__((sda));

extern int g_scroll_list_repeat_timer __attribute__((sda));

extern int g_scroll_list_index_copy[];

/* Turns on a few menu setting flags when the panel exists and the matching options are set. */
int random_stuff_page_enter(void)
{
    if (g_ui != 0) {
        if (g_challenge_mode_count != 0) {
            *(volatile int *)&g_extras_entry3_enabled = 1;
            *(volatile int *)&g_extras_entry2_enabled = 1;
        }
        if (g_extras_entry1_earned != 0)
            g_extras_entry1_enabled = 1;
        if (g_extras_entry4_earned != 0)
            g_extras_entry4_enabled = 1;
        if (g_extras_entry0_earned != 0)
            g_extras_entry0_enabled = 1;
    }
    return 0;
}

/* Handles input for a scrolling list of seven entries: up and down move the choice with a click sound, confirm and back leave. */
int endorsements_page_update(void)
{
    int flags = g_pad_state.pressed_unmasked;
    int result = 0;
    if (flags & PAD_TRIANGLE) {
        g_scroll_list_repeat_timer = 0;
        return menu_go_back();
    }
    if (flags & 0x900) {
        g_scroll_list_repeat_timer = 0;
        result = 1;
    } else if (flags & 0x8000) {
        if (--g_scroll_list_repeat_timer >= 0)
            snd_play_from_global_bank(3, 0, 0);
        else
            snd_play_from_global_bank(5, 0, 0);
        if (g_scroll_list_repeat_timer < 0)
            g_scroll_list_repeat_timer = 0;
    } else if (flags & 0x2000) {
        if (++g_scroll_list_repeat_timer < 7)
            snd_play_from_global_bank(3, 0, 0);
        else
            snd_play_from_global_bank(5, 0, 0);
        if (g_scroll_list_repeat_timer >= 7)
            g_scroll_list_repeat_timer = 6;
    }
    g_scroll_list_index_copy[0] = g_scroll_list_repeat_timer;
    return result;
}

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ u16 unk_08;
    /* 0x0A */ u8 pad_0A[0x2];
    /* 0x0C */ s32 unk_0C;
} HelpPageUpdateData;

/* Handles menu input: confirm or back leave, otherwise it passes the buttons on and sends the chosen entry's key and value to the menu. */
int help_page_update(void)
{
    struct { short reserved; unsigned short key; int value; } message;
    PadState *state = &g_pad_state;
    int flags = state->pressed_unmasked;
    int result = 0;
    if (flags & PAD_TRIANGLE) {
        return menu_go_back();
    }
    if (flags & 0x900) {
        result = 1;
    } else {
        ui_update_tab_screen(flags);
        if (((int)state->pressed_unmasked & 0x40) && g_ui != 0) {
            HelpPageUpdateData *data = tab_screen_get_selected_entry(&g_ui->tab_screen);
            message.key = data->unk_08;
            message.value = data->unk_0C;
            menu_start_action(&message);
        }
    }
    return result;
}

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ u16 unk_08;
    /* 0x0A */ u8 pad_0A[0x2];
    /* 0x0C */ s32 unk_0C;
} SpecialPageUpdateData;

/* Like the menu input above, but plays a refusal sound when the chosen entry has no value. */
int special_page_update(void)
{
    struct { short reserved; unsigned short key; int value; } message;
    PadState *state = &g_pad_state;
    int flags = state->pressed_unmasked;
    int result = 0;
    if (flags & PAD_TRIANGLE) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else {
        ui_update_tab_screen_2(flags);
        if (((int)state->pressed_unmasked & 0x40) && g_ui != 0) {
            SpecialPageUpdateData *data = tab_screen_get_selected_entry(&g_ui->tab_screen);
            message.key = data->unk_08;
            message.value = data->unk_0C;
            if (message.value == 0)
                snd_play_from_global_bank(5, 0, 0);
            menu_start_action(&message);
        }
    }
    return result;
}

extern int g_eight_entry_cursor __attribute__((sda));
extern unsigned char g_special_item_collected_flags[8] __attribute__((sda));
extern int g_arena_state_flag __attribute__((sda));

extern EightEntryFlagTargets *g_eight_entry_flag_targets[];
extern MenuGrid g_eight_entry_menu_fields;

/* Handles input for an eight entry menu: moves the choice, plays sounds, and starts the screen for the chosen entry if it is available. */
int short_cuts_page_update(void)
{
    int flags = g_pad_state.pressed_unmasked;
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
case 7:            level_leave_for(21, 1); break;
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
