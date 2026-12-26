#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct TodanoPathPickVars {
    /* 0x00 */ u8 pad_00[0x298];
    /* 0x298 */ s32 unk_298;
    /* 0x29C */ u8 pad_29C[0x14];
    /* 0x2B0 */ s32 unk_2B0;
    /* 0x2B4 */ s32 unk_2B4;
} TodanoPathPickVars;

typedef int L12_25178Quad __attribute__((mode(TI)));

extern s32 *g_path_zone_table[];
extern f32 g_wanderer_min_sight_dist __attribute__((sda));

extern int math_random_int_below(int);
extern float vec_distance_xy(void *, void *);
extern int subtract_integer_with_clamp(int);
extern s32 CollLine(void *from, void *to, s32 mode, void *self, s32 flags);

/* Picks a random point of the object's list other than the current one (+0x2B0), up to 30
   tries. With LIMIT set, a point farther than the global range from the current target
   (+0x2B4) is taken only if it is no more steps away than the current one. The point may
   be at most 2.0 above the object and has to be in sight. Returns its index, or the
   current one when no try succeeds. */
s32 path_pick_random_visible_point(Moby *object, s32 limit)
{
    f32 from[4] __attribute__((aligned(16)));
    f32 target[4] __attribute__((aligned(16)));
    f32 to[4] __attribute__((aligned(16)));
    TodanoPathPickVars *state = object->pvars;
    s32 *list = g_path_zone_table[state->unk_298];
    f32 dist;
    s32 steps;
    s32 current;
    s32 pick;
    s32 i;

    qcopy(from, object->position);
    from[2] += 0.5f;
    qcopy(target, (L12_25178Quad *)list + state->unk_2B4 + 1);
    for (i = 0; i < 30; i++) {
        pick = math_random_int_below(list[0]);
        if (pick == state->unk_2B0)
            continue;
        qcopy(to, (L12_25178Quad *)list + pick + 1);
        to[2] += 0.5f;
        if (limit != 0) {
            dist = vec_distance_xy(to, target);
            steps = subtract_integer_with_clamp(pick - state->unk_2B4);
            current = subtract_integer_with_clamp(state->unk_2B0 - state->unk_2B4);
            if (g_wanderer_min_sight_dist < dist && current < steps)
                continue;
        }
        if (from[2] + 2.0f < to[2])
            continue;
        if (CollLine(from, to, 2, object, 0) == 0)
            return pick;
    }
    return state->unk_2B0;
}
