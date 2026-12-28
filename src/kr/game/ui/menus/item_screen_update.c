#include "common.h"
#include "enums/item_id.h"
#include "structs/pad.h"
#include "structs/vector.h"
#include "structs/ui_kr.h"
#include "structs/weapon_row.h"
#include "game/math.h"

typedef struct quad {
    int v[4];
} quad;
extern int g_selected_item_material __attribute__((sda));
extern short g_missed_experience[4];
extern unsigned char g_item_owned_flags[] MACRO_ADDR;
extern quad g_grid_menu_quad_template;
extern Vec2f g_grid_menu_offsets[];
extern float g_grid_menu_cursor_x_offset __attribute__((sda));
extern float g_grid_menu_cursor_y_offset;
extern float g_grid_menu_icon_x_offset __attribute__((sda));
extern float g_grid_menu_icon_y_offset;
extern float g_grid_menu_title_x_offset __attribute__((sda));
extern float g_grid_menu_title_y_offset;
extern float g_grid_menu_text_x_offset __attribute__((sda));
extern float g_grid_menu_text_y_offset;
extern float g_grid_menu_frame_x_offset __attribute__((sda));
extern float g_grid_menu_frame_y_offset;
extern float g_grid_menu_panel_x_offset __attribute__((sda));
extern float g_grid_menu_panel_y_offset;
extern float g_grid_menu_label_x_offset __attribute__((sda));
extern float g_grid_menu_label_y_offset;
extern int weapon_set_level(int, int);
extern void item_screen_move_first_group_kr(char *, unsigned int);
extern void item_screen_move_single_kr(char *, unsigned int);
extern void item_screen_move_main_grid_kr(char *, unsigned int);
extern void item_screen_move_small_group_kr(char *, unsigned int);
extern void widget_set_position(char *, float, float, float, float);
extern int *widget_get_colors(char *);
extern void item_screen_place_widgets_kr(char *);

/* menu update: clears the index at +0x444, dispatches on the mode at +0x448 (0 to 3), stores the id of the
   selected entry in g_selected_item_material, then repositions ten widgets from the position pointer at +0x430; returns 0 */
int item_screen_update_kr(UiItemScreen *menu, unsigned int buttons)
{
    menu->selected = 0;
    g_selected_item_material = -1;
    weapon_set_level(ITEM_COMMANDO_SUIT, g_missed_experience[4]);
    switch (menu->group) {
    case 0:
        item_screen_move_first_group_kr(menu, buttons);
        break;
    case 1:
        item_screen_move_single_kr(menu, buttons);
        break;
    case 2:
        item_screen_move_main_grid_kr(menu, buttons);
        break;
    case 3:
        item_screen_move_small_group_kr(menu, buttons);
        break;
    }
    if (menu->group == 3) {
        quad table = g_grid_menu_quad_template;
        int idx = menu->selected;

        g_selected_item_material = table.v[idx];
    } else {
        int idx = menu->selected;

        if (g_item_owned_flags[idx])
            g_selected_item_material = g_weapon_table[g_item_slot_to_record[idx]].unk_06;
        if (menu->group == 2 && idx == 7 && g_item_owned_flags[49] && !g_item_owned_flags[7])
            g_selected_item_material = g_weapon_table[g_item_slot_to_record[49]].unk_06;
    }
    {
        Vec2f offset = g_grid_menu_offsets[0];
        Vec2f **pos = (Vec2f **)&menu->position;

        widget_set_position(&menu->back, g_grid_menu_cursor_x_offset + (*pos)->x, g_grid_menu_cursor_y_offset + (*pos)->y, 0.0f, 0.0f);
        widget_set_position(&menu->inner, g_grid_menu_frame_x_offset + (*pos)->x, g_grid_menu_frame_y_offset + (*pos)->y, 0.0f, 0.0f);
        widget_set_position(&menu->frame, g_grid_menu_icon_x_offset + (*pos)->x, g_grid_menu_icon_y_offset + (*pos)->y, 0.0f, 0.0f);
        widget_set_position(&menu->border, g_grid_menu_title_x_offset + (*pos)->x, g_grid_menu_title_y_offset + (*pos)->y, 0.0f, 0.0f);
        widget_set_position(&menu->cursor, g_grid_menu_text_x_offset + (*pos)->x, g_grid_menu_text_y_offset + (*pos)->y, 0.0f, 0.0f);
        widget_set_position(&menu->title, offset.x + (*pos)->x, offset.y + (*pos)->y, 0.0f, 0.0f);
        widget_set_position(&menu->hint, g_grid_menu_panel_x_offset + (*pos)->x, g_grid_menu_panel_y_offset + (*pos)->y, 0.0f, 0.0f);
        widget_set_position(&menu->name_label, g_grid_menu_label_x_offset + (*pos)->x, g_grid_menu_label_y_offset + (*pos)->y, 0.0f, 0.0f);
        widget_set_position(&menu->cursor, g_grid_menu_label_x_offset + (*pos)->x, g_grid_menu_label_y_offset + (*pos)->y, 0.0f, 0.0f);
        widget_set_position(&menu->cursor_frame, g_grid_menu_label_x_offset + (*pos)->x, g_grid_menu_label_y_offset + (*pos)->y, 0.0f, 0.0f);
    }
    if (g_pad_state.pressed_unmasked & PAD_DIRECTIONS)
        color_ping_pong(0, 0, 1, 0, 1);
    *widget_get_colors(&menu->cursor_frame) = color_ping_pong(0x60442D00, 0x70FFFEED, 20, 0, 0);
    item_screen_place_widgets_kr(menu);
    return 0;
}
