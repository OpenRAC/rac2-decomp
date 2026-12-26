#include "common.h"
#include "structs/ui_pal.h"

/* func_PAL_00339968, the PAL copy of func_00337C10: the same C, where template us2 func_US2_00338AB8. */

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
void text_panel_init_pal(UiTextBox *panel, UiPool *pool)
{
    UiSprite *top;
    UiSprite *bracket;

    panel->text[0] = 0;
    panel->half_height = 0;
    panel->half_width = 0;
    panel->mode = 0;
    panel->unk_1CC = 0;
    panel->kind = 2;
    panel->max_width = 0x28;
    panel->line_count = 1;
    memset(panel->lines, 0, 0x78);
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
        panel->position = xy;
        colour = ui_use_cell((void *)16, pool_alloc_cell(pool));
        colour[0] = 0.0f;
        colour[1] = 0.0f;
        *(int *)colour = 0x60442D00;
        ((int *)colour)[2] = 0;
        ((int *)colour)[3] = 0;
        panel->box_color = colour;
        cell4 = ui_use_cell((void *)16, pool_alloc_cell(pool));
        panel->fade = cell4;
        cell4[1] = 0;
        cell4[2] = 0;
        cell4[3] = 0;
        cell4[0] = 0;
        cellC = ui_use_cell((void *)16, pool_alloc_cell(pool));
        panel->text_color = cellC;
        cellC[1] = 0;
        cellC[2] = 0;
        cellC[3] = 0;
        cellC[0] = 0;
    }
    bracket = &panel->corner;
    top = &panel->edge;
    sprite_init(bracket, g_str_text_bracket_name, pool);
    sprite_set_image(bracket, g_ui[0]->images, 0x57);
    sprite_set_frame(bracket, 0.02f);
    widget_set_visible(bracket, 1);
    *widget_get_colors(bracket) = 0x55F0C070;
    sprite_init(top, g_str_text_top_name, pool);
    sprite_set_image(top, g_ui[0]->images, 0x58);
    widget_set_visible(top, 1);
    *widget_get_colors(top) = 0x55F0C070;
    *panel->text_color = 0x80F0F0F0;
    panel->timer = 0;
    *panel->fade = 0;
}

/* clamps a caller-supplied terminator value (-1 meaning unset) to 360, then runs two callees on two sub-objects of one handle, the second with a float pair */
/* clamps a caller-supplied terminator value (-1 meaning unset) to 180, then runs two callees on two sub-objects of one handle, the second with a float pair */
