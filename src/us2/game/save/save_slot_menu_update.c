#include "common.h"
#include "structs/menu.h"
#include "structs/ui_us2.h"
#include "structs/memcard.h"

/* func_US2_002DD888, the USA v2.00 copy of func_002DCB58, at -G32 like v1.01's unit. The same C, where the
   word D_001B1A3C becomes the accessors func_US2_00299960/68 (one extra saved register), the back test also
   needs D_001A8C8C clear, the field offset is 0x3CEA0 and the delay 0x2C92. */
typedef struct { char p00[0x14]; char *owner; int value; char p1c[0xC4]; char *screen; int fe4; char pe8[0x4C]; int fallback; int busy; int delay; char p140[0x24]; int ready; } MenuRoot;
typedef struct { char reserved[0x1B4]; int alt; char p1b8[0xC]; int flags; } PadState;
typedef struct { char p00[0x30]; int flags; char p34[0xC]; int cursor; int f44; int f48; int stage; } SaveMenu;
typedef struct { char p00[0x12C]; int f12c; char p130[0x40]; int f170; } SaveScreen;

extern PadState g_pad_state;
extern MemoryCardState g_memcard_state;
extern SaveScreen g_page_save_question;
extern int g_save_menu_cursor[];
extern UiState *g_ui;
extern int g_menu_panel_flag;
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
extern void popup_set_row_us2(char *, int);
extern int pending_request_get_us2(void);
extern int pending_request_take_us2(void);
extern void save_start_to_slot(int, int);
extern void menu_set_confirm_pending(void);
extern int menu_send_request(int, char *);
extern int request_begin_slot(int, int, int, int, int);
extern int menu_get_counter(void);
extern int menu_get_mode(void);
extern int snd_play_from_global_bank(int, unsigned int, void *);

/* Handles the save-game slot menu: moves the cursor over the four slots, asks before overwriting a used slot, and updates the slot summary after a save finishes. */
int save_slot_menu_update_us2(SaveMenu *menu)
{
    int old_cursor;
    int buttons;

    if (*(SaveMenu **)((s32)g_menu_system.current + 0xE8) != menu)
        return 0;
    if (g_ui != 0)
        popup_set_row_us2(&g_ui->popup, menu->cursor);
    if (menu->stage == 0 && g_menu_system.previous == (char *)&g_page_save_question && g_page_save_question.f12c != 0)
        menu->stage = 1;
    if (menu->stage == 1) {
        save_start_to_slot(menu->f48, menu->cursor);
        g_menu_system.card_op_pending = 1;
        pending_request_take_us2();
        g_menu_system.card_op_text = 0x2C92;
    }
    menu->stage = 2;
    old_cursor = menu->cursor;
    if (g_menu_system.card_op_pending != 0) {
        if (g_memcard_state.state >= CARD_FORMAT)
            return 0;
        if (g_memcard_state.job >= 0)
            return 0;
        if (g_menu_system.card_idle_frames < 11)
            return 0;
        g_menu_system.card_op_pending = 0;
        if (g_memcard_state.error != 0 || g_memcard_state.card[0].result != 0 || pending_request_get_us2() != 0) {
            g_save_menu_flags |= 0x80;
            if (g_memcard_state.save_requests != 0) {
                g_memcard_state.save_requests = 0;
                menu_set_confirm_pending();
            }
            if (request_begin_slot(4, 1, 1, (int)(s32)g_menu_system.current, 0) == 0)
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
    if ((g_pad_state.flags & 0x900) && g_menu_system.close_locked == 0 && g_menu_panel_flag == 0)
        return 1;
    if (g_pad_state.flags & 0x10) {
        return menu_go_back();
    }
    if (g_save_menu_screen == 9)
        menu_send_request(4, g_menu_panel_active ? g_page_title_save : g_page_save);
    else if (g_save_menu_screen != 16 && g_save_menu_screen != 1) {
        if (menu_get_counter() == 0 && menu_get_mode() == 1)
            request_begin_slot(4, 1, 1, (int)(s32)g_menu_system.current, 0);
        else {
            int value = *(int *)((s32)g_menu_system.current + 0xE0);
            int status;
            if (value != 0)
                g_menu_system.next = value;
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
        buttons = g_pad_state.alt;
    else
        buttons = g_pad_state.flags;
    menu->cursor = g_save_slot_cursor;
    if ((buttons & 0x1000) && g_save_slot_cursor != 0)
        menu->cursor = g_save_slot_cursor - 1;
    if ((buttons & 0x4000) && menu->cursor < 3)
        menu->cursor = menu->cursor + 1;
    g_save_slot_cursor = menu->cursor;
    if (buttons & 0x40) {
        MemoryCardState *save = &g_memcard_state;
        if (save->card[0].type == CARD_TYPE_PS2) {
            snd_play_from_global_bank(4, 0, 0);
            if (save->card[0].slots[menu->cursor].level != -1) {
                g_menu_system.question = 0;
                g_menu_system.next = (int)&g_page_save_question;
                g_save_menu_cursor[0] = menu->cursor;
            } else
                menu->stage = 1;
        }
    }
    if (menu->cursor != old_cursor)
        snd_play_from_global_bank(3, 0, 0);
    return 0;
}
