#include "common.h"
#include "enums/message_mode.h"
#include "enums/save_screen.h"
#include "enums/game_mode.h"
#include "structs/menu.h"
#include "structs/ui_us2.h"
#include "structs/memcard.h"
#include "game/ui.h"
#include "game/save.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "structs/pad.h"
#include "globals/page_title_save_question.h"

/* save_slot_menu_update_with_confirm_us2, the USA v2.00 copy of save_slot_menu_update_with_confirm (src/game/save/save_slot_menu_update_with_confirm.c): the word
   g_map_state_flag becomes the accessors pending_request_get_us2/68, the field offset 0x3CAA8 becomes 0x3CEA0 and
   the delay 0x2DFC becomes 0x2C92. The save-slot menu's handler. -O2 -G32 -Wa,-G32 like its siblings (config/cflags.txt). The screen for the
   cross button is one store of a conditional value, so its base address is formed once before
   the test. The empty-slot arm tests the 0x2000 flag as the other arm does; jump2's cross-jumping
   merges its two identical outcomes after life analysis, which leaves retail's dead
   `andi 0x2000` there. */
typedef struct { char p00[0x30]; int flags; char p34[0xC]; int cursor; int f44; int f48; int stage; } SaveMenu;

extern PadState g_pad_state;
extern PageTitleSaveQuestion g_page_title_save_question;
extern PageTitleSaveQuestion g_page_save_at_end_question;
extern int g_save_menu_cursor[];
extern UiState *g_ui;
extern int g_save_menu_flags;
extern int g_save_menu_screen;
extern int g_menu_panel_active;
extern int g_menu_panel_flag;
extern int g_current_map_index;
extern int g_player_bolts;
extern int g_frame_counter_2;
extern unsigned char g_extras_unlocked_flag;
extern SaveClock g_cd_clock_buffer;
extern int g_save_slot_cursor;
extern char g_page_save_at_end[];
extern char g_page_title_save[];
extern char g_page_save[];
extern void popup_set_row_us2(char *, int);
extern int pending_request_get_us2(void);
extern int pending_request_take_us2(void);

