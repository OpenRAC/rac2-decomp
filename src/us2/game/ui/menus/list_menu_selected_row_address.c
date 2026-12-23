#include "include_asm.h"
#include "names.h"

extern int list_menu_get_selection(char *);

int list_menu_selected_row_address_us2(char *object) { int index = list_menu_get_selection(object); return *(int *)(object + 0xE8) + index * 20; }

