#include "common.h"
#include "structs/ui_kr.h"
#include "game/ui.h"
#include "game/gameplay.h"

extern void UpdateItemStatusHud_kr(struct UiHud *self);
extern void resident_update_bolt_counter_kr(void);
extern void text_panel_update_mode(int);
extern void hud_update_help_box_kr(UiHudParts *hud);

/* Updates the item status HUD, the primary HUD sub object and the text panel, then a fixed HUD hook. */
void hud_update_subsystems_kr(UiHudParts *p)
{
    UpdateItemStatusHud_kr(&p->hud);
    hud_update_help_box_kr(p);
    text_panel_update_mode(&p->message_box);
    resident_update_bolt_counter_kr();
}

void text_panel_draw_scaled(int);

/* Draws the text panel of the HUD's alternate sub object, scaled. */
void hud_draw_help_box_kr(UiHudParts *hud)
{
  text_panel_draw_scaled(&hud->help_box);
  return;
}
