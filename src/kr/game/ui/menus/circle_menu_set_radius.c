#include "common.h"
#include "structs/ui_kr.h"
#include "game/ui.h"
#include "game/particles.h"
#include "game/text.h"
#include "structs/menu_vtable.h"

extern void label_draw_kr(struct UiLabel *label);

void circle_menu_set_radius_kr(UiCircleMenu *menu, f32 radius) { menu->radius = radius; }

/* lot6 -- measured bodies with sizes recorded in the catalogue. */
void circle_menu_set_entry_mode_kr(u8 *menu, s32 index, s32 mode) { menu += index * 4; *(s32 *)(menu + 0x1C8) = mode; }

/* Selects an entry in the circle menu if the number is within the entry count. */
void circle_menu_set_selection_kr(UiCircleMenu *menu, s32 index) { if (index < menu->count) menu->selected = index; }

/* Turns the circle menu on or off. */
void circle_menu_set_enabled_kr(UiCircleMenu *menu, s32 enabled) { menu->enabled = enabled; }

/* Destroys the prompt bar: its five text widgets and three sprites. */
void *prompt_bar_construct_kr(UiPromptBar *object)
{
	char *piece = (char *)object->buttons;
	int i;

	for (i = 4; i != -1; i--) {
		sprite_construct(piece);
		piece += 76;
	}
	label_construct(&object->first_text);
	label_construct(&object->second_text);
	label_construct(&object->third_text);
	return object;
}

void prompt_bar_set_texts_enabled_kr(UiPromptBar *bar, s32 enabled) { bar->texts_enabled = enabled; }

void prompt_bar_set_extras_enabled_kr(UiPromptBar *bar, s32 enabled) { bar->extras_enabled = enabled; }

/* Updates the prompt bar each frame: moves its widgets to the anchor position. */
void prompt_bar_update_kr(UiPromptBar *object) {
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

/* Draws the prompt bar: its sprites and the button prompt texts. */
void prompt_bar_draw_kr(UiPromptBar *object)
{
    char *slotRecord = (char *)object->buttons;
    char *slotVtable = (char *)&object->buttons[0].base.vtable;
    char *slotFlag = (char *)object->button_images;
    int i;

    for (i = 4; i >= 0; i--) {
        if (*(short *)slotFlag != 0) {
            MenuVtable *t = *(MenuVtable **)slotVtable;
            t->fn(slotRecord + t->n);
        }
        slotRecord += 76;
        slotVtable += 76;
        slotFlag += 2;
    }
    if (object->texts_enabled != 0) {
        label_draw_kr(&object->first_text);
        if (object->extras_enabled != 0) {
            if (object->unk_29C != 0)
                label_draw_kr(&object->third_text);
            if (object->unk_298 != 0)
                label_draw_kr(&object->second_text);
        }
    }
}
