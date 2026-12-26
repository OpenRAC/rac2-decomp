#include "common.h"
#include "structs/ui_us2.h"

extern void UpdateItemStatusHud(void *);
extern void hud_update_subobject_primary(int);
extern void text_panel_update_mode(int);
extern void resident_update_bolt_counter(void);

/* Updates the item status HUD, the primary HUD sub object and the text panel, then a fixed HUD hook. (USA v2.00) */
void hud_update_subsystems_us2(UiHudParts *hud)
{
    UpdateItemStatusHud(&hud->hud);
    hud_update_subobject_primary((int)hud);
    text_panel_update_mode(&hud->message_box);
    resident_update_bolt_counter();
}

void text_panel_update_mode(int);

/* Updates the text panel of the HUD's primary sub object. (USA v2.00) */
void hud_update_subobject_primary_us2(UiHudParts *hud)
{
  text_panel_update_mode(&hud->help_box);
}

void text_panel_draw_scaled(int);

/* Draws the text panel of the HUD's alternate sub object, scaled. (USA v2.00) */
void hud_update_subobject_alt_us2(UiHudParts *hud)
{
  text_panel_draw_scaled(&hud->help_box);
  return;
}

