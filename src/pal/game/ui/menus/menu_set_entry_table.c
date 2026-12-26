#include "common.h"
#include "structs/ui_pal.h"

extern void option_list_set_rows(unsigned char *owner, float *records);
extern u8 g_item_owned_flags[] __attribute__((section(".sdata")));
extern u8 g_movie_seen_flags[] __attribute__((section(".sdata")));

/* func_00347F80 is built from 00345358-wrap.c. */


/* Stores the entry table and counts its entries (until a non-positive first float), wrapping the selection if it is out of range. (PAL) */
void option_list_set_rows_pal(UiOptionList *menu,f32 *records) {
 f32 *end;
 menu->rows=records;
 menu->count=0;
 end=records+0x50;
 if(records[0]>0.0f) {
  do {
   records+=5;
   (menu->count)++;
  } while(*records>0.0f && (s32)records<(s32)end);
 }
 if(menu->selected>=menu->count) menu->selected=0;
}
