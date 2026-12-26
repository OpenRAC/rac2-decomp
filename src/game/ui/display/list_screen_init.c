#include "common.h"
#include "structs/ui.h"

extern void *pool_alloc_cell(void *);
extern int *ui_use_cell(int, int);
extern void sprite_init(void *, void *, void *);
extern void label_init(void *, void *, void *);
extern void label_set_alignment(void *, int);
extern int *widget_get_colors(void *);
extern void sprite_set_image(void *, void *, int);
extern char *GetLocalizedString(int);
extern void label_set_text(void *, int);
extern int list_screen_layout(void *, int);
extern char g_menu_widget_desc_first[], g_menu_widget_desc_second[], g_menu_widget_desc_third[], g_menu_widget_desc_fourth[], g_menu_hud_label_desc[];
extern char g_list_screen_hud_desc_first[], g_list_screen_hud_desc_second[], g_list_screen_hud_desc_third[];
extern char g_list_screen_hud_desc_a[], g_list_screen_hud_desc_b[], g_list_screen_hud_desc_c[], g_list_screen_hud_desc_d[], g_list_screen_hud_desc_e[];
extern UiState *g_ui[] __attribute__((sda));
extern char g_list_screen_flag_bytes[8] __attribute__((sda));

/* Binds the screen to its owner: allocates the 16-byte position block, initialises the four
   76-byte and nine 72-byte widgets by name ("0".."3", "title", "missions", ...), sets their
   colours, fonts and labels, marks the "  Exit" label with glyph 0x12 and lays them out.
   The block's four zero stores are written 1, 2, 3, 0 for retail's 0, 4, 8, C order. */
void list_screen_init(UiListScreen *obj, UiPool *arg)
{
    obj->pool = arg;
    obj->enabled = 1;
    if (arg) {
        int *position = ui_use_cell(16, pool_alloc_cell(arg));
        obj->position = position;
        position[1] = 0;
        position[2] = 0;
        position[3] = 0;
        position[0] = 0;
    }
    (obj->position)[0] = 256.0f;
    (obj->position)[1] = 198.0f;
    sprite_init(obj->sprites, g_menu_widget_desc_first, arg);
    sprite_init(&obj->sprites[1], g_menu_widget_desc_second, arg);
    sprite_init(&obj->sprites[2], g_menu_widget_desc_third, arg);
    sprite_init(&obj->sprites[3], g_menu_widget_desc_fourth, arg);
    label_init(obj->labels, g_menu_hud_label_desc, arg);
    label_init(&obj->labels[1], g_list_screen_hud_desc_a, arg);
    label_init(&obj->labels[2], g_list_screen_hud_desc_b, arg);
    label_init(&obj->labels[3], g_list_screen_hud_desc_c, arg);
    label_init(&obj->labels[4], g_list_screen_hud_desc_d, arg);
    label_init(&obj->labels[5], g_list_screen_hud_desc_e, arg);
    label_init(&obj->labels[6], g_list_screen_hud_desc_first, arg);
    label_init(&obj->labels[7], g_list_screen_hud_desc_second, arg);
    label_init(&obj->labels[8], g_list_screen_hud_desc_third, arg);
    label_set_alignment(&obj->labels[1], 0);
    label_set_alignment(&obj->labels[2], 0);
    label_set_alignment(&obj->labels[3], 0);
    label_set_alignment(&obj->labels[4], 0);
    label_set_alignment(&obj->labels[5], 0);
    label_set_alignment(&obj->labels[6], 0);
    label_set_alignment(&obj->labels[7], 0);
    label_set_alignment(&obj->labels[8], 2);
    *widget_get_colors(obj->sprites) = 0x60442D00;
    *widget_get_colors(&obj->sprites[1]) = 0x60241700;
    *widget_get_colors(&obj->sprites[2]) = 0x55F0C070;
    *widget_get_colors(&obj->sprites[3]) = 0x55F0C070;
    *widget_get_colors(obj->labels) = 0x80F0F0F0;
    *widget_get_colors(&obj->labels[1]) = 0x80F0F0F0;
    *widget_get_colors(&obj->labels[2]) = 0x80F0F0F0;
    *widget_get_colors(&obj->labels[3]) = 0x80F0F0F0;
    *widget_get_colors(&obj->labels[4]) = 0x80F0F0F0;
    *widget_get_colors(&obj->labels[5]) = 0x80F0F0F0;
    *widget_get_colors(&obj->labels[6]) = 0x80F0F0F0;
    *widget_get_colors(&obj->labels[7]) = 0x80F0F0F0;
    *widget_get_colors(&obj->labels[8]) = 0x80F0F0F0;
    sprite_set_image(obj->sprites, g_ui[0]->images, 0x5F);
    sprite_set_image(&obj->sprites[1], g_ui[0]->images, 0x60);
    sprite_set_image(&obj->sprites[2], g_ui[0]->images, 0x61);
    sprite_set_image(&obj->sprites[3], g_ui[0]->images, 0x62);
    g_list_screen_flag_bytes[0] = 0x12;
    label_set_text(obj->labels, GetLocalizedString(0x2D65));
    label_set_text(&obj->labels[1], GetLocalizedString(0x2D5D));
    label_set_text(&obj->labels[2], GetLocalizedString(0x3293));
    label_set_text(&obj->labels[3], GetLocalizedString(0x2D69));
    label_set_text(&obj->labels[4], GetLocalizedString(0x2D6A));
    label_set_text(&obj->labels[5], GetLocalizedString(0x2D6B));
    label_set_text(&obj->labels[6], GetLocalizedString(0x2D4F));
    label_set_text(&obj->labels[7], obj->text);
    list_screen_layout(obj, 0);
}

