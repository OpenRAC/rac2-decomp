#include "common.h"
#include "enums/text_id_kr.h"
#include "game/text.h"
#include "game/gameplay.h"

extern void SetupGifPaging(int);
extern void ui_draw_tab_screen_kr(void);
extern int g_right_text_x_kr __attribute__((sda));
extern int g_right_text_y_kr;

int help_page_draw_kr(void)
{
    SetupGifPaging(0);
    ui_draw_tab_screen_kr();
    text_draw_right_aligned_small(g_right_text_x_kr, g_right_text_y_kr, 0x80F0F0F0ULL, (u8 *)GetLocalizedString(TEXT_EXIT), -1);
    DoGifPaging();
    return 0;
}
