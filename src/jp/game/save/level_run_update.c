#include "common.h"
#include "structs/ui_kr.h"
#include "structs/memcard.h"
#include "game/ui.h"
#include "game/text.h"

extern void hud_update_help_box_jp(void *hud);

extern UiState *g_ui[] __attribute__((sda));

/* Runs the level object update routine, if a level object is loaded. */
void level_run_update_jp(void) {
    if (g_ui[0] != 0)
        hud_update_help_box_jp(&g_ui[0]->hud);
}
