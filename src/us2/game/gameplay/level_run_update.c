#include "common.h"
#include "structs/ui_us2.h"
#include "game/ui.h"
#include "game/text.h"

extern UiState *g_ui[] __attribute__((sda));

void level_run_update_us2(void) {
    if (g_ui[0] != 0)
        hud_update_help_box(&g_ui[0]->hud);
}

extern UiState *D_L00_001A904C_6 __attribute__((sda));

/* Loads a 32-bit global pointer from a fixed data address; if non-null, tail-forwards it (offset by 0x36F28) plus ten incoming arguments to an overlay-local callee. */
void level_forward_draw_args_us2(int box, int style, int text, int mode, int center, int length, int single, int first, int second, int third)
{
    UiState *level_data = D_L00_001A904C_6;

    if (level_data != 0)
        text_draw_framed_box((int *)(&level_data->hud), box, style, text, mode, center, length, single, first, second, third);
}

extern void hud_update_subsystems_us2(void *);

/* Updates the HUD subsystems, if the resident data exists. */
void hud_update_subsystems_call_us2(void) {
    if (g_ui[0] != 0)
        hud_update_subsystems_us2(&g_ui[0]->hud);
}

extern void hud_draw_us2(void *);

/* Draws the HUD bolt counter, if the resident data exists. */
void hud_item_bolt_draw_call_us2(void) {
    if (g_ui[0] != 0)
        hud_draw_us2(&g_ui[0]->hud);
}

extern void choice_list_draw_us2(void *);

/* Calls a resident menu panel function, if the resident data exists. */
void resident_panel_call_a_us2(void) {
    if (g_ui[0] != 0)
        choice_list_draw_us2(&g_ui[0]->choice_list);
}

extern void weapon_screen_draw_us2(void *);

/* Calls a resident menu panel function, if the resident data exists. */
void resident_panel_call_b_us2(void) {
    if (g_ui[0] != 0)
        weapon_screen_draw_us2(&g_ui[0]->weapon_screen);
}

extern void gadget_screen_draw_us2(void *);

/* Calls a resident menu panel function, if the resident data exists. */
void resident_panel_call_c_us2(void) {
    if (g_ui[0] != 0)
        gadget_screen_draw_us2(&g_ui[0]->gadget_screen);
}
