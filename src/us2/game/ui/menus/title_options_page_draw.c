#include "common.h"
#include "game/gameplay.h"
#include "game/ui.h"

extern void SetupGifPaging(long);
void SetupGifPaging(long);
void DoGifPaging(void);
extern void SetupGifPaging(long arg0);
extern void SetupGifPaging(long param_1);

/* Draws a third kind of menu page between the start and end of screen drawing. */
int title_options_page_draw_us2(void) {
    SetupGifPaging(0);
    ui_draw_list_menu();
    DoGifPaging();
    return 0;
}
