#include "common.h"
#include "structs/ui_us2.h"
#include "game/particles.h"
#include "game/ui.h"


/* Constructs the mission screen parts (v2.00 version of mission_screen_construct): eight sub-objects at byte offsets 8, 84, 160, 236 (step 76) and 312, 384, 456, 528 (step 72) of the argument with two different helpers and returns the argument. */
void *mission_screen_construct_us2(UiMissionScreen *screen)
{
    sprite_construct(screen->sprites);
    sprite_construct(&screen->sprites[1]);
    sprite_construct(&screen->sprites[2]);
    sprite_construct(&screen->sprites[3]);
    label_construct(screen->labels);
    label_construct(&screen->labels[1]);
    label_construct(&screen->labels[2]);
    label_construct(&screen->labels[3]);
    return screen;
}
