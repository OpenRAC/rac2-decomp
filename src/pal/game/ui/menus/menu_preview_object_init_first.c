#include "common.h"
#include "structs/ui_pal.h"

extern UiState *g_ui[] __attribute__((sda));
extern UiState *g_ui[] __attribute__((sda));
extern void item_list_screen_set_title_mode(char *, int);
extern void item_list_screen_fill(char *, char *);
extern void item_list_screen_reset(char *);
extern void item_list_screen_set_extra_value(char *, char *);
extern char g_menu_item_table_first[];
extern char g_preview_extra_value_first[];
extern UiState *g_ui[] __attribute__((sda));

/* Sets up the first preview item menu: title mode 0, its item table and extra value (PAL). */
int weapon_help_page_enter_pal(void)
{
    if (g_ui[0] != 0) {
        item_list_screen_set_title_mode(&g_ui[0]->item_list_screen, 0);
        item_list_screen_fill(&g_ui[0]->item_list_screen, g_menu_item_table_first);
        item_list_screen_reset(&g_ui[0]->item_list_screen);
        item_list_screen_set_extra_value(&g_ui[0]->item_list_screen, g_preview_extra_value_first);
    }
    return 0;
}

extern char g_menu_item_table_second[];
extern char g_preview_extra_value_second[];

/* Sets up the second preview item menu: title mode 1, its item table and extra value (PAL). */
int gadget_help_page_enter_pal(void)
{
    if (g_ui[0] != 0) {
        item_list_screen_set_title_mode(&g_ui[0]->item_list_screen, 1);
        item_list_screen_fill(&g_ui[0]->item_list_screen, g_menu_item_table_second);
        item_list_screen_reset(&g_ui[0]->item_list_screen);
        item_list_screen_set_extra_value(&g_ui[0]->item_list_screen, g_preview_extra_value_second);
    }
    return 0;
}

