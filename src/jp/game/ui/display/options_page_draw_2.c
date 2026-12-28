#include "common.h"
#include "enums/text_id_jp.h"
#include "game/text.h"
#include "game/gameplay.h"
#include "game/ui.h"

#include "structs/pad.h"
#include "structs/ui_kr.h"

/* Draws a right-aligned button hint text at a screen position that also moves in display mode 1.
   */
extern float g_hud_scale[] __attribute__((sda));
extern int g_hud_mode[] __attribute__((sda));
extern void SetupGifPaging(long);
extern void ui_draw_tab_screen_2_jp(void);

static __inline__ int scaled_screen_coord(float value, float offset)
{
    float scaled = value * g_hud_scale[0] + 0.5f;
    if (g_hud_mode[0] == 1)
        return (int)(scaled + offset);
    return (int)scaled;
}

int options_page_draw_jp(void)
{
    int y;

    SetupGifPaging(0);
    ui_draw_tab_screen_2_jp();
    y = scaled_screen_coord(329.0f, -36.0f);
    text_draw_right_aligned_small(0x1C7, y, 0x80F0F0F0ULL, (u8 *)GetLocalizedString(TEXT_EXIT), -1);
    DoGifPaging();
    return 0;
}

