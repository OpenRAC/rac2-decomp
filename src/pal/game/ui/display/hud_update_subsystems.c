#include "common.h"
#include "structs/ui_pal.h"

extern void UpdateItemStatusHud(void *);
extern void hud_update_subobject_primary(int);
extern void text_panel_update_mode(int);
extern void resident_update_bolt_counter(void);

/* Updates the HUD parts and then runs a sync step (PAL layout). */
void hud_update_subsystems_pal(UiHudParts *hud)
{
    UpdateItemStatusHud(&hud->hud);
    hud_update_subobject_primary((int)hud);
    text_panel_update_mode(&hud->message_box);
    resident_update_bolt_counter();
}

void text_panel_update_mode(int);

/* Updates a part of the HUD stored inside this object (PAL layout). */
void hud_update_subobject_primary_pal(UiHudParts *hud_ptr)
{
  text_panel_update_mode(&hud_ptr->help_box);
}

void text_panel_draw_scaled(int);

/* Draws another part of the HUD stored inside this object (PAL layout). */
void hud_update_subobject_alt_pal(UiHudParts *hud_ptr)
{
  text_panel_draw_scaled(&hud_ptr->help_box);
  return;
}

