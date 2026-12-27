#include "common.h"
#include "structs/menu.h"
#include "structs/ui_pal.h"
#include "structs/pad.h"
#include "game/audio.h"
#include "game/ui.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ u16 unk_08;
    /* 0x0A */ u8 pad_0A[0x2];
    /* 0x0C */ s32 unk_0C;
} SpecialPageUpdateData;

extern UiState *g_ui;

/* Handles input on the pause menu list: starts the selected entry's action on confirm, closes or refuses on cancel, and plays the refuse sound for an entry with no value. (PAL copy) */
int special_page_update_pal(void)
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
