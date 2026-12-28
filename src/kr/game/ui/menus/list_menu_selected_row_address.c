#include "common.h"
#include "game/ui.h"

int list_menu_selected_row_address_kr(char *object) { int index = small_list_menu_get_selected(object); return *(int *)(object + 0xE8) + index * 20; }
