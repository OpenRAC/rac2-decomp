#include "common.h"
#include "enums/text_id_us2.h"
#include "game/text.h"
#include "game/gameplay.h"

/* help_page_draw_us2, the USA v2.00 copy of help_page_draw: the same draw sequence, where the text
 * (string 0x2BE5) goes through text_draw_right_aligned_small at a stored position instead of a computed one. */

extern void SetupGifPaging(int);
extern void tab_screen_draw_call_us2(void);
extern int g_right_text_x __attribute__((sda));
extern int g_right_text_y;

int help_page_draw_us2(void)
{
    SetupGifPaging(0);
    tab_screen_draw_call_us2();
    text_draw_right_aligned_small(g_right_text_x, g_right_text_y, 0x80F0F0F0ULL, (u8 *)GetLocalizedString(TEXT_EXIT), -1);
    DoGifPaging();
    return 0;
}
