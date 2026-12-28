#include "common.h"
#include "enums/text_id_jp.h"
#include "game/text.h"
#include "game/gameplay.h"

extern void SetupGifPaging(int);
extern void ui_draw_tab_screen_2_jp(void);
extern int g_right_text_alt_x_jp __attribute__((sda));
extern int g_right_text_alt_y_jp;

int special_page_draw_jp(void)
{
    SetupGifPaging(0);
    ui_draw_tab_screen_2_jp();
    text_draw_right_aligned_small(g_right_text_alt_x_jp, g_right_text_alt_y_jp, 0x80F0F0F0ULL, (u8 *)GetLocalizedString(TEXT_EXIT), -1);
    DoGifPaging();
    return 0;
}
