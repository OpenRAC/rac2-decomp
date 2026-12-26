#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
extern short g_lightning_strip_timers[4];
extern u8 g_lightning_draw_callback_data[];

/* Creates a strip-effect object with its supplied vectors and rendering parameters. */
void *energy_strip_create_pal(void *position, void *direction, s32 duration, s32 kind,
                       s32 first, s32 second, float jitter, s32 third, s32 texture,
                       float width, float height, float fade) {
    Moby *object = CreateMoby(0x133E);
    char *state;
    int i;
    if (object) {
        state = object->pvars;
        object->update_dist = 255;
        object->draw_dist = 255;
        object->in_view = 1;
        object->state = 0;
        *(s32 *)(state + 0x2C) = kind;
        *(s32 *)(state + 0x10) = ((s32)(duration) * 5 + 2) / 6;
        *(s32 *)(state + 0x14) = first;
        *(s32 *)(state + 0x18) = second;
        *(s32 *)(state + 0x1C) = third;
        *(float *)(state + 0x20) = width;
        *(float *)(state + 0x24) = height;
        *(float *)(state + 0x28) = fade;
        *(s32 *)(state + 0x30) = texture;
        *(float *)(state + 0x34) = jitter;
        qcopy(state, direction);
        qcopy(object->position, position);
        for (i = 2; i >= 0; i--) g_lightning_strip_timers[i] = -1;
    }
    return object;
}
