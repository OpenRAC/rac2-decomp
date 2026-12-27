#include "common.h"
#include "structs/ui_us2.h"
#include "game/gameplay.h"
#include "game/particles.h"
#include "globals/view_params.h"

/* text_box_draw_frame_us2, the USA v2.00 copy of text_box_draw_frame: the same C. */

 /* text width */

/* Text box laid out by text_panel_init/msg_box_init_state: text at +0xA8, its line table at +0x1D8. */
extern int sprintf(char *, char *, ...); /* formats into a buffer */
 /* screen size: [1] = height */
extern void text_box_draw_frame_us2(char *, unsigned int, unsigned int, float, float, float, float);

/* a bump/free-list allocator. `p` (the parameter, moved to `$a1`) is a six-word */
 /* memset */
 /* "aTxBrack" */
 /* "aTxTop" */
extern UiState *g_ui[] __attribute__((sda));

/* Formats text (with up to three extra strings) into a buffer, lays it out in the box with the
   font routine chosen by mode, optionally centres the box vertically on the screen, then draws a
   padded backing rectangle and frame behind it and lays the text out again on top. */
extern ViewParams g_view_params;
extern void gfx_draw_scaled_object_two_axes(int, float, float, unsigned int, float, float, float);

/* Draws a frame when the level object exists: with the view scale at +0xB0 of g_view_params
   set to 0.62 (restored afterwards), the two sprites at +0x220C go at the left and right
   ends and the four of +0x2210 at the corners, inset by 16; the last argument is computed
   from the frame's height, then from its width. Colour = alpha << 24 | color. */
void text_box_draw_frame_us2(char *obj, unsigned int alpha, unsigned int color, float top, float bottom, float left, float right)
{
    float saved, scale, uv, insetRight, insetLeft, border;

    if (g_ui[0]) {
        scale = 1.0f;
        saved = g_view_params.fov;
        g_view_params.fov = 0.62f;
        UpdateViewContext();
        uv = ((bottom - top) - 26.0f) * 0.008928572f;
        uv = uv * 0.31100002f + 0.0375f;
        if (widget_get_id() == 1)
            scale = 0.9f;
        alpha <<= 24;
        alpha |= color;
        gfx_draw_scaled_object_two_axes(*(int *)(obj + 0x222c), left, top, alpha, -1.0f, scale, uv);
        border = 16.0f;
        gfx_draw_scaled_object_two_axes(*(int *)(obj + 0x222c), right, top, alpha, 1.0f, scale, uv);
        uv = ((right - left) - 150.0f) * 0.003267974f;
        insetLeft = left + border;
        insetRight = right - border;
        uv = uv * 0.43300003f + 0.102f;
        gfx_draw_scaled_object_two_axes(*(int *)(obj + 0x2230), insetLeft, top, alpha, -1.0f, 1.0f, uv);
        gfx_draw_scaled_object_two_axes(*(int *)(obj + 0x2230), insetRight, top, alpha, 1.0f, 1.0f, uv);
        gfx_draw_scaled_object_two_axes(*(int *)(obj + 0x2230), insetLeft, bottom, alpha, -1.0f, -1.0f, uv);
        gfx_draw_scaled_object_two_axes(*(int *)(obj + 0x2230), insetRight, bottom, alpha, 1.0f, -1.0f, uv);
        g_view_params.fov = saved;
        UpdateViewContext();
    }
}

extern int sprintf(char *, char *, ...);

/* Writes the localised text `text_id` (with `value` as its only argument) into the
   buffer at +0x1E14 of the object, then initialises the sub-object at +0x1D6C with a
   count that defaults to 120 when the caller passes -1. The two pointers are defined
   in this order on purpose: it is what puts the buffer in $s1 and the count in $s2. */
