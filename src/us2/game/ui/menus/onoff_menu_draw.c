#include "include_asm.h"
#include "names.h"
#include "structs/ui_us2.h"

typedef struct { int ids[2]; } SolTextPair;
extern SolTextPair g_toggle_menu_text_pair;
extern char g_str_toggle_menu_format[];
extern void prompt_bar_draw_us2(void *);
extern char *GetLocalizedString(int);
extern int sprintf(char *, const char *, ...);
extern int text_draw_centered_small(int, int, unsigned long, char *, int);

/* Draws the on/off option menu: the prompt bar and the current setting. */
void widescreen_screen_draw_us2(UiToggleScreen *object)
{
    char buffer[128];
    SolTextPair pair;
    char *first;
    char *second;
    char *format;
    prompt_bar_draw_us2(&object->prompts);
    pair = g_toggle_menu_text_pair;
    format = g_str_toggle_menu_format;
    first = GetLocalizedString(0x307A);
    second = GetLocalizedString(pair.ids[*(unsigned char *)0x1A7BB9 != 0]);
    sprintf(buffer, format, first, second);
    text_draw_centered_small(0x100, 0xAA, 0x80F0F0F0UL, buffer, -1);
}

/* Draws a one-option menu: the prompt bar and the current setting. */
void vibration_screen_draw_us2(UiToggleScreen *object)
{
    char buffer[128];
    SolTextPair pair;
    char *first;
    char *second;
    char *format;
    prompt_bar_draw_us2(&object->prompts);
    pair = g_toggle_menu_text_pair;
    format = g_str_toggle_menu_format;
    first = GetLocalizedString(0x2C30);
    second = GetLocalizedString(pair.ids[*(unsigned char *)0x1A7BBA != 0]);
    sprintf(buffer, format, first, second);
    text_draw_centered_small(0x100, 0xAA, 0x80F0F0F0UL, buffer, -1);
}

extern void *prompt_bar_construct_us2(void *);
extern unsigned long long option_list_construct(void *);

/* Destroys a list page: its prompt bar and list widgets. */
void *list_page_construct_us2(UiListPage *object) {
    prompt_bar_construct_us2(&object->prompts);
    option_list_construct(&object->list);
    return object;
}

extern void *label_construct(void *);

/* Destroys a simple list page: its prompt bar and list widget. */
void *help_log_screen_construct_us2(UiHelpLogScreen *object) {
    prompt_bar_construct_us2(&object->prompts);
    label_construct(&object->label);
    return object;
}

#include "common.h"
typedef struct { char pad[8]; short n; void (*fn)(char *); } ENTRY;
typedef struct {
    int x;
    int y;
    int text;
    float scale;
} Row;
extern void sprite_draw(char *);
extern void label_draw_us2(char *);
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
static __inline__ void SetColor_0033B910(UiIcon *w, int c)
{
    *widget_get_colors(w) = c;
}

/* Draws the map screen: its sprites, the level spots and the cursor lines. */
void map_screen_draw_us2(UiMapScreen *obj)
{
    int i;
    char *base;

    sprite_draw(&obj->back);
    sprite_draw(&obj->inner);
    sprite_draw(&obj->frame);
    label_draw_us2(&obj->title);
    label_draw_us2(&obj->left_hint);
    label_draw_us2(&obj->right_hint);
    icon_draw(&obj->map);
    for (i = 0; i < 21; i++) {
        widget_set_position(&obj->arrow, (float)g_map_spot_table[i].x + (obj->position)[0],
                      (float)g_map_spot_table[i].y + (obj->position)[1], 0.0f, 0.0f);
        icon_set(&obj->arrow, 0xE99E, g_map_spot_table[i].text);
        widget_set_scale(&obj->arrow, g_map_spot_table[i].scale, g_map_spot_table[i].scale, 0.0f, 0.0f);
        if (g_map_unlocked_flags[i] == 0)
            SetColor_0033B910(&obj->arrow, 0x70A0C0C0);
        else
            SetColor_0033B910(&obj->arrow, 0x7029A1FF);
        if (g_map_visited_flags[i] != 0)
            icon_draw(&obj->arrow);
    }
    base = g_map_overlay_state;
    if (*(int *)(base + 0x230) < 21) {
        UiSprite *first = obj->marks;
        UiSprite *mid = &obj->marks[1];
        UiSprite *bar = &obj->marks[2];
        char *q = (char *)&obj->marks[0].base.vtable;
        char *r = first;
        int k;

        for (k = 2; k >= 0; k--) {
            ENTRY *t = *(ENTRY **)q;
            t->fn(r + t->n);
            r += 76;
            q += 76;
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
