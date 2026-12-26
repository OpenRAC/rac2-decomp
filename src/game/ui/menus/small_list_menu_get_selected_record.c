#include "common.h"
#include "structs/ui.h"

extern int small_list_menu_get_selected(char *);
/* Returns the address of the selected 20-byte record in the list's table. */
int small_list_menu_get_selected_record(UiSmallListMenu *menu) { int index = small_list_menu_get_selected(menu); return (int)menu->rows + index * 20; }
