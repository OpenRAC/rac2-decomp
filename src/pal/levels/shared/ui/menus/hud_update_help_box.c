#include "common.h"

extern void text_panel_update_mode(char *p);

/* Updates the text panel embedded in the object (PAL copy). */
void hud_update_help_box_l00_pal(char *p)
{
    text_panel_update_mode(p + 0x1D8C);
}

extern void text_panel_draw_scaled(char *p);

/* Draws the scaled text panel embedded in the object (PAL copy). */
void hud_draw_help_box_l00_pal(char *p)
{
    text_panel_draw_scaled(p + 0x1D8C);
}
