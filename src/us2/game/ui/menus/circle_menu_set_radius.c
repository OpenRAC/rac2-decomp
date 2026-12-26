#include "common.h"
#include "structs/ui_us2.h"


/* func_0033A688 is matched in 003399B0-g8.c (-G8 small data). */

/* func_0033A6D8 is matched in 003399B0-g8.c (-G8 small data). */

/* Measured target: byte-identical across all 27 levels. */
void circle_menu_set_radius_us2(UiCircleMenu *a0, f32 a1) { a0->radius = a1; }


/* lot6 -- measured bodies with sizes recorded in the catalogue. */
void circle_menu_set_entry_mode_us2(u8 *a0, s32 a1, s32 a2) { a0 += a1 * 4; *(s32 *)(a0 + 0x1C8) = a2; }

/* writes the value if it is below the maximum; byte-identical across all 27 levels. */
void circle_menu_set_selection_us2(UiCircleMenu *a0, s32 a1) { if (a1 < a0->count) a0->selected = a1; }

/* Measured target: byte-identical across all 27 levels. */
void circle_menu_set_enabled_us2(UiCircleMenu *a0, s32 a1) { a0->enabled = a1; }

extern int prompt_bar_construct(int);
extern void *F7d9c8805_FUN_003361A8(int);
extern char *F7d9c8805_FUN_00336968(int);

/* Destroys the prompt bar: its five text widgets and three sprites. */
void *prompt_bar_construct_us2(UiPromptBar *object)
{
	char *slot = (char *)object->buttons;
	int i;

	for (i = 4; i != -1; i--) {
		F7d9c8805_FUN_003361A8(slot);
		slot += 76;
	}
	F7d9c8805_FUN_00336968(&object->first_text);
	F7d9c8805_FUN_00336968(&object->second_text);
	F7d9c8805_FUN_00336968(&object->third_text);
	return object;
}


extern void prompt_bar_set_texts_enabled(unsigned char *owner, int value);

/* func_0033ABD8 is matched in 003399B0-g8.c (-G8 small data). */

/* Measured target: byte-identical across all 27 levels. */
void prompt_bar_set_texts_enabled_us2(UiPromptBar *a0, s32 a1) { a0->texts_enabled = a1; }

/* Measured target: byte-identical across all 27 levels. */
void prompt_bar_set_extras_enabled_us2(UiPromptBar *a0, s32 a1) { a0->extras_enabled = a1; }

extern void widget_set_position(void *, float, float, float, float);
extern void sprite_set_frame(void *, float);

/* Updates the prompt bar each frame: moves its widgets to the anchor position. */
void prompt_bar_update_us2(UiPromptBar *object) {
    char *r = (char *)object->buttons;
    char *q = (char *)object->button_images;
    int i;
    for (i = 4; i >= 0; i--) {
        if (*(short *)q != 0) {
            float *position = object->position;
            widget_set_position(r, position[0], position[1], 0.0f, 0.0f);
            sprite_set_frame(r, object->spacing);
        }
        r += 76;
        q += 2;
    }
    if (object->texts_enabled != 0) {
        widget_set_position(&object->first_text, (object->position)[0] + object->first_text_offset[0], (object->position)[1] + object->first_text_offset[1], 0.0f, 0.0f);
        widget_set_position(&object->third_text, (object->position)[0] + object->second_text_offset[0], (object->position)[1] + object->second_text_offset[1], 0.0f, 0.0f);
        widget_set_position(&object->second_text, (object->position)[0] + object->third_text_offset[0], (object->position)[1] + object->third_text_offset[1], 0.0f, 0.0f);
    }
}

extern void F624a0727_FUN_00336A78(char *target);
typedef struct { char pad[8]; short n; void (*fn)(char *); } ENTRY;

/* Draws the prompt bar: its sprites and the button prompt texts. */
void prompt_bar_draw_us2(UiPromptBar *object)
{
    char *r = (char *)object->buttons;
    char *q = (char *)&object->buttons[0].base.vtable;
    char *p = (char *)object->button_images;
    int i;

    for (i = 4; i >= 0; i--) {
        if (*(short *)p != 0) {
            ENTRY *t = *(ENTRY **)q;
            t->fn(r + t->n);
        }
        r += 76;
        q += 76;
        p += 2;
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

