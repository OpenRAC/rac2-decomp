#include "include_asm.h"
#include "names.h"

extern void SetupGifPaging(long);
extern void DoGifPaging(void);
extern void SetupGifPaging(long arg0);
extern void SetupGifPaging(long param_1);
extern void resident_menu_draw_frame(void);
void SetupGifPaging(long);
void DoGifPaging(void);

/* Draws a menu screen through a helper between the paging calls. */
int menu_draw_screen_via_helper_b_us2(void) {
    SetupGifPaging(0);
    resident_menu_draw_frame();
    DoGifPaging();
    return 0;
}

