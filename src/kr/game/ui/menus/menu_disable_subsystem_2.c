#include "common.h"
#include "structs/ui_kr.h"
#include "game/gameplay.h"
#include "game/text.h"

extern UiState *g_ui[] __attribute__((sda));
extern void popup_set_box_value_kr(void *, int);

/* Tells the sound or menu system to turn off, then returns 0. */
int menu_disable_subsystem_kr(void) {
    if (g_ui[0] != 0)
        popup_set_box_value_kr(&g_ui[0]->popup, 0);
    return 0;
}
