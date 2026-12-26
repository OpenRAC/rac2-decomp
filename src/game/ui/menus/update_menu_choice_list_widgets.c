#include "common.h"
#include "structs/ui.h"

/* Menu list update: shows the widgets for the current mode, places the five fixed widgets and
   the list rows relative to the menu origin, greys out disabled rows, then steps the selection
   on up/down (wrapping at both ends, skipping disabled rows) and highlights it. Its own unit:
   - -G8 for the $gp-relative D_001AE5EC;
   - -frac2-hazard-labels: the branch out of the `if` arm lands on the hazard nop after the
     shared `mtc1` of the origin height, as in retail;
   - -frac2-gcse-unsplit-edges: with the low wrap through a pointer (WrapLow, as in
     func_00347F80), its branch only becomes a conditional move after the loop pass, which
     keeps retail's -1 inside the selection loop;
   - -fmove-all-movables: loop.c's pass 1 would otherwise leave the 0x80808080 constant of the
     row loop for the rerun pass, after the induction-variable inits.
   The four initialised locals (i, v, start, lim) bring the RTL to 284 insns, so gcse's PRE table
   has 143 buckets and numbers the E4 widget copy before the `pad & 0x1000` mask: the two spilled
   values then take retail's stack slots (4 and 8). The enabled flags are read through a struct
   pointer so that the index is added to its own base register (`addu base, index`). */

typedef struct { int enabled[7]; } EnabledSet; /* at menu + 0x418, one per list row */

extern float g_list_menu_value_float __attribute__((sda));
extern const float g_list_menu_positions[10] __attribute__((section(".sdata")));

extern void widget_set_visible(void *, int);
extern void sprite_set_frame(void *, float);
extern float *widget_get_position(void *);
extern int *widget_get_colors(void *);
extern void widget_set_scale(void *, float, float, float, float);
extern int math_ping_pong_blend_values(int, int, int, int, int);
extern int snd_play_from_global_bank(int, int, void *);

/* Replaces a negative index with the last one. */
static inline void WrapLow(int *index, int last)
{
    if (*index < 0)
        *index = last;
}


