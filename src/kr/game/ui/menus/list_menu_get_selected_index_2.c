#include "common.h"
#include "structs/ui_kr.h"
#include "game/ui.h"

extern int list_menu_get_selected_index_kr(int);

extern int menu_get_word_60_kr(unsigned char *);

/* Returns the selected index of the list widget in the page. */
int list_menu_get_selected_index_kr(int owner)
{
    return menu_get_word_60_kr(&((UiListPage *)owner)->list);
}
