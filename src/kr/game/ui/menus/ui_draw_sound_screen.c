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

extern void sound_screen_draw_kr(struct UiSoundScreen *object);
extern UiState *g_ui;

/* Draws a menu panel, if the menu system exists. */
void ui_draw_sound_screen_kr(void) {
    if (g_ui != 0)
        sound_screen_draw_kr(&g_ui->sound_screen);
}
