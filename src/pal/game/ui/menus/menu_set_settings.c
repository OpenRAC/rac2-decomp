#include "common.h"
#include "structs/ui_pal.h"




void option_list_set_row_places_pal(UiOptionList *a0, s32 a1, s32 a2) { a0->first_y = a1; a0->row_height = a2; }

/* Stores a word at offset 0xC8 of the menu. (PAL) */
void menu_set_field_c8_pal(UiOptionList *menu, unsigned int value)
{
  menu->marks_selected = value;
  return;
}


/* Sets the menu position (x, y) and clears the next two words. (PAL) */
void option_list_set_position_pal(UiOptionList *menu,f32 x,f32 y) {
 (menu->position)[0]=x;
 (menu->position)[1]=y;
 ((s32 *)menu->position)[2]=0;
 ((s32 *)menu->position)[3]=0;
}

/* Measured target: byte-identical across all 27 levels. */
void option_list_set_selected_pal(UiOptionList *a0, s32 a1) { a0->selected = a1; }

/* Measured target: byte-identical across all 27 levels. */
void option_list_set_marked_row_pal(UiOptionList *a0, s32 a1) { a0->marked_row = a1; }

extern int option_list_get_selected(unsigned char *);

/* Measured target: byte-identical across all 27 levels. */
s32 option_list_get_selected_pal(UiOptionList *a0) { return a0->selected; }

/* Measured target: byte-identical across all 27 levels. */
s32 option_list_get_count_pal(UiOptionList *a0) { return a0->count; }


extern void *Faac80289_FUN_003361A8(char *p);
extern char *Faac80289_FUN_00336968(char *p);

/* Initializes the menu's seven widgets and seven text rows and returns the menu. (PAL) */
char *choice_list_construct_pal(UiChoiceList *menu)
{
    char *row = (char *)menu->labels;
    int i;

    Faac80289_FUN_003361A8(&menu->back);
    Faac80289_FUN_003361A8(&menu->frame);
    Faac80289_FUN_003361A8(&menu->lines);
    Faac80289_FUN_003361A8(&menu->highlight);
    Faac80289_FUN_003361A8(&menu->border);
    Faac80289_FUN_003361A8(&menu->row_back);
    Faac80289_FUN_003361A8(&menu->row_frame);

    for (i = 6; i != -1; i--) {
        Faac80289_FUN_00336968(row);
        row += 88;
    }
    return menu;
}

/* Measured target: byte-identical across all 27 levels. */
void choice_list_set_second_frame_pal(UiChoiceList *a0, s32 a1) { a0->shows_second_frame = a1; }

/* Measured target: byte-identical across all 27 levels. */
void choice_list_set_mode_pal(UiChoiceList *a0, s32 a1) { a0->mode = a1; }

