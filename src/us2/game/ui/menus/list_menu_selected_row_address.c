#include "include_asm.h"
#include "names.h"

extern int small_list_menu_get_selected(char *);

int list_menu_selected_row_address_us2(char *object) { int index = small_list_menu_get_selected(object); return *(int *)(object + 0xE8) + index * 20; }

