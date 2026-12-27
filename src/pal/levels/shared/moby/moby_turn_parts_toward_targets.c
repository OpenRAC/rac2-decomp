#include "common.h"
#include "pal_units.h"

#include "pvars/taxi.h"
#include "structs/moby.h"
#include "game/moby.h"
extern f32 g_route_moby_bob_height __attribute__((sda));
extern f32 g_route_moby_bob_speed __attribute__((sda));
extern f32 g_route_moby_wobble_angle __attribute__((sda));
extern f32 g_route_moby_tilt_wobble_speed __attribute__((sda));
extern f32 g_route_moby_turn_wobble_speed __attribute__((sda));

/* Turns the two moving parts of the object toward their targets, except while it is in states 5 or 7 (PAL: 50 Hz rates). */
void moby_turn_parts_toward_targets_pal(Moby *moby) {
    u8 state;
    TaxiVars *vars;

    state = moby->state;
    vars = moby->pvars;
    if ((state != 5) && (state != 7)) {
        moby_bob(moby, &vars->bob_phase, &vars->bob_speed, g_route_moby_bob_height, g_route_moby_bob_speed * PAL_SPEED(DEG_PER_SEC(1)), vars->base_z);
    }
    moby_wobble(moby, &vars->wobble_phase, &vars->wobble_turn, g_route_moby_wobble_angle, g_route_moby_tilt_wobble_speed * PAL_SPEED(DEG_PER_SEC(1)), g_route_moby_turn_wobble_speed * PAL_SPEED(DEG_PER_SEC(1)));
}
