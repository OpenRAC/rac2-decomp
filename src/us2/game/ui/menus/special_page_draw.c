#include "common.h"
#include "enums/text_id_us2.h"
#include "game/text.h"
#include "game/gameplay.h"
/* special_page_draw_us2, the v2.00 relative of special_page_draw: the same C, built with -G8, where the
 * x and y become v2.00 data (0x1C7 and 0x100), the callee text_draw_right_aligned_small and the text id 0x2BE5. */

extern void SetupGifPaging(int);
extern void tab_screen_draw_2_call_us2(void);
extern int g_right_text_alt_x __attribute__((sda));
extern int g_right_text_alt_y;

int special_page_draw_us2(void)
{
    SetupGifPaging(0);
    tab_screen_draw_2_call_us2();
    text_draw_right_aligned_small(g_right_text_alt_x, g_right_text_alt_y, 0x80F0F0F0ULL, (u8 *)GetLocalizedString(TEXT_EXIT), -1);
    DoGifPaging();
    return 0;
}
