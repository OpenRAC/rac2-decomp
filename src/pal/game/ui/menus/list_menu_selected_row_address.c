#include "common.h"
#include "structs/ui_pal.h"

extern int small_list_menu_get_selected(char *);

int list_menu_selected_row_address_pal(char *object) { int index = small_list_menu_get_selected(object); return *(int *)(object + 0xE8) + index * 20; }

extern void option_list_set_rows(unsigned char *owner, float *records);

/* Gives the list menu a new table of records and keeps it (PAL). */
void small_list_menu_set_rows_pal(UiSmallListMenu *owner, float *records)
{
    option_list_set_rows(&owner->list, records);
    owner->rows = records;
}

extern void *option_list_update(char *, int);
extern void option_list_set_position(char *, float, float);

/* Selects an entry of the list menu and moves the list to the menu position (PAL). */
int small_list_menu_set_selected_pal(UiSmallListMenu *object, int selection)
{
    UiOptionList *child = &object->list;
    option_list_update(child, selection);
    option_list_set_position(child, (object->position)[0], (object->position)[1]);
    return 0;
}

