#include "common.h"
#include "enums/message_mode.h"
#include "enums/save_screen.h"
#include "enums/game_mode.h"
#include "structs/menu.h"
#include "structs/ui_us2.h"
#include "structs/memcard.h"
#include "game/audio.h"
#include "game/ui.h"
#include "game/gameplay.h"
#include "game/save.h"
#include "structs/pad.h"
#include "game/particles.h"

/* load_slot_menu_update_us2, the USA v2.00 copy of load_slot_menu_update, at -G32 like v1.01's unit. The same C, where the
   word g_map_state_flag becomes the accessors pending_request_get_us2/68 (one extra saved register), the back test also
   needs g_menu_panel_flag clear, the field offset is 0x3CEA0 and the delay 0x2C93. */
typedef struct { char p00[0x30]; int flags; char p34[0xC]; int cursor; } SaveMenu;

extern PadState g_pad_state;
extern UiState *g_ui;
extern int g_menu_panel_flag;
extern int g_save_menu_flags;
extern int g_save_menu_screen;
extern int g_menu_panel_active;
extern int g_audio_mode_option;
extern int g_current_map_index;
extern unsigned char g_map_unlocked_flags;
extern int g_save_slot_cursor;
extern short g_load_slot_flags[];
extern int g_load_slot_menu_state[];
extern char g_save_packet_scratch[];
extern char g_page_title_load[];
extern char g_page_load[];
extern void popup_set_row_us2(char *, int);
extern int pending_request_get_us2(void);
extern int pending_request_take_us2(void);

int load_slot_menu_update_us2(SaveMenu *menu)
{
    int oldCursor = menu->cursor;
    int buttons;

    if (g_ui != 0)
        popup_set_row_us2(&g_ui->popup, oldCursor);
    if (g_menu_system.card_op_pending != 0) {
        if (g_memcard_state.state >= CARD_FORMAT)
            return 0;
        if (g_memcard_state.job >= 0)
            return 0;
        if (g_menu_system.card_idle_frames < 11)
            return 0;
        g_menu_system.card_op_pending = 0;
        if (g_memcard_state.error != 0 || g_memcard_state.card[0].result != 0 || pending_request_get_us2() != 0) {
            g_memcard_state.save_requests = 0;
            g_save_menu_flags |= SAVE_FLAG_LOAD_FAILED;
            if (game_mode_begin(GAME_MODE_MESSAGE, GAME_MODE_COMES_BACK, MESSAGE_MEMORY_CARD, (int)(s32)g_menu_system.current, 0) == 0)
                return 0;
        } else {
            g_memcard_state.save_requests = 1;
            snd_set_default_group_volumes();
            snd_pump_music_and_disc_read(1);
            snd_SetPlaybackMode(g_audio_mode_option == 0);
            if (g_current_map_index <= 0 && g_map_unlocked_flags == 0)
                load_data_and_setup_callback();
            else
                game_mode_begin(GAME_MODE_SPACE, GAME_MODE_STAYS, 5, g_current_map_index, 0);
            g_load_slot_flags[0] = 0;
            return 0;
        }
    }
    if ((g_pad_state.pressed_unmasked & (PAD_SELECT | PAD_START)) && g_menu_system.close_locked == 0 && g_menu_panel_flag == 0)
        return 1;
    if (g_pad_state.pressed_unmasked & PAD_TRIANGLE) {
        return menu_go_back();
    }
    if (g_save_menu_screen == SAVE_SCREEN_CARD_FOUND)
        menu_send_request(5, g_menu_panel_active ? g_page_title_load : g_page_load);
    else if (g_save_menu_screen != SAVE_SCREEN_READY && g_save_menu_screen != SAVE_SCREEN_AUTO_SAVES) {
        if (menu_get_counter() == 0 && menu_get_mode() == 1)
            game_mode_begin(GAME_MODE_MESSAGE, GAME_MODE_COMES_BACK, MESSAGE_MEMORY_CARD, (int)(s32)g_menu_system.current, 0);
        else {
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
    if (buttons & 0x40) {
        if (g_memcard_state.card[0].type == CARD_TYPE_PS2 && g_memcard_state.card[0].slots[g_save_slot_cursor].level >= 0) {
            snd_play_from_global_bank(4, 0, 0);
            g_memcard_state.chosen_card = 0;
            g_memcard_state.card[0].save_index = menu->cursor;
            save_build_packet(g_save_packet_scratch);
            menu_init_block_fields();
            if (g_memcard_state.job < 0) {
                g_memcard_state.job_card = 0;
                g_memcard_state.job = CARD_JOB_LOAD;
            }
            g_menu_system.card_op_pending = 1;
            pending_request_take_us2();
            g_menu_system.card_op_text = 0x2C93;
            g_load_slot_menu_state[0] = 0;
        } else
            snd_play_from_global_bank(5, 0, 0);
    }
    if (menu->cursor != oldCursor)
        snd_play_from_global_bank(3, 0, 0);
    return 0;
}
