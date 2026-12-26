#include "common.h"
#include "structs/ui_pal.h"


#ifndef RAC2_T_ENTRY_F624A0727
#define RAC2_T_ENTRY_F624A0727
#endif


extern void *F8b17817c_FUN_003361A8(char *block);

extern char *F8b17817c_FUN_00336968(char *block);

extern void *F8b17817c_FUN_003366D0(char *block);


/* Sets where the three text labels sit relative to the bar position. */
void prompt_bar_set_text_offsets_pal(UiPromptBar *bar, f32 textAX, f32 textAY, f32 textBX, f32 textBY, f32 textCX, f32 textCY) {
    bar->first_text_offset[0] = textAX;
    bar->first_text_offset[1] = textAY;
    bar->second_text_offset[0] = textBX;
    bar->second_text_offset[1] = textBY;
    bar->third_text_offset[0] = textCX;
    bar->third_text_offset[1] = textCY;
}

/* Sets the three text strings shown on the button prompt bar. */
void prompt_bar_set_texts_pal(UiPromptBar *object, unsigned int textA, unsigned int textB, unsigned int textC)
{
    label_set_text(&object->first_text, textA);
    label_set_text(&object->third_text, textB);
    label_set_text(&object->second_text, textC);
}

/* Measured target: byte-identical across all 27 levels. */
/* Sets the spacing value used when the button prompt icons are placed. */
void prompt_bar_set_spacing_pal(UiPromptBar *bar, f32 spacing) { bar->spacing = spacing; }


/* Cleans up all pictures and texts of the map screen and gives the screen back. */
char *map_screen_construct_pal(UiMapScreen *object)
{
    int index;
    char *block;

    F8b17817c_FUN_003361A8(&object->back);
    F8b17817c_FUN_003361A8(&object->inner);
    F8b17817c_FUN_003361A8(&object->frame);
    block = object->marks;
    for (index = 2; index != -1; index--) {
        F8b17817c_FUN_003361A8(block);
        block += 76;
    }
    F8b17817c_FUN_00336968(&object->title);
    F8b17817c_FUN_00336968(&object->left_hint);
    F8b17817c_FUN_00336968(&object->right_hint);
    F8b17817c_FUN_003366D0(&object->map);
    F8b17817c_FUN_003366D0(&object->arrow);
    return object;
}


/* func_0033B170 is matched in 0033AE20-g8.c (-G8 small data). */

/* func_0033B540 is matched in 0033AE20-g8.c (-G8 small data). */


