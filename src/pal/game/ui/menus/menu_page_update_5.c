#include "common.h"
#include "structs/menu.h"
#include "structs/ui_pal.h"
#include "structs/pad.h"

extern MenuSystem g_menu_system;
extern int g_menu_input_flags;
extern int resident_widescreen_screen_update(int);

/* Handles input for a menu page: confirms the selection, closes on a button press, otherwise passes the buttons on (PAL). */
int widescreen_page_update_pal(void) {
    int result = 0;
    int flags = g_menu_input_flags;
    if (flags & PAD_TRIANGLE) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else
        resident_widescreen_screen_update(flags);
    return result;
}

extern void SetupGifPaging(long);
extern void DoGifPaging(void);
void SetupGifPaging(long);
void DoGifPaging(void);
extern void SetupGifPaging(long arg0);
extern void resident_widescreen_screen_draw(void);
extern void SetupGifPaging(long param_1);

/* Implementation matching decompiled output */
/* Draws a menu page between the start and end of screen drawing (PAL). */
long widescreen_page_draw_pal(void)
{
  SetupGifPaging(0);
  resident_widescreen_screen_draw();
  DoGifPaging();
  return 0;
}

extern void resident_list_page_draw(void);

/* Candidate function: FUN_002d3390 */
/* Draws a menu page between the start and end of screen drawing (PAL). */
unsigned long long old_options_page_draw_pal(void)
{
    SetupGifPaging(0);
    resident_list_page_draw();
    DoGifPaging();
    return 0;
}

extern UiState *g_ui[] __attribute__((sda));
extern float g_resident_list_page_records[];
extern void ref_L00_002D33C0_01(unsigned char *, float *);
extern UiState *g_ui[] __attribute__((sda));
extern UiState *g_ui[] __attribute__((sda));

/* Initialises the preview helper object once the resident data is loaded (PAL). */
int old_options_page_enter_pal(void)
{
    if (g_ui[0] != 0)
        ref_L00_002D33C0_01(&g_ui[0]->list_page, g_resident_list_page_records);
    return 0;
}

extern PadState g_pad_state;
extern int resident_item_list_screen_update(int);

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
        resident_item_list_screen_update((int)g_pad_state.held_unmasked);
    return result;
}

extern void resident_item_list_screen_draw(void);

/* Draws a menu page between the start and end of screen drawing (PAL). */
int item_help_page_draw_pal(void) {
    SetupGifPaging(0);
    resident_item_list_screen_draw();
    DoGifPaging();
    return 0;
}

