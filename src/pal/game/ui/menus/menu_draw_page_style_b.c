#include "include_asm.h"
#include "names.h"
extern void SetupGifPaging(long);
extern void DoGifPaging(void);
void SetupGifPaging(long);
void DoGifPaging(void);
extern void SetupGifPaging(long arg0);
extern void SetupGifPaging(long param_1);
extern void resident_quick_select_screen_draw_alt(void);

/* Draws a menu page of the second style between SetupGifPaging and DoGifPaging (PAL). */
int quick_select_page_draw_pal(void) {
    SetupGifPaging(0);
    resident_quick_select_screen_draw_alt();
    DoGifPaging();
    return 0;
}
