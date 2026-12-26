#include "common.h"
#include "structs/ui_us2.h"
#include "structs/weapon_row.h"

typedef struct vec2 {
    float x;
    float y;
} vec2;
typedef struct quad {
    int v[4];
} quad;
extern int g_selected_item_material __attribute__((sda));
extern short g_player_state_shorts[4];
extern unsigned char g_item_owned_flags[];
extern u8 g_item_slot_to_record[];
extern WeaponRow g_weapon_table[];
extern int g_menu_input_flags[];
extern quad g_grid_menu_quad_template;
extern vec2 g_grid_menu_offsets[];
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
extern int menu_seek_chain_entry(int, int);
extern void item_screen_move_first_group(char *, unsigned int);
extern void item_screen_move_single(char *, unsigned int);
extern void item_screen_move_main_grid(char *, unsigned int);
extern void item_screen_move_small_group(char *, unsigned int);
extern void widget_set_position(char *, float, float, float, float);
extern int math_ping_pong_blend_values(int, int, int, int, int);
extern int *widget_get_colors(char *);
extern void item_screen_place_widgets(char *);

/* menu update: clears the index at +0x444, dispatches on the mode at +0x448 (0 to 3), stores the id of the
   selected entry in D_001ADB10, then repositions ten widgets from the position pointer at +0x430; returns 0 */
int item_screen_update_us2(UiItemScreen *self, unsigned int buttons)
{
    self->selected = 0;
    g_selected_item_material = -1;
    menu_seek_chain_entry(6, g_player_state_shorts[4]);
    switch (self->group) {
    case 0:
        item_screen_move_first_group(self, buttons);
        break;
    case 1:
        item_screen_move_single(self, buttons);
        break;
    case 2:
        item_screen_move_main_grid(self, buttons);
        break;
    case 3:
        item_screen_move_small_group(self, buttons);
        break;
    }
    if (self->group == 3) {
        quad table = g_grid_menu_quad_template;
        int idx = self->selected;

        g_selected_item_material = table.v[idx];
    } else {
        int idx = self->selected;

        if (g_item_owned_flags[idx])
            g_selected_item_material = g_weapon_table[g_item_slot_to_record[idx]].unk_06;
    }
    {
        float zero = 0.0f;
        vec2 offset = g_grid_menu_offsets[0];
        vec2 **pos = (vec2 **)&self->position;

        widget_set_position(&self->back, g_grid_menu_cursor_x_offset + (*pos)->x, g_grid_menu_cursor_y_offset + (*pos)->y, zero, zero);
        widget_set_position(&self->inner, g_grid_menu_frame_x_offset + (*pos)->x, g_grid_menu_frame_y_offset + (*pos)->y, zero, zero);
        widget_set_position(&self->frame, g_grid_menu_icon_x_offset + (*pos)->x, g_grid_menu_icon_y_offset + (*pos)->y, zero, zero);
        widget_set_position(&self->border, g_grid_menu_title_x_offset + (*pos)->x, g_grid_menu_title_y_offset + (*pos)->y, zero, zero);
        widget_set_position(&self->cursor, g_grid_menu_text_x_offset + (*pos)->x, g_grid_menu_text_y_offset + (*pos)->y, zero, zero);
        widget_set_position(&self->title, offset.x + (*pos)->x, offset.y + (*pos)->y, zero, zero);
        widget_set_position(&self->hint, g_grid_menu_panel_x_offset + (*pos)->x, g_grid_menu_panel_y_offset + (*pos)->y, zero, zero);
        widget_set_position(&self->name_label, g_grid_menu_label_x_offset + (*pos)->x, g_grid_menu_label_y_offset + (*pos)->y, zero, zero);
        widget_set_position(&self->cursor, g_grid_menu_label_x_offset + (*pos)->x, g_grid_menu_label_y_offset + (*pos)->y, zero, zero);
        widget_set_position(&self->cursor_frame, g_grid_menu_label_x_offset + (*pos)->x, g_grid_menu_label_y_offset + (*pos)->y, zero, zero);
    }
    if (g_menu_input_flags[0] & 0xF000)
        math_ping_pong_blend_values(0, 0, 1, 0, 1);
    *widget_get_colors(&self->cursor_frame) = math_ping_pong_blend_values(0x60442D00, 0x70FFFEED, 20, 0, 0);
    item_screen_place_widgets(self);
    return 0;
}
