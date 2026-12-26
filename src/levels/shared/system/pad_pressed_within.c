#include "common.h"
#include "structs/pad.h"


/* walks the 30-entry history ring back from its head (at most arg1 entries) and returns the
   first entry's mask bits, storing how far back it was */
/* rac1-decomp src/overlays/shared/npc_dialog_and_pad_history.c: pad_pressed_within() */
int PadPressedWithin(int buttons, int frames, int *ago) {
    int known = g_pad_state.hist_count;
    int i;
    if (known >= frames)
        known = frames;
    for (i = 1; i < known + 1; i++) {
        int k = (g_pad_state.hist_idx - i + PAD_HISTORY) % PAD_HISTORY;
        if (((u32 *)&g_pad_state.hist_btn)[k] & buttons) {
            if (ago)
                *ago = i - 1;
            return ((u32 *)&g_pad_state.hist_btn)[k] & buttons;
        }
    }
    return 0;
}
