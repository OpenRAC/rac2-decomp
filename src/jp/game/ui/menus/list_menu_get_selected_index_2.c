#include "common.h"
#include "structs/ui_kr.h"
#include "game/ui.h"

extern int list_menu_get_selected_index_jp(int);

extern int menu_get_word_60_jp(unsigned char *);

/* Returns the selected index of the list widget in the page. */
int list_menu_get_selected_index_jp(int owner)
{
    return menu_get_word_60_jp(&((UiListPage *)owner)->list);
}
