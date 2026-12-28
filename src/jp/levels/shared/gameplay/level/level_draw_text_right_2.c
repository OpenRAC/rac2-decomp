#include "common.h"
#include "enums/text_id_jp.h"
#include "game/text.h"
#include "game/gameplay.h"

extern void SetupGifPaging(int);
extern void ui_draw_tab_screen_2_l00_jp(void);
extern int g_right_text_alt_x_l00_jp __attribute__((sda));
extern int g_right_text_alt_y_l00_jp[] __attribute__((sda));

/* menu_draw_centered_prompt_low_l00_jp, the Japanese copy of special_page_draw: the same C, where the
 * text position comes from two PAL words in place of 0x1A5 and the scaled 256,
 * the string id becomes 0xB60, and the draw call is text_draw_right_aligned_small. Retail reads
 * the first word through $gp and the second through lui, hence the two
 * declaration forms, as in weapons_page_draw_jp. */
int menu_draw_centered_prompt_low_l00_jp(void)
{
    SetupGifPaging(0);
    ui_draw_tab_screen_2_l00_jp();
    text_draw_right_aligned_small(g_right_text_alt_x_l00_jp, g_right_text_alt_y_l00_jp[0], 0x80F0F0F0ULL,
                  (u8 *)GetLocalizedString(TEXT_EXIT), -1);
    DoGifPaging();
    return 0;
}
