#include "common.h"
#include "structs/ui_pal.h"

/* func_PAL_003402F0, the PAL copy of func_0033E348: the same C, where rename func_00348128 becomes func_PAL_0034A2F0. */

extern int list_menu_get_selected_index_pal(int);

extern int option_list_get_selected_pal(unsigned char *);

/* Qwen draft (branch qwen/autonomy, 4419d477), checked by tools/check.py */
int list_menu_get_selected_index_pal(int owner)
{
    return option_list_get_selected_pal(&((UiListPage *)owner)->list);
}

extern void prompt_bar_update(char *);
extern void prompt_bar_set_position(char *, float, float);
extern void prompt_bar_update(char *p);
extern void prompt_bar_set_position(char *p, float x, float y);

/* Calls twelve sub-object handlers in sequence, each with the object base plus a fixed byte offset (8, 684, 744, 816, 888, 960, 1040, 1112, 1184, 1256, 1328, 1400), then returns the object pointer. */
