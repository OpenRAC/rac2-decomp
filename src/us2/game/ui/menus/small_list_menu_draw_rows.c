#include "common.h"
#include "structs/ui_us2.h"
#include "game/ui.h"
#include "game/moby.h"
#include "game/math.h"

extern int menu_get_word_c0_us2(void *);
extern float g_small_list_row_spacing __attribute__((sda));
extern float g_small_list_text_x_offset __attribute__((sda));
extern int g_menu_input_flags[];
extern int small_list_menu_get_selected(void *);
extern void option_list_draw_rows_us2(void *);

/* Draws the rows of a small list menu. */
void small_list_menu_draw_rows_us2(UiSmallListMenu *self)
{
    int count = menu_get_word_c0_us2(&self->list);
    int i;
    int *slot;

    if (g_menu_input_flags[0] & 0x5000)
        math_ping_pong_blend_values(0, 0, 1, 0, 1);
    for (i = 0; i < count; i++) {
        float step = (float)i;
        widget_set_position(&self->back, (self->position)[0] + g_small_list_text_x_offset,
                      (self->position)[1] + g_small_list_row_spacing * step, 0.0f, 0.0f);
        widget_set_position(&self->frame, (self->position)[0] + g_small_list_text_x_offset,
                      (self->position)[1] + g_small_list_row_spacing * step, 0.0f, 0.0f);
        slot = widget_get_colors(&self->frame);
        *slot = small_list_menu_get_selected(self) == i ? math_ping_pong_blend_values(0x20FFFEED, 0x70FFFEED, 0x14, 0, 0) : 0x55F0C070;
        sprite_draw(&self->back);
        sprite_draw(&self->frame);
    }
    option_list_draw_rows_us2(&self->list);
}
