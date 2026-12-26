#include "common.h"
#include "structs/ui_pal.h"

extern void option_list_set_row_places(void *, int, int);
extern void sprite_set_frame(void *, float);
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

/* Sets up the small list menu: position, two widgets and the list, then selects the first entry (PAL). */
void small_list_menu_init_pal(UiSmallListMenu *object, UiPool *parent)
{
    int *allocation;
    UiSprite *first;
    UiSprite *second;
    UiOptionList *widget;
    object->pool = parent;
    if (parent) {
        allocation = ui_use_cell(16, pool_alloc_cell(parent));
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
    sprite_init(first, g_menu_widget_desc_first, parent);
    sprite_init(second, g_menu_widget_desc_second, parent);
    *widget_get_colors(first) = 0x60442D00;
    *widget_get_colors(second) = 0x55F0C070;
    sprite_set_image(first, g_ui[0]->images, 0x73);
    sprite_set_image(second, g_ui[0]->images, 0x74);
    sprite_set_frame(first, g_small_list_value_float);
    sprite_set_frame(second, g_small_list_value_float);
    option_list_init(widget, parent);
    option_list_set_row_places(widget, 11, 60);
    small_list_menu_set_selected(object, 0);
}

extern void widget_set_position(void *, float, float, float, float);
extern int option_list_get_count_pal(void *);
extern float g_small_list_row_spacing __attribute__((sda));
extern float g_small_list_text_x_offset __attribute__((sda));
extern int g_menu_input_flags[];
extern int small_list_menu_get_selected_pal(void *);
extern void sprite_draw(void *);
extern void option_list_draw_rows_pal(void *);
extern int math_ping_pong_blend_values_pal(int, int, int, int, int);

/* Draws the rows of the small list menu, highlighting the selected one (PAL). */
void small_list_menu_draw_rows_pal(UiSmallListMenu *self)
{
    int count = option_list_get_count_pal(&self->list);
    int i;
    int *slot;

    if (g_menu_input_flags[0] & 0x5000)
        math_ping_pong_blend_values_pal(0, 0, 1, 0, 1);
    for (i = 0; i < count; i++) {
        float step = (float)i;
        widget_set_position(&self->back, (self->position)[0] + g_small_list_text_x_offset,
                      (self->position)[1] + g_small_list_row_spacing * step, 0.0f, 0.0f);
        widget_set_position(&self->frame, (self->position)[0] + g_small_list_text_x_offset,
                      (self->position)[1] + g_small_list_row_spacing * step, 0.0f, 0.0f);
        slot = widget_get_colors(&self->frame);
        *slot = small_list_menu_get_selected_pal(self) == i ? math_ping_pong_blend_values_pal(0x20FFFEED, 0x70FFFEED, 0x14, 0, 0) : 0x55F0C070;
        sprite_draw(&self->back);
        sprite_draw(&self->frame);
    }
    option_list_draw_rows_pal(&self->list);
}
