#include "common.h"
#include "structs/hud.h"

extern HudElement g_hud_elements_l00[];

/* Runs the callback the slot at g_hud_elements_l00[a0 & HUD_SLOT_BITS] holds, and answers whether it
   had one: the callback takes the slot itself, so the pointer stays live across the
   call, as the retail keeps it in $a0 while the callback sits in $v0. */
int hud_init_element(u32 slot_index)
{
    HudElement *element = &g_hud_elements_l00[slot_index & HUD_SLOT_BITS];
    int r = 0;

    if (element != 0 && element->init != 0) {
        element->init(element);
        r = 1;
    }
    return r;
}
