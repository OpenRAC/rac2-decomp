#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/collision.h"
#include "structs/flight_motion.h"

/* follower_clamp_push_vector is a unit of its own: it needs the opt-in quadword-copy profile and its
   scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier, config/cflags.txt), which give
   retail's grouped `lq`/`sq` with register addresses and keep the instructions around the
   copy on their own side of it. */

extern unsigned int scene_get_state_word(void);
extern VecQuad g_coll_hit_position;
extern VecQuad g_coll_hit_point;
extern char *g_follower_tuning_table __attribute__((sda));
extern int g_moby_motion_state_words[];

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
    char *table;
    float dist;

    if (scene_get_state_word() != 0)
        return;
    object = moby_get_motion_data((unsigned char *)owner);
    if (object == 0)
        return;
    pos = object->goal;
    table = g_follower_tuning_table + g_moby_motion_state_words[0] * 128;
    FastVecSub(offset, pos, table + 0x30);
    dist = FastVecLength((char *)offset);
    if (*(float *)table < dist) {
        vec_scale_to_length((VecQuad *)offset, (char *)offset, dist - (dist - *(float *)table));
        FastVecAdd(pos, (VecQuad *)offset, table + 0x30);
    }
    if (CollLine(owner->position, pos, 2, owner, 0)) {
        VecQuad *pd = (VecQuad *)oldPos;
        VecQuad *pe;
        *pd = g_coll_hit_position;
        FastVecScale((char *)pushDir, (char *)&g_coll_hit_position + 0x20, 0.00097656f);
        vec_scale_to_length((VecQuad *)pushVec, (char *)pushDir, 5.0f);
        pe = (VecQuad *)newPos;
        FastVecAdd((char *)pe, pd, (char *)pushVec);
        *(VecQuad *)pos = *pe;
    }
    if (coll_test_point(pos, 2, owner, 5.0f)) {
        *(VecQuad *)pos = g_coll_hit_point;
    }
}
