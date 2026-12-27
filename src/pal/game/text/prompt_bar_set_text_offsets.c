#include "common.h"
#include "structs/ui_pal.h"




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

    sprite_construct(&object->back);
    sprite_construct(&object->inner);
    sprite_construct(&object->frame);
    block = object->marks;
    for (index = 2; index != -1; index--) {
        sprite_construct(block);
        block += 76;
    }
    label_construct(&object->title);
    label_construct(&object->left_hint);
    label_construct(&object->right_hint);
    icon_construct(&object->map);
    icon_construct(&object->arrow);
    return object;
}
