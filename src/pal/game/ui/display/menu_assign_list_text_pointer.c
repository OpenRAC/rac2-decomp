#include "common.h"
#include "structs/ui_pal.h"

extern UiState *g_ui[] __attribute__((sda));
extern UiState *g_ui[] __attribute__((sda));
extern void *tab_screen_get_selected_value(void *);
extern UiState *g_ui[] __attribute__((sda));

/* Stores the selected tab menu value in the object's text pointer. */
int special_page_text_update_pal(char *object) {
    if (g_ui[0] != 0)
        *(void **)(object + 0x34) = tab_screen_get_selected_value(&g_ui[0]->tab_screen);
    return 0;
}

