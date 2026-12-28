#include "common.h"
#include "structs/ui.h"
#include "structs/memcard.h"
#include "game/ui.h"
#include "game/text.h"

extern void text_draw_framed_box_jp(struct UiTextBox *object, short *box, int style, char *text, int mode, int center,
    int length, int single, char *first, char *second, int third);

extern int D_L00_001A904C_6 __attribute__((sda));

/* Draws a framed text box with the HUD object of the level data, if level data is loaded. The
   arguments are passed on unchanged to text_draw_framed_box. */
void level_forward_draw_args_jp(void *box, int style, int text, int mode, int center, int length, int single, int first, void *second, void *third)
{
    int level_data = D_L00_001A904C_6;

    if (level_data != 0)
        text_draw_framed_box_jp((int *)(level_data + 0x36F28), box, style, text, mode, center, length, single, first, second, third);
}
