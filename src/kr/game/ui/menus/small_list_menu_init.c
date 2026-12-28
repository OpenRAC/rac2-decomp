#include "common.h"
#include "structs/pad.h"
#include "structs/ui_kr.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/particles.h"
#include "game/text.h"

extern void menu_set_words_b8_bc_kr(void *, int, int);

extern int *ui_use_cell(int, int);
extern char g_menu_widget_desc_first[], g_menu_widget_desc_second[];
extern UiState *g_ui[] __attribute__((sda));
extern float g_small_list_value_float __attribute__((sda));
extern int *widget_get_colors(void *);
extern void option_list_init_kr(void *, void *);
extern int small_list_menu_set_selected(void *, int);
/* Sets up a small list menu: its position, two panels and its scrolling list. */
void small_list_menu_init_kr(UiSmallListMenu *object, UiPool *argument)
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
    object->position[1] = 120.0f;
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
    option_list_init_kr(widget, argument);
    menu_set_words_b8_bc_kr(widget, 11, 60);
    small_list_menu_set_selected(object, 0);
}

