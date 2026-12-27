#include "common.h"
#include "structs/hero.h"
#include "pvars/snivelak.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/animation.h"
#include "game/math.h"

extern float g_snivelak_hover_height_offset __attribute__((sda));

/* Two timed transitions of the same handle: the first drops the swung state once the
   measured clock passes the level's threshold, the second raises it below the other. */
void snivelak_switch_fly_hover_state_pal(Moby *moby)
{
    SnivelakVars *vars;
    Hero *hero;

    vars = moby->pvars;
    if (vars->has_started != 0) {
        if (vars->initial_height + g_snivelak_hover_height_offset > g_hero.motion.near_ground_point[2]) {
            vars->has_started = 0;
            vars->last_state = moby->state;
            vars->last_behavior = moby->behavior;
            moby_set_state(moby, SNIVELAK_DROPS, SNIVELAK_IN_AIR);
        }
    } else {
        hero = &g_hero;
        if (hero->state.current != HERO_STATE_BOUNCE_JUMP
            && vars->initial_height + g_snivelak_hover_height_offset < hero->motion.near_ground_point[2]) {
            vars->rise_speed = 0;
            vars->has_started = 1;
            if (moby->next_seq != 0x16)
                anim_start_blended(moby, 0x16, 0, 0x19);
            if (vars->body->next_seq == 0xA)
                anim_start_blended(vars->body, 0, 0, 0x19);
        }
    }
}
