#include "common.h"
#include "enums/text_id_us2.h"
#include "game/text.h"
#include "game/gameplay.h"

extern void SetupGifPaging(int);
extern void ui_draw_tab_screen_l00_us2(void);
extern int g_right_text_extra_x __attribute__((sda));
extern int g_right_text_extra_y;

/* menu_draw_centered_prompt_l00_us2, the USA v2.00 relative of help_page_draw: the same draw sequence,
   with the text id 0x2BE5, the position read from a level pair (not the boot unit's g_popup_box_x pair) and text_draw_right_aligned_small drawing it. */
int menu_draw_centered_prompt_l00_us2(void)
{
    SetupGifPaging(0);
    ui_draw_tab_screen_l00_us2();
    text_draw_right_aligned_small(g_right_text_extra_x, g_right_text_extra_y, 0x80F0F0F0ULL, (unsigned char *)GetLocalizedString(TEXT_EXIT), -1);
    DoGifPaging();
    return 0;
}
