#include "include_asm.h"
#include "names.h"

extern void SetupGifPaging(long);
extern void DoGifPaging(void);
void SetupGifPaging(long);
void DoGifPaging(void);
extern void SetupGifPaging(long arg0);
extern void SetupGifPaging(long param_1);
extern void resident_menu_draw_if_active_alt(void);

/* Draws a third kind of menu page between the start and end of screen drawing. */
int title_options_page_draw_us2(void) {
    SetupGifPaging(0);
    resident_menu_draw_if_active_alt();
    DoGifPaging();
    return 0;
}

