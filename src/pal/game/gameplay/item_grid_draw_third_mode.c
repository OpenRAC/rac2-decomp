#include "common.h"
#include "structs/vector.h"
#include "structs/ui_pal.h"
#include "game/render.h"
#include "game/ui.h"

extern char g_help_pending_entries[];
extern int g_item_grid_third_mode_desc_a __attribute__((sda));
extern int g_item_grid_third_mode_desc_b __attribute__((sda));
extern int g_item_grid_third_mode_desc_c __attribute__((sda));
extern int g_item_grid_third_mode_desc_d __attribute__((sda));
extern int g_item_grid_third_mode_desc_e __attribute__((sda));
extern int g_item_grid_third_mode_desc_f __attribute__((sda));
extern int g_item_grid_third_mode_desc_g __attribute__((sda));

/* Draws the item grid in its third mode, highlighted while the menu mode is 2. */
void item_grid_draw_third_mode_pal(UiItemScreen *menu)
{
    int f[23];

    f[16] = 0;
    f[14] = 0;
    f[11] = 0;
    f[13] = 0;
    f[20] = 0;

    f[21] = 1;
    f[19] = menu->selected;
    f[21] = menu->group == 2;
    f[3] = menu->column;
    f[4] = menu->row;
    f[9] = (int)&g_item_grid_third_mode_desc_g;
    f[1] = g_item_grid_third_mode_desc_a;
    f[2] = g_item_grid_third_mode_desc_b;
    f[0] = (int)g_help_pending_entries;
    f[17] = (int)&menu->name_label;
    f[10] = (int)&menu->cursor;
    f[12] = (int)&menu->cursor_frame;
    f[15] = (int)&menu->icon;
    f[18] = (int)menu->position;
    f[8] = (int)&g_item_grid_third_mode_desc_f;
    f[7] = (int)&g_item_grid_third_mode_desc_e;
    f[6] = (int)&g_item_grid_third_mode_desc_d;
    f[5] = (int)&g_item_grid_third_mode_desc_c;
    f[22] = 1;
    DrawItemGrid(f);
}

extern char g_grid_menu_selection_rows[];
extern int g_item_grid_first_mode_desc_a __attribute__((sda));
extern int g_item_grid_first_mode_desc_b __attribute__((sda));
extern int g_item_grid_first_mode_desc_c __attribute__((sda));
extern int g_item_grid_first_mode_desc_d __attribute__((sda));
extern int g_item_grid_first_mode_desc_e __attribute__((sda));
extern int g_item_grid_first_mode_desc_f __attribute__((sda));
extern int g_item_grid_first_mode_desc_g __attribute__((sda));

/* Draws the item grid in its first mode, highlighted while the menu mode is 0. */
void item_grid_draw_first_mode_pal(UiItemScreen *menu)
{
    int f[23];

    f[16] = 0;
    f[14] = 0;
    f[11] = 0;
    f[13] = 0;
    f[20] = 0;

    f[21] = 1;
    f[19] = menu->selected;
    f[21] = menu->group == 0;
    f[3] = menu->column;
    f[4] = menu->row;
    f[9] = (int)&g_item_grid_first_mode_desc_g;
    f[1] = g_item_grid_first_mode_desc_a;
    f[2] = g_item_grid_first_mode_desc_b;
    f[0] = (int)g_grid_menu_selection_rows;
    f[17] = (int)&menu->name_label;
    f[10] = (int)&menu->cursor;
    f[12] = (int)&menu->cursor_frame;
    f[15] = (int)&menu->icon;
    f[18] = (int)menu->position;
    f[8] = (int)&g_item_grid_first_mode_desc_f;
    f[7] = (int)&g_item_grid_first_mode_desc_e;
    f[6] = (int)&g_item_grid_first_mode_desc_d;
    f[5] = (int)&g_item_grid_first_mode_desc_c;
    f[22] = 1;
    DrawItemGrid(f);
}

extern float g_object_offset_x_a __attribute__((sda));
extern float g_object_offset_y_a;
extern float g_object_offset_x_b __attribute__((sda));
extern float g_object_offset_y_b;
extern float g_object_offset_x_c __attribute__((sda));
extern float g_object_offset_y_c;
extern float g_object_offset_x_d __attribute__((sda));
extern float g_object_offset_y_d;

