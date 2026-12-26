#include "common.h"
#include "structs/ui_pal.h"
#include "game/ui.h"

/* list_menu_get_selected_index_pal, the PAL copy of list_menu_get_selected_index: the same C, where rename option_list_get_selected becomes option_list_get_selected_pal. */

extern int list_menu_get_selected_index_pal(int);

extern int option_list_get_selected_pal(unsigned char *);

/* Qwen draft (branch qwen/autonomy, 4419d477), checked by tools/check.py */
int list_menu_get_selected_index_pal(int owner)
{
    return option_list_get_selected_pal(&((UiListPage *)owner)->list);
}


/* Calls twelve sub-object handlers in sequence, each with the object base plus a fixed byte offset (8, 684, 744, 816, 888, 960, 1040, 1112, 1184, 1256, 1328, 1400), then returns the object pointer. */
