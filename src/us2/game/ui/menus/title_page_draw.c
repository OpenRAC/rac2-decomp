#include "common.h"
#include "structs/menu.h"
#include "structs/ui_us2.h"
#include "structs/pad.h"
#include "game/gameplay.h"
#include "game/ui.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ u16 unk_08;
    /* 0x0A */ u8 pad_0A[0x2];
    /* 0x0C */ s32 unk_0C;
} TitleOptionsPageUpdateEntry;

extern void SetupGifPaging(long);
void SetupGifPaging(long);
void DoGifPaging(void);
extern void SetupGifPaging(long arg0);
extern void SetupGifPaging(long param_1);

/* Draws a second kind of menu page between the start and end of screen drawing. */
int title_page_draw_us2(void) {
    SetupGifPaging(0);
    ui_draw_small_list_menu();
    DoGifPaging();
    return 0;
}

extern UiState *g_ui[] __attribute__((sda));
extern char g_title_rows[];

/* Sets up the text of a menu page when the menu data is loaded. */
int title_page_enter_us2(void)
{
    if (g_ui[0] != 0) {
        menu_set_value(&g_ui[0]->small_list_menu, 1);
        small_list_menu_set_rows(&g_ui[0]->small_list_menu, g_title_rows);
    }
    return 0;
}

/* Reads the buttons on a menu page: cancel goes back, other keys close it, and confirm sends the chosen entry to the menu request handler. */
int title_options_page_update_us2(void)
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
        ui_update_list_menu(flags);
        if ((state[0x1C4 / 4] & 0x40) && g_ui[0]) {
            TitleOptionsPageUpdateEntry *entry = (char *)list_menu_get_selected_record(&g_ui[0]->list_menu);
            struct { short unused; unsigned short id; int value; } request;
            request.id = entry->unk_08;
            request.value = entry->unk_0C;
            menu_start_action(&request);
        }
    }
    return result;
}
