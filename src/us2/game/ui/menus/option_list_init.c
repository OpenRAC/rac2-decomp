#include "common.h"
#include "structs/ui_us2.h"
#include "game/text.h"
#include "game/ui.h"

extern void label_init_us2(void *, void *, void *);
extern char g_list_menu_attach_widget_defaults[];

/* option_list_init_us2, the USA v2.00 copy of option_list_init: the same C, where the fields move 0x10 on
   and the new field at 0x54 is cleared too. */
void option_list_init_us2(UiOptionList *menu, UiPool *items)
{
    int *cursorPos;
    menu->selected = 0;
    menu->count = 0;
    menu->pool = items;
    if (items) {
        cursorPos = ui_use_cell(16, pool_alloc_cell(items));
        menu->position = cursorPos;
        cursorPos[1] = 0; cursorPos[2] = 0; cursorPos[3] = 0; cursorPos[0] = 0;
    }
    label_init_us2(&menu->label, g_list_menu_attach_widget_defaults, items);
    menu->selected_color = 0x70FFFEED;
    menu->normal_color = 0x80F0F0F0;
    menu->disabled_color = 0x80808080;
    menu->row_height = 32;
    *(int *)((char *)menu + 0x54) = 0;
    menu->first_y = 0;
    menu->text_is_pointer = 0;
    menu->marks_selected = 0;
    menu->marked_row = -1;
}

extern u8 g_item_owned_flags[] __attribute__((section(".sdata")));
extern u8 g_weapon_mods_owned[] __attribute__((section(".sdata")));

/* Sets the list menu's record table, counts its records (stopping at a non-positive first value or the table end),
   and resets the selection to 0 if it is now past the count. */
void option_list_set_rows_us2(UiOptionList *object,f32 *entries) {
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

void menu_set_words_b8_bc_us2(UiOptionList *a0, s32 a1, s32 a2) { a0->first_y = a1; a0->row_height = a2; }

/* Sets the menu position pair (x, y) and clears the two words after it. */
void option_list_set_position_us2(UiOptionList *object,f32 x,f32 y) {
 object->position[0]=x;
 object->position[1]=y;
 ((s32 *)object->position)[2]=0;
 ((s32 *)object->position)[3]=0;
}

/* Destroys the seven labels and seven rows of a menu page and returns it. */
char *menu_page_destruct_us2(UiChoiceList *page)
{
    char *row = (char *)page->labels;
    int i;

    sprite_construct(&page->back);
    sprite_construct(&page->frame);
    sprite_construct(&page->lines);
    sprite_construct(&page->highlight);
    sprite_construct(&page->border);
    sprite_construct(&page->row_back);
    sprite_construct(&page->row_frame);

    for (i = 6; i != -1; i--) {
        label_construct(row);
        row += 88;
    }
    return page;
}
