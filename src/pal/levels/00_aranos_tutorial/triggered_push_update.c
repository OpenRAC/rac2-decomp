#include "common.h"
#include "pal_units.h"

#include "pvars/triggered_push.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/math.h"
#include "game/audio.h"
#include "vector_math.h"
#include "game/moby.h"
typedef struct { f32 first; f32 second; s32 flag; s32 pad; } StackArgs;

/* Waits for a trigger, then pushes the object along its heading for about 100 frames and removes it (PAL: 50 Hz speed). */
void triggered_push_update_pal(Moby *object) {
    TriggeredPushVars *state  = object->pvars;
    f32 angle ;
    f32 pi ;
    f32 ratio ;
    StackArgs args;
    s32 count;
    if (object->state == 0 && IsPointInCuboid((s32)g_hero.motion.pos, state->cuboid) != 0) {
        object->state = 1;
        state->push_count = 0;
        PlayMobySound(0, 0, object);
    }
    if (object->state == 1) {
        angle = object->rot[2];
        pi = DEG(180);
        ratio = PAL_SPEED(PER_SEC(25));
        args.first = FastCos(angle + pi) * ratio;
        args.second = FastSin(object->rot[2] + pi) * ratio;
        args.flag = 0;
        FastVecAdd(object->position, object->position, &args);
        count = state->push_count + 1;
        state->push_count = count;
        if (count >= 0x65) {
            DeleteMoby(object);
        }
    }
}
