#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern void moby_scale_owner_words_by_angles(void *a0, void *a1, void *a2, float f12, float f13, float f14);

/* func_L00_002A70F8 is defined in L00_002A70F8-glow.c. */

/* func_L00_002A74A8 is defined in L00_002A74A8-tint.c. */


/* runs a three-float setup over two resident blocks when the mode is 124, then publishes a
   height once two resident flags are clear */
void hero_update_model_wobble_pal(void)
{
    Hero *base = &g_hero;

    if (base->state.current == HERO_STATE_FREEZE_IN_WATER)
        moby_scale_owner_words_by_angles(base->moby, &base->rock_phase_a, &base->rock_phase_b,
                      0.174532949924469f, 0.031415932f, 0.04188791f);
    if (*(short *)((char *)(u8 *)base + 0x6BC) == 0)
        return;
    if (base->rail_switching != 0)
        return;
    base->moby->rot[1] = base->unk_6B0;
}
