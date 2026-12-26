#include "common.h"
#include "structs/moby.h"
#include "structs/moby_blocks.h"
#include "structs/hero.h"
#include "structs/vector.h"


extern int g_requested_setting_b __attribute__((sda));

/* Stores a value in a second global setting. */
void request_set_setting_b_pal(int value) {
    g_requested_setting_b = value;
}


extern int moby_step_controller_pal(void *, void *, float);

extern int moby_step_controller_pal(void *, void *, float);
