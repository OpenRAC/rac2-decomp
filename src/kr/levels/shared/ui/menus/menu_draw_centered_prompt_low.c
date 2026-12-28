#include "common.h"
#include "enums/text_id_kr.h"
#include "game/text.h"
#include "game/gameplay.h"

extern void SetupGifPaging(int);
extern void ui_draw_tab_screen_2_l00_kr(void);
extern int g_right_text_alt_x_l00_kr __attribute__((sda));
extern int g_right_text_alt_y_l00_kr;

/* Draws the right-aligned prompt text 0x2BE5 (alternate position) between GIF paging setup and finish; returns zero. */
int menu_draw_centered_prompt_low_l00_kr(void)
{
    SetupGifPaging(0);
    ui_draw_tab_screen_2_l00_kr();
    text_draw_right_aligned_small(g_right_text_alt_x_l00_kr, g_right_text_alt_y_l00_kr, 0x80F0F0F0ULL, (u8 *)GetLocalizedString(TEXT_EXIT), -1);
    DoGifPaging();
    return 0;
}
