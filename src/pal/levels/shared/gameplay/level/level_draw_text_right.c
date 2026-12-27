#include "common.h"
#include "enums/text_id_pal.h"
#include "game/text.h"
#include "game/gameplay.h"

extern void SetupGifPaging(int);
extern void ui_draw_tab_screen_l00_pal(void);
extern int g_text_right_x_e __attribute__((sda));
extern int g_text_right_y_e[] __attribute__((sda));


/* level_draw_text_right_l00_pal, the PAL copy of help_page_draw: the same shape, where the
 * text position comes from two PAL words in place of 0x1A5 and the scaled 293,
 * the string id becomes 0xB60, the second call is the PAL level's own
 * ui_draw_tab_screen_l00_pal and the draw call is text_draw_right_aligned_small. As in
 * weapons_page_draw_pal, retail reads the first word through $gp and the second
 * through lui, hence the two declaration forms and the -G8 unit. */
int level_draw_text_right_l00_pal(void)
{
    SetupGifPaging(0);
    ui_draw_tab_screen_l00_pal();
    text_draw_right_aligned_small(g_text_right_x_e, g_text_right_y_e[0], 0x80F0F0F0ULL, (char *)GetLocalizedString(TEXT_EXIT), -1);
    DoGifPaging();
    return 0;
}
