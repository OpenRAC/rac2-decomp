#include "common.h"
#include "enums/text_id_us2.h"
#include "game/text.h"
#include "game/gameplay.h"
/* menu_draw_centered_prompt_low_l00_us2, the level copy of special_page_draw_us2 (the v2.00 relative of
 * special_page_draw): the same C, where tab_screen_draw_2_call_us2 becomes the level's ui_draw_tab_screen_2_l00_us2. */

extern void SetupGifPaging(int);
extern void ui_draw_tab_screen_2_l00_us2(void);
extern int g_right_text_alt_x __attribute__((sda));
extern int g_right_text_alt_y;

/* Draws the right-aligned prompt text 0x2BE5 (alternate position) between GIF paging setup and finish; returns zero. */
int menu_draw_centered_prompt_low_l00_us2(void)
{
    SetupGifPaging(0);
    ui_draw_tab_screen_2_l00_us2();
    text_draw_right_aligned_small(g_right_text_alt_x, g_right_text_alt_y, 0x80F0F0F0ULL, (u8 *)GetLocalizedString(TEXT_EXIT), -1);
    DoGifPaging();
    return 0;
}
