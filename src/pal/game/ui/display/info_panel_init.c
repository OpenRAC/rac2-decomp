#include "common.h"
#include "structs/ui_pal.h"

extern int planet_screen_update_pal(char *, int);
extern char g_circle_menu_icon_data[];
extern char *GetLocalizedString(int);
extern void label_set_text(void *, void *);
extern void *pool_alloc_cell(void *);
extern int *ui_use_cell(int, int);
extern void prompt_bar_init_pal(void *, void *, void *);
extern void label_init_pal(void *, void *, void *);
extern void sprite_init(void *, void *, void *);
extern void widget_set_scale(void *, float, float, float, float);
extern void label_set_alignment(void *, int);
extern unsigned int *widget_get_colors(void *);
extern void icon_init(void *, void *, void *);
extern void icon_set(void *, int, int);
extern void sprite_set_image(void *, void *, int);
extern int g_info_panel_prompt_ids[2] __attribute__((sda));
extern UiState *g_ui;
extern char g_info_panel_count_desc_header[], g_info_panel_count_desc_first[], g_info_panel_count_desc_second[], g_info_panel_count_desc_third[];

/* Sets up the info panel: prompt bar, labels, location name and the three save counters (PAL). */
void planet_screen_init_pal(UiPlanetScreen *object, UiPool *owner)
{
    int *allocation;
    UiLabel *label_1;
    UiLabel *label_2;
    UiLabel *label_3;
    UiLabel *location_label;
    UiLabel *location_name;
    UiSprite *image;
    UiLabel *heading;
    UiIcon *cursor;
    UiLabel *count_1;
    UiLabel *count_2;
    UiLabel *count_3;
    char *table;
    unsigned int color;
    object->pool = owner;
    if (owner) {
        allocation = ui_use_cell(16, pool_alloc_cell(owner));
        object->position = allocation;
        allocation[1] = 0;
        allocation[2] = 0;
        allocation[3] = 0;
        allocation[0] = 0;
    }
    (object->position)[0] = 255.0f;
    (object->position)[1] = 200.0f;
    label_1 = &object->back_hint;
    label_2 = &object->title;
    label_3 = &object->info;
    location_label = &object->name_label;
    location_name = &object->value;
    image = &object->box;
    heading = &object->hint;
    cursor = &object->icon;
    color = 0x80F0F0F0;
    prompt_bar_init_pal(&object->prompts, owner, g_info_panel_prompt_ids);
    table = g_circle_menu_icon_data;
    label_init_pal(label_1, table, owner);
    label_init_pal(label_2, table, owner);
    count_1 = object->counters;
    count_2 = &object->counters[1];
    label_init_pal(label_3, table, owner);
    count_3 = &object->counters[2];
    label_init_pal(location_label, table, owner);
    label_init_pal(location_name, table, owner);
    sprite_init(image, table, owner);
    label_init_pal(heading, table, owner);
    label_set_text(location_name, object->name);
    label_set_text(heading, GetLocalizedString(0xAD2));
    widget_set_scale(heading, 0.9f, 0.9f, 0.0f, 0.0f);
    label_set_text(label_1, GetLocalizedString(0xB60));
    label_set_text(label_2, GetLocalizedString(0x1B61));
    label_set_text(label_3, GetLocalizedString(0xBE2));
    label_set_alignment(label_1, 0);
    label_set_alignment(label_2, 0);
    label_set_alignment(label_3, 0);
    *widget_get_colors(label_1) = color;
    *widget_get_colors(label_2) = color;
    *widget_get_colors(label_3) = color;
    *widget_get_colors(location_label) = color;
    *widget_get_colors(location_name) = color;
    *widget_get_colors(heading) = color;
    *widget_get_colors(image) = 0x55F0C070;
    icon_init(cursor, table, owner);
    icon_set(cursor, 0xEAA2, 0);
    widget_set_scale(cursor, 32.0f, 32.0f, 0.0f, 0.0f);
    *widget_get_colors(cursor) = 0x60F0F0B0;
    sprite_set_image(image, g_ui->images, 0x5D);
    label_init_pal(count_1, g_info_panel_count_desc_first, object->pool);
    label_init_pal(count_2, g_info_panel_count_desc_second, object->pool);
    label_init_pal(count_3, g_info_panel_count_desc_third, object->pool);
    *widget_get_colors(count_1) = color;
    *widget_get_colors(count_2) = color;
    *widget_get_colors(count_3) = color;
    label_set_text(count_1, object->counter_texts);
    label_set_text(count_2, object->counter_texts[1]);
    label_set_text(count_3, object->counter_texts[2]);
    planet_screen_update_pal(object, 0);
}

