#include "common.h"
#include "structs/ui_pal.h"


/* Sets the offsets of the prompt bar's three texts from its anchor. */
void prompt_bar_set_text_offsets_pal(UiPromptBar *bar, f32 first_x, f32 first_y, f32 second_x, f32 second_y, f32 third_x, f32 third_y) {
    bar->first_text_offset[0] = first_x;
    bar->first_text_offset[1] = first_y;
    bar->second_text_offset[0] = second_x;
    bar->second_text_offset[1] = second_y;
    bar->third_text_offset[0] = third_x;
    bar->third_text_offset[1] = third_y;
}

/* Sets the strings of the prompt bar's three texts. */
void prompt_bar_set_texts_pal(UiPromptBar *object, unsigned int first_text, unsigned int second_text, unsigned int third_text)
{
    label_set_text(&object->first_text, first_text);
    label_set_text(&object->third_text, second_text);
    label_set_text(&object->second_text, third_text);
}

/* Measured target: byte-identical across all 27 levels. */
void prompt_bar_set_spacing_pal(UiPromptBar *a0, f32 a1) { a0->spacing = a1; }

extern void *F8b17817c_FUN_003361A8(char *block);
extern char *F8b17817c_FUN_00336968(char *block);
extern void *F8b17817c_FUN_003366D0(char *block);

/* Destroys the map screen's sprites and texts and returns the screen. */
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

