#include "common.h"
#include "pvars/sliding_platform.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern float fast_arc_tan(float, float);
extern int FloatToInt(float);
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
    char *held;
    int i;
    int count;

    anchor[0] = 0.0f;
    anchor[1] = -9.0f;
    anchor[2] = -3.3f;
    anchor[3] = 0.0f;
    matrix_mul_vec3(anchor, anchor, self->rot_rows);
    FastVecAdd(anchor, anchor, self->position);
    if (state->actor_10 != 0) {
        *(float *)(((char *)state->actor_10) + 0x10) = anchor[0] - 2.0f;
        *(float *)(((char *)state->actor_10) + 0x14) = anchor[1];
        *(float *)(((char *)state->actor_10) + 0x18) = anchor[2];
        *(float *)(((char *)state->actor_10) + 0x1C) = anchor[3];
    }
    if (state->actor_14 != 0) {
        *(float *)(((char *)state->actor_14) + 0x10) = anchor[0];
        *(float *)(((char *)state->actor_14) + 0x14) = anchor[1] + 1.0f;
        *(float *)(((char *)state->actor_14) + 0x18) = anchor[2];
        *(float *)(((char *)state->actor_14) + 0x1C) = anchor[3];
    }
    if (state->actor_18 != 0) {
        *(float *)(((char *)state->actor_18) + 0x10) = anchor[0];
        *(float *)(((char *)state->actor_18) + 0x14) = anchor[1] - 1.0f;
        *(float *)(((char *)state->actor_18) + 0x18) = anchor[2];
        *(float *)(((char *)state->actor_18) + 0x1C) = anchor[3];
    }
    held = state->actor_10;
    for (count = 0, i = 0; i < 3; i++) {
        Hero *hero = &g_hero;

        if (i == 1) {
            held = state->actor_14;
        }
        if (i == 2) {
            held = state->actor_18;
        }
        if (held == 0) {
            continue;
        }
        *(int *)(held + 0xF0) = 0;
        *(int *)(held + 0xF4) = 0;
        *(float *)(held + 0xF8) =
            fast_arc_tan(hero->motion.pos[0] - *(float *)(held + 0x10),
                          hero->motion.pos[1] - *(float *)(held + 0x14));
        *(int *)(held + 0xFC) = 0;
        switch (*(short *)(held + 0xAA)) {
        case 0x9CA:
            armed_enemy_setup(held, 0);
            break;
        case 0xB22:
            actor_revive(held, 0);
            break;
        case 0xC3B:
            flamethrower_robot_wake(held, 0);
            break;
        case 0xC3E:
            *(float *)(held + 0x18) = *(float *)(held + 0x18) + 0.5f;
            blade_ball_wake(held, FloatToInt((float)count * 0.16666667f));
            break;
        }
    }
    *(int *)&state->actor_10 = 0;
    *(int *)&state->actor_14 = 0;
    *(int *)&state->actor_18 = 0;
}

