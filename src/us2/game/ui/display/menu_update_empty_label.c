#include "common.h"
#include "structs/ui_us2.h"

extern int item_list_get_count(u8 *);
extern void widget_set_visible(u8 *, int);
extern void widget_set_position(void *, float, float, float, float);
extern float g_menu_empty_label_y_offset;
extern float g_menu_empty_label_x_offset __attribute__((sda));

/* Hides the empty-list label when the list has entries, otherwise places it next to the menu (USA v2.00 item_list_screen_update_empty_label). */
void item_list_screen_update_empty_label_us2(UiItemListScreen *menu) {
    if (item_list_get_count(&menu->list) == 0) {
        widget_set_visible(&menu->text_label, 0);
    } else {
        int *position = (int *)menu->position;
        widget_set_position(&menu->text_label, g_menu_empty_label_x_offset + *(float *)position,
                      g_menu_empty_label_y_offset + *(float *)((u8 *)position + 4), 0.0f, 0.0f);
    }
}

extern char *GetLocalizedString(int);
extern int sprintf(char *, const char *, ...);
extern unsigned int func_001157AC(const char *);
extern char *strncpy(void *, int, int);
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
        sprintf(buffer, g_str_menu_title_format, GetLocalizedString(0x2BE7), GetLocalizedString(0x2BEB));
        break;
    case 2:
        sprintf(buffer, g_str_menu_title_format, GetLocalizedString(0x2BEA), GetLocalizedString(0x2BEB));
        break;
    case 1:
        sprintf(buffer, g_str_menu_title_format, GetLocalizedString(0x2BE8), GetLocalizedString(0x2BEB));
        break;
    }
    if (func_001157AC(buffer) >= 49)
        sprintf(object->title, g_str_string_format, GetLocalizedString(0));
    else
        strncpy(object->title, (int)buffer, 49);
    position = object->position;
    widget_set_position(&object->title_label, g_menu_title_text_x_offset + position[0], g_menu_title_text_y_offset + position[1], 0.0f, 0.0f);
}
