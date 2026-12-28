#include "common.h"
#include "structs/ui_kr.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/ui.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/text.h"
#include "globals/map_marker_entry.h"

extern int gadget_screen_update_kr(struct UiGadgetScreen *menu, int buttons, int *outMode);
extern UiState *g_ui;

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int ui_update_gadget_screen_kr(int first, int second)
{
    if (g_ui != 0)
        return gadget_screen_update_kr(&g_ui->gadget_screen, first, second);
    return 0;
}
