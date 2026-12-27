#include "common.h"
#include "structs/menu.h"
#include "structs/ui_us2.h"
#include "structs/pad.h"
#include "game/ui.h"
#include "game/gameplay.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ u16 unk_08;
    /* 0x0A */ u8 pad_0A[0x2];
    /* 0x0C */ s32 unk_0C;
} OldOptionsPageUpdateEntry;

extern UiState *g_ui __attribute__((sda));

/* Handles button input for a menu page and, if the preview button is pressed, sends the selected entry as a menu message. (USA v2.00) */
int old_options_page_update_us2(void)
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

extern void SetupGifPaging(long);
void SetupGifPaging(long);
void DoGifPaging(void);
extern void SetupGifPaging(long arg0);
extern void SetupGifPaging(long param_1);

/* Draws one menu page by calling its page-specific draw routine between the common start and end of menu drawing. (USA v2.00) */
unsigned long long old_options_page_draw_us2(void)
{
    SetupGifPaging(0);
    ui_draw_list_page();
    DoGifPaging();
    return 0;
}

/* Draws one menu page by calling its page-specific draw routine between the common start and end of menu drawing. (USA v2.00) */
int item_help_page_draw_us2(void) {
    SetupGifPaging(0);
    ui_draw_item_list_screen();
    DoGifPaging();
    return 0;
}
