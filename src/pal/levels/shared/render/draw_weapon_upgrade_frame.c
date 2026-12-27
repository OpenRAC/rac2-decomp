#include "common.h"
#include "game/render.h"
extern unsigned int g_draw_enable_mask_l00;
extern short g_screen_overlay_active;
extern void RenderFrame_pal(void);

void draw_weapon_upgrade_frame_pal(void)
{
    clear_large_picture(0);
    gfx_set_clear_color_packet(0, 0, 0, 0x80);
    if (g_screen_overlay_active != 0)
        g_draw_enable_mask_l00 = 0x100FF;
    else
        g_draw_enable_mask_l00 = 0x70;
    RenderFrame_pal();
}
