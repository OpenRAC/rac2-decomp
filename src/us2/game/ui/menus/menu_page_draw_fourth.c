#include "include_asm.h"
#include "names.h"

extern void SetupGifPaging(long);
extern void DoGifPaging(void);
void SetupGifPaging(long);
void DoGifPaging(void);
extern void SetupGifPaging(long arg0);
extern void SetupGifPaging(long param_1);
extern void resident_map_screen_draw(void);

/* Draws a fourth kind of menu page between the start and end of screen drawing. */
int menu_page_draw_fourth_us2(void) {
    SetupGifPaging(0);
    resident_map_screen_draw();
    DoGifPaging();
    return 0;
}

