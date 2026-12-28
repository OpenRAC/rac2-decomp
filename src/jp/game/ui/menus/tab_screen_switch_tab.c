#include "common.h"
#include "structs/ui_kr.h"
#include "game/text.h"
#include "game/particles.h"
#include "game/ui.h"

extern float g_tab_screen_cursor_step_y __attribute__((sda));
extern float g_tab_screen_cursor_base_y;
extern float g_tab_screen_cursor_offset_x __attribute__((sda));

/* Moves the cursor to the selected row of the current tab. */
void tab_screen_position_cursor_jp(UiTabScreen *self)
{
    int index = self->tab;
    float *v = self->position;
    int *base = (int *)((char *)self + (index << 2));

    widget_set_position(&self->cursor, g_tab_screen_cursor_offset_x + v[0],
            (g_tab_screen_cursor_base_y + g_tab_screen_cursor_step_y * (float)base[0x6E]) + v[1],
            0.0f, 0.0f);
}
