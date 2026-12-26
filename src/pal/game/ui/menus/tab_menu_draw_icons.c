#include "common.h"
#include "structs/ui_pal.h"

extern void widget_set_position(void *, float, float, float, float);
extern void icon_set(void *, int, int);
extern int *widget_get_colors(void *);
extern void icon_draw(void *);
extern float g_tab_screen_icon_offset_x __attribute__((sda));
extern float g_tab_screen_icon_offset_y;
extern float g_tab_screen_icon_spacing __attribute__((sda));

/* Draws the icon of each row of the tab menu list, tinting the selected one (PAL). */
void tab_screen_draw_icons_pal(UiTabScreen *self)
{
    int i;

    for (i = 0; i < self->icon_count; i++) {
        widget_set_position(&(*(int *)&self->icon.base.position), ((float *)self->position)[0] + g_tab_screen_icon_offset_x,
                ((float *)self->position)[1] + g_tab_screen_icon_offset_y + g_tab_screen_icon_spacing * (float)i, 0.0f, 0.0f);
        if (self->tab == 2) {
            int icon_id = ((int *)self->tab_icons)[i];

            if (icon_id == 5)
                icon_set(&(*(int *)&self->icon.base.position), 60062, 5);
            else
                icon_set(&(*(int *)&self->icon.base.position), icon_id, 0);
        } else if (self->tab == 0) {
            int icon_id = ((int *)self->tab_icons)[i];

            if (icon_id == 6)
                icon_set(&(*(int *)&self->icon.base.position), 60055, 0);
            else
                icon_set(&(*(int *)&self->icon.base.position), self->tab_icon, icon_id);
        } else {
            icon_set(&(*(int *)&self->icon.base.position), self->tab_icon, ((int *)self->tab_icons)[i]);
        }
        {
            int *color = widget_get_colors(&(*(int *)&self->icon.base.position));
            int diff = self->selected[self->tab] ^ i;
            int alt = 0x70FFFEED;

            *color = diff ? 0x60F0F0B0 : alt;
        }
        icon_draw(&(*(int *)&self->icon.base.position));
    }
}
