#include "common.h"
#include "structs/ui_pal.h"
#include "game/ui.h"

void option_list_set_row_places_pal(UiOptionList *menu, s32 first, s32 second) { menu->first_y = first; menu->row_height = second; }

/* Stores a word at offset 0xC8 of the menu. (PAL) */
void menu_set_field_c8_pal(UiOptionList *menu, unsigned int value)
{
  menu->marks_selected = value;
  return;
}

/* Sets the menu position (x, y) and clears the next two words. (PAL) */
void option_list_set_position_pal(UiOptionList *menu,f32 posX,f32 posY) {
 menu->position[0]=posX;
 menu->position[1]=posY;
 ((s32 *)menu->position)[2]=0;
 ((s32 *)menu->position)[3]=0;
}

/* Measured target: byte-identical across all 27 levels. */
void option_list_set_selected_pal(UiOptionList *menu, s32 index) { menu->selected = index; }

/* Measured target: byte-identical across all 27 levels. */
/* Stores a value in a menu field. */
void option_list_set_marked_row_pal(UiOptionList *menu, s32 value) { menu->marked_row = value; }

/* Measured target: byte-identical across all 27 levels. */
s32 option_list_get_selected_pal(UiOptionList *a0) { return a0->selected; }

/* Measured target: byte-identical across all 27 levels. */
/* Gives back how many entries a menu has. */
s32 option_list_get_count_pal(UiOptionList *menu) { return menu->count; }

/* Sets up the seven sprites and seven labels of a menu screen. */
char *choice_list_construct_pal(UiChoiceList *menu)
{
    char *label = menu->labels;
    int i;

    sprite_construct(&menu->back);
    sprite_construct(&menu->frame);
    sprite_construct(&menu->lines);
    sprite_construct(&menu->highlight);
    sprite_construct(&menu->border);
    sprite_construct(&menu->row_back);
    sprite_construct(&menu->row_frame);

    for (i = 6; i != -1; i--) {
        label_construct(label);
        label += 88;
    }
    return menu;
}

/* Measured target: byte-identical across all 27 levels. */
void choice_list_set_second_frame_pal(UiChoiceList *a0, s32 a1) { a0->shows_second_frame = a1; }

/* Measured target: byte-identical across all 27 levels. */
void choice_list_set_mode_pal(UiChoiceList *a0, s32 a1) { a0->mode = a1; }
