#include "common.h"
#include "structs/ui.h"





extern int item_list_get_selected(unsigned char *owner);


extern void item_list_reset(unsigned char *owner);

/* Target: func_003427B0 — identity function returning its first argument */
/* Disassembly: jr ra; move v0,a0 (MIPS delay slot) */
/* Compiled with: -O2 -G0 -ffunction-sections */

/* Returns the value it is given. */
unsigned long item_list_construct(unsigned long value)
{
  return value;
}


extern void *pool_alloc_cell(void *);
extern void *ui_use_cell(void *, void *);
extern void *memset(void *, int, int);
/* Sets up an empty menu list: allocates its position, and resets its counts, sizes and scroll state. */
void item_list_init(UiItemList *object, UiPool *argument)
{
    object->pool = argument;
    if (argument) {
        int *allocation = ui_use_cell((void *)16, pool_alloc_cell(argument));
        object->position = allocation;
        allocation[1] = 0;
        allocation[2] = 0;
        allocation[3] = 0;
        allocation[0] = 0;
    }
    memset(object->ids, 0, 0x64);
    object->count = 0;
    object->state = 0;
    object->scroll_offset = 0;
    object->selected = 0;
    object->icon_size = 16.0f;
    *(int *)&object->unk_08 = 0;
    object->first_visible = 0;
    object->last_visible = 0;
    object->frames = 0;
    object->row_height = 16.0f;
    object->backward = 0;
}


/* Returns the id of the entry the menu list has selected, or 0 when the list is empty. */
s32 item_list_get_selected(u8 *list) {
 if(((UiItemList *)list)->count!=0) return ((UiItemList *)list)->ids[*(s32 *)(list+0x14)];
 return 0;
}


/* The table of ids the engine accepts, at the boot's resident data. */
extern u8 g_item_owned_flags[] __attribute__((sda));

extern int item_list_update(void *owner, int flags);

/* Collects the ids of the list's entries the engine's table accepts into the
   owner's array at 0x28, then hands the owner to the walker with half the count. */
int item_list_fill(UiItemList *owner, char *list)
{
    s16 id;
    int i;

    owner->count = 0;
    for (i = 0; i < 25 && *(s16 *)(list + i * 10 + 6) >= 0; i++) {
        u8 *table = g_item_owned_flags;
        s32 *ids = (s32 *)owner->ids;

        id = *(s16 *)(list + i * 10 + 6);
        if (table[id] == 0) {
            continue;
        }
        if (owner->count < 25) {
            s32 *dst = ids + owner->count;
            *dst = id;
            owner->count += 1;
        }
    }
    owner->selected = owner->count / 2;
    return item_list_update(owner, 0);
}


/* lot11 -- measured bodies with sizes recorded in the catalogue. */


/* Sets the two spacing values of a menu list, the second being the row height. */
void item_list_set_spacing(UiItemList *list, f32 spacing, f32 rowHeight) { list->unk_08 = spacing; list->row_height = rowHeight; }

/* Measured target: byte-identical across all 27 levels. */
/* Sets the icon size of a menu list. */
void item_list_set_icon_size(UiItemList *list, f32 iconSize) { list->icon_size = iconSize; }

/* Sets the on-screen position of a menu list. */
void item_list_set_position(float **position, float x, float y) {
    (*position)[0] = x;
    (*position)[1] = y;
}

/* Measured target: byte-identical across all 27 levels. */
/* Clears a state value inside a menu list. */
void item_list_reset(u8 *list) { ((UiItemList *)list)->frames = 0; }

/* Measured target: byte-identical across all 27 levels. */
/* Returns how many entries the menu list holds. */
s32 item_list_get_count(UiItemList *list) { return list->count; }
