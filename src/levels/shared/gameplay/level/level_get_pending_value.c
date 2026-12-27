#include "common.h"

extern int g_selected_item_material_any;

/* Returns a value stored by another level. */
int level_get_pending_value(void)
{
    return g_selected_item_material_any;
}


/* Clears the pending pointer the level keeps at +0x1FC0. */
void hud_clear_message_box(void *a0) {
    int *p = *(int **)((char *)a0 + 0x1FC0);
    *p = 0;
}
