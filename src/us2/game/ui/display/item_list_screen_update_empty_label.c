#include "common.h"
#include "enums/text_id_us2.h"
#include "structs/ui_us2.h"
#include "game/gameplay.h"
#include "game/ui.h"

extern void *GetLocalizedString(int string_id);

extern float g_menu_empty_label_y_offset;
extern float g_menu_empty_label_x_offset __attribute__((sda));

/* Hides the empty-list label when the list has entries, otherwise places it next to the menu (USA v2.00 item_list_screen_update_empty_label). */
void item_list_screen_update_empty_label_us2(UiItemListScreen *menu) {
    if (item_list_get_count(&menu->list) == 0) {
        widget_set_visible(&menu->text_label, 0);
    } else {
        UiItemList *position = (UiItemList *)((int *)menu->position);
        widget_set_position(&menu->text_label, g_menu_empty_label_x_offset + *(float *)&position->position,
                      g_menu_empty_label_y_offset + position->icon_size, 0.0f, 0.0f);
    }
}

extern int sprintf(char *, const char *, ...);
extern unsigned int strlen(const char *);
extern char g_str_menu_title_format[];
extern char g_str_string_format[];
extern float g_menu_title_text_x_offset __attribute__((sda));
extern float g_menu_title_text_y_offset;

/* Builds the menu title text for the current mode, truncates it to fit and places its widget (USA v2.00 item_list_screen_update_title). */
void item_list_screen_update_title_us2(UiItemListScreen *object)
{
    char buffer[256];
    float *position;
    widget_set_visible(&object->title_label, 1);
    switch (object->title_mode) {
    case 0:
        sprintf(buffer, g_str_menu_title_format, GetLocalizedString(TEXT_WEAPONS), GetLocalizedString(TEXT_HELP));
        break;
    case 2:
        sprintf(buffer, g_str_menu_title_format, GetLocalizedString(TEXT_ITEMS), GetLocalizedString(TEXT_HELP));
        break;
    case 1:
        sprintf(buffer, g_str_menu_title_format, GetLocalizedString(TEXT_GADGETS), GetLocalizedString(TEXT_HELP));
        break;
    }
    if (strlen(buffer) >= 49)
        sprintf(object->title, g_str_string_format, GetLocalizedString(0));
    else
        strncpy(object->title, (int)buffer, 49);
    position = object->position;
    widget_set_position(&object->title_label, g_menu_title_text_x_offset + position[0], g_menu_title_text_y_offset + position[1], 0.0f, 0.0f);
}
