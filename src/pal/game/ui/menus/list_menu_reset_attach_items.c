#include "common.h"
#include "structs/ui_pal.h"

extern void *pool_alloc_cell(void *);
extern void *ui_use_cell(int, int);
extern void label_init(void *, void *, void *);
extern char g_list_menu_attach_widget_defaults[];

/* Resets a list menu: clears the selection and count, stores the pool, allocates its position and sets default colors. (PAL) */
void option_list_init_pal(UiOptionList *object, UiPool *data)
{
    int *position;
    object->selected = 0;
    object->count = 0;
    object->pool = data;
    if (data) {
        position = ui_use_cell(16, pool_alloc_cell(data));
        object->position = position;
        position[1] = 0; position[2] = 0; position[3] = 0; position[0] = 0;
    }
    label_init(&object->label, g_list_menu_attach_widget_defaults, data);
    object->selected_color = 0x70FFFEED;
    object->normal_color = 0x80F0F0F0;
    object->disabled_color = 0x80808080;
    object->row_height = 32;
    object->first_y = 0;
    object->text_is_pointer = 0;
    object->marks_selected = 0;
    object->marked_row = -1;
}

