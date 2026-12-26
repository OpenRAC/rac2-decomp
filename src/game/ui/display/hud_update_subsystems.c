#include "common.h"
#include "structs/ui.h"

extern void UpdateItemStatusHud(void *);
extern void hud_update_subobject_primary(int);
extern void text_panel_update_mode(int);
extern void resident_update_bolt_counter(void);
/* Updates the HUD parts and then runs a sync step. */
void hud_update_subsystems(UiHudParts *p)
{
    UpdateItemStatusHud(&p->hud);
    hud_update_subobject_primary((int)p);
    text_panel_update_mode(&p->message_box);
    resident_update_bolt_counter();
}
