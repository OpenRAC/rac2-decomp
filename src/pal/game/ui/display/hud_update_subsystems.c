#include "common.h"
#include "structs/ui_pal.h"
#include "game/ui.h"
#include "game/gameplay.h"

extern void text_panel_update_mode(int);

/* Updates the HUD parts and then runs a sync step (PAL layout). */
void hud_update_subsystems_pal(UiHudParts *p)
{
    UpdateItemStatusHud(&p->hud);
    hud_update_help_box((int)p);
    text_panel_update_mode(&p->message_box);
    resident_update_bolt_counter();
}

void text_panel_update_mode(int);

/* Updates a part of the HUD stored inside this object (PAL layout). */
void hud_update_help_box_pal(UiHudParts *hud_ptr)
{
  text_panel_update_mode(&hud_ptr->help_box);
}

void text_panel_draw_scaled(int);

/* Draws another part of the HUD stored inside this object (PAL layout). */
void hud_draw_help_box_pal(UiHudParts *hud)
{
  text_panel_draw_scaled(&hud->help_box);
  return;
}
