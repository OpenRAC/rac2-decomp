#include "include_asm.h"
#include "names.h"
extern void SetupGifPaging(long);
extern void DoGifPaging(void);
void SetupGifPaging(long);
void DoGifPaging(void);
extern void SetupGifPaging(long arg0);
extern void SetupGifPaging(long param_1);
extern void resident_quick_select_screen_draw_alt(void);

/* Draws a menu page through the paging helper. */
int quick_select_page_draw_us2(void) {
    SetupGifPaging(0);
    resident_quick_select_screen_draw_alt();
    DoGifPaging();
    return 0;
}
