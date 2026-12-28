#include "common.h"
#include "enums/text_id_jp.h"
#include "game/text.h"
#include "game/gameplay.h"

extern void SetupGifPaging(int);
extern void ui_draw_tab_screen_l00_jp(void);
extern int g_right_text_extra_x_jp __attribute__((sda));
extern int g_right_text_extra_y_jp[] __attribute__((sda));

/* menu_draw_centered_prompt_l00_jp, the Japanese copy of help_page_draw: the same shape, where the
 * text position comes from two PAL words in place of 0x1A5 and the scaled 293,
 * the string id becomes 0xB60, the second call is the PAL level's own
 * ui_draw_tab_screen_l00_jp and the draw call is text_draw_right_aligned_small. As in
 * weapons_page_draw_jp, retail reads the first word through $gp and the second
 * through lui, hence the two declaration forms and the -G8 unit. */
int menu_draw_centered_prompt_l00_jp(void)
{
    SetupGifPaging(0);
    ui_draw_tab_screen_l00_jp();
    text_draw_right_aligned_small(g_right_text_extra_x_jp, g_right_text_extra_y_jp[0], 0x80F0F0F0ULL, (char *)GetLocalizedString(TEXT_EXIT), -1);
    DoGifPaging();
    return 0;
}
