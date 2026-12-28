#include "common.h"
#include "structs/ui_kr.h"
#include "game/ui.h"
#include "game/gameplay.h"

void text_panel_draw_scaled(int);

/* Draws the text panel of the HUD's alternate sub object, scaled. */
void hud_draw_help_box_jp(UiHudParts *hud)
{
  text_panel_draw_scaled(&hud->help_box);
  return;
}
