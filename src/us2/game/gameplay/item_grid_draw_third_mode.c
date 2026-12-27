#include "common.h"
#include "structs/vector.h"
#include "structs/ui_us2.h"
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

/* Draws the grid menu page for its third mode (USA v2.00 copy). */
void item_grid_draw_third_mode_us2(UiItemScreen *menu)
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

/* Draws the grid menu page for its first mode (USA v2.00 copy). */
void item_grid_draw_first_mode_us2(UiItemScreen *menu)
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

extern float g_object_offset_x_a_2 __attribute__((sda));
extern float g_object_offset_y_a_2;
extern float g_object_offset_x_b_2 __attribute__((sda));
extern float g_object_offset_y_b_2;
extern float g_object_offset_x_c_2 __attribute__((sda));
extern float g_object_offset_y_c_2;
extern float g_object_offset_x_d_2 __attribute__((sda));
extern float g_object_offset_y_d_2;

void item_screen_place_widgets_us2(UiItemScreen *menu)
{

    widget_set_position(menu->counters, g_object_offset_x_a_2 + ((Vec2f *)menu->position)->x,
            g_object_offset_y_a_2 + ((Vec2f *)menu->position)->y, 0.0f, 0.0f);
    widget_set_position(&menu->counters[1], g_object_offset_x_b_2 + ((Vec2f *)menu->position)->x,
            g_object_offset_y_b_2 + ((Vec2f *)menu->position)->y, 0.0f, 0.0f);
    widget_set_position(&menu->counters[2], g_object_offset_x_c_2 + ((Vec2f *)menu->position)->x,
            g_object_offset_y_c_2 + ((Vec2f *)menu->position)->y, 0.0f, 0.0f);
    widget_set_position(&menu->status, g_object_offset_x_d_2 + ((Vec2f *)menu->position)->x,
            g_object_offset_y_d_2 + ((Vec2f *)menu->position)->y, 0.0f, 0.0f);
}

extern char g_str_object_label_a[];
extern int g_object_desc_a_nine __attribute__((sda));
extern int g_object_desc_a_eight __attribute__((sda));
extern int g_object_desc_a_one __attribute__((sda));
extern int g_object_desc_a_two __attribute__((sda));
extern int g_object_desc_a_seven __attribute__((sda));
extern int g_object_desc_a_six __attribute__((sda));
extern int g_object_desc_a_five __attribute__((sda));

/* Draws the grid menu page for its second mode (USA v2.00 copy). */
void item_grid_draw_second_mode_us2(UiItemScreen *menu)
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
    f[9] = (int)&g_object_desc_a_nine;
    f[1] = g_object_desc_a_one;
    f[2] = g_object_desc_a_two;
    f[0] = (int)g_str_object_label_a;
    f[17] = (int)&menu->name_label;
    f[10] = (int)&menu->cursor;
    f[12] = (int)&menu->cursor_frame;
    f[15] = (int)&menu->icon;
    f[18] = (int)menu->position;
    f[8] = (int)&g_object_desc_a_eight;
    f[7] = (int)&g_object_desc_a_seven;
    f[6] = (int)&g_object_desc_a_six;
    f[5] = (int)&g_object_desc_a_five;
    f[22] = 1;
    DrawItemGrid(f);
}

extern char g_str_object_label_b[];
extern int g_object_desc_b_nine __attribute__((sda));
extern int g_object_desc_b_eight __attribute__((sda));
extern int g_object_desc_b_one __attribute__((sda));
extern int g_object_desc_b_two __attribute__((sda));
extern int g_object_desc_b_seven __attribute__((sda));
extern int g_object_desc_b_six __attribute__((sda));
extern int g_object_desc_b_five __attribute__((sda));

/* Draws the grid menu page for its fourth mode (USA v2.00 copy). */
void item_grid_draw_fourth_mode_us2(UiItemScreen *menu)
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
    f[9] = (int)&g_object_desc_b_nine;
    f[1] = g_object_desc_b_one;
    f[2] = g_object_desc_b_two;
    f[0] = (int)g_str_object_label_b;
    f[17] = (int)&menu->name_label;
    f[10] = (int)&menu->cursor;
    f[12] = (int)&menu->cursor_frame;
    f[15] = (int)&menu->icon;
    f[18] = (int)menu->position;
    f[8] = (int)&g_object_desc_b_eight;
    f[7] = (int)&g_object_desc_b_seven;
    f[6] = (int)&g_object_desc_b_six;
    f[5] = (int)&g_object_desc_b_five;
    f[22] = 1;
    DrawItemGrid(f);
}
