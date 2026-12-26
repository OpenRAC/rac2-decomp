#include "common.h"
#include "pvars/spawner1885.h"
#include "structs/voice.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "game/render.h"

typedef float Vector[4] __attribute__((aligned(16)));


/* func_L06_0033BDC0 is matched in L06_0033BDC0-scene-g8.c. */


/* Implemented in L06_00361728-helpers.c. */

/* func_L06_003660F0 is matched in L06_003660F0.c (built with -mno-split-addresses). */


/* func_L06_003C5ED8 is in L06_003C5ED8.c. */

/* func_L06_003D0AC8 is defined in L06_003D0AC8.c. */


/* runs a moby's timer down and picks the dying or the revived path from what is left */
void spawner_update_damage_timer_pal(Moby *moby, Spawner1885Vars *vars)
{
    float damage_step = moby_update_aim_target_strength(moby, moby_get_hit(moby, 0xC30000, 0));

    if (damage_step > 0.0f) {
        float time_left = vars->time_left - damage_step;

        vars->time_left = time_left;
        if (time_left > 0.0f) {
            vars->fade.color[0] = 0x5A;
            gfx_start_color_fade(moby, (char *)vars + 0x50);
        } else {
            SetDeathBits(moby, 0, 3);
            moby->state = 2;
            vars->fade.color[0] = 0x78;
            gfx_start_color_fade(moby, (char *)vars + 0x50);
        }
    }
    moby->hit_slot = 0xFF;
    gfx_update_color_fade(moby, (char *)vars + 0x50);
}


/* func_L06_003F3800 is matched in L06_003F3800-g8.c. */

/* func_L06_003F3EF0 is defined in L06_003F3EF0-helpers.c. */


/* func_L06_003FDA08 is matched in L06_0033BDC0-g8.c (it takes the $gp addresses of small-data objects). */

/* func_L06_003FDEB8 is in L06_003FE178-g8.c. */

/* func_L06_003FE178 is in L06_003FE178-g8.c. */

/* func_L06_00400498 is in L06_00400498-g8.c. */

/* func_L06_004012B0 is in L06_004012B0.c. */

/* func_L06_00402230 is matched in L06_00402230.c (built with -g). */

/* func_L06_00403F60 is matched in L06_0033BDC0-g8.c (it reaches a global through $gp). */


/* func_L06_00419CA8 is defined in L06_00419CA8-g8.c. */

