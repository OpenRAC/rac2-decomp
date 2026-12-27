#include "common.h"
#include "structs/moby.h"
/* boss_pick_strongest_generator is a unit of its own: it reads $gp (hence -g8), and it is built with
   -mno-split-addresses, which keeps the threshold load as one `lwc1 $f2,g_mothership_hit_damage_floor` for
   the assembler to expand through $at, as retail has it. Measured on this body:
   - in the shared -g8 unit no declaration gives that form: plain and sda make the load
     $gp-relative, and nosda splits it (`lui $v0` + `lwc1`, scheduled a word early);
   - the index and the running best are set after the early return, so the compared -1 and the
     stored -1 stay two registers and 0.0f is loaded after the test;
   - the slots are read by index: walking a pointer swaps the counter and pointer registers. */

extern Moby *g_mothership_boss_moby __attribute__((sda));

extern float g_mothership_hit_damage_floor __attribute__((nosda));

/* Stores the index of the live slot with the greatest measure above the threshold (or -1). */
void boss_pick_strongest_generator(void) {
    char *state = ((Moby *)(u8 *)g_mothership_boss_moby)->pvars;
    int index;
    float best;
    int i;

    if (*(int *)(state + 0x60C) == -1)
        return;
    index = -1;
    best = 0.0f;
    for (i = 0; i < 5; i++) {
        Moby *m = ((char **)(state + 0x358))[i];

        if (m != 0) {
            float v = *(float *)(m->pvars + 0x20);

            if (g_mothership_hit_damage_floor < v && best < v) {
                best = v;
                index = i;
            }
        }
    }
    *(int *)(state + 0x60C) = index;
}
