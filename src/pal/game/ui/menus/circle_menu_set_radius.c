#include "common.h"
#include "structs/ui_pal.h"
#include "game/ui.h"
#include "game/particles.h"
#include "game/text.h"

/* Measured target: byte-identical across all 27 levels. */
void circle_menu_set_radius_pal(UiCircleMenu *menu, f32 radius) { menu->radius = radius; }

/* lot6 -- measured bodies with sizes recorded in the catalogue. */
void circle_menu_set_entry_mode_pal(u8 *menu, s32 a1, s32 mode) { menu += a1 * 4; *(s32 *)(menu + 0x1C8) = mode; }

/* writes the value if it is below the maximum; byte-identical across all 27 levels. */
/* Selects an entry in the circle menu if the number is within the entry count. */
void circle_menu_set_selection_pal(UiCircleMenu *menu, s32 index) { if (index < menu->count) menu->selected = index; }

/* Measured target: byte-identical across all 27 levels. */
/* Turns the circle menu on or off. */
void circle_menu_set_enabled_pal(UiCircleMenu *menu, s32 enabled) { menu->enabled = enabled; }

/* Destroys the prompt bar's five sprites and three texts and returns the bar. */
void *prompt_bar_construct_pal(UiPromptBar *bar)
{
	char *piece = (char *)((UiPromptBar *)bar)->buttons;
	int i;

	for (i = 4; i != -1; i--) {
		sprite_construct(piece);
		piece += 76;
	}
	label_construct(&((UiPromptBar *)bar)->first_text);
	label_construct(&((UiPromptBar *)bar)->second_text);
	label_construct(&((UiPromptBar *)bar)->third_text);
	return bar;
}

/* Measured target: byte-identical across all 27 levels. */
void prompt_bar_set_texts_enabled_pal(UiPromptBar *bar, s32 enabled) { bar->texts_enabled = enabled; }

/* Measured target: byte-identical across all 27 levels. */
void prompt_bar_set_extras_enabled_pal(UiPromptBar *bar, s32 enabled) { bar->extras_enabled = enabled; }

/* Moves each shown button sprite to the bar's anchor and, when texts are enabled, places the three texts at their offsets. */
void prompt_bar_update_pal(UiPromptBar *object) {
    char *sprite = (char *)object->buttons;
    char *flags = (char *)object->button_images;
    int i;
    for (i = 4; i >= 0; i--) {
        if (*(short *)flags != 0) {
            float *position = object->position;
            widget_set_position(sprite, position[0], position[1], 0.0f, 0.0f);
            sprite_set_frame(sprite, object->spacing);
        }
        sprite += 76;
        flags += 2;
    }
    if (object->texts_enabled != 0) {
        widget_set_position(&object->first_text, object->position[0] + object->first_text_offset[0], object->position[1] + object->first_text_offset[1], 0.0f, 0.0f);
        widget_set_position(&object->third_text, object->position[0] + object->second_text_offset[0], object->position[1] + object->second_text_offset[1], 0.0f, 0.0f);
        widget_set_position(&object->second_text, object->position[0] + object->third_text_offset[0], object->position[1] + object->third_text_offset[1], 0.0f, 0.0f);
    }
}

typedef struct { char pad[8]; short n; void (*fn)(char *); } ENTRY;

/* Draws each shown button sprite and, when texts are enabled, the three texts. */
void prompt_bar_draw_pal(UiPromptBar *object)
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
