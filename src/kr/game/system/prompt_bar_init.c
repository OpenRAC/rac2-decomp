#include "common.h"
#include "structs/ui_kr.h"
#include "game/gameplay.h"
#include "game/particles.h"
#include "game/text.h"

extern int *ui_use_cell(int, int);
extern void label_init_kr(void *, void *, void *);
extern int *widget_get_colors(void *);
extern UiState *g_ui[] __attribute__((sda));
/* Binds the screen to its owner: allocates the 16-byte position block, initialises the four
   76-byte and nine 72-byte widgets by name ("0".."3", "title", "missions", ...), sets their
   colours, fonts and labels, marks the "  Exit" label with glyph 0x12 and lays them out.
   The block's four zero stores are written 1, 2, 3, 0 for retail's 0, 4, 8, C order. */
/* The X bias lives in small data, so this file is built with -G8. */
extern void widget_set_position(char *, float, float, float, float);

/* The table of four resident ints is reached through $gp and the resident
   pointer through the small-data unit, so this body needs -G8. */
extern char g_circle_menu_icon_data[];

extern char g_circle_menu_header_data[], g_circle_menu_icon_data[];
extern int g_prompt_bar_slot_colors[2] __attribute__((sda));

/* Constructor of a gadget made of five sprite slots (76 bytes each from +0xC, switched on by the
   five shorts of LIST, which are also kept at +0x188) and three 72-byte sprites at +0x198, +0x1E0
   and +0x228, each with an 8-byte offset beside it at +0x278, +0x280 and +0x288.  The blank name
   is g_circle_menu_icon_data; the slot loop reaches it as g_circle_menu_header_data + 8 and the three sprites through the
   spent list pointer, which keeps the compiler from hoisting it across the loop. */
void prompt_bar_init_kr(UiPromptBar *object, UiPool *owner, short *list)
{
    char *vel278, *vel280;
    UiLabel *rec1E0;
    UiLabel *rec228;
    char *slotRecord;
    UiLabel *rec198;
    char *vel288;
    short *slotFlags, *slotIds;
    int *slotColor;
    int i;

    object->pool = owner;
    if (owner) {
        int *allocation = ui_use_cell(16, pool_alloc_cell(owner));
        object->position = allocation;
        allocation[1] = 0;
        allocation[2] = 0;
        allocation[3] = 0;
        allocation[0] = 0;
    }
    vel278 = object->first_text_offset;
    rec198 = &object->first_text;
    vel288 = object->second_text_offset;
    rec228 = &object->third_text;
    slotFlags = (short *)object->button_images;
    rec1E0 = &object->second_text;
    slotColor = g_prompt_bar_slot_colors;
    slotRecord = object->buttons;
    vel280 = object->third_text_offset;
    slotIds = list;
    for (i = 4; i >= 0; i--) {
        if (*slotIds != 0) {
            sprite_init(slotRecord, g_circle_menu_header_data + 8, owner);
            *widget_get_colors(slotRecord) = *slotColor;
            sprite_set_image(slotRecord, g_ui[0]->images, *slotIds);
        }
        *slotFlags = *slotIds;
        slotColor++;
        slotRecord += 0x4C;
        slotIds++;
        slotFlags++;
    }
    slotIds = (short *)g_circle_menu_icon_data;
    label_init_kr(rec198, slotIds, owner);
    memset(vel278, 0, 8);
    widget_set_position(rec198, 0.0f, 0.0f, 0.0f, 0.0f);
    *widget_get_colors(rec198) = 0x80F0F0F0;
    label_init_kr(rec228, slotIds, owner);
    memset(vel288, 0, 8);
    widget_set_position(rec228, 0.0f, 0.0f, 0.0f, 0.0f);
    *widget_get_colors(rec228) = 0x80F0F0F0;
    label_init_kr(rec1E0, slotIds, owner);
    memset(vel280, 0, 8);
    widget_set_position(rec1E0, 0.0f, 0.0f, 0.0f, 0.0f);
    *widget_get_colors(rec1E0) = 0x80F0F0F0;
    object->spacing = 0.0f;
    object->texts_enabled = 1;
    object->extras_enabled = 1;
    object->unk_004 = 0;
    object->unk_29C = 1;
}
