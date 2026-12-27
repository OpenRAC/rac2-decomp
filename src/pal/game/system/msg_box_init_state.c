#include "common.h"
#include "structs/ui_pal.h"
#include "game/gameplay.h"
#include "game/text.h"

/* msg_box_init_state_pal, the PAL copy of msg_box_init_state: the same C, plus a store of the second argument at +0x1C4. */
/* Sets up a message box: position, mode and duration, and measures its text width. */
void msg_box_init_state_pal(UiTextBox *box, int mode, int duration, float x, float y)
{
    char *text = (char *)box->text;

    box->kind = mode;
    *(float *)((int)box->position) = x;
    *(float *)((int)box->position + 4) = y;
    box->text[255] = 0;
    box->timer = duration;
    *(int *)box->lines = (int)text;
    box->max_width = text_measure_width_small((unsigned char *)text, -1);
    box->line_count = 1;
    *(float *)((int)box->fade) = 1.0f;
}

extern void text_box_layout_lines_pal(void *, int, int, float, float);

/* clamps a caller-supplied terminator value (-1 meaning unset) to 360, then runs two callees on two sub-objects of one handle, the second with a float pair */
void msg_box_init_long_pal(UiTextBox *screen, int textValue, int requestedDuration)
{
    int duration = (requestedDuration == -1) ? 300 : requestedDuration;
    int textBox = (int)screen + 8156;

    strncpy((void *)((int)screen + 8324), textValue, 255);
    text_box_layout_lines_pal((void *)textBox, 2, duration, 255.0f, 80.0f);
}

/* clamps a caller-supplied terminator value (-1 meaning unset) to 180, then runs two callees on two sub-objects of one handle, the second with a float pair */
void msg_box_init_short_pal(UiTextBox *screen, int textValue, int requestedDuration)
{
    int duration = (requestedDuration == -1) ? 150 : requestedDuration;
    int textBox = (int)screen + 7564;

    strncpy((void *)((int)screen + 7732), textValue, 254);
    text_box_layout_lines_pal((void *)textBox, 2, duration, 255.0f, 123.0f);
}