/* The X bias lives in small data, so this file is built with -G8. */
extern float g_circle_menu_label_offset_x __attribute__((sda));
extern float g_circle_menu_label_offset_y;
extern void widget_set_position(char *, float, float, float, float);

/* Offsets the record position by the two resident biases and hands it to the
   shared spawn helper with no rotation. */
/* Moves the circle menu label to sit next to the menu centre. */
void circle_menu_position_label(UiCircleMenu *menu)
{
    if (menu->enabled != 0) {
        float *position = menu->position;

        widget_set_position(&menu->label, position[0] + g_circle_menu_label_offset_x,
                      position[1] + g_circle_menu_label_offset_y, 0.0f, 0.0f);
    }
}

/* The table of four resident ints is reached through $gp and the resident
   pointer through the small-data unit, so this body needs -G8. */
extern UiState *g_ui[] __attribute__((sda));
extern char g_circle_menu_icon_data[];
extern int g_circle_menu_icon_colors __attribute__((sda));
extern void widget_set_visible(char *, int);

/* Sets up the four button icons of the circle menu and counts how many entries its table has. */
void circle_menu_init_entries(UiCircleMenu *obj, int *iconIds, char *table)
{
    char *icon = (char *)obj->sprites;
    int *iconColor = (int *)&g_circle_menu_icon_colors;
    int i;
    int entryCount;
    int *entryMode;
    int tableOffset;

    for (i = 3; i >= 0; i--) {
        if (*iconIds != 0) {
            sprite_init(icon, g_circle_menu_icon_data, (int)obj->pool);
            *(int *)widget_get_colors(icon) = *iconColor;
            sprite_set_image(icon, g_ui[0]->images, *iconIds);
        } else {
            sprite_set_image(icon, g_ui[0]->images, 0);
            widget_set_visible(icon, 0);
        }
        icon += 76;
        iconColor += 1;
        iconIds += 1;
    }
    obj->count = 0;
    *(int *)&obj->entries = (int)table;
    entryCount = 0;
    if (*(int *)(table + 4) != -1) {
        /* The named -1 makes the compiler keep the loop's comparison constant
           in the preheader, where the retail body has it. */
        int minus = -1;
        tableOffset = 0;
        entryMode = (int *)obj->modes;
        do {
            *entryMode++ = 0;
            tableOffset += 0x18;
            obj->count = obj->count + 1;
            entryCount++;
            if (*(int *)(tableOffset + (int)(int)obj->entries + 4) == minus)
                break;
        } while (entryCount < 16);
    }
}

extern float FastCos(float);
extern float FastSin(float);
extern void widget_set_scale(char *, float, float, float, float);
extern int *widget_get_colors(void *);
extern void icon_draw(char *);
extern void icon_set(char *, int, int);
extern char *GetLocalizedString(int);
extern void label_draw(char *);
extern float g_circle_menu_second_value_x __attribute__((sda));
extern float g_circle_menu_second_value_y;
extern int g_circle_menu_icon_offset_x __attribute__((sda));
extern int g_circle_menu_icon_offset_y;
extern float g_circle_menu_sin_scale __attribute__((sda));
extern float g_circle_menu_self_offset_x __attribute__((sda));
extern float g_circle_menu_self_offset_y;

typedef struct { int first, second, color; float angle; short id; short pad; int text; } Entry;
typedef struct { char pad[8]; short n; void (*fn)(char *); } Vtable;

/* Draws the selection list: two fixed sprites, then one sprite per entry placed around the stored
   position (the radius at +0x204 scales the cosine and the sine of the entry's angle), and for the
   selected entry the cursor sprite and its label. A mode (the ints from +0x1B8) of 1 gives the
   sprite the tint 0x80808080 instead of the entry's own colour; a mode of 2 clears the flag given
   to func_00335E68 and keeps the cursor from being moved and labelled.
   ENTRY_0033A6D8 is entry i of the array that starts at self + 0. `one` holds the 1 of the mode
   test in a register of its own: written as a bare 1 in the comparison, the constant is not
   hoisted out of the loop. The pointer to the modes is assigned where it is first used, and the
   cursor sprite (self + 4) reaches its virtual call through a variable: these decide which
   induction variable and which register the compiler picks. */
