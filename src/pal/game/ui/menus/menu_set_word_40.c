#include "common.h"
#include "structs/ui_pal.h"
#include "globals/view_params.h"

/* menu_set_word_40_us2, the USA v2.00 copy of bar_set_max: the same C. */

 /* text width */

/* Text box laid out by text_panel_init/msg_box_init_state: text at +0xA8, its line table at +0x1D8. */
extern int sprintf(char *, char *, ...); /* formats into a buffer */
 /* screen size: [1] = height */
extern void text_box_draw_frame_pal(char *, unsigned int, unsigned int, float, float, float, float);

/* Complete boot bodies from liolu PRs #72 and #75; refreshed in one combined batch. */
void menu_set_word_40_pal(UiBar *a0, s32 a1) { a0->max = a1; }

/* a bump/free-list allocator. `p` (the parameter, moved to `$a1`) is a six-word */
 /* memset */
 /* "aTxBrack" */
 /* "aTxTop" */
/* Draws a frame when the level object exists: with the view scale at +0xB0 of g_view_params
   set to 0.62 (restored afterwards), the two sprites at +0x220C go at the left and right
   ends and the four of +0x2210 at the corners, inset by 16; the last argument is computed
   from the frame's height, then from its width. Colour = alpha << 24 | color. */
void text_box_draw_frame_pal(char *obj, unsigned int alpha, unsigned int color, float top, float bottom, float left, float right);

extern int sprintf(char *, char *, ...);

/* Writes the localised text `text_id` (with `value` as its only argument) into the
   buffer at +0x1E14 of the object, then initialises the sub-object at +0x1D6C with a
   count that defaults to 120 when the caller passes -1. The two pointers are defined
   in this order on purpose: it is what puts the buffer in $s1 and the count in $s2. */
