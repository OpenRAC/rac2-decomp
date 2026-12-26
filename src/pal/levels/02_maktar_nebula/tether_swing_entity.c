#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct TetherSwingVars {
    /* 0x00 */ u8 pad_00[0x44];
    /* 0x44 */ f32 radius;
} TetherSwingVars;

typedef int TI128 __attribute__((mode(TI)));
extern unsigned char *g_moby_l02_pool[3] __attribute__((sda));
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
int tether_swing_entity_pal(Moby *moby) {
    TetherSwingVars *state = moby->pvars;
    Moby *entity = g_moby_l02_pool[0] + (*(int *)state << 8);
    float tilt;
    float heading;
    float v0[4];
    float v1[4];
    float v2[4];
    char *point;
    unsigned char *entity_pos;
    Hero *hero;

    if (entity->oclass == 0x9C8)
        tilt = g_tether_swing_tilts[1];
    else
        tilt = g_tether_swing_tilts[0];
    heading = moby->rot[2];
    hero = &g_hero;
    if (FastDiffRots(moby->rot[2],
                      fast_arc_tan(hero->motion.pos[0] - moby->position[0],
                                    hero->motion.pos[1] - moby->position[1])) < 1.5707964f)
        heading = FastAddRotations(heading, 3.1415927f);
    point = (char *)state + 0x10;
    vec_build_spherical_offset(v0, state->radius, heading, tilt * 0.01745329424738884f);
    entity_pos = entity->position;
    FastVecSub(v1, v0, point);
    vec_clamp_length(v1, g_tether_swing_velocity_limit * 0.00040000002f);
    FastVecAdd(point, point, v1);
    FastVecAdd(entity_pos, entity_pos, point);
    FastVecSub(v2, entity_pos, moby->position);
    v2[2] = 0;
    if (0.0f < FastVecDot(point, v2)) {
        *(TI128 *)point = *(TI128 *)v0;
        return 1;
    }
    return 0;
}
