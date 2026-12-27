#include "common.h"
#include "structs/ui_pal.h"
#include "game/ui.h"
#include "structs/menu.h"

extern UiState *g_ui[] __attribute__((sda));
extern UiState *g_ui[] __attribute__((sda));
extern UiState *g_ui[] __attribute__((sda));

/* Stores the selected tab menu value in the object's text pointer. */
int special_page_text_update_pal(MenuLabel *label) {
    if (g_ui[0] != 0)
        label->text_id = tab_screen_get_selected_value(&g_ui[0]->tab_screen);
    return 0;
}
