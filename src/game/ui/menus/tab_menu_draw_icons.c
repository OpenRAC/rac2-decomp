#include "names.h"


extern void object_set_first_float4(void *, float, float, float, float);

extern void hud_set_widget_value_pair(void *, int, int);

extern int *object_get_fourth_field(void *);

extern void hud_draw_colored_quad_widget(void *);

extern float g_tab_menu_icon_offset_x __attribute__((sda));

extern float g_tab_menu_icon_offset_y;

extern float g_tab_menu_icon_spacing __attribute__((sda));

struct Obj {
    char pad[380];
    int icon_widget;
    char pad2[56];
    int tbl440[3];
    int a452;
    int *p456;
    int icon_count;
    char pad3[72];
    float *fp536;
    char pad4[224];
    int tab;
};

/* Draws the row of icons of the tabbed menu, highlighting the selected one. */
void tab_menu_draw_icons(struct Obj *menu)
{
    int i;

    for (i = 0; i < menu->icon_count; i++) {
        object_set_first_float4(&menu->icon_widget, menu->fp536[0] + g_tab_menu_icon_offset_x,
                menu->fp536[1] + g_tab_menu_icon_offset_y + g_tab_menu_icon_spacing * (float)i, 0.0f, 0.0f);
        if (menu->tab == 2) {
            int icon_id = menu->p456[i];

            if (icon_id == 5)
                hud_set_widget_value_pair(&menu->icon_widget, 60062, 5);
            else
                hud_set_widget_value_pair(&menu->icon_widget, icon_id, 0);
        } else if (menu->tab == 0) {
            int icon_variant = menu->p456[i];

            if (icon_variant == 6)
                hud_set_widget_value_pair(&menu->icon_widget, 60055, 0);
            else
                hud_set_widget_value_pair(&menu->icon_widget, menu->a452, icon_variant);
        } else {
            hud_set_widget_value_pair(&menu->icon_widget, menu->a452, menu->p456[i]);
        }
        {
            int *color = object_get_fourth_field(&menu->icon_widget);
            int not_selected = menu->tbl440[menu->tab] ^ i;
            int selected_color = 0x70FFFEED;

            *color = not_selected ? 0x60F0F0B0 : selected_color;
        }
        hud_draw_colored_quad_widget(&menu->icon_widget);
    }
}
