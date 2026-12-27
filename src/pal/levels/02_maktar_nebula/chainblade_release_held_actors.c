#include "common.h"
#include "moby_classes.h"
#include "units.h"
#include "pvars/sliding_platform.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"

extern void armed_enemy_setup(char *, int);
extern void actor_revive(char *, int);
extern void flamethrower_robot_wake(char *, int);
extern void blade_ball_wake(char *, int);

/* Builds a four-float vector and hands it to the two vector helpers, tints the three colour
   records of the actor's state from it, then walks the three actors the state points at:
   each gets the angle to the hero written at 0xF8 and the behaviour its type selects. */
void chainblade_release_held_actors_pal(Moby *self) {
    float anchor[4];
    SlidingPlatformVars *state = self->pvars;
    Moby *actor;
    int i;
    int count;

    anchor[0] = 0.0f;
    anchor[1] = -9.0f;
    anchor[2] = -3.3f;
    anchor[3] = 0.0f;
    matrix_mul_vec3(anchor, anchor, self->rot_rows);
    FastVecAdd(anchor, anchor, self->position);
    if (state->actor_10 != 0) {
        ((Moby *)state->actor_10)->position[0] = anchor[0] - 2.0f;
        ((Moby *)state->actor_10)->position[1] = anchor[1];
        ((Moby *)state->actor_10)->position[2] = anchor[2];
        ((Moby *)state->actor_10)->position[3] = anchor[3];
    }
    if (state->actor_14 != 0) {
        ((Moby *)state->actor_14)->position[0] = anchor[0];
        ((Moby *)state->actor_14)->position[1] = anchor[1] + 1.0f;
        ((Moby *)state->actor_14)->position[2] = anchor[2];
        ((Moby *)state->actor_14)->position[3] = anchor[3];
    }
    if (state->actor_18 != 0) {
        ((Moby *)state->actor_18)->position[0] = anchor[0];
        ((Moby *)state->actor_18)->position[1] = anchor[1] - 1.0f;
        ((Moby *)state->actor_18)->position[2] = anchor[2];
        ((Moby *)state->actor_18)->position[3] = anchor[3];
    }
    actor = state->actor_10;
    for (count = 0, i = 0; i < 3; i++) {

        if (i == 1) {
            actor = state->actor_14;
        }
        if (i == 2) {
            actor = state->actor_18;
        }
        if (actor == 0) {
            continue;
        }
        actor->rot[0] = 0;
        actor->rot[1] = 0;
        actor->rot[2] =
            fast_arc_tan(g_hero.motion.pos[0] - actor->position[0],
                          g_hero.motion.pos[1] - actor->position[1]);
        actor->rot[3] = 0;
        switch (actor->oclass) {
        case MOBY_CLASS_MEGACORP_GLADIATOR: /* moby class 2506 */
            armed_enemy_setup(actor, 0);
            break;
        case MOBY_CLASS_MSR_CHAINSAW_MODEL: /* moby class 2850 */
            actor_revive(actor, 0);
            break;
        case MOBY_CLASS_MEGACORP_SECURITY_ROBOT_FLAMETHROWER: /* Megacorp Security Robot - Flamethrower */
            flamethrower_robot_wake(actor, 0);
            break;
        case MOBY_CLASS_PX6_BLADEBALL: /* PX6 BladeBall */
            actor->position[2] = actor->position[2] + 0.5f;
            blade_ball_wake(actor, FloatToInt((float)count * PER_SEC(10)));
            break;
        }
    }
    state->actor_10 = 0;
    state->actor_14 = 0;
    state->actor_18 = 0;
}
