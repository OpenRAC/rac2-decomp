#include "common.h"
#include "structs/menu.h"
#include "structs/pad.h"
#include "game/gameplay.h"
#include "game/ui.h"

/* Handles button input for a menu page: reports cancel or accept, and otherwise passes the buttons to the page handler. (USA v2.00) */
int vibration_page_update_us2(void) {
    int result = 0;
    int flags = g_pad_state.pressed_unmasked;
    if (flags & PAD_TRIANGLE) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else
        ui_update_vibration_screen(flags);
    return result;
}

extern void SetupGifPaging(long);
void SetupGifPaging(long);
void DoGifPaging(void);
extern void SetupGifPaging(long arg0);
extern void SetupGifPaging(long param_1);

/* Draws one menu page by calling its page-specific draw routine between the common start and end of menu drawing. (USA v2.00) */
int vibration_page_draw_us2(void) {
    SetupGifPaging(0);
    ui_draw_vibration_screen();
    DoGifPaging();
    return 0;
}
