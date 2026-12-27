#include "common.h"
#include "pvars/damosel_enemy2.h"
#include "structs/moby.h"

extern void anim_start_blended_pal(char *, int, int, int);

/* Plays an animation on the moby, on its linked part, or both (bits 1 and 2 of the mask). (PAL) */
void moby_play_anim_and_link_pal(Moby *moby, int anim_id, int unused_2, int unused_3, int target_bits, float blend) {
    DamoselEnemy2Vars *vars = moby->pvars;

    if (target_bits & 1)
        anim_start_blended_pal(moby, anim_id, 0, 3);
    if (target_bits & 2)
        anim_start_blended_pal(vars->target_moby, anim_id, 0, 3);
}
