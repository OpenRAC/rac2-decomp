#include "common.h"
#include "structs/ui_us2.h"


/* Sets the position offsets of the prompt bar texts. */
void prompt_bar_set_text_offsets_us2(UiPromptBar *object, f32 first_x, f32 first_y, f32 second_x, f32 second_y, f32 third_x, f32 third_y) {
    object->first_text_offset[0] = first_x;
    object->first_text_offset[1] = first_y;
    object->second_text_offset[0] = second_x;
    object->second_text_offset[1] = second_y;
    object->third_text_offset[0] = third_x;
    object->third_text_offset[1] = third_y;
}

/* Sets the three prompt texts of the prompt bar. */
void prompt_bar_set_texts_us2(UiPromptBar *object, unsigned int first_text, unsigned int second_text, unsigned int third_text)
{
    label_set_text(&object->first_text, first_text);
    label_set_text(&object->third_text, second_text);
    label_set_text(&object->second_text, third_text);
}

/* Measured target: byte-identical across all 27 levels. */
void prompt_bar_set_spacing_us2(UiPromptBar *a0, f32 a1) { a0->spacing = a1; }

extern void *F8b17817c_FUN_003361A8(char *block);
extern char *F8b17817c_FUN_00336968(char *block);
extern void *F8b17817c_FUN_003366D0(char *block);

/* Destroys all the widgets of the map screen. */
char *map_screen_construct_us2(UiMapScreen *object)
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

