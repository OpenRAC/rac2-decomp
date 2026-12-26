#include "common.h"
#include "structs/draw.h"
#include "game/render.h"

extern int g_draw_enable_mask __attribute__((sda));

/* Renders a frame with every layer enabled. */
void gfx_render_frame_all_layers_us2(void) {
    extern int g_draw_enable_mask __attribute__((sda));
    clear_large_picture(0);
    g_draw_enable_mask = DRAW_GAME_SCENE;
    RenderFrame();
}

void menu_draw_pause_panels(int);
extern unsigned int menu_get_second_value(void);
extern void menu_draw_pause_panels(int);
extern void menu_draw_message_panel(void);

/* Renders the extra-layer frame when the menu value is 1, or draws the pause panels when it is 0, then draws the message panel. */
void gfx_render_frame_extra_layers_us2(void)
{
    if (menu_get_second_value() == 1) {
        clear_large_picture(0);
        g_draw_enable_mask = DRAW_EMPTY_HOOK | DRAW_HUD | DRAW_GAME_SCENE;
        RenderFrame();
    } else if (menu_get_second_value() == 0) {
        menu_draw_pause_panels(1);
    }
    menu_draw_message_panel();
}

/* Draws the pause panels with argument 0. */
void gfx_call_frame_helper_zero_us2(void)
{
  menu_draw_pause_panels(0);
  return;
}
