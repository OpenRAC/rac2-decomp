#include "common.h"
#include "game/ui.h"

/* Returns the selected index of the sub-object at +16. */
int small_list_menu_get_selected_l00_pal(char *p)
{
    return option_list_get_selected(p + 16);
}
