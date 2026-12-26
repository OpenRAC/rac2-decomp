#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MaktarActorPick2Vars {
    /* 0x00 */ u8 pad_00[0x4A0];
    /* 0x4A0 */ f32 unk_4A0[4];
} MaktarActorPick2Vars;

typedef int TI128 __attribute__((mode(TI)));

extern float fast_arc_tan(float, float);
extern float math_random_float_range(float, float);
extern float FastCos(float);
extern float FastSin(float);

/* Moves the actor's effect point to a spot around the target position at arg1: the heading from
   the target to the actor plus up to a quarter turn either way, at a distance of 8 plus or minus
   2; the point is copied from arg1 into the state (+0x4A0) and then offset in x and y. */
/* Picks a random spot near the target for the actor to walk to, about 8 units away. */
void actor_pick_approach_point(Moby *actor, char *target_pos) {
    MaktarActorPick2Vars *state;
    float angle;
    float radius;

    angle = fast_arc_tan(actor->position[0] - *(float *)target_pos,
                          actor->position[1] - *(float *)(target_pos + 4));
    angle += math_random_float_range(-0.78539824f, 0.78539824f);
    radius = math_random_float_range(-2.0f, 2.0f) + 8.0f;
    state = actor->pvars;
    qcopy(state->unk_4A0, target_pos);
    state->unk_4A0[0] += radius * FastCos(angle);
    state->unk_4A0[1] += radius * FastSin(angle);
}
