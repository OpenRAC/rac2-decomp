#include "common.h"
#include "structs/pad.h"
#include "structs/menu.h"
#include "game/gameplay.h"

extern MenuSystem g_menu_system;
extern int resident_helpdesk_screen_update(int);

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
        resident_helpdesk_screen_update(flags);
    return result;
}

extern void SetupGifPaging(long);
void SetupGifPaging(long);
void DoGifPaging(void);
extern void SetupGifPaging(long arg0);
extern void resident_helpdesk_screen_draw(void);
extern void SetupGifPaging(long param_1);

/* Draws the third menu page between the GIF paging calls. */
unsigned long long helpdesk_page_draw_pal(void)
{
    SetupGifPaging(0);
    resident_helpdesk_screen_draw();
    DoGifPaging();
    return 0;
}

extern int resident_subtitles_screen_update(int);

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
        resident_subtitles_screen_update(flags);
    return result;
}

extern void resident_subtitles_screen_draw(void);

/* Draws the fourth menu page between the GIF paging calls. */
int subtitles_page_draw_pal(void) {
    SetupGifPaging(0);
    resident_subtitles_screen_draw();
    DoGifPaging();
    return 0;
}

extern int resident_vibration_screen_update(int);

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
        resident_vibration_screen_update(flags);
    return result;
}

extern void resident_vibration_screen_draw(void);

/* Draws the fifth menu page between the GIF paging calls. */
int vibration_page_draw_pal(void) {
    SetupGifPaging(0);
    resident_vibration_screen_draw();
    DoGifPaging();
    return 0;
}

extern int resident_sound_screen_update(int);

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
        resident_sound_screen_update(flags);
    return result;
}

extern void resident_sound_screen_draw(void);

/* Draws the sixth menu page between the GIF paging calls. */
int sound_page_draw_pal(void) {
    SetupGifPaging(0);
    resident_sound_screen_draw();
    DoGifPaging();
    return 0;
}
