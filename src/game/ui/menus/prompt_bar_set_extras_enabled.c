#include "common.h"
#include "structs/ui.h"
#include "game/gameplay.h"
#include "game/particles.h"

extern void label_draw(char *target);

typedef struct { char pad[8]; short n; void (*fn)(char *); } ENTRY;




/* Measured target: byte-identical across all 27 levels. */
/* Turns the extra labels of the button prompt bar on or off. */
void prompt_bar_set_extras_enabled(UiPromptBar *bar, s32 enabled) { bar->extras_enabled = enabled; }

extern void widget_set_position(void *, float, float, float, float);

/* Moves the icons and text of the button prompt bar to the bar position each frame. */
void prompt_bar_update(UiPromptBar *object) {
    char *slotRecord = (char *)object->buttons;
    char *slotFlag = (char *)object->button_images;
    int i;
    for (i = 4; i >= 0; i--) {
        if (*(short *)slotFlag != 0) {
            float *position = object->position;
            widget_set_position(slotRecord, position[0], position[1], 0.0f, 0.0f);
            sprite_set_frame(slotRecord, object->spacing);
        }
        slotRecord += 76;
        slotFlag += 2;
    }
    if (object->texts_enabled != 0) {
        widget_set_position(&object->first_text, object->position[0] + object->first_text_offset[0], object->position[1] + object->first_text_offset[1], 0.0f, 0.0f);
        widget_set_position(&object->third_text, object->position[0] + object->second_text_offset[0], object->position[1] + object->second_text_offset[1], 0.0f, 0.0f);
        widget_set_position(&object->second_text, object->position[0] + object->third_text_offset[0], object->position[1] + object->third_text_offset[1], 0.0f, 0.0f);
    }
}

/* Draws the icons and text of the button prompt bar. */
void prompt_bar_draw(UiPromptBar *object)
{
    char *slotRecord = (char *)object->buttons;
    char *slotVtable = (char *)&object->buttons[0].base.vtable;
    char *slotFlag = (char *)object->button_images;
    int i;

    for (i = 4; i >= 0; i--) {
        if (*(short *)slotFlag != 0) {
            ENTRY *vtable = *(ENTRY **)slotVtable;
            vtable->fn(slotRecord + vtable->n);
        }
        slotRecord += 76;
        slotVtable += 76;
        slotFlag += 2;
    }
    if (object->texts_enabled != 0) {
        label_draw(&object->first_text);
        if (object->extras_enabled != 0) {
            if (object->unk_29C != 0)
                label_draw(&object->third_text);
            if (object->unk_298 != 0)
                label_draw(&object->second_text);
        }
    }
}

/* Sets the x and y position of a menu. */
void prompt_bar_set_position(float **position, float x, float y) {
    (*position)[0] = x;
    (*position)[1] = y;
}

/* Sets where the three text labels sit relative to the bar position. */
void prompt_bar_set_text_offsets(UiPromptBar *bar, f32 textAX, f32 textAY, f32 textBX, f32 textBY, f32 textCX, f32 textCY) {
    bar->first_text_offset[0] = textAX;
    bar->first_text_offset[1] = textAY;
    bar->second_text_offset[0] = textBX;
    bar->second_text_offset[1] = textBY;
    bar->third_text_offset[0] = textCX;
    bar->third_text_offset[1] = textCY;
}

/* Sets the three text strings shown on the button prompt bar. */
void prompt_bar_set_texts(UiPromptBar *object, unsigned int textA, unsigned int textB, unsigned int textC)
{
    label_set_text(&object->first_text, textA);
    label_set_text(&object->third_text, textB);
    label_set_text(&object->second_text, textC);
}

/* Measured target: byte-identical across all 27 levels. */
/* Sets the spacing value used when the button prompt icons are placed. */
void prompt_bar_set_spacing(UiPromptBar *bar, f32 spacing) { bar->spacing = spacing; }

/* Cleans up all pictures and texts of the map screen and gives the screen back. */
char *map_screen_construct(UiMapScreen *object)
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

/* Cleans up the button prompt bar inside this menu and gives the menu back. */
char *progressive_scan_screen_construct(UiToggleScreen *object)
{
    prompt_bar_construct(&object->prompts);
    return object;
}
