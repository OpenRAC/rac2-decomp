#include "common.h"
#include "enums/message_mode.h"
#include "enums/save_screen.h"
#include "enums/game_mode.h"
#include "structs/menu.h"
#include "structs/ui_pal.h"
#include "structs/memcard.h"
#include "game/ui.h"
#include "game/audio.h"
#include "game/save.h"
#include "structs/pad.h"
#include "globals/page_save_question.h"

typedef struct { char p00[0x30]; int flags; char p34[0xC]; int cursor; int f44; int f48; int stage; } SaveMenu;

extern MenuSystem g_menu_system;
extern PadState g_pad_state;
extern PageSaveQuestion g_page_save_question;
extern int g_save_menu_cursor[];
extern UiState *g_ui;
extern int g_save_menu_flags;
extern int g_save_menu_screen;
extern int g_menu_panel_active;
extern int g_current_map_index;
extern int g_player_bolts;
extern int g_frame_counter_2;
extern unsigned char g_extras_unlocked_flag;
extern SaveClock g_cd_clock_buffer;
extern int g_save_slot_cursor;
extern char g_page_title_save[];
extern char g_page_save[];
extern void popup_set_row_pal(char *, int);
extern int menu_send_request_pal(int, char *);
extern int menu_get_pending_value_pal(void);
extern int menu_take_pending_value_pal(void);

/* Save slot menu input: picks a slot with up and down, saves into an empty slot, or asks to confirm before overwriting a used one. */
int save_slot_menu_update_pal(SaveMenu *menu)
{
    int oldCursor;
    int buttons;

    if (g_menu_system.current->focus != menu)
        return 0;
    if (g_ui != 0)
        popup_set_row_pal(&g_ui->popup, menu->cursor);
    if (menu->stage == 0 && (char *)g_menu_system.previous == (char *)&g_page_save_question && g_page_save_question.unk_12C != 0)
        menu->stage = 1;
    if (menu->stage == 1) {
        save_start_to_slot(menu->f48, menu->cursor);
        g_menu_system.card_op_pending = 1;
        menu_take_pending_value_pal();
        g_menu_system.card_op_text = 0xC0D;
    }
    menu->stage = 2;
    oldCursor = menu->cursor;
    if (g_menu_system.card_op_pending != 0) {
        if (g_memcard_state.state >= CARD_FORMAT)
            return 0;
        if (g_memcard_state.job >= 0)
            return 0;
        if (g_menu_system.card_idle_frames < 11)
            return 0;
        g_menu_system.card_op_pending = 0;
        if (g_memcard_state.error != 0 || g_memcard_state.card[0].result != 0 || menu_get_pending_value_pal() != 0) {
            g_save_menu_flags |= SAVE_FLAG_SAVE_FAILED;
            if (g_memcard_state.save_requests != 0) {
                g_memcard_state.save_requests = 0;
                menu_set_confirm_pending();
            }
            if (game_mode_begin(GAME_MODE_MESSAGE, GAME_MODE_COMES_BACK, MESSAGE_MEMORY_CARD, (int)g_menu_system.current, 0) == 0)
                return 0;
        } else {
            g_memcard_state.save_requests = 1;
            g_memcard_state.card[0].slots[g_memcard_state.card[0].save_index].bolts = g_player_bolts;
            g_memcard_state.card[0].slots[g_memcard_state.card[0].save_index].level = g_current_map_index;
            g_memcard_state.card[0].slots[g_memcard_state.card[0].save_index].time = g_frame_counter_2;
            {
                SaveClock *stamp = &g_memcard_state.card[0].slots[g_memcard_state.card[0].save_index].clock;
                *stamp = g_cd_clock_buffer;
            }
            g_memcard_state.card[0].slots[g_memcard_state.card[0].save_index].challenge_mode_count = g_extras_unlocked_flag;
        }
    }
    if ((g_pad_state.pressed_unmasked & (PAD_SELECT | PAD_START)) && g_menu_system.close_locked == 0)
        return 1;
    if (g_pad_state.pressed_unmasked & PAD_TRIANGLE) {
        return menu_go_back();
    }
    if (g_save_menu_screen == SAVE_SCREEN_CARD_FOUND)
        menu_send_request_pal(4, g_menu_panel_active ? g_page_title_save : g_page_save);
    else if (g_save_menu_screen != SAVE_SCREEN_READY && g_save_menu_screen != SAVE_SCREEN_AUTO_SAVES) {
        if (menu_get_counter() == 0 && menu_get_mode() == 1)
            game_mode_begin(GAME_MODE_MESSAGE, GAME_MODE_COMES_BACK, MESSAGE_MEMORY_CARD, (int)g_menu_system.current, 0);
        else {
            MenuPage *parentScreen = g_menu_system.current->back;
            int status;
            if ((int)parentScreen != 0)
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
    if (buttons & 0x40) {
        if (g_memcard_state.card[0].type == CARD_TYPE_PS2) {
            snd_play_from_global_bank(4, 0, 0);
            if (g_memcard_state.card[0].slots[menu->cursor].level != -1) {
                g_menu_system.question = 0;
                g_menu_system.next = &g_page_save_question;
                g_save_menu_cursor[0] = menu->cursor;
            } else
                menu->stage = 1;
        }
    }
    if (menu->cursor != oldCursor)
        snd_play_from_global_bank(3, 0, 0);
    return 0;
}
