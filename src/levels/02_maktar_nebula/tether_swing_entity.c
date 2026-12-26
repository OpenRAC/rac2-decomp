#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct TetherSwingVars {
    /* 0x00 */ u8 pad_00[0x44];
    /* 0x44 */ f32 radius;
} TetherSwingVars;

/* func_L02_003E8E90 is a unit of its own: it needs the opt-in quadword-copy profile
   (-frac2-qcopy), which gives retail's `lq`/`sq` with a register address. It reads $gp data,
   hence -G8. */

typedef int TI128 __attribute__((mode(TI)));

extern unsigned char *g_moby_l02_pool[3] __attribute__((sda));


/* Two plain words, tilts in degrees. Read as one array with `[1]` in the first arm, they keep the
   two arms apart (as two scalars the else load is hoisted above the test, 8 bytes shorter). */
extern float g_tether_swing_tilts[2];

extern float g_tether_swing_velocity_limit __attribute__((sda));

extern float fast_arc_tan(float, float);

extern float FastDiffRots(float, float);

extern float FastAddRotations(float, float);

extern void vec_build_spherical_offset(void *, float, float, float);

extern void FastVecSub(void *, void *, void *);

extern void vec_clamp_length(float *, float);

extern void FastVecAdd(void *, void *, void *);

extern float FastVecDot(void *, void *);

/* Steers the point at +0x10 of the actor's private data. The velocity comes from the actor's
   heading (turned by pi when the hero is within a quarter turn of it, as seen from the actor) and
   a tilt chosen by the class of the entity the actor follows (0x9C8 or not). The point moves by
   the velocity's difference to it, limited in length, and the entity's own point moves by the
   new one. When the new point and the flat vector from the actor to the entity make a positive
   product, the point is replaced by the velocity and the result is 1. */
int tether_swing_entity(Moby *actor) {
    TetherSwingVars *state = actor->pvars;
    Moby *entity = g_moby_l02_pool[0] + (*(int *)state << 8);
    float tilt;
    float heading;
    float wantedVel[4];
    float velDelta[4];
    float flatOffset[4];
    char *point;
    unsigned char *entityPos;
    Hero *hero;

    if (entity->oclass == 0x9C8 /* moby class 2504 */)
        tilt = g_tether_swing_tilts[1];
    else
        tilt = g_tether_swing_tilts[0];
    heading = actor->rot[2];
    hero = &g_hero;
    if (FastDiffRots(actor->rot[2],
                      fast_arc_tan(hero->motion.pos[0] - actor->position[0],
                                    hero->motion.pos[1] - actor->position[1])) < 1.5707964f)
        heading = FastAddRotations(heading, 3.1415927f);
    point = (char *)state + 0x10;
    vec_build_spherical_offset(wantedVel, state->radius, heading, tilt * 0.01745329424738884f);
    entityPos = entity->position;
    FastVecSub(velDelta, wantedVel, point);
    vec_clamp_length(velDelta, g_tether_swing_velocity_limit * 0.00027777778450399637f);
    FastVecAdd(point, point, velDelta);
    FastVecAdd(entityPos, entityPos, point);
    FastVecSub(flatOffset, entityPos, actor->position);
    flatOffset[2] = 0;
    if (0.0f < FastVecDot(point, flatOffset)) {
        *(TI128 *)point = *(TI128 *)wantedVel;
        return 1;
    }
    return 0;
}
