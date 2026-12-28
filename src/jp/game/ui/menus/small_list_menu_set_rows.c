#include "common.h"
#include "structs/ui_kr.h"
#include "game/ui.h"

extern void option_list_set_rows_jp(void *menu, void *entries);

/* Sets the record table of a list menu and of its list. */
void small_list_menu_set_rows_jp(UiSmallListMenu *owner, float *records)
{
    option_list_set_rows_jp(&owner->list, records);
    owner->rows = records;
}
