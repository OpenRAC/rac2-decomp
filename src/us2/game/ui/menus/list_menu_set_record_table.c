#include "common.h"
#include "structs/ui_us2.h"

extern void option_list_set_rows(unsigned char *owner, float *records);

/* func_00342118 is in 00341C20-g8.c (it reaches small data through $gp). */

/* Sets the record table of a list menu. */
void list_menu_set_record_table_us2(UiListMenu *owner, float *records)
{
    owner->rows = records;
    option_list_set_rows(&owner->list, records);
}

