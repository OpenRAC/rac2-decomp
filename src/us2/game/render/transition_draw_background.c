#include "common.h"
#include "structs/draw.h"
#include "game/render.h"

extern short g_transition_mode;
extern int g_draw_enable_mask __attribute__((sda));
extern void gfx_render_frame_all_layers(void);
extern void transition_render_scene(void);

/* Draws the background of the transition screen for the current transition type (USA v2.00). */
void transition_draw_background_us2(void)
{
    switch (g_transition_mode) {
    case 0:
    case 3:
        gfx_render_frame_all_layers();
        break;
    case 1:
        g_draw_enable_mask = DRAW_GAME_SCENE;
        RenderFrame();
        break;
    case 2:
        transition_render_scene();
        break;
    }
}
