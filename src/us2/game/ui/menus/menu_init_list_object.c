#include "common.h"
#include "structs/ui_us2.h"

extern UiState *g_ui[] __attribute__((sda));
extern void tab_screen_set_enabled(void *, int);
extern UiState *g_ui[] __attribute__((sda));
extern void *tab_screen_get_selected_value(void *);
extern UiState *g_ui[] __attribute__((sda));

/* Sets up the menu list widget and hands the object its text-list pointer. */
int help_page_text_update_us2(void *object) { UiState *root=g_ui[0]; if (root != 0) { tab_screen_set_enabled(&root->tab_screen,1); *(void **)((char *)object+0x34)=tab_screen_get_selected_value(&g_ui[0]->tab_screen); } return 0; }

extern void tab_screen_set_enabled_us2(void *, int);
extern void tab_screen_set_tables_us2(char *, char *, char *, char *);
extern void tab_screen_switch_tab_us2(char *, int);
extern char g_help_rows[];
extern char g_options_rows[];
extern char g_special_rows[];

/* Enables the extras tab menu, gives it its three tables and switches to the first tab. */
int help_page_enter_us2(void)
{
    if (g_ui[0] != 0) {
        tab_screen_set_enabled_us2(&g_ui[0]->tab_screen, 1);
        tab_screen_set_tables_us2(&g_ui[0]->tab_screen, g_help_rows, g_options_rows, g_special_rows);
        tab_screen_switch_tab_us2(&g_ui[0]->tab_screen, 0);
    }
    return 0;
}

