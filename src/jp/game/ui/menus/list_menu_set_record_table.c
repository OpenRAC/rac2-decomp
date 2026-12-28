#include "common.h"
#include "structs/ui_kr.h"
#include "game/ui.h"

extern void option_list_set_rows_jp(void *menu, void *entries);

/* Sets the record table of a list menu. */
void list_menu_set_record_table_jp(UiListMenu *owner, float *records)
{
    owner->rows = records;
    option_list_set_rows_jp(&owner->list, records);
}
