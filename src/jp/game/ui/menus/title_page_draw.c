#include "common.h"
#include "structs/menu.h"
#include "structs/ui_kr.h"
#include "structs/pad.h"
#include "game/gameplay.h"
#include "game/ui.h"

extern void small_list_menu_set_rows_jp(struct UiSmallListMenu *owner, float *records);

extern UiState *g_ui[] __attribute__((sda));
extern char g_title_rows[];

/* Sets up the text of a menu page when the menu data is loaded. */
int title_page_enter_jp(void)
{
    if (g_ui[0] != 0) {
        menu_set_value(&g_ui[0]->small_list_menu, 1);
        small_list_menu_set_rows_jp(&g_ui[0]->small_list_menu, g_title_rows);
    }
    return 0;
}
