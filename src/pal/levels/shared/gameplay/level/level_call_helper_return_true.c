#include "common.h"

extern void ui_update_help_box_l00_pal(void);

/* Calls a level helper and returns 1, so the hook it is stored as always reports success. */
int level_call_helper_return_true_pal(void) {
    ui_update_help_box_l00_pal();
    return 1;
}
