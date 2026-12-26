#include "common.h"
#include "structs/ui_us2.h"

extern int *widget_get_colors(void *);
extern void widget_set_visible(void *, int);
extern void sprite_init(void *, void *, void *);
extern void sprite_set_image(void *, int, int);
extern void sprite_set_frame(void *, float);
extern void *memset(void *, int, unsigned int);
extern char g_str_text_bracket_name[];
extern char g_str_text_top_name[];
extern UiState *g_ui[] __attribute__((sda));

/* Initialises a text panel: clears its state and, when a pool is given, takes four 16-byte
   cells from it with func_00336E40/func_00336DA8 (255,108 / colour 0x60442D00 / two cleared
   cells), then sets up the "aTxBrack" and "aTxTop" widgets at +0x10 and +0x5C with
   D_001A8CFC[0] + 0x8710 and colour 0x55F0C070. The cleared cells store word 0 last, as in
   func_00339078; the colour cell is cleared as floats before its integer colour is stored. */
void text_panel_init_us2(UiTextBox *obj, UiPool *pool)
{
    UiSprite *top;
    UiSprite *bracket;

    obj->text[0] = 0;
    obj->half_height = 0;
    obj->half_width = 0;
    obj->mode = 0;
    obj->unk_1CC = 0;
    obj->kind = 2;
    obj->max_width = 0x28;
    obj->line_count = 1;
    memset(obj->lines, 0, 0x78);
    if (pool != 0) {
        float *xy;
        float *colour;
        int *cell4;
        int *cellC;

        xy = ui_use_cell((void *)16, pool_alloc_cell(pool));
        xy[0] = 255.0f;
        xy[1] = 108.0f;
        ((int *)xy)[2] = 0;
        ((int *)xy)[3] = 0;
        obj->position = xy;
        colour = ui_use_cell((void *)16, pool_alloc_cell(pool));
        colour[0] = 0.0f;
        colour[1] = 0.0f;
        *(int *)colour = 0x60442D00;
        ((int *)colour)[2] = 0;
        ((int *)colour)[3] = 0;
        obj->box_color = colour;
        cell4 = ui_use_cell((void *)16, pool_alloc_cell(pool));
        obj->fade = cell4;
        cell4[1] = 0;
        cell4[2] = 0;
        cell4[3] = 0;
        cell4[0] = 0;
        cellC = ui_use_cell((void *)16, pool_alloc_cell(pool));
        obj->text_color = cellC;
        cellC[1] = 0;
        cellC[2] = 0;
        cellC[3] = 0;
        cellC[0] = 0;
    }
    bracket = &obj->corner;
    top = &obj->edge;
    sprite_init(bracket, g_str_text_bracket_name, pool);
    sprite_set_image(bracket, g_ui[0]->images, 0x57);
    sprite_set_frame(bracket, 0.02f);
    widget_set_visible(bracket, 1);
    *widget_get_colors(bracket) = 0x55F0C070;
    sprite_init(top, g_str_text_top_name, pool);
    sprite_set_image(top, g_ui[0]->images, 0x58);
    widget_set_visible(top, 1);
    *widget_get_colors(top) = 0x55F0C070;
    *obj->text_color = 0x80F0F0F0;
    obj->timer = 0;
    *obj->fade = 0;
}


extern int text_measure_width_small(unsigned char *text, int length); /* text width */

/* Sets up a message box: position, duration and text width (v2.00 version of msg_box_init_state, which also stores the mode at +0x1C4). */
void msg_box_init_state_us2(UiTextBox *panel, int mode, int duration, float x, float y)
{
    unsigned char *text = (unsigned char *)panel->text;

    panel->kind = mode;
    *(float *)((int)panel->position) = x;
    *(float *)((int)panel->position + 4) = y;
    panel->text[255] = 0;
    panel->timer = duration;
    *(int *)panel->lines = (int)text;
    panel->max_width = text_measure_width_small(text, -1);
    panel->line_count = 1;
    *(float *)((int)panel->fade) = 1.0f;
}

extern char *strncpy(void *, int, int);
extern void layout_text_box_lines_us2(void *, int, int, float, float);

/* Copies the long message text into the box and lays it out; a duration of -1 means the default 360 frames (v2.00 version of msg_box_init_long). */
void msg_box_init_long_us2(UiTextBox *screen, int text, int requested_duration)
{
    int duration = (requested_duration == -1) ? 360 : requested_duration;
    int text_box = (int)screen + 8156;

    strncpy((void *)((int)screen + 8324), text, 255);
    layout_text_box_lines_us2((void *)text_box, 2, duration, 255.0f, 80.0f);
}





/* Copies the short message text into the box and lays it out; a duration of -1 means the default 180 frames. */
void msg_box_init_short_us2(UiTextBox *screen, int text, int requested_duration)
{
    int duration = (requested_duration == -1) ? 180 : requested_duration;
    int text_box = (int)screen + 7564;

    strncpy((void *)((int)screen + 7732), text, 254);
    layout_text_box_lines_us2((void *)text_box, 2, duration, 255.0f, 123.0f);
}