/* Places four of the grid menu's widgets relative to the menu position. */
void item_screen_place_widgets_pal(UiItemScreen *menu)
{

    widget_set_position(menu->counters, g_object_offset_x_a + ((Vec2f *)menu->position)->x,
            g_object_offset_y_a + ((Vec2f *)menu->position)->y, 0.0f, 0.0f);
    widget_set_position(&menu->counters[1], g_object_offset_x_b + ((Vec2f *)menu->position)->x,
            g_object_offset_y_b + ((Vec2f *)menu->position)->y, 0.0f, 0.0f);
    widget_set_position(&menu->counters[2], g_object_offset_x_c + ((Vec2f *)menu->position)->x,
            g_object_offset_y_c + ((Vec2f *)menu->position)->y, 0.0f, 0.0f);
    widget_set_position(&menu->status, g_object_offset_x_d + ((Vec2f *)menu->position)->x,
            g_object_offset_y_d + ((Vec2f *)menu->position)->y, 0.0f, 0.0f);
}

extern char g_str_menu_item_a[];
extern int g_menu_field_nine_a __attribute__((sda));
extern int g_menu_field_eight_a __attribute__((sda));
extern int g_menu_field_one_a __attribute__((sda));
extern int g_menu_field_two_a __attribute__((sda));
extern int g_menu_field_seven_a __attribute__((sda));
extern int g_menu_field_six_a __attribute__((sda));
extern int g_menu_field_five_a __attribute__((sda));

/* Draws the item grid in its second mode, highlighted while the menu mode is 1. */
void item_grid_draw_second_mode_pal(UiItemScreen *menu)
{
    int f[23];

    f[16] = 0;
    f[14] = 0;
    f[11] = 0;
    f[13] = 0;
    f[20] = 0;

    f[21] = 1;
    f[19] = menu->selected;
    f[21] = menu->group == 1;
    f[3] = menu->column;
    f[4] = menu->row;
    f[9] = (int)&g_menu_field_nine_a;
    f[1] = g_menu_field_one_a;
    f[2] = g_menu_field_two_a;
    f[0] = (int)g_str_menu_item_a;
    f[17] = (int)&menu->name_label;
    f[10] = (int)&menu->cursor;
    f[12] = (int)&menu->cursor_frame;
    f[15] = (int)&menu->icon;
    f[18] = (int)menu->position;
    f[8] = (int)&g_menu_field_eight_a;
    f[7] = (int)&g_menu_field_seven_a;
    f[6] = (int)&g_menu_field_six_a;
    f[5] = (int)&g_menu_field_five_a;
    f[22] = 1;
    DrawItemGrid(f);
}

extern char g_str_menu_item_b[];
extern int g_menu_field_nine_b __attribute__((sda));
extern int g_menu_field_eight_b __attribute__((sda));
extern int g_menu_field_one_b __attribute__((sda));
extern int g_menu_field_two_b __attribute__((sda));
extern int g_menu_field_seven_b __attribute__((sda));
extern int g_menu_field_six_b __attribute__((sda));
extern int g_menu_field_five_b __attribute__((sda));

/* Draws the item grid in its fourth mode, highlighted while the menu mode is 3. */
void item_grid_draw_fourth_mode_pal(UiItemScreen *menu)
{
    int f[23];

    f[16] = 0;
    f[14] = 0;
    f[11] = 0;
    f[13] = 0;
    f[20] = 0;

    f[21] = 1;
    f[19] = menu->selected;
    f[21] = menu->group == 3;
    f[3] = menu->column;
    f[4] = menu->row;
    f[9] = (int)&g_menu_field_nine_b;
    f[1] = g_menu_field_one_b;
    f[2] = g_menu_field_two_b;
    f[0] = (int)g_str_menu_item_b;
    f[17] = (int)&menu->name_label;
    f[10] = (int)&menu->cursor;
    f[12] = (int)&menu->cursor_frame;
    f[15] = (int)&menu->icon;
    f[18] = (int)menu->position;
    f[8] = (int)&g_menu_field_eight_b;
    f[7] = (int)&g_menu_field_seven_b;
    f[6] = (int)&g_menu_field_six_b;
    f[5] = (int)&g_menu_field_five_b;
    f[22] = 1;
    DrawItemGrid(f);
}
