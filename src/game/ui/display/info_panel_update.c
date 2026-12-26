#include "common.h"
#include "structs/ui.h"

/* The x offsets use small-data loads; incomplete SDA y declarations retain
 * the absolute macro loads without claiming an unmeasured array extent. */
extern void prompt_bar_update(void *);
extern void prompt_bar_set_position(void *, float, float);
extern void widget_set_position(void *, float, float, float, float);
extern char *text_format_location_name(char *, int);
extern char *GetLocalizedString(int);
extern void label_set_text(void *, void *);
extern void planet_screen_place_counters(void *);
extern int map_page_update(int);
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
/* Updates the info panel: moves every part into place and shows the text for the selected item. */
int planet_screen_update(UiPlanetScreen *object, int flags)
{
    UiPromptBar *child = &object->prompts;
    UiLabel *label = &object->name_label;
    char *state;
    int text;
    float x, y;

    prompt_bar_update(child);
    prompt_bar_set_position(child, (object->position)[0], (object->position)[1]);
    x = g_info_panel_offset_x_first + (object->position)[0];
    y = g_info_panel_offset_y_first[0] + (object->position)[1];
    widget_set_position(&object->back_hint, x, y, 0.0f, 0.0f);
    x = g_info_panel_offset_x_second + (object->position)[0];
    y = g_info_panel_offset_y_second[0] + (object->position)[1];
    widget_set_position(&object->title, x, y, 0.0f, 0.0f);
    x = g_info_panel_offset_x_third + (object->position)[0];
    y = g_info_panel_offset_y_third[0] + (object->position)[1];
    widget_set_position(&object->info, x, y, 0.0f, 0.0f);
    x = g_info_panel_offset_x_sixth + (object->position)[0];
    y = g_info_panel_offset_y_sixth[0] + (object->position)[1];
    widget_set_position(&object->icon, x, y, 0.0f, 0.0f);
    x = g_info_panel_offset_x_seventh + (object->position)[0];
    y = g_info_panel_offset_y_seventh[0] + (object->position)[1];
    widget_set_position(&object->box, x, y, 0.0f, 0.0f);
    x = g_info_panel_offset_x_fifth + (object->position)[0];
    y = g_info_panel_offset_y_fifth[0] + (object->position)[1];
    widget_set_position(label, x, y, 0.0f, 0.0f);
    x = g_info_panel_offset_x_fourth + (object->position)[0];
    y = g_info_panel_offset_y_fourth[0] + (object->position)[1];
    widget_set_position(&object->value, x, y, 0.0f, 0.0f);
    state = g_map_overlay_state;
    text_format_location_name(object->name, *(int *)(state + 0x230));
    text = g_menu_text_id_table[*(int *)(state + 0x230) * 2 + 1];
    if (text >= 0)
        label_set_text(label, GetLocalizedString(text));
    else
        label_set_text(label, g_circle_menu_icon_data);
    planet_screen_place_counters(object);
    map_page_update(0);
    return (flags >> 6) & 1;
}
