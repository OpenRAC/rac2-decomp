#include "common.h"
#include "structs/ui_us2.h"

extern void *pool_alloc_cell(void *);
extern void *ui_use_cell(int, int);
extern void label_init_us2(void *, void *, void *);
extern char g_list_menu_attach_widget_defaults[];

/* func_US2_00348BF8, the USA v2.00 copy of func_00347EC8: the same C, where the fields move 0x10 on
   and the new field at 0x54 is cleared too. */
void option_list_init_us2(UiOptionList *object, UiPool *data)
{
    int *position;
    object->selected = 0;
    object->count = 0;
    object->pool = data;
    if (data) {
        position = ui_use_cell(16, pool_alloc_cell(data));
        object->position = position;
        position[1] = 0; position[2] = 0; position[3] = 0; position[0] = 0;
    }
    label_init_us2(&object->label, g_list_menu_attach_widget_defaults, data);
    object->selected_color = 0x70FFFEED;
    object->normal_color = 0x80F0F0F0;
    object->disabled_color = 0x80808080;
    object->row_height = 32;
    *(int *)((char *)object + 0x54) = 0;
    object->first_y = 0;
    object->text_is_pointer = 0;
    object->marks_selected = 0;
    object->marked_row = -1;
}


extern void option_list_set_rows(unsigned char *owner, float *records);
extern u8 g_item_owned_flags[] __attribute__((section(".sdata")));
extern u8 g_movie_seen_flags[] __attribute__((section(".sdata")));

/* func_00347F80 is built from 00345358-wrap.c. */


/* Sets the list menu's record table, counts its records (stopping at a non-positive first value or the table end),
   and resets the selection to 0 if it is now past the count. */
void option_list_set_rows_us2(UiOptionList *object,f32 *records) {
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


void menu_set_words_b8_bc_us2(UiOptionList *a0, s32 a1, s32 a2) { a0->first_y = a1; a0->row_height = a2; }



/* Sets the menu position pair (x, y) and clears the two words after it. */
void option_list_set_position_us2(UiOptionList *object,f32 x,f32 y) {
 (object->position)[0]=x;
 (object->position)[1]=y;
 ((s32 *)object->position)[2]=0;
 ((s32 *)object->position)[3]=0;
}






/* func_US2_00348E70 is built from 00348E70-menu.c. */

extern void *Faac80289_FUN_003361A8(char *p);
extern char *Faac80289_FUN_00336968(char *p);

/* func_00348138 is built from 00345358-menu.c. */

/* Destroys the seven labels and seven rows of a menu page and returns it. */
char *menu_page_destruct_us2(UiChoiceList *page)
{
    char *row = (char *)page->labels;
    int i;

    Faac80289_FUN_003361A8(&page->back);
    Faac80289_FUN_003361A8(&page->frame);
    Faac80289_FUN_003361A8(&page->lines);
    Faac80289_FUN_003361A8(&page->highlight);
    Faac80289_FUN_003361A8(&page->border);
    Faac80289_FUN_003361A8(&page->row_back);
    Faac80289_FUN_003361A8(&page->row_frame);

    for (i = 6; i != -1; i--) {
        Faac80289_FUN_00336968(row);
        row += 88;
    }
    return page;
}



