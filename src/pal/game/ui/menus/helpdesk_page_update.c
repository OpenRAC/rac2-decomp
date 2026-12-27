#include "common.h"
#include "structs/pad.h"
#include "structs/menu.h"
#include "game/gameplay.h"
#include "game/ui.h"

/* Handles input on the first menu page: closes or refuses on cancel, otherwise passes the buttons on. */
int helpdesk_page_update_pal(void) {
    int result = 0;
    int flags = g_pad_state.pressed_unmasked;
    if (flags & 0x10) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else
        ui_update_helpdesk_screen(flags);
    return result;
}

extern void SetupGifPaging(long);
void SetupGifPaging(long);
void DoGifPaging(void);
extern void SetupGifPaging(long arg0);
extern void SetupGifPaging(long param_1);

/* Draws the third menu page between the GIF paging calls. */
unsigned long long helpdesk_page_draw_pal(void)
{
    SetupGifPaging(0);
    ui_draw_helpdesk_screen();
    DoGifPaging();
    return 0;
}

/* Handles input on the second menu page: closes or refuses on cancel, otherwise passes the buttons on. */
int subtitles_page_update_pal(void) {
    int result = 0;
    int flags = g_pad_state.pressed_unmasked;
    if (flags & 0x10) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else
        ui_update_subtitles_screen(flags);
    return result;
}

/* Draws the fourth menu page between the GIF paging calls. */
int subtitles_page_draw_pal(void) {
    SetupGifPaging(0);
    ui_draw_subtitles_screen();
    DoGifPaging();
    return 0;
}

/* Handles input on the third menu page: closes or refuses on cancel, otherwise passes the buttons on. */
int vibration_page_update_pal(void) {
    int result = 0;
    int flags = g_pad_state.pressed_unmasked;
    if (flags & 0x10) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else
        ui_update_vibration_screen(flags);
    return result;
}

/* Draws the fifth menu page between the GIF paging calls. */
int vibration_page_draw_pal(void) {
    SetupGifPaging(0);
    ui_draw_vibration_screen();
    DoGifPaging();
    return 0;
}

/* Handles input on the fourth menu page: closes or refuses on cancel, otherwise passes the buttons on. */
int sound_page_update_pal(void) {
    int result = 0;
    int flags = g_pad_state.pressed_unmasked;
    if (flags & 0x10) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else
        ui_update_sound_screen(flags);
    return result;
}

/* Draws the sixth menu page between the GIF paging calls. */
int sound_page_draw_pal(void) {
    SetupGifPaging(0);
    ui_draw_sound_screen();
    DoGifPaging();
    return 0;
}
