#include "common.h"
#include "structs/ui.h"
#include "game/gameplay.h"
#include "game/text.h"

/* Prepares a short (about three seconds) message with its text value and position on screen. */
void msg_box_init_short(UiTextBox *screen, int textValue, int requestedDuration)
{
    int duration = (requestedDuration == -1) ? 180 : requestedDuration;
    int textBox = (int)screen + 7532;

    strncpy((void *)((int)screen + 7700), textValue, 254);
    LayoutTextBoxLines((void *)textBox, 1, duration, 255.0f, 123.0f);
}

/* Does nothing. */
void ui_nop_b(void)
{
}

/* text_panel_update_fade needs $gp-relative data: it lives in the -g8 sibling file. */

/* Does nothing. */
void ui_nop_c(void)
{
}
