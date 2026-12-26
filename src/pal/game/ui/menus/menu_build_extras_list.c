#include "common.h"
#include "structs/ui_pal.h"

extern UiState *g_ui[] __attribute__((sda));
extern void tab_screen_set_enabled_pal(void *, int);
extern void tab_screen_set_tables_pal(char *, char *, char *, char *);
extern void tab_screen_switch_tab_pal(char *, int);
extern char g_help_rows[];
extern char g_options_rows[];
extern char g_special_rows[];
extern UiState *g_ui[] __attribute__((sda));
extern UiState *g_ui[] __attribute__((sda));

/* Builds the three-entry Extras menu list and selects its first entry (PAL). */
int help_page_enter_pal(void)
{
    if (g_ui[0] != 0) {
        tab_screen_set_enabled_pal(&g_ui[0]->tab_screen, 1);
        tab_screen_set_tables_pal(&g_ui[0]->tab_screen, g_help_rows, g_options_rows, g_special_rows);
        tab_screen_switch_tab_pal(&g_ui[0]->tab_screen, 0);
    }
    return 0;
}

