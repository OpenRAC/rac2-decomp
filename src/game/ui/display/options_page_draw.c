#include "common.h"
#include "enums/text_id.h"
#include "game/text.h"
#include "game/gameplay.h"
#include "game/ui.h"

extern float g_hud_scale[] __attribute__((sda));
extern void SetupGifPaging(int);

/* Draw centered text in scaled screen coordinates. */
int options_page_draw(void)
{
    float position;
    int y;

    SetupGifPaging(0);
    ui_draw_tab_screen_2();
    position = 329.0f;
    y = (int)(g_hud_scale[0] * position + 0.5f);
    /* One-pass text draw group after coordinate conversion. */
    do {
        text_draw_centered_small(0x1A6, y, 0x80F0F0F0ULL, (u8 *)GetLocalizedString(TEXT_EXIT), -1);
    } while (0);
    DoGifPaging();
    return 0;
}
