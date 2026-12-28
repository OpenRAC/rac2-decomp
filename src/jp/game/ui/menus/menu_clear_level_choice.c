#include "common.h"
#include "structs/ui.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/ui.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/text.h"
#include "globals/map_marker_entry.h"

extern void msg_box_init_localized_jp(struct UiTextBox *object, int text_id, int value, int count);

extern UiState *g_ui;

/* Passes three values to the first menu panel, if the menu system exists. */
void msg_box_show_text_id_jp(int first, int second, int third) { if (g_ui != 0) msg_box_init_localized_jp(&g_ui->hud, first, second, third); }
