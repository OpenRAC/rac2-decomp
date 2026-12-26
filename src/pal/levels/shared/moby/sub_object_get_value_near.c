#include "common.h"
#include "game/ui.h"

/* Returns the selected index of the sub-object at +16. */
int sub_object_get_value_near_pal(char *object)
{
    return option_list_get_selected(object + 16);
}

