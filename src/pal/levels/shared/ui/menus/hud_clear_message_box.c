#include "common.h"
/* hud_clear_message_box_pal, the PAL copy of hud_clear_message_box: the same C. */

/* Clears the pending pointer the level keeps at +0x1FC0. */
void hud_clear_message_box_pal(void *a0) {
    int *p = *(int **)((char *)a0 + 0x1fe0);
    *p = 0;
}
