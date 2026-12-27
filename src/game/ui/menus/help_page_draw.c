#include "common.h"
#include "enums/text_id.h"
#include "game/text.h"
#include "game/gameplay.h"
#include "game/ui.h"

extern void SetupGifPaging(int);
extern float g_hud_scale[] __attribute__((sda));

/* Draw the centered panel text in scaled screen coordinates. */
int help_page_draw(void)
{
    float unscaled_y;
    int screen_y;

    SetupGifPaging(0);
    ui_draw_tab_screen();
    unscaled_y = 293.0f;
    screen_y = (int)(g_hud_scale[0] * unscaled_y + 0.5f);
    /* One-pass text draw group after coordinate conversion. */
    do {
        text_draw_centered_small(0x1A5, screen_y, 0x80F0F0F0ULL, (u8 *)GetLocalizedString(TEXT_EXIT), -1);
    } while (0);
    DoGifPaging();
    return 0;
}
