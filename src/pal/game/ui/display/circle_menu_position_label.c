#include "common.h"
#include "structs/ui_pal.h"

extern float g_circle_menu_label_offset_x __attribute__((sda));
extern float g_circle_menu_label_offset_y;
extern void widget_set_position(char *, float, float, float, float);

/* Offsets the record position by the two resident biases and hands it to the
   shared spawn helper with no rotation. */
void circle_menu_position_label_pal(UiCircleMenu *menu)
{
    if (menu->enabled != 0) {
        float *position = menu->position;

        widget_set_position(&menu->label, position[0] + g_circle_menu_label_offset_x,
                      position[1] + g_circle_menu_label_offset_y, 0.0f, 0.0f);
    }
}

extern int *widget_get_colors(void *);
extern char *GetLocalizedString(int);
extern void label_set_text(void *, int);
extern void widget_set_visible(char *, int);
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
extern int *widget_get_colors(void *);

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
void circle_menu_draw_pal(UiCircleMenu *self)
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

extern void sprite_init(void *, void *, void *);
extern void sprite_set_image(void *, void *, int);
extern UiState *g_ui[] __attribute__((sda));
extern UiState *g_ui[] __attribute__((sda));
extern char g_circle_menu_icon_data[];
extern int g_circle_menu_icon_colors __attribute__((sda));
extern void sprite_init(void *, void *, void *);
extern void sprite_set_image(void *, void *, int);
extern char g_circle_menu_header_data[], g_circle_menu_icon_data[];

/* Builds the circle menu's four icon sprites from the list of label ids, clears the entry modes and stores the entry table (PAL: PAL field offsets). */
void circle_menu_init_entries_pal(UiCircleMenu *menu, int *label_ids, char *entries)
{
    char *sprite = (char *)menu->sprites;
    int *colors = (int *)&g_circle_menu_icon_colors;
    int i;
    int count;
    int *modes;
    int offset;

    for (i = 3; i >= 0; i--) {
        if (*label_ids != 0) {
            sprite_init(sprite, g_circle_menu_icon_data, (int)menu->pool);
            *(int *)widget_get_colors(sprite) = *colors;
            sprite_set_image(sprite, g_ui[0]->images, *label_ids);
        } else {
            sprite_set_image(sprite, g_ui[0]->images, 0);
            widget_set_visible(sprite, 0);
        }
        sprite += 76;
        colors += 1;
        label_ids += 1;
    }
    menu->count = 0;
    *(int *)&menu->entries = (int)entries;
    count = 0;
    if (*(int *)(entries + 4) != -1) {
        /* The named -1 makes the compiler keep the loop's comparison constant
           in the preheader, where the retail body has it. */
        int minus = -1;
        offset = 0;
        modes = (int *)menu->modes;
        do {
            *modes++ = 0;
            offset += 0x18;
            menu->count = menu->count + 1;
            count++;
            if (*(int *)(offset + (int)(int)menu->entries + 4) == minus)
                break;
        } while (count < 16);
    }
}
