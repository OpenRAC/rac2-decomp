#include "common.h"
#include "enums/item_id.h"
#include "structs/menu.h"
#include "structs/ui_kr.h"
#include "structs/weapon_row.h"
#include "structs/pad.h"
#include "game/audio.h"
#include "game/ui.h"

extern int ui_update_tab_screen_2_kr(int value);
extern s32 tab_screen_get_selected_entry_kr(struct UiTabScreen *self);
extern void menu_start_action_kr(void *args);

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ u16 unk_08;
    /* 0x0A */ u8 pad_0A[0x2];
    /* 0x0C */ s32 unk_0C;
} SpecialPageUpdateData;

extern UiState *g_ui;

/* Menu input handler: on confirm, sends the selected entry as a menu action, with the refuse sound when it has no value. */
int special_page_update_kr(void)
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
        ui_update_tab_screen_2_kr(flags);
        if (((int)state->pressed_unmasked & 0x60) && g_ui != 0) {
            SpecialPageUpdateData *data = tab_screen_get_selected_entry_kr(&g_ui->tab_screen);
            message.key = data->unk_08;
            message.value = data->unk_0C;
            if (message.value == 0)
                snd_play_from_global_bank(5, 0, 0);
            menu_start_action_kr(&message);
        }
    }
    return result;
}
