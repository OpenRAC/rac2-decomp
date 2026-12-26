#include "common.h"
#include "structs/ui_us2.h"

extern int planet_screen_update_us2(char *, int);
extern char g_circle_menu_icon_data[];
extern char *GetLocalizedString(int);
extern void label_set_text(void *, void *);
extern void *pool_alloc_cell(void *);
extern int *ui_use_cell(int, int);
extern void prompt_bar_init_us2(void *, void *, void *);
extern void label_init_us2(void *, void *, void *);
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

/* Builds the info panel: the prompt bar, the labels, the icon and the three count lines, then fills them in. (USA v2.00) */
void planet_screen_init_us2(UiPlanetScreen *object, UiPool *owner)
{
    int *allocation;
    UiLabel *text_a;
    UiLabel *text_b;
    UiLabel *text_c;
    UiLabel *text_d;
    UiLabel *text_e;
    UiSprite *bar;
    UiLabel *text_g;
    UiIcon *icon;
    UiLabel *count_a;
    UiLabel *count_b;
    UiLabel *count_c;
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
    text_a = &object->back_hint;
    text_b = &object->title;
    text_c = &object->info;
    text_d = &object->name_label;
    text_e = &object->value;
    bar = &object->box;
    text_g = &object->hint;
    icon = &object->icon;
    color = 0x80F0F0F0;
    prompt_bar_init_us2(&object->prompts, owner, g_info_panel_prompt_ids);
    table = g_circle_menu_icon_data;
    label_init_us2(text_a, table, owner);
    label_init_us2(text_b, table, owner);
    count_a = object->counters;
    count_b = &object->counters[1];
    label_init_us2(text_c, table, owner);
    count_c = &object->counters[2];
    label_init_us2(text_d, table, owner);
    label_init_us2(text_e, table, owner);
    sprite_init(bar, table, owner);
    label_init_us2(text_g, table, owner);
    label_set_text(text_e, object->name);
    label_set_text(text_g, GetLocalizedString(0x333E));
    widget_set_scale(text_g, 0.9f, 0.9f, 0.0f, 0.0f);
    label_set_text(text_a, GetLocalizedString(0x2BE5));
    label_set_text(text_b, GetLocalizedString(0x3129));
    label_set_text(text_c, GetLocalizedString(0x2C67));
    label_set_alignment(text_a, 0);
    label_set_alignment(text_b, 0);
    label_set_alignment(text_c, 0);
    *widget_get_colors(text_a) = color;
    *widget_get_colors(text_b) = color;
    *widget_get_colors(text_c) = color;
    *widget_get_colors(text_d) = color;
    *widget_get_colors(text_e) = color;
    *widget_get_colors(text_g) = color;
    *widget_get_colors(bar) = 0x55F0C070;
    icon_init(icon, table, owner);
    icon_set(icon, 0xEAA2, 0);
    widget_set_scale(icon, 32.0f, 32.0f, 0.0f, 0.0f);
    *widget_get_colors(icon) = 0x60F0F0B0;
    sprite_set_image(bar, g_ui->images, 0x5D);
    label_init_us2(count_a, g_info_panel_count_desc_first, object->pool);
    label_init_us2(count_b, g_info_panel_count_desc_second, object->pool);
    label_init_us2(count_c, g_info_panel_count_desc_third, object->pool);
    *widget_get_colors(count_a) = color;
    *widget_get_colors(count_b) = color;
    *widget_get_colors(count_c) = color;
    label_set_text(count_a, object->counter_texts);
    label_set_text(count_b, object->counter_texts[1]);
    label_set_text(count_c, object->counter_texts[2]);
    planet_screen_update_us2(object, 0);
}

extern void prompt_bar_update_us2(void *);
extern void prompt_bar_set_position(void *, float, float);
extern void widget_set_position(void *, float, float, float, float);
extern char *text_format_location_name(char *, int);
extern void planet_screen_place_counters_us2(void *);
extern int map_page_update_us2(int);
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

/* Places the info panel's parts around its anchor and sets the location name and label text. (USA v2.00) */
int planet_screen_update_us2(char *object, int flags)
{
    UiPromptBar *child = (UiPromptBar *)&((UiPlanetScreen *)object)->prompts;
    UiLabel *label = (UiLabel *)&((UiPlanetScreen *)object)->name_label;
    char *state;
    int text;
    float x, y;

    prompt_bar_update_us2(child);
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
    planet_screen_place_counters_us2(object);
    map_page_update_us2(0);
    return (flags >> 6) & 1;
}
