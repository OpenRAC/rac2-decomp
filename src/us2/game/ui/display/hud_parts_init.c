#include "common.h"
#include "game/particles.h"
#include "game/ui.h"

/* hud_parts_init_us2, the USA v2.00 copy of hud_parts_init: the same C, where rename bar_set_max becomes menu_set_word_40_us2; rename hud_init becomes hud_init_us2; rename text_panel_init becomes text_panel_init_us2; pad 0x1590 becomes 5552. */
#include "structs/ui_us2.h"

extern UiState *g_ui __attribute__((sda));
extern char g_records_widget_data_a[];
extern char g_records_widget_data_b[];

extern void *image_table_find(int, int);
extern void bar_set_height(void *, int);
extern void menu_set_word_40_us2(void *, int);
extern void bar_set_value(void *, int);
extern void bar_set_back_color(void *, unsigned int);
extern void bar_set_unk_38(void *, int);
extern void hud_init_us2(void *, void *, void *);
extern void *icon_get_frame(void *);
extern void text_panel_init_us2(void *, void *);


/* Sets up the records screen: looks up two table entries, initialises the 20 record rows and the ammo/bolt HUD,
   the title label and two text panels. (USA v2.00) */
void hud_parts_init_us2(UiHudParts *object, UiState *font_data, UiPool *context)
{
    UiHudParts *set = object;
    char *record = (char *)0x8710;
    char *end = (char *)&set->extra_bar.base.position;
    void *colour;

    set->corner_image = image_table_find((int)g_ui + (int)record, 0x57);
    set->edge_image = image_table_find((int)g_ui + (int)record, 0x58);
    record = (char *)set;
    do {
        bar_init(record, 0x20, 1, g_records_widget_data_a, context);
        bar_set_height(record, 5);
        menu_set_word_40_us2(record, 0x64);
        bar_set_value(record, 0);
        bar_set_fill_colors(record, 0x8049C1FF, 0x80001EFF);
        bar_set_other_colors(record, 0x50F0C070, 0x50F0C070);
        bar_set_back_color(record, 0x80000000);
        bar_set_unk_38(record, 1);
        record += 0x48;
    } while (record < end);
    record = (char *)&set->icon.base.position;
    hud_init_us2(&set->hud.ammo_panel.base.position, font_data, context);
    icon_init(record, g_records_widget_data_b, context);
    colour = widget_get_colors(record);
    *(float *)colour = 2155905152.0f;
    colour = icon_get_frame(record);
    *(float *)colour = 60008.0f;
    colour = icon_get_frame(record);
    *(int *)((char *)colour + 4) = 0;
    set->pool = context;
    text_panel_init_us2(&set->help_box.position, context);
    text_panel_init_us2(&set->message_box.position, context);
}
