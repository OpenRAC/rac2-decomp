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
    char *actor;
    int i;
    int count;

    anchor[0] = 0.0f;
    anchor[1] = -9.0f;
    anchor[2] = -3.3f;
    anchor[3] = 0.0f;
    matrix_mul_vec3(anchor, anchor, self->rot_rows);
    FastVecAdd(anchor, anchor, self->position);
    if (state->actor_10 != 0) {
        *(float *)((state->actor_10) + 0x10) = anchor[0] - 2.0f;
        *(float *)((state->actor_10) + 0x14) = anchor[1];
        *(float *)((state->actor_10) + 0x18) = anchor[2];
        *(float *)((state->actor_10) + 0x1C) = anchor[3];
    }
    if (state->actor_14 != 0) {
        *(float *)((state->actor_14) + 0x10) = anchor[0];
        *(float *)((state->actor_14) + 0x14) = anchor[1] + 1.0f;
        *(float *)((state->actor_14) + 0x18) = anchor[2];
        *(float *)((state->actor_14) + 0x1C) = anchor[3];
    }
    if (state->actor_18 != 0) {
        *(float *)((state->actor_18) + 0x10) = anchor[0];
        *(float *)((state->actor_18) + 0x14) = anchor[1] - 1.0f;
        *(float *)((state->actor_18) + 0x18) = anchor[2];
        *(float *)((state->actor_18) + 0x1C) = anchor[3];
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
        *(int *)(actor + 0xF0) = 0;
        *(int *)(actor + 0xF4) = 0;
        ((Moby *)actor)->rot[2] =
            fast_arc_tan(g_hero.motion.pos[0] - ((Moby *)actor)->position[0],
                          g_hero.motion.pos[1] - ((Moby *)actor)->position[1]);
        *(int *)(actor + 0xFC) = 0;
        switch (((Moby *)actor)->oclass) {
        case MOBY_CLASS_MEGACORP_GLADIATOR:
            armed_enemy_setup(actor, 0);
            break;
        case MOBY_CLASS_MSR_CHAINSAW_MODEL:
            actor_revive(actor, 0);
            break;
        case MOBY_CLASS_MEGACORP_SECURITY_ROBOT_FLAMETHROWER:
            flamethrower_robot_wake(actor, 0);
            break;
        case MOBY_CLASS_PX6_BLADEBALL:
            ((Moby *)actor)->position[2] = ((Moby *)actor)->position[2] + 0.5f;
            blade_ball_wake(actor, FloatToInt((float)count * PER_SEC(10)));
            break;
        }
    }
    state->actor_10 = 0;
    state->actor_14 = 0;
    state->actor_18 = 0;
}