void circle_menu_draw(UiCircleMenu *self)
{
    if (self->enabled != 0) {
        UiSprite *rec0 = &self->sprites[1];
        UiSprite *rec1 = &self->sprites[2];
        float *position = self->position;
        int i;

        widget_set_position(rec0, position[0], position[1], 0.0f, 0.0f);
        widget_set_scale(rec0, g_circle_menu_second_value_x, g_circle_menu_second_value_y, 0.0f, 0.0f);
        ((Vtable *)self->sprites[1].base.vtable)->fn((char *)rec0 + ((Vtable *)self->sprites[1].base.vtable)->n);
        position = self->position;
        widget_set_position(rec1, position[0], position[1], 0.0f, 0.0f);
        widget_set_scale(rec1, g_circle_menu_second_value_x, g_circle_menu_second_value_y, 0.0f, 0.0f);
        ((Vtable *)self->sprites[2].base.vtable)->fn((char *)rec1 + ((Vtable *)self->sprites[2].base.vtable)->n);
        for (i = 0; i < self->count; i++) {
            UiIcon *rec = &self->icon;
            int *mode;
            int one = 1;
            float cs, sn;

            cs = self->radius * FastCos(((Entry *)self->entries)[i].angle);
            sn = self->radius * FastSin(((Entry *)self->entries)[i].angle);
            icon_set(rec, ((Entry *)self->entries)[i].first, ((Entry *)self->entries)[i].second);
            position = self->position;
            widget_set_position(rec, position[0] + (float)g_circle_menu_icon_offset_x + cs,
                          position[1] + (float)g_circle_menu_icon_offset_y + g_circle_menu_sin_scale * sn, 0.0f, 0.0f);
            mode = ((int *)&self->modes[i]);
            *widget_get_colors(rec) = (*mode == one) ? 0x80808080 : ((Entry *)self->entries)[i].color;
            widget_set_visible(rec, *mode != 2);
            icon_draw(rec);
            if (i == self->selected) {
                UiSprite *cursor;

                widget_set_scale(self->sprites, g_circle_menu_second_value_x, g_circle_menu_second_value_y, 0.0f, 0.0f);
                if (*mode != 2) {
                    position = self->position;
                    widget_set_position(self->sprites, position[0] + g_circle_menu_self_offset_x + cs,
                                  position[1] + g_circle_menu_self_offset_y + g_circle_menu_sin_scale * sn, 0.0f, 0.0f);
                    {
                        int text = ((Entry *)self->entries)[i].text;

                        if (text != 0) {
                            label_set_text(&self->label, text);
                        } else {
                            text = GetLocalizedString(((Entry *)self->entries)[i].id);
                            label_set_text(&self->label, text);
                        }
                        label_draw(&self->label);
                    }
                }
                cursor = self->sprites;
                ((Vtable *)self->sprites[0].base.vtable)->fn((char *)cursor + ((Vtable *)self->sprites[0].base.vtable)->n);
            }
        }
    }
}

extern void *pool_alloc_cell(void *);
extern int *ui_use_cell(int, int);
extern void sprite_init(void *, void *, void *);
extern void label_init(void *, void *, void *);
extern int *widget_get_colors(void *);
extern void sprite_set_image(void *, void *, int);
extern void *memset(void *, int, int);
extern char g_circle_menu_header_data[], g_circle_menu_icon_data[];
extern int g_prompt_bar_slot_colors[2] __attribute__((sda));

/* Constructor of a gadget made of five sprite slots (76 bytes each from +0xC, switched on by the
   five shorts of LIST, which are also kept at +0x188) and three 72-byte sprites at +0x198, +0x1E0
   and +0x228, each with an 8-byte offset beside it at +0x278, +0x280 and +0x288.  The blank name
   is D_001ADC88; the slot loop reaches it as D_001ADC80 + 8 and the three sprites through the
   spent list pointer, which keeps the compiler from hoisting it across the loop. */
void prompt_bar_init(UiPromptBar *object, UiPool *owner, short *list)
{
    char *slotRecord;
    UiLabel *rec198;
    UiLabel *rec1E0;
    UiLabel *rec228;
    char *vel278, *vel280, *vel288;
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
    label_init(rec198, slotIds, owner);
    memset(vel278, 0, 8);
    widget_set_position(rec198, 0.0f, 0.0f, 0.0f, 0.0f);
    *widget_get_colors(rec198) = 0x80F0F0F0;
    label_init(rec228, slotIds, owner);
    memset(vel288, 0, 8);
    widget_set_position(rec228, 0.0f, 0.0f, 0.0f, 0.0f);
    *widget_get_colors(rec228) = 0x80F0F0F0;
    label_init(rec1E0, slotIds, owner);
    memset(vel280, 0, 8);
    widget_set_position(rec1E0, 0.0f, 0.0f, 0.0f, 0.0f);
    *widget_get_colors(rec1E0) = 0x80F0F0F0;
    object->spacing = 0.0f;
    object->texts_enabled = 1;
    object->extras_enabled = 1;
    object->unk_004 = 0;
    object->unk_29C = 1;
}
