#include "common.h"
#include "game/text.h"
#include "game/render.h"
#include "globals/fading_text_layouts.h"
#include "globals/fading_text_style.h"

extern FadingTextStyle g_fading_text_style_l00;
extern FadingTextLayouts g_fading_text_layouts_l00[];
/* Screen width: a .sdata global the compiler addresses through the assembler macro. */
extern int g_screen_width MACRO_ADDR;

extern int text_measure_width_first_set(char *, int);
extern int math_blend_quadratic_to_int(float, float, float);

/* Draws one banner line of TEXT at Y. MODE 0 centres it, 1 centres it shifted by T,
   2 slides it in and 3 slides it out with fraction T. Pass 0 draws the text box in
   COLOR, pass 1 a translucent black bar whose alpha follows the slide. */
/* Draws or shades one line of banner text, centred or sliding in or out of the screen. */
void DrawSlidingTextLine(char *text, float t, int mode, int color, int y, int pass)
{
    int box[8];
    int x = 0;
    float alpha = 0.0f;
    int width = text_measure_width_first_set(text, strlen(text));

    switch (mode) {
    case 1:
        x = (int)t;
    case 0:
        alpha = 1.0f;
        x += g_screen_width / 2;
        break;
    case 2:
        x = math_blend_quadratic_to_int(g_fading_text_style_l00.slide, (float)(g_screen_width / 2) + (float)width, t) - width;
        alpha = t;
        break;
    case 3:
        x = width + g_screen_width
            - math_blend_quadratic_to_int(g_fading_text_style_l00.slide, (float)(g_screen_width / 2) + (float)width, 1.0f - t);
        alpha = 1.0f - t;
        break;
    }
    if (pass == 0) {
        FontSetWindow(box, y, y + g_fading_text_layouts_l00[g_fading_text_style_l00.layout].step, -g_screen_width, g_screen_width * 2,
                      x, y + g_fading_text_layouts_l00[g_fading_text_style_l00.layout].step / 2, g_fading_text_style_l00.style, 3);
        text_draw_window_small(box, color, text, -1);
    } else if (pass == 1) {
        int shade = (int)(alpha * 96.0f) << 24;
        gfx_draw_colored_rectangle(y + 2, y + g_fading_text_layouts_l00[g_fading_text_style_l00.layout].step - 2, -g_screen_width,
                      g_screen_width * 2, shade);
    }
}
