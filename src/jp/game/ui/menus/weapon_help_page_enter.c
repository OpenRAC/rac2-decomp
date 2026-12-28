#include "common.h"
#include "structs/ui_kr.h"
#include "game/ui.h"

extern void item_list_screen_set_title_mode_jp(u8 *menu, u32 mode);
extern void item_list_screen_fill_jp(struct UiItemListScreen *menu, const u8 *table);
extern void item_list_screen_reset_jp(struct UiItemListScreen *owner);
extern void menu_set_word_360_jp(struct UiItemListScreen *menu, void *value);

extern UiState *g_ui[] __attribute__((sda));
extern char g_weapons_page_items[];
extern char g_preview_extra_value_first[];

/* Sets up the first model preview object of the menu with its model data. */
int weapon_help_page_enter_jp(void)
{
    if (g_ui[0] != 0) {
        item_list_screen_set_title_mode_jp(&g_ui[0]->item_list_screen, 0);
        item_list_screen_fill_jp(&g_ui[0]->item_list_screen, g_weapons_page_items);
        item_list_screen_reset_jp(&g_ui[0]->item_list_screen);
        menu_set_word_360_jp(&g_ui[0]->item_list_screen, g_preview_extra_value_first);
    }
    return 0;
}

extern char g_gadgets_page_items[];
extern char g_preview_extra_value_second[];

/* Sets up the second model preview object of the menu with its model data. */
int gadget_help_page_enter_jp(void)
{
    if (g_ui[0] != 0) {
        item_list_screen_set_title_mode_jp(&g_ui[0]->item_list_screen, 1);
        item_list_screen_fill_jp(&g_ui[0]->item_list_screen, g_gadgets_page_items);
        item_list_screen_reset_jp(&g_ui[0]->item_list_screen);
        menu_set_word_360_jp(&g_ui[0]->item_list_screen, g_preview_extra_value_second);
    }
    return 0;
}
