#include "common.h"
#include "structs/ui_us2.h"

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

/* Sets up a small list menu: its position, two widgets and the list. */
void small_list_menu_init_us2(UiSmallListMenu *object, UiPool *argument)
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
