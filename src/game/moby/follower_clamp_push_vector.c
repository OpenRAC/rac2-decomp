#include "common.h"
#include "structs/space_mission.h"
#include "structs/cuboid.h"
#include "structs/collision.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/collision.h"
#include "structs/flight_motion.h"
#include "game/math.h"

/* follower_clamp_push_vector is a unit of its own: it needs the opt-in quadword-copy profile and its
   scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier, config/cflags.txt), which give
   retail's grouped `lq`/`sq` with register addresses and keep the instructions around the
   copy on their own side of it. */

extern CollisionHit g_collision_hit;
extern Cuboid *g_spheres __attribute__((sda));
extern SpaceMissionState g_space_mission_state;

/* Keeps the follower's push vector inside its allowed range and stops it from going into walls or the ground. */
void follower_clamp_push_vector(Moby *owner)
{
    float offset[4];
    float pushDir[4];
    float pushVec[4];
    float oldPos[4];
    float newPos[4];
    FlightMotion *object;
    char *pos;
    Cuboid *table;
    float dist;

    if (scene_get_state_word() != 0)
        return;
    object = moby_get_flight_motion((unsigned char *)owner);
    if (object == 0)
        return;
    pos = object->goal;
    table = &g_spheres[g_space_mission_state.arena_sphere];
    FastVecSub(offset, pos, table->position);
    dist = FastVecLength(offset);
    if (table->axes[0][0] < dist) {
        vec_scale_to_length((VecQuad *)offset, offset, dist - (dist - table->axes[0][0]));
        FastVecAdd(pos, (VecQuad *)offset, table->position);
    }
    if (CollLine(owner->position, pos, 2, owner, 0)) {
        VecQuad *pd = (VecQuad *)oldPos;
        VecQuad *pe;
        *pd = *(VecQuad *)((u8 *)&g_collision_hit + 0x20);
        FastVecScale(pushDir, g_collision_hit.normal.i, 0.00097656f);
        vec_scale_to_length((VecQuad *)pushVec, pushDir, 5.0f);
        pe = (VecQuad *)newPos;
        FastVecAdd(pe, pd, pushVec);
        *(VecQuad *)pos = *pe;
    }
    if (coll_test_point(pos, 2, owner, 5.0f)) {
        vec_copy(pos, ((u8 *)&g_collision_hit + 0x30));
    }
}
