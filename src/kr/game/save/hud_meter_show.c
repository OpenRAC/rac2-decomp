#include "common.h"
#include "structs/ui_kr.h"
#include "structs/memcard.h"
#include "game/ui.h"
#include "game/text.h"

extern UiState *g_ui[] __attribute__((sda));

/* Passes a value on to another part of the level object, if one is loaded. */
void hud_meter_show_kr(int value) {
    if (g_ui[0] != 0)
        meter_show(&g_ui[0]->hud.hud.meter, value);
}
