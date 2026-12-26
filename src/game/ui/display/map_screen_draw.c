/* func_0033B910: draw the 21-row menu panel and its frame lines. */
#include "common.h"
#include "structs/ui.h"

#ifndef RAC2_T_ENTRY_F624A0727
#define RAC2_T_ENTRY_F624A0727
typedef struct { char pad[8]; short n; void (*fn)(char *); } ENTRY;
#endif

typedef struct {
    int x;
    int y;
    int text;
    float scale;
} Row;

extern void sprite_draw(char *);
extern void label_draw(char *);
extern void icon_draw(char *);
extern void widget_set_position(void *, float, float, float, float);
extern void icon_set(char *, int, int);
extern void widget_set_scale(void *, float, float, float, float);
extern int *widget_get_colors(char *);
extern float *widget_get_position(char *);
extern void gfx_draw_screen_line(int, int, int, int, unsigned long long, int);
extern Row g_map_spot_table[];
extern unsigned char g_map_visited_flags[] MACRO_ADDR;
extern unsigned char g_map_unlocked_flags[] MACRO_ADDR;
extern char g_map_overlay_state[];

/* Sets a widget's color through the pointer in its fourth field. */
static __inline__ void SetColor_0033B910(UiIcon *widget, int color)
{
    *widget_get_colors(widget) = color;
}

/* Draws the map screen: title, labels, each of the 21 map spots, and the frame lines. */
void map_screen_draw(UiMapScreen *screen)
{
    int i;
    char *overlay;

    sprite_draw(&screen->back);
    sprite_draw(&screen->inner);
    sprite_draw(&screen->frame);
    label_draw(&screen->title);
    label_draw(&screen->left_hint);
    label_draw(&screen->right_hint);
    icon_draw(&screen->map);
    for (i = 0; i < 21; i++) {
        widget_set_position(&screen->arrow, (float)g_map_spot_table[i].x + (screen->position)[0],
                      (float)g_map_spot_table[i].y + (screen->position)[1], 0.0f, 0.0f);
        icon_set(&screen->arrow, 0xE99E, g_map_spot_table[i].text);
        widget_set_scale(&screen->arrow, g_map_spot_table[i].scale, g_map_spot_table[i].scale, 0.0f, 0.0f);
        if (g_map_unlocked_flags[i] == 0)
            SetColor_0033B910(&screen->arrow, 0x70A0C0C0);
        else
            SetColor_0033B910(&screen->arrow, 0x7029A1FF);
        if (g_map_visited_flags[i] != 0)
            icon_draw(&screen->arrow);
    }
    overlay = g_map_overlay_state;
    if (*(int *)(overlay + 0x230) < 21) {
        UiSprite *first = screen->marks;
        UiSprite *mid = &screen->marks[1];
        UiSprite *bar = &screen->marks[2];
        char *vtable_field = (char *)&screen->marks[0].base.vtable;
        char *widget = first;
        int widgets_left;

        for (widgets_left = 2; widgets_left >= 0; widgets_left--) {
            ENTRY *vtable = *(ENTRY **)vtable_field;
            vtable->fn(widget + vtable->n);
            widget += 76;
            vtable_field += 76;
        }
        gfx_draw_screen_line((int)(widget_get_position(first)[0] + 1.0f),
                      (int)(widget_get_position(mid)[1] + 6.0f),
                      (int)(widget_get_position(first)[0] + 1.0f),
                      (int)(widget_get_position(first)[1] - 4.0f), 0x180000FF, 0);
        gfx_draw_screen_line((int)(widget_get_position(bar)[0] + 8.0f),
                      (int)(widget_get_position(bar)[1] + 2.0f),
                      (int)(widget_get_position(bar)[0] + 304.0f),
                      (int)(widget_get_position(bar)[1] + 2.0f), 0x180000FF, 0);
        gfx_draw_screen_line((int)(widget_get_position(first)[0] + 1.0f),
                      (int)(widget_get_position(mid)[1] + 6.0f),
                      (int)(widget_get_position(first)[0] + 1.0f),
                      (int)(widget_get_position(first)[1] - 4.0f), 0x180000FF, 0);
        gfx_draw_screen_line((int)(widget_get_position(bar)[0] + 8.0f),
                      (int)(widget_get_position(bar)[1] + 2.0f),
                      (int)(widget_get_position(bar)[0] + 304.0f),
                      (int)(widget_get_position(bar)[1] + 2.0f), 0x180000FF, 0);
    }
}
