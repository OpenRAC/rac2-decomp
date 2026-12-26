#include "common.h"
#include "structs/ui_us2.h"

/* func_US2_0033F398, the USA v2.00 copy of func_0033E348: the same C, where rename func_00348128 becomes func_US2_00348E60. */

extern int list_menu_get_selected_index_us2(int);

extern int menu_get_word_60_us2(unsigned char *);

/* Qwen draft (branch qwen/autonomy, 4419d477), checked by tools/check.py */
/* Returns the selected index of the list widget in the page. (USA v2.00) */
int list_menu_get_selected_index_us2(int owner)
{
    return menu_get_word_60_us2(&((UiListPage *)owner)->list);
}

extern void prompt_bar_update(char *);
extern void prompt_bar_set_position(char *, float, float);
extern void prompt_bar_update(char *p);
extern void prompt_bar_set_position(char *p, float x, float y);

/* Calls twelve sub-object handlers in sequence, each with the object base plus a fixed byte offset (8, 684, 744, 816, 888, 960, 1040, 1112, 1184, 1256, 1328, 1400), then returns the object pointer. */
