#include "common.h"
#include "structs/map_overlay.h"
#include "structs/ui_pal.h"
#include "game/particles.h"
#include "game/text.h"


extern int planet_screen_update_pal(char *, int);
extern char g_circle_menu_icon_data[];
extern void label_set_text(void *, void *);
extern int *ui_use_cell(int, int);
extern void prompt_bar_init_pal(void *, void *, void *);
extern void label_init_pal(void *, void *, void *);
extern void widget_set_scale(void *, float, float, float, float);
extern void label_set_alignment(void *, int);
extern unsigned int *widget_get_colors(void *);
extern void icon_set(void *, int, int);
extern int g_info_panel_prompt_ids[2] __attribute__((sda));
extern UiState *g_ui;
extern char g_info_panel_count_desc_header[], g_info_panel_count_desc_first[], g_info_panel_count_desc_second[], g_info_panel_count_desc_third[];

/* Sets up the info panel: prompt bar, labels, location name and the three save counters (PAL). */
void planet_screen_init_pal(UiPlanetScreen *object, UiPool *owner)
{
    int *allocation;
    UiLabel *buttonText;
    UiLabel *titleText;
    UiLabel *infoText;
    UiLabel *nameText;
    UiLabel *valueText;
    UiSprite *boxText;
    UiLabel *hintText;
    UiIcon *cursor;
    UiLabel *countText1;
    UiLabel *countText2;
    UiLabel *countText3;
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
    object->position[0] = 255.0f;
    object->position[1] = 200.0f;
    buttonText = &object->back_hint;
    titleText = &object->title;
    infoText = &object->info;
    nameText = &object->name_label;
    valueText = &object->value;
    boxText = &object->box;
    hintText = &object->hint;
    cursor = &object->icon;
    color = 0x80F0F0F0;
    prompt_bar_init_pal(&object->prompts, owner, g_info_panel_prompt_ids);
    table = g_circle_menu_icon_data;
    label_init_pal(buttonText, table, owner);
    label_init_pal(titleText, table, owner);
    countText1 = object->counters;
    countText2 = &object->counters[1];
    label_init_pal(infoText, table, owner);
    countText3 = &object->counters[2];
    label_init_pal(nameText, table, owner);
    label_init_pal(valueText, table, owner);
    sprite_init(boxText, table, owner);
    label_init_pal(hintText, table, owner);
    label_set_text(valueText, object->name);
    label_set_text(hintText, GetLocalizedString(0xAD2));
    widget_set_scale(hintText, 0.9f, 0.9f, 0.0f, 0.0f);
    label_set_text(buttonText, GetLocalizedString(0xB60));
    label_set_text(titleText, GetLocalizedString(0x1B61));
    label_set_text(infoText, GetLocalizedString(0xBE2));
    label_set_alignment(buttonText, 0);
    label_set_alignment(titleText, 0);
    label_set_alignment(infoText, 0);
    *widget_get_colors(buttonText) = color;
    *widget_get_colors(titleText) = color;
    *widget_get_colors(infoText) = color;
    *widget_get_colors(nameText) = color;
    *widget_get_colors(valueText) = color;
    *widget_get_colors(hintText) = color;
    *widget_get_colors(boxText) = 0x55F0C070;
    icon_init(cursor, table, owner);
    icon_set(cursor, 0xEAA2, 0);
    widget_set_scale(cursor, 32.0f, 32.0f, 0.0f, 0.0f);
    *widget_get_colors(cursor) = 0x60F0F0B0;
    sprite_set_image(boxText, g_ui->images, 0x5D);
    label_init_pal(countText1, g_info_panel_count_desc_first, object->pool);
    label_init_pal(countText2, g_info_panel_count_desc_second, object->pool);
    label_init_pal(countText3, g_info_panel_count_desc_third, object->pool);
    *widget_get_colors(countText1) = color;
    *widget_get_colors(countText2) = color;
    *widget_get_colors(countText3) = color;
    label_set_text(countText1, object->counter_texts);
    label_set_text(countText2, object->counter_texts[1]);
    label_set_text(countText3, object->counter_texts[2]);
    planet_screen_update_pal(object, 0);
}

extern void prompt_bar_update_pal(void *);
extern void prompt_bar_set_position(void *, float, float);
extern void widget_set_position(void *, float, float, float, float);
extern void planet_screen_place_counters_pal(void *);
extern int map_page_update_pal(int);
extern MapOverlay g_map_overlay_state;
extern char g_circle_menu_icon_data[];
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
    MapOverlay *state;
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
    state = &g_map_overlay_state;
    text_format_location_name(((UiPlanetScreen *)object)->name, state->level);
    text = g_menu_text_id_table[state->level * 2 + 1];
    if (text >= 0)
        label_set_text(label, GetLocalizedString(text));
    else
        label_set_text(label, g_circle_menu_icon_data);
    planet_screen_place_counters_pal(object);
    map_page_update_pal(0);
    return (flags >> 6) & 1;
}
