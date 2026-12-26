#include "common.h"
#include "structs/ui_us2.h"

extern void *sprite_construct(void *p);
extern char *label_construct(void *p);

/* func_00338F58 is matched in 00338F58.c. */

/* Constructs the mission screen parts (v2.00 version of mission_screen_construct): eight sub-objects at byte offsets 8, 84, 160, 236 (step 76) and 312, 384, 456, 528 (step 72) of the argument with two different helpers and returns the argument. */
void *mission_screen_construct_us2(UiMissionScreen *panel)
{
    sprite_construct(panel->sprites);
    sprite_construct(&panel->sprites[1]);
    sprite_construct(&panel->sprites[2]);
    sprite_construct(&panel->sprites[3]);
    label_construct(panel->labels);
    label_construct(&panel->labels[1]);
    label_construct(&panel->labels[2]);
    label_construct(&panel->labels[3]);
    return panel;
}
