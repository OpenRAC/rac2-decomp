#include "common.h"
#include "structs/ui_us2.h"
#include "game/ui.h"


/* Sets the record table of a list menu. */
void list_menu_set_record_table_us2(UiListMenu *owner, float *records)
{
    owner->rows = records;
    option_list_set_rows(&owner->list, records);
}
