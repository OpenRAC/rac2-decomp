#include "common.h"
#include "globals/view_params.h"
#include "structs/ui.h"
#include "game/gameplay.h"
#include "globals/hud_float_params.h"

extern ViewParams g_view_params_l00;
extern void text_panel_draw(char *);
extern void ui_nop_d(char *);

/* Draws a text panel with the screen scale set slightly smaller, unless it is hidden. */
void text_panel_draw_scaled(UiTextBox *panel)
{
    float savedScale;
    if (*(float *)(int)panel->fade == 0.0f)
        return;
    savedScale = g_view_params_l00.fov;
    g_view_params_l00.fov = 0.62f;
    UpdateViewContext();
    switch (panel->mode) {
    case 0: text_panel_draw(panel); break;
    case 2: ui_nop_d(panel); break;
    }
    g_view_params_l00.fov = savedScale;
    UpdateViewContext();
}
