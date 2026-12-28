#include "common.h"
#include "structs/ui_kr.h"
#include "game/ui.h"
#include "game/gameplay.h"

extern void UpdateItemStatusHud_jp(struct UiHud *self);
extern void resident_update_bolt_counter_jp(void);
extern void text_panel_update_mode(int);
extern void hud_update_help_box_jp(UiHudParts *hud);

/* Updates the item status HUD, the primary HUD sub object and the text panel, then a fixed HUD hook. */
void hud_update_subsystems_jp(UiHudParts *p)
{
    UpdateItemStatusHud_jp(&p->hud);
    hud_update_help_box_jp(p);
    text_panel_update_mode(&p->message_box);
    resident_update_bolt_counter_jp();
}
