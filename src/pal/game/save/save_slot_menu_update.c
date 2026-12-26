#include "common.h"
#include "structs/memcard.h"

/* func_PAL_002DD850, the PAL copy of func_002DCB58 (src/game/save/save_slot_menu_update.c): the same C, where the
   flag D_001B1A3C goes through func_PAL_00299518 and func_PAL_00299520, the field at D_001A8CFC
   moves to 0x3CF50, the delay is 0xC0D and the menu's mode and stage values change. Compiled at -G32
   like v1.01's unit (config/cflags.txt). The word at D_0025E9E0 gets its own %hi, not one derived
   from D_0025E870's, so it is its own global. */
typedef struct { char p00[0x14]; char *owner; int value; char p1c[0xC4]; char *screen; int fe4; char pe8[0x4C]; int fallback; int busy; int delay; char p140[0x24]; int ready; } MenuRoot;
typedef struct { char reserved[0x1B4]; int alt; char p1b8[0xC]; int flags; } PadState;
typedef struct { char p00[0x30]; int flags; char p34[0xC]; int cursor; int f44; int f48; int stage; } SaveMenu;
typedef struct { char p00[0x12C]; int f12c; char p130[0x40]; int f170; } SaveScreen;

extern MenuRoot g_pause_menu_state;
extern PadState g_pad_state;
extern MemoryCardState g_memcard_state;
extern SaveScreen g_save_screen;
extern int g_save_menu_cursor[];
extern char *g_resident_data_base;
extern int g_save_menu_flags;
extern int g_save_menu_screen;
extern int g_menu_panel_active;
extern int g_current_map_index;
extern int g_player_bolts;
extern int g_frame_counter_2;
extern unsigned char g_extras_unlocked_flag;
extern SaveClock g_cd_clock_buffer;
extern int g_save_slot_cursor;
extern char g_save_slot_screen_alt[];
extern char g_save_slot_screen[];
extern void popup_set_row_pal(char *, int);
extern void save_start_to_slot(int, int);
extern void menu_set_confirm_pending(void);
extern int menu_send_request_pal(int, char *);
extern int request_begin_slot(int, int, int, int, int);
extern int menu_get_counter(void);
extern int menu_get_mode(void);
extern int snd_play_from_global_bank(int, unsigned int, void *);
extern int menu_get_pending_value_pal(void);
extern int menu_take_pending_value_pal(void);

/* Save slot menu input: picks a slot with up and down, saves into an empty slot, or asks to confirm before overwriting a used one. */
int save_slot_menu_update_pal(SaveMenu *menu)
{
    int old;
    int buttons;

    if (*(SaveMenu **)(g_pause_menu_state.owner + 0xE8) != menu)
        return 0;
    if (g_resident_data_base != 0)
        popup_set_row_pal(g_resident_data_base + 0x3CF50, menu->cursor);
    if (menu->stage == 0 && g_pause_menu_state.screen == (char *)&g_save_screen && g_save_screen.f12c != 0)
        menu->stage = 1;
    if (menu->stage == 1) {
        save_start_to_slot(menu->f48, menu->cursor);
        g_pause_menu_state.busy = 1;
        menu_take_pending_value_pal();
        g_pause_menu_state.delay = 0xC0D;
    }
    menu->stage = 2;
    old = menu->cursor;
    if (g_pause_menu_state.busy != 0) {
        if (g_memcard_state.state >= CARD_FORMAT)
            return 0;
        if (g_memcard_state.job >= 0)
            return 0;
        if (g_pause_menu_state.ready < 11)
            return 0;
        g_pause_menu_state.busy = 0;
        if (g_memcard_state.error != 0 || g_memcard_state.card[0].result != 0 || menu_get_pending_value_pal() != 0) {
            g_save_menu_flags |= 0x80;
            if (g_memcard_state.save_requests != 0) {
                g_memcard_state.save_requests = 0;
                menu_set_confirm_pending();
            }
            if (request_begin_slot(4, 1, 1, (int)g_pause_menu_state.owner, 0) == 0)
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
    if ((g_pad_state.flags & 0x900) && g_pause_menu_state.fallback == 0)
        return 1;
    if (g_pad_state.flags & 0x10) {
        int value = *(int *)(g_pause_menu_state.owner + 0xE0);
        int status;
        if (value != 0)
            g_pause_menu_state.value = value;
        else if (g_pause_menu_state.fallback == 0) {
            status = -1;
            goto finish;
        }
        status = 0;
finish:
        return status;
    }
    if (g_save_menu_screen == 9)
        menu_send_request_pal(4, g_menu_panel_active ? g_save_slot_screen_alt : g_save_slot_screen);
    else if (g_save_menu_screen != 16 && g_save_menu_screen != 1) {
        if (menu_get_counter() == 0 && menu_get_mode() == 1)
            request_begin_slot(4, 1, 1, (int)g_pause_menu_state.owner, 0);
        else {
            int value = *(int *)(g_pause_menu_state.owner + 0xE0);
            int status;
            if (value != 0)
                g_pause_menu_state.value = value;
            else if (g_pause_menu_state.fallback == 0) {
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
    if (g_pause_menu_state.ready < 11)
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
                g_pause_menu_state.fe4 = 0;
                g_pause_menu_state.value = (int)&g_save_screen;
                g_save_menu_cursor[0] = menu->cursor;
            } else
                menu->stage = 1;
        }
    }
    if (menu->cursor != old)
        snd_play_from_global_bank(3, 0, 0);
    return 0;
}
