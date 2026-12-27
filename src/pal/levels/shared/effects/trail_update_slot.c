#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "structs/moby.h"

#include "structs/vector.h"
#include "game/math.h"

typedef struct {
    VecQuad pos;
    VecQuad a;
    VecQuad b;
    VecQuad c;
    VecQuad d;
    short flag;
    short count;
    float t;
    float u;
    float rate;
} TrailSlot;

typedef struct {
    char pad0[0x18];
    short index;
    short id;
} TrailSource;

extern float g_trail_time_step __attribute__((sda));
extern float g_trail_u_scroll_step __attribute__((sda));
extern float g_trail_rotation_rate __attribute__((sda));
extern char *level_get_slot_body(int, int);
extern int *level_get_slot_header(int, int);

/* Advances one trail slot by a step, scrolling its timers and moving its points; returns 0 when the slot has finished. */
int trail_update_slot_pal(Moby *self)
{
    TrailSource *source = self->pvars;
    char *base = level_get_slot_body(MOBY_CLASS_PULSE_RIFLE, source->id);
    char *data = base + *level_get_slot_header(MOBY_CLASS_PULSE_RIFLE, source->id);
    TrailSlot *slots = (TrailSlot *)data;
    VecQuad rot[1];

    if (slots[source->index].flag == 0)
        return 0;
    if (FastDecTimer(&slots[source->index].count)) {
        slots[source->index].flag = 0;
        return 0;
    }
    qcopy_nc(&slots[source->index].b, self->position);
    slots[source->index].t += g_trail_time_step;
    if (slots[source->index].t >= 4.0f)
        slots[source->index].t -= 4.0f;
    slots[source->index].u += g_trail_u_scroll_step;
    if (slots[source->index].u >= 4.0f)
        slots[source->index].u -= 4.0f;
    vec_scale_to_length(rot, source, g_trail_rotation_rate * PAL_SPEED(PER_SEC(1)));
    FastVecAdd(&slots[source->index], &slots[source->index], rot);
    FastVecAdd(&slots[source->index].a, &slots[source->index].a, rot);
    return 1;
}
