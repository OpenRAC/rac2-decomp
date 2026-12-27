#include "common.h"
#include "structs/ui_us2.h"
#include "game/text.h"
#include "globals/view_params.h"

/* msg_box_init_localized_us2, the USA v2.00 copy of msg_box_init_localized: the same C, where rename msg_box_init_state becomes msg_box_init_state_us2. */

 /* text width */

/* Text box laid out by text_panel_init/msg_box_init_state_us2: text at +0xA8, its line table at +0x1D8. */
extern int sprintf(char *, char *, ...); /* formats into a buffer */
 /* screen size: [1] = height */

/* a bump/free-list allocator. `p` (the parameter, moved to `$a1`) is a six-word */
 /* memset */
 /* "aTxBrack" */
 /* "aTxTop" */
/* Initialises an object: two float stores through the pointer at +0, clears byte +423, stores an int at +440, calls a callee with (this+168, -1) storing its result at +468 and the address at +472, sets +432 to 1 and writes 1.0f through the pointer at +4. */
void msg_box_init_state_us2(char *p, int a1, int a2, float f12, float f13);

/* Draws a frame when the level object exists: with the view scale at +0xB0 of g_view_params
   set to 0.62 (restored afterwards), the two sprites at +0x220C go at the left and right
   ends and the four of +0x2210 at the corners, inset by 16; the last argument is computed
   from the frame's height, then from its width. Colour = alpha << 24 | color. */
void text_box_draw_frame(char *obj, unsigned int alpha, unsigned int color, float top, float bottom, float left, float right);

extern int sprintf(char *, char *, ...);

/* Writes the localised text `text_id` (with `value` as its only argument) into the
   buffer at +0x1E14 of the object, then initialises the sub-object at +0x1D6C with a
   count that defaults to 120 when the caller passes -1. The two pointers are defined
   in this order on purpose: it is what puts the buffer in $s1 and the count in $s2. */
void msg_box_init_localized_us2(UiTextBox *object, int text_id, int value, int count)
{
    char *sub = (char *)object + 0x1d8c;
    int limit = (count == -1) ? 120 : count;
    char *buffer = (char *)object + 0x1e34;

    sprintf(buffer, GetLocalizedString(text_id), value);
    msg_box_init_state_us2(sub, 2, limit, 255.0f, 135.0f);
}
