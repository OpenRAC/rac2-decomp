#include "common.h"
#include "structs/ui_kr.h"
#include "game/ui.h"

extern void list_menu_set_record_table_jp(struct UiListMenu *owner, float *records);

extern UiState *g_ui[] __attribute__((sda));
extern char g_title_options_rows_jp[];

/* Sets up the text of another menu page when the menu data is loaded. */
int title_options_page_enter_jp(void)
{
    if (g_ui[0] != 0) {
        list_menu_set_enabled(&g_ui[0]->list_menu, 1);
        list_menu_set_record_table_jp(&g_ui[0]->list_menu, g_title_options_rows_jp);
    }
    return 0;
}
