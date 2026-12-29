#include "common.h"
#include "structs/ui_kr.h"
#include "game/ui.h"
#include "game/particles.h"
#include "game/math.h"
#include "game/audio.h"

typedef struct { int enabled[7]; } EnabledSet; /* at menu + 0x418, one per list row */

extern float g_list_menu_value_float __attribute__((sda));
extern const float g_list_menu_positions[10] __attribute__((section(".sdata")));

static inline void WrapLow(int *index, int last)
{
    if (*index < 0)
        *index = last;
}

/* Updates a menu choice list: shows the widgets for the current mode, places them and the rows relative to the
   menu origin, greys out disabled rows, then moves the selection on d-pad up/down (wrapping, skipping disabled
   rows) and highlights it; returns the selection. */
int choice_list_update_jp(UiChoiceList *m, int pad)
{
    UiSprite *lines = (UiSprite *)&m->lines;
    UiSprite *frame = (UiSprite *)&m->frame;
    UiSprite *border = (UiSprite *)&m->border;
    UiSprite *row_back = (UiSprite *)&m->row_back;
    UiSprite *row_frame = (UiSprite *)&m->row_frame;
    UiSprite *widget_130;
    UiSprite *widget_4c;
    UiSprite *widget_98;
    float *pos;
    EnabledSet *enabled_rows;
    int step, i = 0, next_index = 0, start_index = 0, last_index = 0;

    widget_set_visible(m, m->mode == 0);
    widget_set_visible(lines, m->mode == 0);
    widget_set_visible(frame, m->mode == 0);
    widget_set_visible(&m->highlight, m->mode == 0);
    widget_set_visible(border, m->mode == 0);
    widget_set_visible(row_back, m->mode == 1);
    widget_set_visible(row_frame, m->mode == 1);
    sprite_set_frame(row_back, g_list_menu_value_float);
    sprite_set_frame(row_frame, g_list_menu_value_float);

    if (m->mode == 0 && m->shows_second_frame != 0) {
        sprite_set_frame(m, 1.0f);
        sprite_set_frame(&m->lines, 1.0f);
        sprite_set_frame(&m->frame, 1.0f);
        sprite_set_frame(&m->border, 1.0f);
        widget_98 = ((u8 *)&m->lines);
        widget_4c = ((u8 *)&m->frame);
        widget_130 = ((u8 *)&m->border);
        (m->position)[1] = 170.0f;
    } else {
        sprite_set_frame(m, 0.0f);
        sprite_set_frame(&m->lines, 0.0f);
        sprite_set_frame(&m->frame, 0.0f);
        sprite_set_frame(&m->border, 0.0f);
        widget_98 = ((u8 *)&m->lines);
        widget_4c = ((u8 *)&m->frame);
        widget_130 = ((u8 *)&m->border);
        (m->position)[1] = 190.0f;
    }

    pos = ((float *)widget_get_position(m));
    pos[0] = g_list_menu_positions[0] + (m->position)[0];
    pos[1] = g_list_menu_positions[1] + (m->position)[1];
    pos = ((float *)widget_get_position(widget_130));
    pos[0] = g_list_menu_positions[2] + (m->position)[0];
    pos[1] = g_list_menu_positions[3] + (m->position)[1];
    pos = ((float *)widget_get_position(widget_4c));
    pos[0] = g_list_menu_positions[4] + (m->position)[0];
    pos[1] = g_list_menu_positions[5] + (m->position)[1];
    pos = ((float *)widget_get_position(widget_98));
    pos[0] = g_list_menu_positions[6] + (m->position)[0];
    pos[1] = g_list_menu_positions[7] + (m->position)[1];
    pos = ((float *)widget_get_position(&m->highlight));
    pos[0] = g_list_menu_positions[8] + (m->position)[0];
    pos[1] = g_list_menu_positions[9] + (m->position)[1];

    for (i = 0; i < m->count; i++) {
        UiLabel *row = (UiLabel *)&m->labels[i];

        pos = ((float *)widget_get_position(row));
        pos[0] = ((float *)((int)m->row_places + i * 12))[0] + (m->position)[0];
        pos[1] = ((float *)((int)m->row_places + i * 12))[1] + (m->position)[1];
        widget_set_scale(row, ((float *)((int)m->row_places + i * 12))[2], 0.0f, 0.0f, 0.0f);
        if (m->enabled[i] != 0)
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
        start_index = m->selected;
        color_ping_pong(0, 0, 1, 0, 1);
        last_index = m->count - 1;
        enabled_rows = (EnabledSet *)m->enabled;
        do {
            int wrapped;
            next_index = m->selected + step;
            if (last_index < next_index)
                next_index = 0;
            wrapped = next_index;
            WrapLow(&wrapped, last_index);
            m->selected = wrapped;
            if (enabled_rows->enabled[wrapped] != 0)
                break;
        } while (start_index != m->selected);
    }
    sprite_set_frame(&m->highlight, (float)m->selected);
    *((unsigned int *)widget_get_colors(&m->labels[m->selected])) = 0x70FFFEED;
    return m->selected;
}
