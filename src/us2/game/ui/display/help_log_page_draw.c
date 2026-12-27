#include "common.h"
#include "game/gameplay.h"
#include "game/ui.h"

extern void SetupGifPaging(long);
extern void SetupGifPaging(long arg0);
extern void SetupGifPaging(long param_1);
void SetupGifPaging(long);
void DoGifPaging(void);

/* Draws a menu screen through a helper between the paging calls. */
int help_log_page_draw_us2(void) {
    SetupGifPaging(0);
    ui_draw_help_log_screen();
    DoGifPaging();
    return 0;
}
