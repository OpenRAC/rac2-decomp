#include "common.h"
#include "structs/moby.h"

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
    unsigned char *state = object->pvars;
    if (object->state_time < 65000)
        ++object->state_time;
    *(float *)(state + 0xF8) = fast_arc_tan(*(float *)(state + 0x50) - object->position[0],
                                           *(float *)(state + 0x54) - object->position[1]);
    *(float *)(state + 0xF8) = fast_subtract_rotations(*(float *)(state + 0xF8), object->rot[2]);
    moby_update_eased_node(object, state + 0x90, 0, 0.0432f, 0.43200004f);
    position.q = *(Quadword *)object->position;
    position.f[2] += 2.0f;
    *(float *)(state + 0x174) = -fast_arc_tan(vec_distance_xy(&position, state + 0x50),
                                            *(float *)(state + 0x58) - position.f[2]);
    moby_update_eased_node(object, state + 0x110, 1, 0.0432f, 0.43200004f);
    object_swing_along_arc_pal(object);
}
