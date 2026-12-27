#include "common.h"
#include "structs/menu.h"
#include "structs/ui_us2.h"
#include "structs/pad.h"
#include "game/ui.h"
#include "game/gameplay.h"

typedef struct { short reserved00, key; int value; } MenuMessage;

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ u16 unk_08;
    /* 0x0A */ u8 pad_0A[0x2];
    /* 0x0C */ s32 unk_0C;
} OptionsPageUpdateData;

extern UiState *g_ui[] __attribute__((sda));

/* Handles input for a pop-up menu: leaves at once if the game is in a special state, otherwise reports cancel or accept and sends the preview message. (USA v2.00) */
int options_page_update_us2(void)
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
        ui_update_tab_screen_2(flags);
        if (((int)state->pressed_unmasked & 0x40) && g_ui[0] != 0) {
            OptionsPageUpdateData *data = tab_screen_get_selected_entry(&g_ui[0]->tab_screen);
            message.key = data->unk_08;
            message.value = data->unk_0C;
            menu_start_action(&message);
        }
    }
    return result;
}
