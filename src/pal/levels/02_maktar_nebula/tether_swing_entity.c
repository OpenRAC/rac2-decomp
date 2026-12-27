#include "common.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "pvars/tether.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"

extern unsigned char *g_moby_pool_start_l02[3] __attribute__((sda));
extern float g_tether_swing_tilts[2];
extern float g_tether_swing_velocity_limit __attribute__((sda));

/* Steers the point at +0x10 of the actor's private data. The velocity comes from the actor's
   heading (turned by pi when the hero is within a quarter turn of it, as seen from the actor) and
   a tilt chosen by the class of the entity the actor follows (0x9C8 or not). The point moves by
   the velocity's difference to it, limited in length, and the entity's own point moves by the
   new one. When the new point and the flat vector from the actor to the entity make a positive
   product, the point is replaced by the velocity and the result is 1. */
int tether_swing_entity_pal(Moby *moby) {
    TetherVars *state = moby->pvars;
    Moby *entity = g_moby_pool_start_l02[0] + (state->linked_moby << 8);
    float tilt;
    float heading;
    float v0[4];
    float v1[4];
    float v2[4];
    char *point;
    unsigned char *entity_pos;

    if (entity->oclass == MOBY_CLASS_COUNTDOWN_EXPLOSIVE)
        tilt = g_tether_swing_tilts[1];
    else
        tilt = g_tether_swing_tilts[0];
    heading = moby->rot[2];
    if (FastDiffRots(moby->rot[2],
                      fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                                    g_hero.motion.pos[1] - moby->position[1])) < (PI / 2))
        heading = FastAddRotations(heading, PI);
    point = ((char *)state->velocity);
    vec_build_spherical_offset(v0, state->radius, heading, tilt * DEG(1));
    entity_pos = entity->position;
    FastVecSub(v1, v0, point);
    vec_clamp_length(v1, g_tether_swing_velocity_limit * PAL_ACCEL(PER_SEC_SQ(1)));
    FastVecAdd(point, point, v1);
    FastVecAdd(entity_pos, entity_pos, point);
    FastVecSub(v2, entity_pos, moby->position);
    v2[2] = 0;
    if (0.0f < FastVecDot(point, v2)) {
        vec_copy(point, v0);
        return 1;
    }
    return 0;
}
