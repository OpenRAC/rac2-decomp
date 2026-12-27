#include "common.h"

extern int g_hud_mode_any;

extern int g_selected_item_material_any_2;

/* Returns a value that is stored in another level's data. */
int level_get_linked_value_a(void)
{
    return g_hud_mode_any;
}

/* Returns a second value kept in the same level data. */
int level_get_linked_value_b(void)
{
    return g_selected_item_material_any_2;
}
