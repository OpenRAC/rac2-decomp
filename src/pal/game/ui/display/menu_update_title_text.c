#include "common.h"
#include "structs/ui_pal.h"


extern void widget_set_visible(u8 *, int);
extern void widget_set_position(void *, float, float, float, float);
extern char *GetLocalizedString(int);
extern int sprintf(char *, const char *, ...);
extern unsigned int func_001157AC(const char *);
extern char *strncpy(void *, int, int);
extern char g_str_string_format[];
extern float g_menu_title_text_x_offset __attribute__((sda));
extern float g_menu_title_text_y_offset;

/* func_PAL_003456B0, the PAL copy of func_00343638: the same C, where the selector field moves, the
   text ids change and each case formats one string through D_001ADBC8 instead of two. */
void item_list_screen_update_title_pal(UiItemListScreen *object)
{
    char buffer[256];
    float *position;
    widget_set_visible(&object->title_label, 1);
    switch (object->title_mode) {
    case 0:
        sprintf(buffer, g_str_string_format, GetLocalizedString(0xB62));
        break;
    case 2:
        sprintf(buffer, g_str_string_format, GetLocalizedString(0xB65));
        break;
    case 1:
        sprintf(buffer, g_str_string_format, GetLocalizedString(0xB63));
        break;
    }
    if (func_001157AC(buffer) >= 49)
        sprintf(object->title, g_str_string_format, GetLocalizedString(0));
    else
        strncpy(object->title, (int)buffer, 49);
    position = object->position;
    widget_set_position(&object->title_label, g_menu_title_text_x_offset + position[0], g_menu_title_text_y_offset + position[1], 0.0f, 0.0f);
}
