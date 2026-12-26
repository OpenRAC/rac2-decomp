#include "common.h"
#include "game/text.h"
#include "game/gameplay.h"

extern void SetupGifPaging(int);
extern void resident_tab_screen_draw_alt(void);
extern float g_hud_scale[] __attribute__((sda));

/* Draw centered text in scaled screen coordinates. */
int special_page_draw(void)
{
    float unscaled_y;
    int screen_y;

    SetupGifPaging(0);
    resident_tab_screen_draw_alt();
    unscaled_y = 256.0f;
    screen_y = (int)(g_hud_scale[0] * unscaled_y + 0.5f);
    do {
        text_draw_centered_small(0x1A5, screen_y, 0x80F0F0F0ULL, (u8 *)GetLocalizedString(0x2D4F), -1);
    } while (0);
    DoGifPaging();
    return 0;
}
