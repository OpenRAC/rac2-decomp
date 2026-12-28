#include "common.h"
#include "structs/menu.h"
#include "structs/ui_kr.h"
#include "structs/pad.h"
#include "game/gameplay.h"
#include "game/ui.h"

extern int ui_update_list_menu_kr(int value);
extern s32 list_menu_get_selected_record_kr(struct UiListMenu *self);
extern void menu_start_action_kr(void *args);

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ u16 unk_08;
    /* 0x0A */ u8 pad_0A[0x2];
    /* 0x0C */ s32 unk_0C;
} TitleOptionsPageUpdateEntry;

extern UiState *g_ui[] __attribute__((sda));

/* Reads the buttons on a menu page: cancel goes back, other keys close it, and confirm sends the chosen entry to the menu request handler. */
int title_options_page_update_kr(void)
{
    int result = 0;
    int *state = (int *)&g_pad_state;
    int flags = state[0x1C4 / 4];
    if (flags & PAD_TRIANGLE) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else {
        ui_update_list_menu_kr(flags);
        if ((state[0x1C4 / 4] & 0x60) && g_ui[0]) {
            TitleOptionsPageUpdateEntry *entry = (char *)list_menu_get_selected_record_kr(&g_ui[0]->list_menu);
            struct { short unused; unsigned short id; int value; } request;
            request.id = entry->unk_08;
            request.value = entry->unk_0C;
            menu_start_action_kr(&request);
        }
    }
    return result;
}
