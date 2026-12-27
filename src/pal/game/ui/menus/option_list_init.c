#include "common.h"
#include "structs/ui_pal.h"
#include "game/ui.h"
#include "game/text.h"

extern char g_list_menu_attach_widget_defaults[];

/* Resets a list menu: clears the selection and count, stores the pool, allocates its position and sets default colors. (PAL) */
void option_list_init_pal(UiOptionList *menu, UiPool *items)
{
    int *cursorPos;
    menu->selected = 0;
    menu->count = 0;
    menu->pool = items;
    if (items) {
        cursorPos = ui_use_cell(16, pool_alloc_cell(items));
        menu->position = cursorPos;
        cursorPos[1] = 0; cursorPos[2] = 0; cursorPos[3] = 0; cursorPos[0] = 0;
    }
    label_init(&menu->label, g_list_menu_attach_widget_defaults, items);
    menu->selected_color = 0x70FFFEED;
    menu->normal_color = 0x80F0F0F0;
    menu->disabled_color = 0x80808080;
    menu->row_height = 32;
    menu->first_y = 0;
    menu->text_is_pointer = 0;
    menu->marks_selected = 0;
    menu->marked_row = -1;
}
