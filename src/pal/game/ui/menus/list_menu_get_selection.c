#include "common.h"
#include "structs/ui_pal.h"
#include "game/ui.h"

extern int small_list_menu_get_selected(char *);

/* Returns the selected index of the list menu (PAL). */
int small_list_menu_get_selected_pal(UiSmallListMenu *object) {
    return option_list_get_selected(&object->list);
}
