#include "common.h"
#include "enums/text_id_pal.h"
#include "structs/map_overlay.h"
#include "structs/ui_pal.h"
#include "game/particles.h"
#include "game/text.h"

extern int planet_screen_update_jp(UiPlanetScreen *, int);
extern char g_circle_menu_icon_data[];
extern void label_set_text(void *, void *);
extern int *ui_use_cell(int, int);
extern void prompt_bar_init_jp(void *, void *, void *);
extern void label_init_jp(void *, void *, void *);
extern void widget_set_scale(void *, float, float, float, float);
extern void label_set_alignment(void *, int);
extern unsigned int *widget_get_colors(void *);
extern void icon_set(void *, int, int);
extern int g_info_panel_prompt_ids[2] __attribute__((sda));
extern UiState *g_ui;
extern char g_info_panel_count_desc_header[], g_info_panel_count_desc_first[], g_info_panel_count_desc_second[], g_info_panel_count_desc_third[];

/* Sets up the info panel: prompt bar, labels, location name and the three save counters. */
void planet_screen_init_jp(UiPlanetScreen *object, UiPool *owner)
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
    prompt_bar_init_jp(&object->prompts, owner, g_info_panel_prompt_ids);
    table = g_circle_menu_icon_data;
    label_init_jp(buttonText, table, owner);
    label_init_jp(titleText, table, owner);
    countText1 = object->counters;
    countText2 = &object->counters[1];
    label_init_jp(infoText, table, owner);
    countText3 = &object->counters[2];
    label_init_jp(nameText, table, owner);
    label_init_jp(valueText, table, owner);
    sprite_init(boxText, table, owner);
    label_init_jp(hintText, table, owner);
    label_set_text(valueText, object->name);
    label_set_text(hintText, GetLocalizedString(TEXT_PLATINUM_BOLT));
    widget_set_scale(hintText, 0.9f, 0.9f, 0.0f, 0.0f);
    label_set_text(buttonText, GetLocalizedString(TEXT_EXIT));
    label_set_text(titleText, GetLocalizedString(TEXT_PLAY_MOVIE));
    label_set_text(infoText, GetLocalizedString(TEXT_BLAST_OFF));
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
    label_init_jp(countText1, g_info_panel_count_desc_first, object->pool);
    label_init_jp(countText2, g_info_panel_count_desc_second, object->pool);
    label_init_jp(countText3, g_info_panel_count_desc_third, object->pool);
    *widget_get_colors(countText1) = color;
    *widget_get_colors(countText2) = color;
    *widget_get_colors(countText3) = color;
    label_set_text(countText1, object->counter_texts);
    label_set_text(countText2, object->counter_texts[1]);
    label_set_text(countText3, object->counter_texts[2]);
    planet_screen_update_jp(object, 0);
}

extern void prompt_bar_set_position(void *, float, float);
extern void widget_set_position(void *, float, float, float, float);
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
