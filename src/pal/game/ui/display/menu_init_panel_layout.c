#include "common.h"
#include "structs/hud.h"
#include "game/weapons.h"

/* Sets up a pop-up menu panel with its size and starting values (PAL: slide-in value 25). */
/* authored C for independently verified level-native body */
void menu_init_panel_layout_pal(HudElement *panel) {
 weapon_menu_init_slots();
 panel->w=210;
 panel->h=200;
 panel->shown=-2;
 panel->target=25;
 panel->anim.x_offset=0;
 panel->anim.y_offset=0;
 *(s32 *)panel->fade=0;
}
