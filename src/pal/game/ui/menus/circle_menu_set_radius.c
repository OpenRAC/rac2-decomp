#include "common.h"
#include "structs/ui_pal.h"


/* func_0033A688 is matched in 003399B0-g8.c (-G8 small data). */

/* func_0033A6D8 is matched in 003399B0-g8.c (-G8 small data). */

/* Measured target: byte-identical across all 27 levels. */
void circle_menu_set_radius_pal(UiCircleMenu *a0, f32 a1) { a0->radius = a1; }


/* lot6 -- measured bodies with sizes recorded in the catalogue. */
void circle_menu_set_entry_mode_pal(u8 *a0, s32 a1, s32 a2) { a0 += a1 * 4; *(s32 *)(a0 + 0x1C8) = a2; }

/* writes the value if it is below the maximum; byte-identical across all 27 levels. */
void circle_menu_set_selection_pal(UiCircleMenu *a0, s32 a1) { if (a1 < a0->count) a0->selected = a1; }

/* Measured target: byte-identical across all 27 levels. */
void circle_menu_set_enabled_pal(UiCircleMenu *a0, s32 a1) { a0->enabled = a1; }

extern int prompt_bar_construct(int);
extern void *F7d9c8805_FUN_003361A8(int);
extern char *F7d9c8805_FUN_00336968(int);

/* Destroys the prompt bar's five sprites and three texts and returns the bar. */
void *prompt_bar_construct_pal(UiPromptBar *bar)
{
	char *sprite = (char *)bar->buttons;
	int i;

	for (i = 4; i != -1; i--) {
		F7d9c8805_FUN_003361A8(sprite);
		sprite += 76;
	}
	F7d9c8805_FUN_00336968(&bar->first_text);
	F7d9c8805_FUN_00336968(&bar->second_text);
	F7d9c8805_FUN_00336968(&bar->third_text);
	return bar;
}


extern void prompt_bar_set_texts_enabled(unsigned char *owner, int value);

/* func_0033ABD8 is matched in 003399B0-g8.c (-G8 small data). */

/* Measured target: byte-identical across all 27 levels. */
void prompt_bar_set_texts_enabled_pal(UiPromptBar *a0, s32 a1) { a0->texts_enabled = a1; }

/* Measured target: byte-identical across all 27 levels. */
void prompt_bar_set_extras_enabled_pal(UiPromptBar *a0, s32 a1) { a0->extras_enabled = a1; }

extern void widget_set_position(void *, float, float, float, float);
extern void sprite_set_frame(void *, float);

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
        widget_set_position(&object->first_text, (object->position)[0] + object->first_text_offset[0], (object->position)[1] + object->first_text_offset[1], 0.0f, 0.0f);
        widget_set_position(&object->third_text, (object->position)[0] + object->second_text_offset[0], (object->position)[1] + object->second_text_offset[1], 0.0f, 0.0f);
        widget_set_position(&object->second_text, (object->position)[0] + object->third_text_offset[0], (object->position)[1] + object->third_text_offset[1], 0.0f, 0.0f);
    }
}

extern void F624a0727_FUN_00336A78(char *target);
typedef struct { char pad[8]; short n; void (*fn)(char *); } ENTRY;

/* Draws each shown button sprite and, when texts are enabled, the three texts. */
void prompt_bar_draw_pal(UiPromptBar *object)
{
    char *sprite = (char *)object->buttons;
    char *vtables = (char *)&object->buttons[0].base.vtable;
    char *flags = (char *)object->button_images;
    int i;

    for (i = 4; i >= 0; i--) {
        if (*(short *)flags != 0) {
            ENTRY *vtable = *(ENTRY **)vtables;
            vtable->fn(sprite + vtable->n);
        }
        sprite += 76;
        vtables += 76;
        flags += 2;
    }
    if (object->texts_enabled != 0) {
        F624a0727_FUN_00336A78(&object->first_text);
        if (object->extras_enabled != 0) {
            if (object->unk_29C != 0)
                F624a0727_FUN_00336A78(&object->third_text);
            if (object->unk_298 != 0)
                F624a0727_FUN_00336A78(&object->second_text);
        }
    }
}

