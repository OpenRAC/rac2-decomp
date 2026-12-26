#include "common.h"
#include "structs/hero.h"

/* Publishes the argument into the resident word, with 0xFFFFFFFF becoming 5. */
void hero_set_anim_mode_pal(int value)
{
    if (value == -1)
        value = 4;
    g_hero.queued_frame_request = value;
}


