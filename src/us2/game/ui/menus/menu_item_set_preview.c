#include "common.h"
#include "structs/ui_us2.h"

extern UiState *g_ui[] __attribute__((sda));
extern UiState *g_ui[] __attribute__((sda));
extern UiState *g_ui[] __attribute__((sda));
extern void *tab_screen_get_selected_value(void *);

/* Stores the selected value of the open menu's tab menu into the given menu item. (USA v2.00) */
int options_page_text_update_us2(char *object) {
    if (g_ui[0] != 0)
        *(void **)(object + 0x34) = tab_screen_get_selected_value(&g_ui[0]->tab_screen);
    return 0;
}

