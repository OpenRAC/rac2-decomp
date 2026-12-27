#include "common.h"
#include "pal_frames.h"

#include "moby_classes.h"
#include "pvars/lightning_strip_call_ctor.h"
#include "structs/moby.h"
extern short g_lightning_strip_timers[4];

/* Creates a strip-effect object with its supplied vectors and rendering parameters. */
void *energy_strip_create_pal(void *position, void *direction, s32 duration, s32 kind,
                       s32 first, s32 second, float jitter, s32 third, s32 texture,
                       float width, float height, float fade) {
    Moby *object = CreateMoby(MOBY_CLASS_LIGHTNING_STRIP_REFRESH_CALL_CTOR);
    LightningStripCallCtorVars *state;
    int i;
    if (object) {
        state = object->pvars;
        object->update_dist = 255;
        object->draw_dist = 255;
        object->in_view = 1;
        object->state = 0;
        state->unk_2C = kind;
        state->duration = PAL_FRAMES(duration);
        state->unk_14 = first;
        state->unk_18 = second;
        state->third = third;
        state->width = width;
        state->height = height;
        state->fade = fade;
        state->texture = texture;
        state->jitter = jitter;
        qcopy(state, direction);
        qcopy(object->position, position);
        for (i = 2; i >= 0; i--) g_lightning_strip_timers[i] = -1;
    }
    return object;
}
