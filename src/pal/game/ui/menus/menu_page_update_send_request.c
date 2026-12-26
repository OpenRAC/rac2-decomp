#include "include_asm.h"
#include "names.h"
#include "structs/menu.h"

extern MenuSystem g_menu_system;
extern int g_menu_input_flags;
extern int g_menu_input_flags;
extern int menu_update_progressive_scan_screen_pal(int);

/* Handles input for a menu page: confirms the selection, closes on a button press, otherwise passes the buttons on (PAL). */
int progressive_scan_page_update_pal(void) {
    int result = 0;
    int flags = g_menu_input_flags;
    if (flags & 0x10) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else
        menu_update_progressive_scan_screen_pal(flags);
    return result;
}


#include "common.h"
extern void SetupGifPaging(long);
extern void menu_draw_progressive_scan_screen_pal(void);
extern void DoGifPaging(void);

/* Draws a menu page between the start and end of screen drawing (PAL). */
int progressive_scan_page_draw_pal(void)
{
  SetupGifPaging(0);
  menu_draw_progressive_scan_screen_pal();
  DoGifPaging();
  return 0;
}

