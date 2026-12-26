#include "common.h"
#include "structs/ui_pal.h"

extern int small_list_menu_get_selected(char *);
extern int option_list_get_selected(void *);

/* Returns the selected index of the list menu (PAL). */
int small_list_menu_get_selected_pal(UiSmallListMenu *object) {
    return option_list_get_selected(&object->list);
}
