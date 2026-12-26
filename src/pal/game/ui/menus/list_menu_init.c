#include "common.h"
#include "structs/ui_pal.h"

extern void sprite_set_frame(void *, float);
extern void *pool_alloc_cell(void *);
extern int *ui_use_cell(int, int);
extern char g_menu_widget_desc_first[], g_menu_widget_desc_second[];
extern UiState *g_ui[] __attribute__((sda));
extern void sprite_init(void *, void *, void *);
extern int *widget_get_colors(void *);
extern void sprite_set_image(void *, void *, int);
extern void option_list_init(void *, void *);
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
void list_menu_init_pal(UiListMenu *object, UiPool *parent)
{
    int *allocation;
    object->pool = parent;
    if (parent != 0) {
        allocation = ui_use_cell(16, pool_alloc_cell(parent));
        object->position = allocation;
        allocation[1] = 0;
        allocation[2] = 0;
        allocation[3] = 0;
        allocation[0] = 0;
    }
    object->enabled = 1;
    (object->position)[0] = 253.0f;
    (object->position)[1] = 200.0f;
    sprite_init(&object->back, g_menu_widget_desc_first, parent);
    sprite_init(&object->frame, g_menu_widget_desc_third, parent);
    sprite_init(&object->cursor, g_menu_frame_desc, parent);
    icon_init(&object->icon, g_menu_small_icon_desc, parent);
    option_list_init(&object->list, parent);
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
