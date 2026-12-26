#include "common.h"
#include "pvars/hover_tank.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern float FastAddRotations(float a, float b);
extern void math_update_wrapped_angle_offset(char *a0, void *a1, void *a2, f32 f12, f32 f13, f32 f14);
extern void moby_scale_owner_words_by_angles(char *a0, void *a1, void *a2, f32 f12, f32 f13, f32 f14);

/* Saves the moby position and eases its turn angles (PAL: 50 Hz rates). */
void moby_ease_turn_angles_pal(Moby *object) {
    HoverTankVars *frame = object->pvars;
    VecQuad *src = (VecQuad *)object->position;
    VecQuad *dst = (VecQuad *)frame->unk_330;

    *dst = *src;
    math_update_wrapped_angle_offset(object, (char *)frame + 0x360, (char *)frame + 0x364, 0.2f, 0.010471977f,
                  frame->unk_330[2]);
    moby_scale_owner_words_by_angles(object, (char *)frame + 0x358, (char *)frame + 0x35C, 0.087266474962234497f,
                  0.008726647f, 0.010821043f);
    object->rot[0] = FastAddRotations(frame->unk_340, object->rot[0]);
    object->rot[1] = FastAddRotations(frame->unk_344, object->rot[1]);
}
