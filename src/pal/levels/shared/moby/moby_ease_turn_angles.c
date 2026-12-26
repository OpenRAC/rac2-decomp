#include "common.h"
#include "structs/moby.h"

typedef int TI128 __attribute__((mode(TI)));
extern float FastAddRotations(float a, float b);
extern void math_update_wrapped_angle_offset(char *a0, void *a1, void *a2, f32 f12, f32 f13, f32 f14);
extern void moby_scale_owner_words_by_angles(char *a0, void *a1, void *a2, f32 f12, f32 f13, f32 f14);

/* Saves the moby position and eases its turn angles (PAL: 50 Hz rates). */
void moby_ease_turn_angles_pal(Moby *object) {
    char *frame = object->pvars;
    TI128 *src = (TI128 *)object->position;
    TI128 *dst = (TI128 *)(frame + 0x330);

    *dst = *src;
    math_update_wrapped_angle_offset(object, frame + 0x360, frame + 0x364, 0.2f, 0.010471977f,
                  *(f32 *)(frame + 0x338));
    moby_scale_owner_words_by_angles(object, frame + 0x358, frame + 0x35C, 0.087266474962234497f,
                  0.008726647f, 0.010821043f);
    object->rot[0] = FastAddRotations(*(f32 *)(frame + 0x340), object->rot[0]);
    object->rot[1] = FastAddRotations(*(f32 *)(frame + 0x344), object->rot[1]);
}
