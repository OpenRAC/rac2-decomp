#include "common.h"
#include "enums/text_id_pal.h"
#include "structs/map_overlay.h"
#include "structs/ui_pal.h"
#include "game/moby.h"
#include "game/text.h"
#include "globals/map_spot_entry.h"
#include "structs/menu_vtable.h"

typedef struct { int ids[2]; } SolTextPair;
extern SolTextPair g_on_off_text_ids_l00;
extern char g_str_menu_option_format_l00[];
extern void prompt_bar_draw_pal(void *);
extern int sprintf(char *, const char *, ...);

/* Draws the on/off option page: the prompt bar and a centred line with the option's current state. */
void widescreen_screen_draw_pal(UiToggleScreen *object)
{
    char buffer[128];
    SolTextPair pair;
    char *first;
    char *second;
    char *format;
    prompt_bar_draw_pal(&object->prompts);
    pair = g_on_off_text_ids_l00;
    format = g_str_menu_option_format_l00;
    first = GetLocalizedString(TEXT_16_9_WIDESCREEN);
    second = GetLocalizedString(pair.ids[*(unsigned char *)0x1A7C39 != 0]);
    sprintf(buffer, format, first, second);
    text_draw_centered_small(0x100, 0xAA, 0x80F0F0F0UL, buffer, -1);
}

/* Draws a single-toggle option page: the prompt bar and a centred line with the option's current state. */
void vibration_screen_draw_pal(UiToggleScreen *object)
{
    char buffer[128];
    SolTextPair pair;
    char *first;
    char *second;
    char *format;
    prompt_bar_draw_pal(&object->prompts);
    pair = g_on_off_text_ids_l00;
    format = g_str_menu_option_format_l00;
    first = GetLocalizedString(TEXT_VIBRATION);
    second = GetLocalizedString(pair.ids[*(unsigned char *)0x1A7C3A != 0]);
    sprintf(buffer, format, first, second);
    text_draw_centered_small(0x100, 0xAA, 0x80F0F0F0UL, buffer, -1);
}

extern void *prompt_bar_construct_pal(void *);
extern unsigned long long option_list_construct(void *);

/* Destroys the list page's prompt bar and menu, and returns the page. */
void *list_page_construct_pal(UiListPage *object) {
    prompt_bar_construct_pal(&object->prompts);
    option_list_construct(&object->list);
    return object;
}

extern void *label_construct(void *);

/* Destroys the list page's prompt bar and base widget, and returns the page. */
void *help_log_screen_construct_pal(UiHelpLogScreen *object) {
    prompt_bar_construct_pal(&object->prompts);
    label_construct(&object->label);
    return object;
}

/* Hands the record table to the list menu and keeps a pointer to it in the page. */
void list_page_set_records_pal(UiListPage *owner, float *records)
{
    extern void option_list_set_rows_pal(unsigned char *, float *);
    option_list_set_rows_pal(&owner->list, records);
    owner->rows = records;
}

extern void prompt_bar_update_pal(char *);
extern void prompt_bar_set_position(char *, float, float);
extern void prompt_bar_update_pal(char *p);
extern void prompt_bar_set_position(char *p, float x, float y);

/* Updates the page's prompt bar at the stored anchor and returns whether the flags have bit 6 set. */
int help_log_screen_update_pal(UiHelpLogScreen *object, int flags)
{
    UiPromptBar *p = &object->prompts;
    float *v;
    prompt_bar_update_pal(p);
    v = object->position;
    prompt_bar_set_position(p, v[0], v[1]);
    return (flags >> 6) & 1;
}

extern void label_draw_pal(char *);
extern void icon_draw(char *);
extern void widget_set_position(void *, float, float, float, float);
extern void icon_set(char *, int, int);
extern void widget_set_scale(void *, float, float, float, float);
extern int *widget_get_colors(char *);
extern float *widget_get_position(char *);
extern void gfx_draw_screen_line(int, int, int, int, unsigned long long, int);
extern MapSpotEntry g_map_spot_table[];
extern unsigned char g_map_visited_flags[] MACRO_ADDR;
extern unsigned char g_map_unlocked_flags[] MACRO_ADDR;
extern MapOverlay g_map_overlay_state;
static __inline__ void SetColor_0033B910(UiIcon *widget, int color)
{
    *widget_get_colors(widget) = color;
}

/* Draws the map screen: its panels, the 21 spot markers (coloured by unlocked, drawn when visited) and, while a spot is selected, its highlight and frame lines. */
void map_screen_draw_pal(UiMapScreen *screen)
{
    int i;
    MapOverlay *overlay;

    sprite_draw(&screen->back);
    sprite_draw(&screen->inner);
    sprite_draw(&screen->frame);
    label_draw_pal(&screen->title);
    label_draw_pal(&screen->left_hint);
    label_draw_pal(&screen->right_hint);
    icon_draw(&screen->map);
    for (i = 0; i < 21; i++) {
        widget_set_position(&screen->arrow, (float)g_map_spot_table[i].first + screen->position[0],
                      (float)g_map_spot_table[i].second + screen->position[1], 0.0f, 0.0f);
        icon_set(&screen->arrow, 0xE99E, g_map_spot_table[i].text);
        widget_set_scale(&screen->arrow, g_map_spot_table[i].scale, g_map_spot_table[i].scale, 0.0f, 0.0f);
        if (g_map_unlocked_flags[i] == 0)
            SetColor_0033B910(&screen->arrow, 0x70A0C0C0);
        else
            SetColor_0033B910(&screen->arrow, 0x7029A1FF);
        if (g_map_visited_flags[i] != 0)
            icon_draw(&screen->arrow);
    }
    overlay = &g_map_overlay_state;
    if (overlay->level < 21) {
        UiSprite *first = screen->marks;
        UiSprite *mid = &screen->marks[1];
        UiSprite *bar = &screen->marks[2];
        char *vtable_field = (char *)&screen->marks[0].base.vtable;
        char *widget = first;
        int widgets_left;

        for (widgets_left = 2; widgets_left >= 0; widgets_left--) {
            MenuVtable *vtable = *(MenuVtable **)vtable_field;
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
