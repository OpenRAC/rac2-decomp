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


/* Implemented in moby_find_nearest_target.c. */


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
