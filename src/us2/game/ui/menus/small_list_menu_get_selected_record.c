#include "common.h"
#include "game/ui.h"


int small_list_menu_get_selected_record_us2(char *object) { int index = small_list_menu_get_selected(object); return *(int *)(object + 0xE8) + index * 20; }
