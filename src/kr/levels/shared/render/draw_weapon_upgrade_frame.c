#include "common.h"
#include "globals/lens_flare.h"
#include "structs/camera.h"
#include "structs/gs_packet.h"
#include "pvars/goal_controller.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "globals/flare_state.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/math.h"
#include "game/text.h"

extern void RenderFrame_kr(void);

extern unsigned int g_draw_enable_mask_l00;

extern short g_screen_overlay_active;

/* Clears the screen effects and sets the screen overlay colour from a flag, then applies it. */
void draw_weapon_upgrade_frame_kr(void)
{
    clear_large_picture(0);
    gfx_set_clear_color_packet(0, 0, 0, 0x80);
    if (g_screen_overlay_active != 0)
        g_draw_enable_mask_l00 = 0x100FF;
    else
        g_draw_enable_mask_l00 = 0x70;
    RenderFrame_kr();
}
