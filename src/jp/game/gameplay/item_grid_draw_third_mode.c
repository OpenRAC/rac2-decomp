#include "common.h"
#include "structs/vector.h"
#include "structs/ui_kr.h"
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

/* Draws the grid menu page for its third mode. */
void item_grid_draw_third_mode_jp(UiItemScreen *menu)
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

/* Draws the grid menu page for its first mode. */
void item_grid_draw_first_mode_jp(UiItemScreen *menu)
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

extern float ref_JP_00348D90_00 __attribute__((sda));
extern float ref_JP_00348D90_01;
extern float ref_JP_00348D90_02 __attribute__((sda));
extern float ref_JP_00348D90_03;
extern float ref_JP_00348D90_04 __attribute__((sda));
extern float ref_JP_00348D90_05;
extern float ref_JP_00348D90_06 __attribute__((sda));
extern float ref_JP_00348D90_07;

void item_screen_place_widgets_jp(UiItemScreen *menu)
{

    widget_set_position(menu->counters, ref_JP_00348D90_00 + ((Vec2f *)menu->position)->x,
            ref_JP_00348D90_01 + ((Vec2f *)menu->position)->y, 0.0f, 0.0f);
    widget_set_position(&menu->counters[1], ref_JP_00348D90_02 + ((Vec2f *)menu->position)->x,
            ref_JP_00348D90_03 + ((Vec2f *)menu->position)->y, 0.0f, 0.0f);
    widget_set_position(&menu->counters[2], ref_JP_00348D90_04 + ((Vec2f *)menu->position)->x,
            ref_JP_00348D90_05 + ((Vec2f *)menu->position)->y, 0.0f, 0.0f);
    widget_set_position(&menu->status, ref_JP_00348D90_06 + ((Vec2f *)menu->position)->x,
            ref_JP_00348D90_07 + ((Vec2f *)menu->position)->y, 0.0f, 0.0f);
}

extern char ref_JP_00348D90_08[];
extern int ref_JP_00348D90_09 __attribute__((sda));
extern int ref_JP_00348D90_10 __attribute__((sda));
extern int ref_JP_00348D90_11 __attribute__((sda));
extern int ref_JP_00348D90_12 __attribute__((sda));
extern int ref_JP_00348D90_13 __attribute__((sda));
extern int ref_JP_00348D90_14 __attribute__((sda));
extern int ref_JP_00348D90_15 __attribute__((sda));

/* Draws the grid menu page for its second mode. */
void item_grid_draw_second_mode_jp(UiItemScreen *menu)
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
    f[9] = (int)&ref_JP_00348D90_09;
    f[1] = ref_JP_00348D90_11;
    f[2] = ref_JP_00348D90_12;
    f[0] = (int)ref_JP_00348D90_08;
    f[17] = (int)&menu->name_label;
    f[10] = (int)&menu->cursor;
    f[12] = (int)&menu->cursor_frame;
    f[15] = (int)&menu->icon;
    f[18] = (int)menu->position;
    f[8] = (int)&ref_JP_00348D90_10;
    f[7] = (int)&ref_JP_00348D90_13;
    f[6] = (int)&ref_JP_00348D90_14;
    f[5] = (int)&ref_JP_00348D90_15;
    f[22] = 1;
    DrawItemGrid(f);
}

extern char ref_JP_00348D90_16[];
extern int ref_JP_00348D90_17 __attribute__((sda));
extern int ref_JP_00348D90_18 __attribute__((sda));
extern int ref_JP_00348D90_19 __attribute__((sda));
extern int ref_JP_00348D90_20 __attribute__((sda));
extern int ref_JP_00348D90_21 __attribute__((sda));
extern int ref_JP_00348D90_22 __attribute__((sda));
extern int ref_JP_00348D90_23 __attribute__((sda));

/* Draws the grid menu page for its fourth mode. */
void item_grid_draw_fourth_mode_jp(UiItemScreen *menu)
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
    f[9] = (int)&ref_JP_00348D90_17;
    f[1] = ref_JP_00348D90_19;
    f[2] = ref_JP_00348D90_20;
    f[0] = (int)ref_JP_00348D90_16;
    f[17] = (int)&menu->name_label;
    f[10] = (int)&menu->cursor;
    f[12] = (int)&menu->cursor_frame;
    f[15] = (int)&menu->icon;
    f[18] = (int)menu->position;
    f[8] = (int)&ref_JP_00348D90_18;
    f[7] = (int)&ref_JP_00348D90_21;
    f[6] = (int)&ref_JP_00348D90_22;
    f[5] = (int)&ref_JP_00348D90_23;
    f[22] = 1;
    DrawItemGrid(f);
}
