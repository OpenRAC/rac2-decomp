#include "common.h"
#include "enums/text_id_jp.h"
#include "structs/ui_kr.h"
#include "game/gameplay.h"
#include "game/ui.h"

extern void *GetLocalizedString(int string_id);

extern int sprintf(char *, const char *, ...);
extern unsigned int strlen(const char *);
extern char g_str_menu_title_format[];
extern char g_str_string_format[];
extern float g_menu_title_text_x_offset __attribute__((sda));
extern float g_menu_title_text_y_offset;

/* Builds the menu title text for the current mode, truncates it to fit and places its widget. */
void item_list_screen_update_title_jp(UiItemListScreen *object)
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
