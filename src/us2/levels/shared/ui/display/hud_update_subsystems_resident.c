#include "common.h"
#include "structs/ui_us2.h"

extern UiState *g_ui[] __attribute__((sda));
extern void hud_update_subsystems_us2(void *);

/* Updates the HUD subsystems of the resident data, if loaded. */
void hud_update_subsystems_resident_us2(void) {
    if (g_ui[0] != 0)
        hud_update_subsystems_us2(&g_ui[0]->hud);
}


extern void hud_item_bolt_draw_us2(void *);

/* Draws the bolt HUD item of the resident data, if loaded. */
void hud_item_bolt_draw_resident_us2(void) {
    if (g_ui[0] != 0)
        hud_item_bolt_draw_us2(&g_ui[0]->hud);
}


extern void choice_list_draw_us2(void *);

/* Runs the per-frame routine of the resident-data sub-object at +0x39160, if loaded. */
void resident_sub_39160_update_us2(void) {
    if (g_ui[0] != 0)
        choice_list_draw_us2(&g_ui[0]->choice_list);
}



extern void weapon_screen_draw_us2(void *);

/* Runs the per-frame routine of the resident-data sub-object at +0x39620, if loaded. */
void resident_sub_39620_update_us2(void) {
    if (g_ui[0] != 0)
        weapon_screen_draw_us2(&g_ui[0]->weapon_screen);
}


extern void gadget_screen_draw_us2(void *);

/* Runs the per-frame routine of the resident-data sub-object at +0x39AF0, if loaded. */
void resident_sub_39af0_update_us2(void) {
    if (g_ui[0] != 0)
        gadget_screen_draw_us2(&g_ui[0]->gadget_screen);
}


