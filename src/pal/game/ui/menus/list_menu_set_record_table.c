#include "common.h"
#include "structs/ui_pal.h"

extern void option_list_set_rows(unsigned char *owner, float *records);

/* func_00342118 is in 00341C20-g8.c (it reaches small data through $gp). */

/* Stores a record table in the list menu and passes it to its list (PAL). */
void list_menu_set_record_table_pal(UiListMenu *owner, float *records)
{
    owner->rows = records;
    option_list_set_rows(&owner->list, records);
}

