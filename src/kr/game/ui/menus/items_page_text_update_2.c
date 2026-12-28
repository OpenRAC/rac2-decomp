#include "common.h"
#include "structs/music.h"
#include "structs/pad.h"
#include "structs/menu.h"
#include "structs/ui_kr.h"
#include "game/gameplay.h"
#include "game/ui.h"
#include "game/weapons.h"

extern int item_screen_get_selected_text_kr(struct UiItemScreen *state);
extern UiState *g_ui[] __attribute__((sda));

/* Points the object at the menu panel data, if a panel exists. */
int items_page_text_update_l00_kr(MenuLabel *label) {
    if (g_ui[0] != 0)
        label->text_id = item_screen_get_selected_text_kr(&g_ui[0]->item_screen);
    return 0;
}
