#include "common.h"
#include "game/gameplay.h"
#include "game/ui.h"
extern void SetupGifPaging(long);
void SetupGifPaging(long);
void DoGifPaging(void);
extern void SetupGifPaging(long arg0);
extern void SetupGifPaging(long param_1);

/* Draws a menu page of the second style between SetupGifPaging and DoGifPaging (PAL). */
int quick_select_page_draw_pal(void) {
    SetupGifPaging(0);
    ui_draw_quick_select_screen();
    DoGifPaging();
    return 0;
}
