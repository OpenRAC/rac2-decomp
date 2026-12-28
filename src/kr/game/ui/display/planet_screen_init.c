#include "common.h"
#include "enums/text_id_kr.h"
#include "structs/map_overlay.h"
#include "structs/ui_kr.h"
#include "game/particles.h"
#include "game/text.h"

extern int planet_screen_update_kr(UiPlanetScreen *, int);
extern char g_circle_menu_icon_data[];
extern void label_set_text(void *, void *);
extern int *ui_use_cell(int, int);
extern void prompt_bar_init_kr(void *, void *, void *);
extern void label_init_kr(void *, void *, void *);
extern void widget_set_scale(void *, float, float, float, float);
extern void label_set_alignment(void *, int);
extern unsigned int *widget_get_colors(void *);
extern void icon_set(void *, int, int);
extern int g_info_panel_prompt_ids[2] __attribute__((sda));
extern UiState *g_ui;
extern char g_info_panel_count_desc_header[], g_info_panel_count_desc_first[], g_info_panel_count_desc_second[], g_info_panel_count_desc_third[];

/* Builds the info panel: the prompt bar, the labels, the icon and the three count lines, then fills them in. */
void planet_screen_init_kr(UiPlanetScreen *object, UiPool *owner)
{
    int *allocation;
    UiLabel *buttonText;
    UiLabel *titleText;
    UiLabel *infoText;
    UiLabel *nameText;
    UiLabel *valueText;
    UiSprite *boxText;
    UiLabel *hintText;
    UiIcon *icon;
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
    icon = &object->icon;
    color = 0x80F0F0F0;
    prompt_bar_init_kr(&object->prompts, owner, g_info_panel_prompt_ids);
    table = g_circle_menu_icon_data;
    label_init_kr(buttonText, table, owner);
    label_init_kr(titleText, table, owner);
    countText1 = object->counters;
    countText2 = &object->counters[1];
    label_init_kr(infoText, table, owner);
    countText3 = &object->counters[2];
    label_init_kr(nameText, table, owner);
    label_init_kr(valueText, table, owner);
    sprite_init(boxText, table, owner);
    label_init_kr(hintText, table, owner);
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
    icon_init(icon, table, owner);
    icon_set(icon, 0xEAA2, 0);
    widget_set_scale(icon, 32.0f, 32.0f, 0.0f, 0.0f);
    *widget_get_colors(icon) = 0x60F0F0B0;
    sprite_set_image(boxText, g_ui->images, 0x5D);
    label_init_kr(countText1, g_info_panel_count_desc_first, object->pool);
    label_init_kr(countText2, g_info_panel_count_desc_second, object->pool);
    label_init_kr(countText3, g_info_panel_count_desc_third, object->pool);
    *widget_get_colors(countText1) = color;
    *widget_get_colors(countText2) = color;
    *widget_get_colors(countText3) = color;
    label_set_text(countText1, object->counter_texts);
    label_set_text(countText2, object->counter_texts[1]);
    label_set_text(countText3, object->counter_texts[2]);
    planet_screen_update_kr(object, 0);
}

