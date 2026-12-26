#include "common.h"
#include "structs/ui.h"


extern void widget_set_position(void *, float, float, float, float);

extern void icon_set(void *, int, int);

extern int *widget_get_colors(void *);

extern void icon_draw(void *);

extern float g_tab_screen_icon_offset_x __attribute__((sda));

extern float g_tab_screen_icon_offset_y;

extern float g_tab_screen_icon_spacing __attribute__((sda));


/* Draws the row of icons of the tabbed menu, highlighting the selected one. */
void tab_screen_draw_icons(UiTabScreen *menu)
{
    int i;

    for (i = 0; i < menu->icon_count; i++) {
        widget_set_position(&(*(int *)&menu->icon.base.position), ((float *)menu->position)[0] + g_tab_screen_icon_offset_x,
                ((float *)menu->position)[1] + g_tab_screen_icon_offset_y + g_tab_screen_icon_spacing * (float)i, 0.0f, 0.0f);
        if (menu->tab == 2) {
            int icon_id = ((int *)menu->tab_icons)[i];

            if (icon_id == 5)
                icon_set(&(*(int *)&menu->icon.base.position), 60062, 5);
            else
                icon_set(&(*(int *)&menu->icon.base.position), icon_id, 0);
        } else if (menu->tab == 0) {
            int icon_variant = ((int *)menu->tab_icons)[i];

            if (icon_variant == 6)
                icon_set(&(*(int *)&menu->icon.base.position), 60055, 0);
            else
                icon_set(&(*(int *)&menu->icon.base.position), menu->tab_icon, icon_variant);
        } else {
            icon_set(&(*(int *)&menu->icon.base.position), menu->tab_icon, ((int *)menu->tab_icons)[i]);
        }
        {
            int *color = widget_get_colors(&(*(int *)&menu->icon.base.position));
            int not_selected = menu->selected[menu->tab] ^ i;
            int selected_color = 0x70FFFEED;

            *color = not_selected ? 0x60F0F0B0 : selected_color;
        }
        icon_draw(&(*(int *)&menu->icon.base.position));
    }
}
