#include "common.h"

/* Clears the pending pointer the level keeps at +0x1FC0. */
void hud_clear_message_box_jp(void *a0) {
    int *p = *(int **)((char *)a0 + 0x1fe0);
    *p = 0;
}
