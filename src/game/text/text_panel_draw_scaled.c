#include "common.h"
#include "structs/ui.h"

extern float g_hud_float_params[];
extern void UpdateViewContext(void);
extern void text_panel_draw(char *);
extern void ui_nop_d(char *);

/* Draws a text panel with the screen scale set slightly smaller, unless it is hidden. */
void text_panel_draw_scaled(UiTextBox *panel)
{
    float savedScale;
    if (*(float *)(int)panel->fade == 0.0f)
        return;
    savedScale = g_hud_float_params[44];
    g_hud_float_params[44] = 0.62f;
    UpdateViewContext();
    switch (panel->mode) {
    case 0: text_panel_draw(panel); break;
    case 2: ui_nop_d(panel); break;
    }
    g_hud_float_params[44] = savedScale;
    UpdateViewContext();
}
