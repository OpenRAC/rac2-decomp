#include "common.h"
#include "structs/ui.h"

extern float g_list_menu_cursor_y_step __attribute__((sda));
extern float g_list_menu_cursor_y_base;
extern float g_list_menu_cursor_x_offset __attribute__((sda));
extern void widget_set_position(void *, float, float, float, float);
/* Moves the cursor to the row of the selected entry. */
void list_menu_position_cursor(UiListMenu *self)
{
    int index = self->selected;
    float *v = self->position;
    widget_set_position(&self->cursor, g_list_menu_cursor_x_offset + v[0],
            (g_list_menu_cursor_y_base + g_list_menu_cursor_y_step * (float)index) + v[1],
            0.0f, 0.0f);
}

extern float g_list_menu_input_child_x_offset __attribute__((sda));
extern float g_list_menu_input_child_y_offset;
extern float g_list_menu_child_setting_first __attribute__((sda));
extern float g_list_menu_child_setting_second __attribute__((sda));
extern void option_list_set_position(void *, float, float);
extern void option_list_set_row_places(void *, int, int);
extern void *option_list_update(void *, int);
extern int option_list_get_selected(void *);
/* Updates the list from the player input and stores the selected entry. */
void list_menu_update_from_input(UiListMenu *self, int arg)
{
    UiOptionList *child = &self->list;
    float *position = self->position;
    option_list_set_position(child, position[0] + g_list_menu_input_child_x_offset, position[1] + g_list_menu_input_child_y_offset);
    option_list_set_row_places(child, (int)g_list_menu_child_setting_first, (int)g_list_menu_child_setting_second);
    option_list_update(child, arg);
    self->selected = option_list_get_selected(child);
}
extern float g_list_menu_label_x_offset __attribute__((sda));
extern float g_list_menu_label_y_offset;
extern float g_list_menu_item_x_offset __attribute__((sda));
extern float g_list_menu_item_y_offset;
extern float g_list_menu_scales[2] __attribute__((sda));
extern int option_list_get_count(void *);
extern void sprite_set_frame(void *, float);
extern void list_menu_noop_hook(void *);
/* Updates the list menu each frame and returns the selected entry. */
int list_menu_update(UiListMenu *self, int arg)
{
    UiSprite *child = &self->frame;
    float *position = self->position;
    float *scale;
    unsigned int index;
    widget_set_position(&self->back, g_list_menu_label_x_offset + position[0], g_list_menu_label_y_offset + position[1], 0.0f, 0.0f);
    position = self->position;
    widget_set_position(child, g_list_menu_item_x_offset + position[0], g_list_menu_item_y_offset + position[1], 0.0f, 0.0f);
    index = option_list_get_count(&self->list) - 1;
    scale = (float *)((char *)g_list_menu_scales + (index << 2));
    sprite_set_frame(&self->back, *scale);
    sprite_set_frame(child, *scale);
    list_menu_update_from_input(self, arg);
    list_menu_position_cursor(self);
    list_menu_noop_hook(self);
    return self->selected;
}
extern void *pool_alloc_cell(void *);
extern int *ui_use_cell(int, int);
extern char g_menu_widget_desc_first[], g_menu_widget_desc_second[];
extern UiState *g_ui[] __attribute__((sda));
extern float g_small_list_value_float __attribute__((sda));
extern void sprite_init(void *, void *, void *);
extern int *widget_get_colors(void *);
extern void sprite_set_image(void *, void *, int);
extern void option_list_init(void *, void *);
extern int small_list_menu_set_selected(void *, int);
/* Sets up a small list menu: its position, two panels and its scrolling list. */
void small_list_menu_init(UiSmallListMenu *object, UiPool *argument)
{
    int *allocation;
    UiSprite *first;
    UiSprite *second;
    UiOptionList *widget;
    object->pool = argument;
    if (argument) {
        allocation = ui_use_cell(16, pool_alloc_cell(argument));
        object->position = allocation;
        allocation[1] = 0;
        allocation[2] = 0;
        allocation[3] = 0;
        allocation[0] = 0;
    }
    *object->position = 250.0f;
    (object->position)[1] = 120.0f;
    first = &object->back;
    second = &object->frame;
    widget = &object->list;
    sprite_init(first, g_menu_widget_desc_first, argument);
    sprite_init(second, g_menu_widget_desc_second, argument);
    *widget_get_colors(first) = 0x60442D00;
    *widget_get_colors(second) = 0x55F0C070;
    sprite_set_image(first, g_ui[0]->images, 0x73);
    sprite_set_image(second, g_ui[0]->images, 0x74);
    sprite_set_frame(first, g_small_list_value_float);
    sprite_set_frame(second, g_small_list_value_float);
    option_list_init(widget, argument);
    option_list_set_row_places(widget, 11, 60);
    small_list_menu_set_selected(object, 0);
}
extern char g_menu_widget_desc_third[], g_menu_frame_desc[], g_menu_small_icon_desc[];
extern int g_small_list_menu_data __attribute__((sda));
extern void icon_init(void *, void *, void *);
extern void icon_set(void *, int, int);
extern void *memset(void *, int, int);
extern void option_list_set_selected(void *, int);
extern void widget_set_scale(void *, float, float, float, float);
/* Sets up a level object: it allocates the pair of positions at +0x180 and puts
   253.0 and 200.0 in it, names the four children at +0x00, +0x4C, +0xE4 and
   +0x130, gives each of them its colour and its metric, and ends with the
   object's own fields at +0x170, +0x174, +0x178 and +0x17C. */
