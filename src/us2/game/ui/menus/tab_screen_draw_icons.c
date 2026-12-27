#include "common.h"
#include "structs/ui_us2.h"
#include "game/ui.h"

extern float g_tab_screen_icon_offset_x __attribute__((sda));
extern float g_tab_screen_icon_offset_y;
extern float g_tab_screen_icon_spacing __attribute__((sda));

/* Draws the row of icons of a tab menu, tinting the selected one. */
void tab_screen_draw_icons_us2(UiTabScreen *menu)
{
    int i;

    for (i = 0; i < menu->icon_count; i++) {
        widget_set_position(&menu->icon.base.position, ((float *)menu->position)[0] + g_tab_screen_icon_offset_x,
                ((float *)menu->position)[1] + g_tab_screen_icon_offset_y + g_tab_screen_icon_spacing * (float)i, 0.0f, 0.0f);
        if (menu->tab == 2) {
            int icon = ((int *)menu->tab_icons)[i];

            if (icon == 5)
                icon_set(&menu->icon.base.position, 60062, 5);
            else
                icon_set(&menu->icon.base.position, icon, 0);
        } else if (menu->tab == 0) {
            int icon = ((int *)menu->tab_icons)[i];

            if (icon == 6)
                icon_set(&menu->icon.base.position, 60055, 0);
            else
                icon_set(&menu->icon.base.position, menu->tab_icon, icon);
        } else {
            icon_set(&menu->icon.base.position, menu->tab_icon, ((int *)menu->tab_icons)[i]);
        }
        {
            int *color = widget_get_colors(&menu->icon.base.position);
            int not_selected = menu->selected[menu->tab] ^ i;
            int selected_color = 0x70FFFEED;

            *color = not_selected ? 0x60F0F0B0 : selected_color;
        }
        icon_draw(&menu->icon.base.position);
    }
}
