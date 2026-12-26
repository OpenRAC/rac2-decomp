#include "common.h"
#include "structs/ui_us2.h"
#include "game/ui.h"

/* list_menu_get_selected_index_us2, the USA v2.00 copy of list_menu_get_selected_index: the same C, where rename option_list_get_selected becomes menu_get_word_60_us2. */

extern int list_menu_get_selected_index_us2(int);

extern int menu_get_word_60_us2(unsigned char *);

/* Qwen draft (branch qwen/autonomy, 4419d477), checked by tools/check.py */
/* Returns the selected index of the list widget in the page. (USA v2.00) */
int list_menu_get_selected_index_us2(int owner)
{
    return menu_get_word_60_us2(&((UiListPage *)owner)->list);
}


/* Calls twelve sub-object handlers in sequence, each with the object base plus a fixed byte offset (8, 684, 744, 816, 888, 960, 1040, 1112, 1184, 1256, 1328, 1400), then returns the object pointer. */