/* Shows the right parts of the choice list for the mode, places the rows and moves the selection up or down past disabled rows. */
int choice_list_update(UiChoiceList *m, int pad)
{
    UiSprite *w98 = (UiSprite *)&((UiChoiceList *)m)->lines;
    UiSprite *w4C = (UiSprite *)&((UiChoiceList *)m)->frame;
    UiSprite *w130 = (UiSprite *)&((UiChoiceList *)m)->border;
    UiSprite *w17C = (UiSprite *)&((UiChoiceList *)m)->row_back;
    UiSprite *w1C8 = (UiSprite *)&((UiChoiceList *)m)->row_frame;
    UiSprite *widget_130;
    UiSprite *widget_4c;
    UiSprite *widget_98;
    float *pos;
    EnabledSet *enabled_rows;
    int step, i = 0, next_index = 0, start_index = 0, last_index = 0;

    widget_set_visible(m, (((UiChoiceList *)m)->mode) == 0);
    widget_set_visible(w98, (((UiChoiceList *)m)->mode) == 0);
    widget_set_visible(w4C, (((UiChoiceList *)m)->mode) == 0);
    widget_set_visible(&((UiChoiceList *)m)->highlight, (((UiChoiceList *)m)->mode) == 0);
    widget_set_visible(w130, (((UiChoiceList *)m)->mode) == 0);
    widget_set_visible(w17C, (((UiChoiceList *)m)->mode) == 1);
    widget_set_visible(w1C8, (((UiChoiceList *)m)->mode) == 1);
    sprite_set_frame(w17C, g_list_menu_value_float);
    sprite_set_frame(w1C8, g_list_menu_value_float);

    if ((((UiChoiceList *)m)->mode) == 0 && ((UiChoiceList *)m)->shows_second_frame != 0) {
        sprite_set_frame(m, 1.0f);
        sprite_set_frame(&((UiChoiceList *)m)->lines, 1.0f);
        sprite_set_frame(&((UiChoiceList *)m)->frame, 1.0f);
        sprite_set_frame(&((UiChoiceList *)m)->border, 1.0f);
        widget_98 = ((u8 *)&((UiChoiceList *)m)->lines);
        widget_4c = ((u8 *)&((UiChoiceList *)m)->frame);
        widget_130 = ((u8 *)&((UiChoiceList *)m)->border);
        (((UiChoiceList *)m)->position)[1] = 170.0f;
    } else {
        sprite_set_frame(m, 0.0f);
        sprite_set_frame(&((UiChoiceList *)m)->lines, 0.0f);
        sprite_set_frame(&((UiChoiceList *)m)->frame, 0.0f);
        sprite_set_frame(&((UiChoiceList *)m)->border, 0.0f);
        widget_98 = ((u8 *)&((UiChoiceList *)m)->lines);
        widget_4c = ((u8 *)&((UiChoiceList *)m)->frame);
        widget_130 = ((u8 *)&((UiChoiceList *)m)->border);
        (((UiChoiceList *)m)->position)[1] = 190.0f;
    }

    pos = ((float *)widget_get_position(m));
    pos[0] = g_list_menu_positions[0] + (((UiChoiceList *)m)->position)[0];
    pos[1] = g_list_menu_positions[1] + (((UiChoiceList *)m)->position)[1];
    pos = ((float *)widget_get_position(widget_130));
    pos[0] = g_list_menu_positions[2] + (((UiChoiceList *)m)->position)[0];
    pos[1] = g_list_menu_positions[3] + (((UiChoiceList *)m)->position)[1];
    pos = ((float *)widget_get_position(widget_4c));
    pos[0] = g_list_menu_positions[4] + (((UiChoiceList *)m)->position)[0];
    pos[1] = g_list_menu_positions[5] + (((UiChoiceList *)m)->position)[1];
    pos = ((float *)widget_get_position(widget_98));
    pos[0] = g_list_menu_positions[6] + (((UiChoiceList *)m)->position)[0];
    pos[1] = g_list_menu_positions[7] + (((UiChoiceList *)m)->position)[1];
    pos = ((float *)widget_get_position(&((UiChoiceList *)m)->highlight));
    pos[0] = g_list_menu_positions[8] + (((UiChoiceList *)m)->position)[0];
    pos[1] = g_list_menu_positions[9] + (((UiChoiceList *)m)->position)[1];

    for (i = 0; i < ((UiChoiceList *)m)->count; i++) {
        UiLabel *row = (UiLabel *)&((UiChoiceList *)m)->labels[i];

        pos = ((float *)widget_get_position(row));
        pos[0] = ((float *)((int)((UiChoiceList *)m)->row_places + i * 12))[0] + (((UiChoiceList *)m)->position)[0];
        pos[1] = ((float *)((int)((UiChoiceList *)m)->row_places + i * 12))[1] + (((UiChoiceList *)m)->position)[1];
        widget_set_scale(row, ((float *)((int)((UiChoiceList *)m)->row_places + i * 12))[2], 0.0f, 0.0f, 0.0f);
        if (((UiChoiceList *)m)->enabled[i] != 0)
            *((unsigned int *)widget_get_colors(row)) = 0x80F0F0F0;
        else
            *((unsigned int *)widget_get_colors(row)) = 0x80808080;
    }

    step = 0;
    if (pad & 0x1000) {
        snd_play_from_global_bank(3, 0, 0);
        step = -1;
    } else if (pad & 0x4000) {
        snd_play_from_global_bank(3, 0, 0);
        step = 1;
    }
    if (step != 0) {
        start_index = ((UiChoiceList *)m)->selected;
        math_ping_pong_blend_values(0, 0, 1, 0, 1);
        last_index = ((UiChoiceList *)m)->count - 1;
        enabled_rows = (EnabledSet *)((UiChoiceList *)m)->enabled;
        do {
            int wrapped;
            next_index = ((UiChoiceList *)m)->selected + step;
            if (last_index < next_index)
                next_index = 0;
            wrapped = next_index;
            WrapLow(&wrapped, last_index);
            ((UiChoiceList *)m)->selected = wrapped;
            if (enabled_rows->enabled[wrapped] != 0)
                break;
        } while (start_index != ((UiChoiceList *)m)->selected);
    }
    sprite_set_frame(&((UiChoiceList *)m)->highlight, (float)((UiChoiceList *)m)->selected);
    *((unsigned int *)widget_get_colors(&((UiChoiceList *)m)->labels[m->selected])) = 0x70FFFEED;
    return ((UiChoiceList *)m)->selected;
}