extern void prompt_bar_update_pal(void *);
extern void prompt_bar_set_position(void *, float, float);
extern void widget_set_position(void *, float, float, float, float);
extern char *text_format_location_name(char *, int);
extern void planet_screen_place_counters_pal(void *);
extern int map_page_update_pal(int);
extern char g_map_overlay_state[], g_circle_menu_icon_data[];
extern int g_menu_text_id_table[];
extern float g_info_panel_offset_x_first __attribute__((sda));
extern float g_info_panel_offset_y_first[] __attribute__((sda));
extern float g_info_panel_offset_x_second __attribute__((sda));
extern float g_info_panel_offset_y_second[] __attribute__((sda));
extern float g_info_panel_offset_x_third __attribute__((sda));
extern float g_info_panel_offset_y_third[] __attribute__((sda));
extern float g_info_panel_offset_x_fourth __attribute__((sda));
extern float g_info_panel_offset_y_fourth[] __attribute__((sda));
extern float g_info_panel_offset_x_fifth __attribute__((sda));
extern float g_info_panel_offset_y_fifth[] __attribute__((sda));
extern float g_info_panel_offset_x_sixth __attribute__((sda));
extern float g_info_panel_offset_y_sixth[] __attribute__((sda));
extern float g_info_panel_offset_x_seventh __attribute__((sda));
extern float g_info_panel_offset_y_seventh[] __attribute__((sda));

/* Updates the info panel: positions its parts, refreshes the location name and the counters (PAL). */
int planet_screen_update_pal(char *object, int flags)
{
    UiPromptBar *child = (UiPromptBar *)&((UiPlanetScreen *)object)->prompts;
    UiLabel *label = (UiLabel *)&((UiPlanetScreen *)object)->name_label;
    char *state;
    int text;
    float x, y;

    prompt_bar_update_pal(child);
    prompt_bar_set_position(child, (((UiPlanetScreen *)object)->position)[0], (((UiPlanetScreen *)object)->position)[1]);
    x = g_info_panel_offset_x_first + (((UiPlanetScreen *)object)->position)[0];
    y = g_info_panel_offset_y_first[0] + (((UiPlanetScreen *)object)->position)[1];
    widget_set_position(&((UiPlanetScreen *)object)->back_hint, x, y, 0.0f, 0.0f);
    x = g_info_panel_offset_x_second + (((UiPlanetScreen *)object)->position)[0];
    y = g_info_panel_offset_y_second[0] + (((UiPlanetScreen *)object)->position)[1];
    widget_set_position(&((UiPlanetScreen *)object)->title, x, y, 0.0f, 0.0f);
    x = g_info_panel_offset_x_third + (((UiPlanetScreen *)object)->position)[0];
    y = g_info_panel_offset_y_third[0] + (((UiPlanetScreen *)object)->position)[1];
    widget_set_position(&((UiPlanetScreen *)object)->info, x, y, 0.0f, 0.0f);
    x = g_info_panel_offset_x_sixth + (((UiPlanetScreen *)object)->position)[0];
    y = g_info_panel_offset_y_sixth[0] + (((UiPlanetScreen *)object)->position)[1];
    widget_set_position(&((UiPlanetScreen *)object)->icon, x, y, 0.0f, 0.0f);
    x = g_info_panel_offset_x_seventh + (((UiPlanetScreen *)object)->position)[0];
    y = g_info_panel_offset_y_seventh[0] + (((UiPlanetScreen *)object)->position)[1];
    widget_set_position(&((UiPlanetScreen *)object)->box, x, y, 0.0f, 0.0f);
    x = g_info_panel_offset_x_fifth + (((UiPlanetScreen *)object)->position)[0];
    y = g_info_panel_offset_y_fifth[0] + (((UiPlanetScreen *)object)->position)[1];
    widget_set_position(label, x, y, 0.0f, 0.0f);
    x = g_info_panel_offset_x_fourth + (((UiPlanetScreen *)object)->position)[0];
    y = g_info_panel_offset_y_fourth[0] + (((UiPlanetScreen *)object)->position)[1];
    widget_set_position(&((UiPlanetScreen *)object)->value, x, y, 0.0f, 0.0f);
    state = g_map_overlay_state;
    text_format_location_name(((UiPlanetScreen *)object)->name, *(int *)(state + 0x230));
    text = g_menu_text_id_table[*(int *)(state + 0x230) * 2 + 1];
    if (text >= 0)
        label_set_text(label, GetLocalizedString(text));
    else
        label_set_text(label, g_circle_menu_icon_data);
    planet_screen_place_counters_pal(object);
    map_page_update_pal(0);
    return (flags >> 6) & 1;
}
