#include "common.h"

extern void text_panel_update_mode(char *p);

/* Updates the mode of the text panel sub-object. */
void hud_update_help_box_l00_us2(char *p)
{
    text_panel_update_mode(p + 0x1D8C);
}

extern void text_panel_draw_scaled(char *p);

/* Draws the text panel sub-object scaled. */
void hud_draw_help_box_l00_us2(char *p)
{
    text_panel_draw_scaled(p + 0x1D8C);
}
