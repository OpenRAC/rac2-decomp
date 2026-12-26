#include "common.h"
#include "structs/ui_us2.h"

extern void option_list_set_rows(unsigned char *owner, float *records);

/* Sets the record table of a list menu and of its list. */
void small_list_menu_set_rows_us2(UiSmallListMenu *owner, float *records)
{
    option_list_set_rows(&owner->list, records);
    owner->rows = records;
}

