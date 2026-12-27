#include "common.h"
#include "pal_units.h"
#include "game/audio.h"
#include "game/moby.h"
#include "vector_math.h"

#include "pvars/ant_ring.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/voice.h"

/* Picks the actor's next motion slot: case 0 draws a random turn rate, case 1
   re-checks the 0x70-stride table entry before refreshing the aim. */
void ant_ring_update_pal(char *moby)
{
    Moby *obj = moby;
    AntRingVars *vars = obj->pvars;

    switch (obj->state) {
    case 0:
        moby_set_state(obj, 1, -1);
        vars->turn_speed = math_random_signed_float_range(60.0f, 90.0f) * PAL_SPEED(DEG_PER_SEC(1));
        vars->sound = -1;
        break;
    case 1: {
        s32 has_sound = vars->active;

        if (has_sound != 0) {

            if (g_sound_state.voices[vars->sound].moby != obj || g_sound_state.voices[vars->sound].state == 0)
                vars->sound = PlayMobySound(0, 4, obj);
        }
        obj->rot[2] = FastAddRotations(obj->rot[2],
            vars->turn_speed);
        break;
    }
    }
}
