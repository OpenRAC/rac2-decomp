#include "common.h"
#include "pvars/hover_tank.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern float func_002EB478(float a, float b);
extern void math_update_wrapped_angle_offset(char *a0, void *a1, void *a2, f32 f12, f32 f13, f32 f14);
extern void moby_scale_owner_words_by_angles(char *a0, void *a1, void *a2, f32 f12, f32 f13, f32 f14);

/* Remembers the current position and eases the object turn angles toward their new targets. */
void moby_ease_turn_angles(Moby *object) {
    HoverTankVars *frame = object->pvars;
    VecQuad *src = (VecQuad *)object->position;
    VecQuad *dst = (VecQuad *)frame->last_position;

    *dst = *src;
    math_update_wrapped_angle_offset(object, &frame->bob_phase, &frame->bob_offset, 0.2f, 0.0087266480550169945f,
                  frame->last_position[2]);
    moby_scale_owner_words_by_angles(object, &frame->roll_phase, &frame->pitch_phase, 0.087266474962234497f,
                  0.0072722062468528748f, 0.0090175354853272438f);
    object->rot[0] = func_002EB478(frame->roll, object->rot[0]);
    object->rot[1] = func_002EB478(frame->pitch, object->rot[1]);
}
