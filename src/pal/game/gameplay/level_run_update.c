#include "common.h"
#include "structs/ui_pal.h"
#include "game/ui.h"
#include "game/text.h"

extern UiState *g_ui[] __attribute__((sda));

/* Runs the level object update routine, if a level object is loaded. */
void level_run_update_pal(void) {
    if (g_ui[0] != 0)
        hud_update_help_box(&g_ui[0]->hud);
}

extern UiState *D_L00_001A904C_6 __attribute__((sda));

/* Loads a 32-bit global pointer from a fixed data address; if non-null, tail-forwards it (offset by 0x36F28) plus ten incoming arguments to an overlay-local callee. */
void level_forward_draw_args_pal(int box, int style, int text, int mode, int center, int length, int single, int first, int second, int third)
{
    UiState *level_data = D_L00_001A904C_6;

    if (level_data != 0)
        text_draw_framed_box((int *)(&level_data->hud), box, style, text, mode, center, length, single, first, second, third);
}

extern void hud_draw_help_box_pal(int);

/* Draws the first on-screen menu panel, if the menu system exists. */
void menu_draw_top_panel_pal(void)
{
    UiState *value = g_ui[0];

    if (value != 0)
        hud_draw_help_box_pal(&value->hud);
}
