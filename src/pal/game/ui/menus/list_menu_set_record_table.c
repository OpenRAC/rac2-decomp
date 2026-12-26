#include "common.h"
#include "structs/ui_pal.h"
#include "game/ui.h"


/* Stores a record table in the list menu and passes it to its list (PAL). */
void list_menu_set_record_table_pal(UiListMenu *owner, float *records)
{
    owner->rows = records;
    option_list_set_rows(&owner->list, records);
}