void list_menu_init(UiListMenu *object, UiPool *arg)
{
    int *allocation;
    object->pool = arg;
    if (arg != 0) {
        allocation = ui_use_cell(16, pool_alloc_cell(arg));
        object->position = allocation;
        allocation[1] = 0;
        allocation[2] = 0;
        allocation[3] = 0;
        allocation[0] = 0;
    }
    object->enabled = 1;
    (object->position)[0] = 253.0f;
    (object->position)[1] = 200.0f;
    sprite_init(&object->back, g_menu_widget_desc_first, arg);
    sprite_init(&object->frame, g_menu_widget_desc_third, arg);
    sprite_init(&object->cursor, g_menu_frame_desc, arg);
    icon_init(&object->icon, g_menu_small_icon_desc, arg);
    option_list_init(&object->list, arg);
    *widget_get_colors(&object->back) = 0x60442D00;
    *widget_get_colors(&object->frame) = 0x55F0C070;
    *widget_get_colors(&object->cursor) = 0x70FFFEED;
    *widget_get_colors(&object->icon) = 0x60F0F0B0;
    sprite_set_frame(&object->back, 1.0f);
    sprite_set_frame(&object->frame, 1.0f);
    sprite_set_image(&object->back, g_ui[0]->images, 0xCD);
    sprite_set_image(&object->frame, g_ui[0]->images, 0xCE);
    sprite_set_image(&object->cursor, g_ui[0]->images, 0x95);
    widget_set_scale(&object->cursor, 1.0f, 1.05f, 0.0f, 0.0f);
    icon_set(&object->icon, 0xEA9D, 0);
    memset(&object->selected, 0, 4);
    widget_set_scale(&object->icon, 32.0f, 32.0f, 0.0f, 0.0f);
    object->icon_id = 0xEAA6;
    object->icon_frames = &g_small_list_menu_data;
    object->icon_count = 4;
    option_list_set_selected(&object->list, object->selected);
}

extern float g_small_list_row_spacing __attribute__((sda));
extern float g_small_list_text_x_offset __attribute__((sda));
extern int g_menu_input_flags[];
extern int small_list_menu_get_selected(void *);
extern int *widget_get_colors(void *);
extern void sprite_draw(void *);
extern void option_list_draw_rows(void *);
extern int math_ping_pong_blend_values(int, int, int, int, int);

/* Draws every row of the list menu and highlights the selected row. */
void small_list_menu_draw_rows(UiSmallListMenu *self)
{
    int count = option_list_get_count(&self->list);
    int i;
    int *slot;

    if (g_menu_input_flags[0] & 0x5000)
        math_ping_pong_blend_values(0, 0, 1, 0, 1);
    for (i = 0; i < count; i++) {
        float step = (float)i;
        widget_set_position(&self->back, (self->position)[0] + g_small_list_text_x_offset,
                      (self->position)[1] + g_small_list_row_spacing * step, 0.0f, 0.0f);
        widget_set_position(&self->frame, (self->position)[0] + g_small_list_text_x_offset,
                      (self->position)[1] + g_small_list_row_spacing * step, 0.0f, 0.0f);
        slot = widget_get_colors(&self->frame);
        *slot = small_list_menu_get_selected(self) == i ? math_ping_pong_blend_values(0x20FFFEED, 0x70FFFEED, 0x14, 0, 0) : 0x55F0C070;
        sprite_draw(&self->back);
        sprite_draw(&self->frame);
    }
    option_list_draw_rows(&self->list);
}
