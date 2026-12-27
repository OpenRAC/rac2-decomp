#include "common.h"
#include "pal_units.h"
#include "enums/hero_state.h"
#include "structs/hero.h"
#include "game/hero.h"
#include "game/math.h"
#include "vector_math.h"
/* hero_update_speed_targets_l22_pal, the PAL copy of hero_update_speed_targets_l22: the same C, where lit 0.024f becomes 0.0288f. */


/* Loads the level's tuning constants and starts the two subsystems. */


/* Every access names the resident block through a struct cast, so the address's
   %hi stays in one saved register and each frame of the body re-materialises
   its own %lo base. */

/* Per-frame update of the hero's effect slot (0x1870): spends the counted charges
   on the two level-specific actions, fades the effect out (releasing it at zero)
   or in, and creates it when it is allowed and absent. */


/* Sets the hero's speed targets for its current mode and state, then eases the current speeds toward them (PAL: 50 Hz rates). */
extern void hero_update_speed_targets_l22_pal(void);

/* the three routines the tuning table points at; their places differ per level */


/* Restarts the run: resets the racer's state block, plays the two subsystem
   start-ups, then arms the racer for the mode the caller asked for.
   The state block is reached through three block-scoped copies of its address,
   so each frame of the body re-materialises the base instead of keeping it
   live across the calls; the three table entries are the routines the tuning
   table points at, whose places differ from level to level. */

void hero_update_speed_targets_l22_pal(void) {
    Hero *g = &g_hero;
    switch (g->vehicle_mode) {
    case HERO_AS_RATCHET:
        g->capsule_top_target = 0.8f;
        g->capsule_bottom_target = 0.7f;
        g->capsule_radius_target = 0.45f;
        break;
    case HERO_AS_CLANK:
        g->capsule_top_target = 0.59999996f;
        g->capsule_bottom_target = 0.45000002f;
        g->capsule_radius_target = 0.3f;
        break;
    case HERO_AS_GIANT_CLANK:
        g->capsule_top_target = 5.25f;
        g->capsule_bottom_target = 4.45f;
        g->capsule_radius_target = 3.75f;
        break;
    }
    {
        Hero *g = &g_hero;
        if (g->state.control_mode == HERO_MODE_JUMP) {
            if (g->takeoff_frame < g->state_timer && !g->past_jump_apex)
                g->capsule_bottom_target = g->jump_capsule_bottom;
        } else if (g->state.current == HERO_STATE_FALL) {
            g->capsule_bottom_target = 0.5f;
        } else if (g->state.current == HERO_STATE_CROUCH) {
            g->capsule_top_target = 0.35000002f;
        } else if ((unsigned)(g->state.control_mode - 17) < 2) {
            g->capsule_top_target = 0;
            g->capsule_bottom_target = 0;
        } else if (g->on_ice_ground && g->grounded_frames) {
            g->capsule_top_target = 0.8f;
            g->capsule_bottom_target = 0.9f;
        } else {
            Hero *g = &g_hero;
            if (g->state.current == HERO_STATE_FREEZE_IN_WATER)
                g->capsule_radius_target = 0.8f;
        }
    }
    {
        Hero *g = &g_hero;
        if (g->wall_hit && g->state.prev_control_mode != HERO_MODE_WATER_SURFACE && g->state.prev2_control_mode != 18 &&
            (g->vehicle_mode != HERO_AS_RATCHET || !(g->capsule_bottom < 0.53f)) &&
            g->state.control_mode != HERO_MODE_SWIM && !g->in_water &&
            !(vec_distance_xy(g->wall_contact_point, g->motion.pos) > g->capsule_radius * 0.5f))
            return;
    }
    {
        float *speed_targets = &g_hero.capsule_top;
        Hero *g = (char *)speed_targets - 0x250;
        ApproachValue(speed_targets, g->capsule_top_target, 0.024f);
        ApproachValue(speed_targets + 1, g->capsule_bottom_target, 0.024f);
        math_spring_float_to_goal(speed_targets + 5, speed_targets + 6, g->capsule_radius_target, PAL_ACCEL(0.02f), PAL_ACCEL(0.3f), PAL_SPEED(PER_SEC(4)));
    }
}


/* plays one of three resident messages, picked by the type byte; the second argument
   is 1 or 2 depending on the caller's flag */
