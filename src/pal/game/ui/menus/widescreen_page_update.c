#include "common.h"
#include "structs/menu.h"
#include "structs/ui_pal.h"
#include "structs/pad.h"
#include "game/gameplay.h"
#include "game/ui.h"

/* Handles input for a menu page: confirms the selection, closes on a button press, otherwise passes the buttons on (PAL). */
int widescreen_page_update_pal(void) {
    int result = 0;
    int flags = g_pad_state.pressed_unmasked;
    if (flags & PAD_TRIANGLE) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else
        ui_update_widescreen_screen(flags);
    return result;
}

extern void SetupGifPaging(long);
void SetupGifPaging(long);
void DoGifPaging(void);
extern void SetupGifPaging(long arg0);
extern void SetupGifPaging(long param_1);

/* Implementation matching decompiled output */
/* Draws a menu page between the start and end of screen drawing (PAL). */
long widescreen_page_draw_pal(void)
{
  SetupGifPaging(0);
  ui_draw_widescreen_screen();
  DoGifPaging();
  return 0;
}

/* Candidate function: FUN_002d3390 */
/* Draws a menu page between the start and end of screen drawing (PAL). */
unsigned long long old_options_page_draw_pal(void)
{
    SetupGifPaging(0);
    ui_draw_list_page();
    DoGifPaging();
    return 0;
}

extern UiState *g_ui[] __attribute__((sda));
extern float g_resident_list_page_records[];
extern void list_page_set_records_pal(unsigned char *, float *);
extern UiState *g_ui[] __attribute__((sda));
extern UiState *g_ui[] __attribute__((sda));

/* Initialises the preview helper object once the resident data is loaded (PAL). */
int old_options_page_enter_pal(void)
{
    if (g_ui[0] != 0)
        list_page_set_records_pal(&g_ui[0]->list_page, g_resident_list_page_records);
    return 0;
}

/* Handles input for a menu page: confirms or closes, otherwise passes the buttons and message on (PAL). */
int item_help_page_update_pal(void)
{
    int flags = (int)g_pad_state.pressed_unmasked;
    int result = 0;
    if (flags & PAD_TRIANGLE) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else
        ui_update_item_list_screen((int)g_pad_state.held_unmasked);
    return result;
}

/* Draws a menu page between the start and end of screen drawing (PAL). */
int item_help_page_draw_pal(void) {
    SetupGifPaging(0);
    ui_draw_item_list_screen();
    DoGifPaging();
    return 0;
}
