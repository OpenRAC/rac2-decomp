#include "common.h"
#include "structs/menu.h"
#include "structs/ui_kr.h"
#include "structs/pad.h"
#include "game/ui.h"
#include "game/gameplay.h"

extern int ui_update_tab_screen_2_kr(int value);
extern s32 tab_screen_get_selected_entry_kr(struct UiTabScreen *self);
extern void menu_start_action_kr(void *args);

typedef struct { short reserved00, key; int value; } MenuMessage;

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ u16 unk_08;
    /* 0x0A */ u8 pad_0A[0x2];
    /* 0x0C */ s32 unk_0C;
} OptionsPageUpdateData;

extern UiState *g_ui[] __attribute__((sda));

/* Handles input for a pop-up menu: leaves at once if the game is in a special state, otherwise reports cancel or accept and sends the preview message. */
int options_page_update_kr(void)
{
    MenuMessage message;
    int result = 0;
    PadState *state;
    int flags;
    if (menu_get_counter() == 2 && menu_get_mode() == 9) {
        menu_clear_counter();
        level_leave_for(-1, 0);
        return 1;
    }
    menu_clear_counter();
    state = &g_pad_state;
    flags = state->pressed_unmasked;
    if (flags & PAD_TRIANGLE) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else {
        ui_update_tab_screen_2_kr(flags);
        if (((int)state->pressed_unmasked & 0x60) && g_ui[0] != 0) {
            OptionsPageUpdateData *data = tab_screen_get_selected_entry_kr(&g_ui[0]->tab_screen);
            message.key = data->unk_08;
            message.value = data->unk_0C;
            menu_start_action_kr(&message);
        }
    }
    return result;
}
