#include "common.h"
#include "structs/moby.h"
#include "pvars/yeedil_trooper.h"

typedef int Quadword __attribute__((mode(TI)));
typedef union { Quadword q; float f[4]; } Vector;
extern float fast_arc_tan(float, float);
extern float fast_subtract_rotations(float, float);
extern void moby_update_eased_node(void *, void *, int, float, float);
extern float vec_distance_xy(const void *, const void *);
extern void object_swing_along_arc_pal(unsigned char *);

/* Turns the trooper toward its target, tilts it up or down to aim, then runs the move step. */
void trooper_aim_at_target_pal(Moby *object) {
    Vector position;
    YeedilTrooperVars *state = object->pvars;
    if (object->state_time < 65000)
        ++object->state_time;
    state->unk_F8 = fast_arc_tan(state->unk_50[0] - object->position[0],
                                           state->unk_50[1] - object->position[1]);
    state->unk_F8 = fast_subtract_rotations(state->unk_F8, object->rot[2]);
    moby_update_eased_node(object, (unsigned char *)state + 0x90, 0, 0.0432f, 0.43200004f);
    position.q = *(Quadword *)object->position;
    position.f[2] += 2.0f;
    state->unk_174 = -fast_arc_tan(vec_distance_xy(&position, state->unk_50),
                                            state->unk_50[2] - position.f[2]);
    moby_update_eased_node(object, (unsigned char *)state + 0x110, 1, 0.0432f, 0.43200004f);
    object_swing_along_arc_pal(object);
}
