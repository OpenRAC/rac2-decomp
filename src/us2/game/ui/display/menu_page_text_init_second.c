#include "common.h"
#include "structs/ui_us2.h"

extern UiState *g_ui[] __attribute__((sda));
extern void list_menu_set_enabled(char *, int);
extern void list_menu_set_record_table(char *, char *);
extern char g_title_options_rows[];

/* Sets up the text of another menu page when the menu data is loaded. */
int title_options_page_enter_us2(void)
{
    if (g_ui[0] != 0) {
        list_menu_set_enabled(&g_ui[0]->list_menu, 1);
        list_menu_set_record_table(&g_ui[0]->list_menu, g_title_options_rows);
    }
    return 0;
}

