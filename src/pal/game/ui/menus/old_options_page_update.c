#include "common.h"
#include "structs/menu.h"
#include "structs/ui_pal.h"
#include "structs/pad.h"
#include "game/ui.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ u16 unk_08;
    /* 0x0A */ u8 pad_0A[0x2];
    /* 0x0C */ s32 unk_0C;
} OldOptionsPageUpdateEntry;

extern UiState *g_ui __attribute__((sda));

/* Handles input for a menu page with a preview: confirms or closes, passes buttons on, and starts the action of the selected record on X (PAL). */
int old_options_page_update_pal(void)
{
    int result = 0;
    PadState *state = &g_pad_state;
    int flags = state->pressed_unmasked;
    if (flags & PAD_TRIANGLE) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else {
        ui_update_list_page(flags);
        if (((int)state->pressed_unmasked & 0x40) && g_ui) {
            OldOptionsPageUpdateEntry *entry = (char *)list_page_get_selected_record(&g_ui->list_page);
            struct { short unused; unsigned short id; int value; } request;
            request.id = entry->unk_08;
            request.value = entry->unk_0C;
            menu_start_action(&request);
        }
    }
    return result;
}
