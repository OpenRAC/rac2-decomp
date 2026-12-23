#include "include_asm.h"
#include "names.h"

extern int list_menu_get_selection(char *);
/* Returns the address of the selected 20-byte record in the list's table. */
int small_list_menu_get_selected_record(char *menu) { int index = list_menu_get_selection(menu); return *(int *)(menu + 0xD8) + index * 20; }
