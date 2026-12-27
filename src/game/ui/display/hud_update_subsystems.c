#include "common.h"
#include "structs/ui.h"
#include "game/ui.h"
#include "game/gameplay.h"

extern void text_panel_update_mode(int);
/* Updates the HUD parts and then runs a sync step. */
void hud_update_subsystems(UiHudParts *p)
{
    UpdateItemStatusHud(&p->hud);
    hud_update_help_box((int)p);
    text_panel_update_mode(&p->message_box);
    resident_update_bolt_counter();
}
