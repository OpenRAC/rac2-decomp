#include "common.h"
#include "structs/ui_pal.h"

extern UiState *g_ui[] __attribute__((sda));
extern void popup_set_box_value(void *, int);
extern UiState *g_ui[] __attribute__((sda));
extern void popup_set_box_value(void *, int);

/* Turns off the resident subsystem object at +0x3CF50 (PAL). */
int menu_disable_subsystem_pal(void) {
    if (g_ui[0] != 0)
        popup_set_box_value(&g_ui[0]->popup, 0);
    return 0;
}

/* Turns on the resident subsystem object at +0x3CF50 (PAL). */
int menu_enable_subsystem_pal(void) {
    if (g_ui[0] != 0)
        popup_set_box_value(&g_ui[0]->popup, 1);
    return 0;
}

