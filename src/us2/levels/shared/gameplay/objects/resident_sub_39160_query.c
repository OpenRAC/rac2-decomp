#include "common.h"
#include "structs/ui_us2.h"

extern UiState *g_ui;
extern int menu_choice_list_update_widgets_us2(void *, int);

/* Calls the resident-data sub-object routine at +0x39160 with a value, or returns 0 when no resident data is loaded. */
int resident_sub_39160_query_us2(int value) {
    if (g_ui != 0)
        return menu_choice_list_update_widgets_us2(&g_ui->choice_list, value);
    return 0;
}

extern int weapon_screen_update_us2(void *, int);

/* Calls the resident-data sub-object routine at +0x39620 with a value, or returns 0 when no resident data is loaded. */
int resident_sub_39620_query_us2(int value) {
    if (g_ui != 0)
        return weapon_screen_update_us2(&g_ui->weapon_screen, value);
    return 0;
}
