#include "common.h"
#include "pal_units.h"
#include "pvars/hover_tank.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"


/* Saves the moby position and eases its turn angles (PAL: 50 Hz rates). */
void moby_ease_turn_angles_pal(Moby *object) {
    HoverTankVars *frame = object->pvars;
    VecQuad *src = (VecQuad *)object->position;
    VecQuad *dst = (VecQuad *)frame->last_position;

    *dst = *src;
    moby_bob(object, &frame->bob_phase, &frame->bob_offset, 0.2f, 0.010471977f,
                  frame->last_position[2]);
    moby_wobble(object, &frame->wobble_phase, &frame->wobble_turn, DEG(5),
                  0.008726647f, PAL_SPEED(DEG_PER_SEC(31)));
    object->rot[0] = FastAddRotations(frame->roll, object->rot[0]);
    object->rot[1] = FastAddRotations(frame->pitch, object->rot[1]);
}
