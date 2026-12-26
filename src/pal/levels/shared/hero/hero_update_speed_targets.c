#include "common.h"
#include "structs/hero.h"
/* func_PAL_L22_002B7B08, the PAL copy of func_L22_002B7C70: the same C, where lit 0.024f becomes 0.0288f. */


extern int hero_l22_set_move_state(int mode, int flag);

/* Loads the level's tuning constants and starts the two subsystems. */
/* func_L22_002A8B98 is defined in L22_002A8B98-init.c. */

extern float ApproachValue(float *, float, float);
extern int g_pad_pressed_flags;



/* Every access names the resident block through a struct cast, so the address's
   %hi stays in one saved register and each stretch of the body re-materialises
   its own %lo base. */

/* Per-frame update of the hero's effect slot (0x1870): spends the counted charges
   on the two level-specific actions, fades the effect out (releasing it at zero)
   or in, and creates it when it is allowed and absent. */

extern int g_pad_pressed_flags;

/* Sets the hero's speed targets for its current mode and state, then eases the current speeds toward them (PAL: 50 Hz rates). */
extern void hero_l22_update_speed_targets_pal(void);

/* the three routines the tuning table points at; their places differ per level */



/* Restarts the run: resets the racer's state block, plays the two subsystem
   start-ups, then arms the racer for the mode the caller asked for.
   The state block is reached through three block-scoped copies of its address,
   so each stretch of the body re-materialises the base instead of keeping it
   live across the calls; the three table entries are the routines the tuning
   table points at, whose places differ from level to level. */
extern float vec_distance_xy(void *, void *);
extern float ApproachValue(float *, float, float);
extern float math_spring_float_to_goal(float *, float *, float, float, float, float);

void hero_l22_update_speed_targets_pal(void) {
    Hero *hero = &g_hero;
    switch (hero->vehicle_mode) {
    case 0:
        hero->capsule_top_target = 0.8f;
        hero->capsule_bottom_target = 0.7f;
        hero->capsule_radius_target = 0.45f;
        break;
    case 1:
        hero->capsule_top_target = 0.59999996f;
        hero->capsule_bottom_target = 0.45000002f;
        hero->capsule_radius_target = 0.3f;
        break;
    case 2:
        hero->capsule_top_target = 5.25f;
        hero->capsule_bottom_target = 4.45f;
        hero->capsule_radius_target = 3.75f;
        break;
    }
    {
        Hero *hero = &g_hero;
        if (hero->state.control_mode == 4) {
            if (hero->takeoff_frame < hero->state_timer && !hero->past_jump_apex)
                hero->capsule_bottom_target = hero->jump_capsule_bottom;
        } else if (hero->state.current == 6) {
            hero->capsule_bottom_target = 0.5f;
        } else if (hero->state.current == 4) {
            hero->capsule_top_target = 0.35000002f;
        } else if ((unsigned)(hero->state.control_mode - 17) < 2) {
            hero->capsule_top_target = 0;
            hero->capsule_bottom_target = 0;
        } else if (hero->on_ice_ground && hero->grounded_frames) {
            hero->capsule_top_target = 0.8f;
            hero->capsule_bottom_target = 0.9f;
        } else {
            Hero *hero = &g_hero;
            if (hero->state.current == 0x7C)
                hero->capsule_radius_target = 0.8f;
        }
    }
    {
        Hero *hero = &g_hero;
        if (hero->wall_hit && hero->state.prev_control_mode != 18 && hero->state.prev2_control_mode != 18 &&
            (hero->vehicle_mode != 0 || !(hero->capsule_bottom < 0.53f)) &&
            hero->state.control_mode != 17 && !hero->in_water &&
            !(vec_distance_xy(hero->wall_contact_point, hero->motion.pos) > hero->capsule_radius * 0.5f))
            return;
    }
    {
        float *speed_targets = &g_hero.capsule_top;
        char *hero = (char *)speed_targets - 0x250;
        ApproachValue(speed_targets, *(float *)(hero + 0x258), 0.024f);
        ApproachValue(speed_targets + 1, *(float *)(hero + 0x25C), 0.024f);
        math_spring_float_to_goal(speed_targets + 5, speed_targets + 6, *(float *)(hero + 0x260), 0.028800001f, 0.43200004f, 0.080000006f);
    }
}

extern int hero_l22_set_move_state(int a0, int a1);

/* plays one of three resident messages, picked by the type byte; the second argument
   is 1 or 2 depending on the caller's flag */
