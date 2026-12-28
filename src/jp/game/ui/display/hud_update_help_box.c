#include "common.h"
#include "structs/ui_kr.h"

extern void text_panel_update_mode(int);

/* Updates the text panel of the HUD's primary sub object. */
void hud_update_help_box_jp(UiHudParts *hud)
{
  text_panel_update_mode(&hud->help_box);
}
