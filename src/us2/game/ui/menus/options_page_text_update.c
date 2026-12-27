#include "common.h"
#include "structs/ui_us2.h"
#include "game/ui.h"
#include "structs/menu.h"

extern UiState *g_ui[] __attribute__((sda));
extern UiState *g_ui[] __attribute__((sda));
extern UiState *g_ui[] __attribute__((sda));

/* Stores the selected value of the open menu's tab menu into the given menu item. (USA v2.00) */
int options_page_text_update_us2(MenuLabel *label) {
    if (g_ui[0] != 0)
        label->text_id = tab_screen_get_selected_value(&g_ui[0]->tab_screen);
    return 0;
}
