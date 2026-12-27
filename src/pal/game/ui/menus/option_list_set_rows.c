#include "common.h"
#include "structs/ui_pal.h"


/* Sets the list menu's record table, counts its records (stopping at a non-positive first value or the table end),
   and resets the selection to 0 if it is now past the count. */
void option_list_set_rows_pal(UiOptionList *object,f32 *entries) {
 f32 *end;
 object->rows=entries;
 object->count=0;
 end=entries+0x50;
 if(entries[0]>0.0f) {
  do {
   entries+=5;
   object->count++;
  } while(*entries>0.0f && (s32)entries<(s32)end);
 }
 if(object->selected>=object->count) object->selected=0;
}