int save_slot_menu_update_with_confirm_us2(SaveMenu *menu)
{
    int oldCursor;
    int buttons;

    if (g_menu_system.current->focus != menu)
        return 0;
    oldCursor = menu->cursor;
    if (g_ui != 0)
        popup_set_row_us2(&g_ui->popup, oldCursor);
    if (menu->stage == 0 && g_menu_system.previous == (char *)&g_page_title_save_question && ((PageTitleSaveQuestion *)g_menu_system.previous)->unk_12C != 0)
        menu->stage = 1;
    if (menu->stage == 0 && g_menu_system.previous == (char *)&g_page_save_at_end_question && ((PageTitleSaveQuestion *)g_menu_system.previous)->unk_12C != 0)
        menu->stage = 1;
    if (menu->stage == 1) {
        if (menu->flags & 0x2000)
            level_restart_keep_progress(menu->cursor);
        else
            save_clear_slot_and_start(menu->f48, menu->cursor);
        g_memcard_state.save_requests = 1;
        g_menu_system.card_op_pending = 1;
        pending_request_take_us2();
        g_menu_system.card_idle_frames = 0;
        g_menu_system.card_op_text = 0x2C92;
    }
    menu->stage = 2;
    if (g_menu_system.card_op_pending != 0) {
        if (g_memcard_state.state >= CARD_FORMAT)
            return 0;
        if (g_memcard_state.job >= 0)
            return 0;
        if (g_menu_system.card_idle_frames < 11)
            return 0;
        g_menu_system.card_op_pending = 0;
        if (g_memcard_state.error != 0 || g_memcard_state.card[0].result != 0 || pending_request_get_us2() != 0) {
            if (g_menu_panel_flag != 0) {
                g_save_menu_flags |= SAVE_FLAG_SAVE_FAILED;
                game_mode_begin(GAME_MODE_MESSAGE, GAME_MODE_COMES_BACK, MESSAGE_SAVE_FAILED, (int)(s32)g_menu_system.current, 0);
                g_memcard_state.save_requests = 0;
                return 0;
            }
            g_memcard_state.save_requests = 0;
            g_save_menu_flags |= SAVE_FLAG_SAVE_FAILED;
            game_mode_begin(GAME_MODE_MESSAGE, GAME_MODE_COMES_BACK, MESSAGE_MEMORY_CARD, (int)(s32)g_menu_system.current, 0);
            return 0;
        }
        g_memcard_state.save_requests = 1;
        g_memcard_state.card[0].slots[g_memcard_state.card[0].save_index].bolts = g_player_bolts;
        g_memcard_state.card[0].slots[g_memcard_state.card[0].save_index].level = g_current_map_index;
        g_memcard_state.card[0].slots[g_memcard_state.card[0].save_index].time = g_frame_counter_2;
        {
            SaveClock *stamp = &g_memcard_state.card[0].slots[g_memcard_state.card[0].save_index].clock;
            *stamp = g_cd_clock_buffer;
        }
        g_memcard_state.card[0].slots[g_memcard_state.card[0].save_index].challenge_mode_count = g_extras_unlocked_flag;
        load_data_and_setup_callback();
        g_memcard_state.save_requests = 1;
        g_menu_panel_active = 0;
        return 0;
    }
    if ((g_pad_state.pressed_unmasked & (PAD_SELECT | PAD_START)) && g_menu_system.close_locked == 0 && g_menu_panel_flag == 0)
        return 1;
    if ((g_pad_state.pressed_unmasked & PAD_TRIANGLE) && g_menu_panel_flag == 0) {
        return menu_go_back();
    }
    if (g_save_menu_screen == SAVE_SCREEN_CARD_FOUND)
    {
        char *screen;
        if (g_menu_panel_flag != 0)
            screen = g_page_save_at_end;
        else if (g_menu_panel_active != 0)
            screen = g_page_title_save;
        else
            screen = g_page_save;
        menu_send_request(4, screen);
    }
    else if (g_save_menu_screen != SAVE_SCREEN_READY && g_save_menu_screen != SAVE_SCREEN_AUTO_SAVES) {
        if (menu_get_counter() == 0 && menu_get_mode() == 1)
            game_mode_begin(GAME_MODE_MESSAGE, GAME_MODE_COMES_BACK, MESSAGE_MEMORY_CARD, (int)(s32)g_menu_system.current, 0);
        else if (g_menu_panel_flag == 0) {
            MenuPage *parentScreen = ((int)g_menu_system.current->back);
            int status;
            if (parentScreen != 0)
                g_menu_system.next = parentScreen;
            else if (g_menu_system.close_locked == 0) {
                status = -1;
                goto done;
            }
            status = 0;
done:
            return status;
        }
    }
    if (g_memcard_state.state >= CARD_FORMAT)
        return 0;
    if (g_memcard_state.job >= 0)
        return 0;
    if (g_menu_system.card_idle_frames < 11)
        return 0;
    if (g_memcard_state.card[0].type != CARD_TYPE_PS2)
        return 0;
    if (menu->flags & 1)
        buttons = g_pad_state.raw_pressed;
    else
        buttons = g_pad_state.pressed_unmasked;
    menu->cursor = g_save_slot_cursor;
    if ((buttons & 0x1000) && g_save_slot_cursor != 0)
        menu->cursor = g_save_slot_cursor - 1;
    if ((buttons & 0x4000) && menu->cursor < 3)
        menu->cursor = menu->cursor + 1;
    g_save_slot_cursor = menu->cursor;
    if ((buttons & 0x20) && g_memcard_state.card[0].type == CARD_TYPE_PS2) {
        if (menu->flags & 0x2000) {
            g_memcard_state.save_requests = 0;
            level_restart_keep_progress(-1);
            load_data_and_setup_callback();
            return 0;
        }
        save_load_game_data_reset_menu();
        {
            int mode = g_save_menu_flags & ~SAVE_FLAG_SAVE_PAGE;
            mode &= ~4;
            g_save_menu_flags = mode | SAVE_FLAG_SAID_NO;
        }
        load_data_and_setup_callback();
        return 0;
    }
    if (buttons & 0x40) {
        if (g_memcard_state.card[0].slots[menu->cursor].level != -1) {
            g_menu_system.next = (menu->flags & 0x2000) ? (int)&g_page_save_at_end_question : (int)&g_page_title_save_question;
            g_menu_system.question = (menu->flags & 0x2000) ? 2 : 1;
            g_save_menu_cursor[0] = menu->cursor;
        } else {
            if (menu->flags & 0x2000) {
                menu->stage = 1;
                return 0;
            }
            menu->stage = 1;
            return 0;
        }
    }
    if (menu->cursor != oldCursor)
        snd_play_menu_sound_if_enabled(1, 0x11);
    return 0;
}
