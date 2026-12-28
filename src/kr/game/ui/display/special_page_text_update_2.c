#include "common.h"
#include "enums/progress_flag.h"
#include "structs/pad.h"
#include "structs/menu.h"
#include "structs/ui_kr.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "globals/player_stats.h"

extern UiState *g_ui[] __attribute__((sda));

extern void *tab_screen_get_selected_value_kr(void *);

/* Gives the object its text-list pointer when the menu list exists. */
int special_page_text_update_l00_kr(MenuLabel *label) {
    if (g_ui[0] != 0)
        label->text_id = tab_screen_get_selected_value_kr(&g_ui[0]->tab_screen);
    return 0;
}

extern int g_special_items_unlock_flag __asm__("D_001AA438__gp") __attribute__((section(".sdata")));
extern unsigned char g_special_item_collected_flags __asm__("D_001ABA30__gp") __attribute__((section(".sdata")));
