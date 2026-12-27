#include "common.h"
#include "game/gameplay.h"
#include "globals/fading_text_layouts.h"
#include "globals/fading_text_style.h"

extern FadingTextStyle g_fading_text_style_l00;
extern FadingTextLayouts g_fading_text_layouts_l00[];
extern int text_find_level_by_key(int);
extern void DrawSlidingTextLine(char *text, float t, int mode, int color, int y, int pass);
/* Fades one line of text in or out as progress runs from 0 to 1, with a soft outline. */
void text_draw_fading_line(float progress, int item)
{
    int bank, index, text, position, i;
    int colour;
    float ratio, offset;
    float fade;
    float alpha;
    if (!AdvanceGroupedTableOffset(item, &bank, &index))
        return;
    text = text_find_level_by_key(g_fading_text_layouts_l00[bank].base + index);
    if (!text)
        return;
    position = g_fading_text_layouts_l00[g_fading_text_style_l00.layout].top + item * g_fading_text_layouts_l00[g_fading_text_style_l00.layout].step;
    if (progress > 1.0f - g_fading_text_style_l00.fade_378) {
        fade = (progress - 1.0f + g_fading_text_style_l00.fade_378) / g_fading_text_style_l00.fade_378;
        if (fade > 1.0f) fade = 1.0f;
        else if (fade < 0.0f) fade = 0.0f;
        DrawSlidingTextLine((char *)text, fade, 3, -1, position, 1);
        for (i = g_fading_text_style_l00.repeats; i >= 0; i--) {
            int grey, lo, hi;
            offset = i * g_fading_text_style_l00.spacing;
            ratio = (float)(g_fading_text_style_l00.repeats - i) / (float)g_fading_text_style_l00.repeats;
            alpha = (progress - 1.0f + g_fading_text_style_l00.fade_378) / g_fading_text_style_l00.fade_378 + offset;
            grey = (int)(ratio * 255.0f);
            lo = (grey << 8) | 0x80000000;
            hi = (grey << 16) | lo;
            colour = hi | grey;
            if (alpha > 1.0f) alpha = 1.0f;
            else if (alpha < 0.0f) alpha = 0.0f;
            DrawSlidingTextLine((char *)text, alpha, 3, colour, position, 0);
        }
    } else if (progress < g_fading_text_style_l00.fade_378) {
        fade = progress / g_fading_text_style_l00.fade_378;
        if (fade > 1.0f) fade = 1.0f;
        else if (fade < 0.0f) fade = 0.0f;
        DrawSlidingTextLine((char *)text, fade, 2, -1, position, 1);
        for (i = g_fading_text_style_l00.repeats; i >= 0; i--) {
            int grey, lo, hi;
            alpha = progress / g_fading_text_style_l00.fade_378 - i * g_fading_text_style_l00.spacing;
            ratio = (float)(g_fading_text_style_l00.repeats - i) / (float)g_fading_text_style_l00.repeats;
            grey = (int)(ratio * 255.0f);
            lo = (grey << 8) | 0x80000000;
            hi = (grey << 16) | lo;
            colour = hi | grey;
            if (alpha > 1.0f) alpha = 1.0f;
            else if (alpha < 0.0f) alpha = 0.0f;
            DrawSlidingTextLine((char *)text, alpha, 2, colour, position, 0);
        }
    } else {
        DrawSlidingTextLine((char *)text, 1.0f, 0, -1, position, 1);
        DrawSlidingTextLine((char *)text, -2.2f, 1, 0x80000000, position - 2, 0);
        DrawSlidingTextLine((char *)text, 0.0f, 1, 0x80000000, position - 2, 0);
        DrawSlidingTextLine((char *)text, 2.2f, 1, 0x80000000, position - 2, 0);
        DrawSlidingTextLine((char *)text, -2.2f, 1, 0x80000000, position + 2, 0);
        DrawSlidingTextLine((char *)text, 0.0f, 1, 0x80000000, position + 2, 0);
        DrawSlidingTextLine((char *)text, 2.2f, 1, 0x80000000, position + 2, 0);
        DrawSlidingTextLine((char *)text, 1.0f, 0, -1, position, 0);
    }
}
