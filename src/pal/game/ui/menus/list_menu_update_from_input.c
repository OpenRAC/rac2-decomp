#include "common.h"
#include "structs/ui_pal.h"

extern float g_list_menu_input_child_x_offset __attribute__((sda));
extern float g_list_menu_input_child_y_offset;
extern float g_list_menu_child_setting_first __attribute__((sda));
extern float g_list_menu_child_setting_second __attribute__((sda));
extern void option_list_set_position(void *, float, float);
extern void option_list_set_row_places(void *, int, int);
extern void *option_list_update(void *, int);
extern int option_list_get_selected(void *);

/* Moves the list menu's child list next to the menu, runs its selection input and stores the selected index. */
void list_menu_update_from_input_pal(UiListMenu *self, int arg)
{
    UiOptionList *child = &self->list;
    float *position = self->position;
    option_list_set_position(child, position[0] + g_list_menu_input_child_x_offset, position[1] + g_list_menu_input_child_y_offset);
    option_list_set_row_places(child, (int)g_list_menu_child_setting_first, (int)g_list_menu_child_setting_second);
    option_list_update(child, arg);
    self->selected = option_list_get_selected(child);
}

extern void widget_set_position(void *, float, float, float, float);
extern float g_list_menu_label_x_offset __attribute__((sda));
extern float g_list_menu_label_y_offset;
extern float g_list_menu_item_x_offset __attribute__((sda));
extern float g_list_menu_item_y_offset;
extern float g_list_menu_scales[2] __attribute__((sda));
extern int option_list_get_count(void *);
extern void sprite_set_frame(void *, float);
extern void list_menu_noop_hook(void *);

/* Positions and scales the list menu's parts from its entry count, handles input and returns the selected index. */
int list_menu_update_pal(UiListMenu *self, int arg)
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
