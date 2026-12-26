#include "include_asm.h"
#include "names.h"

extern void SetupGifPaging(long);
extern void DoGifPaging(void);
extern void SetupGifPaging(long arg0);
extern void SetupGifPaging(long param_1);
extern void resident_help_log_screen_draw(void);
void SetupGifPaging(long);
void DoGifPaging(void);

/* Draws a menu screen through a helper between the paging calls. */
int help_log_page_draw_us2(void) {
    SetupGifPaging(0);
    resident_help_log_screen_draw();
    DoGifPaging();
    return 0;
}

