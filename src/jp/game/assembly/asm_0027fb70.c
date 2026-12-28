#include "common.h"
#include "structs/draw.h"
#include "game/text.h"
#include "game/ui.h"

void gfx_render_frame_all_layers_jp(void) {
        extern void RenderFrame_jp(void);
    extern int g_draw_enable_mask __attribute__((sda));
    clear_large_picture(0);
    g_draw_enable_mask = DRAW_GAME_SCENE;
    RenderFrame_jp();
}

extern void clear_large_picture(int);
extern int g_draw_enable_mask __attribute__((sda));
extern void RenderFrame_jp(void);
extern void menu_draw_pause_panels_jp(int);
extern void menu_draw_message_panel_jp(void);

void gfx_render_frame_extra_layers_jp(void)
{
    if (menu_get_second_value() == 1) {
        clear_large_picture(0);
        g_draw_enable_mask = DRAW_EMPTY_HOOK | DRAW_HUD | DRAW_GAME_SCENE;
        RenderFrame_jp();
    } else if (!menu_get_second_value()) {
        menu_draw_pause_panels_jp(1);
    }
    menu_draw_message_panel_jp();
}

void func_JP_00280320(void)
{
    menu_draw_pause_panels_jp(0);
}
