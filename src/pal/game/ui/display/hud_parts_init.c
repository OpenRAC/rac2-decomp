#include "common.h"
#include "game/particles.h"
#include "game/ui.h"

/* hud_parts_init_pal, the PAL copy of hud_parts_init: the same C, where rename bar_set_max becomes menu_set_word_40_pal; rename hud_init becomes hud_init_pal; rename text_panel_init becomes text_panel_init_pal; pad 0x1590 becomes 5552. */
#include "structs/ui_pal.h"

extern UiState *g_ui __attribute__((sda));
extern char g_records_widget_data_a[];
extern char g_records_widget_data_b[];

extern void *image_table_find(int, int);
extern void bar_set_height(void *, int);
extern void menu_set_word_40_pal(void *, int);
extern void bar_set_value(void *, int);
extern void bar_set_back_color(void *, unsigned int);
extern void bar_set_unk_38(void *, int);
extern void hud_init_pal(void *, void *, void *);
extern void *icon_get_frame(void *);
extern void text_panel_init_pal(void *, void *);


/* Sets up the records screen: the row_ptr row texts, the ammo and bolt HUD, and the other panels (PAL layout). */
void hud_parts_init_pal(UiHudParts *screen, UiState *font_data, UiPool *context)
{
    UiHudParts *set = screen;
    char *row_ptr = (char *)0x8710;
    char *end = (char *)&set->extra_bar.base.position;
    void *color;

    set->corner_image = image_table_find((int)g_ui + (int)row_ptr, 0x57);
    set->edge_image = image_table_find((int)g_ui + (int)row_ptr, 0x58);
    row_ptr = (char *)set;
    do {
        bar_init(row_ptr, 0x20, 1, g_records_widget_data_a, context);
        bar_set_height(row_ptr, 5);
        menu_set_word_40_pal(row_ptr, 0x64);
        bar_set_value(row_ptr, 0);
        bar_set_fill_colors(row_ptr, 0x8049C1FF, 0x80001EFF);
        bar_set_other_colors(row_ptr, 0x50F0C070, 0x50F0C070);
        bar_set_back_color(row_ptr, 0x80000000);
        bar_set_unk_38(row_ptr, 1);
        row_ptr += 0x48;
    } while (row_ptr < end);
    row_ptr = (char *)&set->icon.base.position;
    hud_init_pal(&set->hud.ammo_panel.base.position, font_data, context);
    icon_init(row_ptr, g_records_widget_data_b, context);
    color = widget_get_colors(row_ptr);
    *(float *)color = 2155905152.0f;
    color = icon_get_frame(row_ptr);
    *(float *)color = 60008.0f;
    color = icon_get_frame(row_ptr);
    *(int *)((char *)color + 4) = 0;
    set->pool = context;
    text_panel_init_pal(&set->help_box.position, context);
    text_panel_init_pal(&set->message_box.position, context);
}
