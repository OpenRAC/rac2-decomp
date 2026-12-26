#include "common.h"
#include "structs/ui_pal.h"


/* func_00347F80 is built from 00345358-wrap.c. */


/* Sets the list menu's record table, counts its records (stopping at a non-positive first value or the table end),
   and resets the selection to 0 if it is now past the count. */
void option_list_set_rows_pal(UiOptionList *object,f32 *records) {
 f32 *records_end;
 object->rows=records;
 object->count=0;
 records_end=records+0x50;
 if(records[0]>0.0f) {
  do {
   records+=5;
   (object->count)++;
  } while(*records>0.0f && (s32)records<(s32)records_end);
 }
 if(object->selected>=object->count) object->selected=0;
}


/* func_US2_00348E70 is built from 00348E70-menu.c. */


/* func_00348138 is built from 00345358-menu.c. */

