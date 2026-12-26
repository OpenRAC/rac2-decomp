#include "include_asm.h"
#include "names.h"

extern int option_list_get_selected(char *object);

/* Returns the selected index of the sub-object at +16. */
int sub_object_get_value_near_pal(char *object)
{
    return option_list_get_selected(object + 16);
}

