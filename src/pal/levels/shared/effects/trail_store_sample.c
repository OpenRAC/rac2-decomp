/* trail_store_sample_pal, the PAL copy of trail_store_sample: the same C, where the sample count is an int scaled to 50 Hz (flags in config/cflags.txt). */
#include "common.h"
#include "pal_frames.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/collision.h"
#include "structs/moby.h"

typedef struct {
    Vec4 pos;            /* 0x00 */
    Vec4 a;              /* 0x10 */
    Vec4 b;              /* 0x20 */
    Vec4 c;              /* 0x30 */
    Vec4 d;              /* 0x40 */
    short flag;         /* 0x50 */
    short count;        /* 0x52 */
    float t;            /* 0x54 */
    float u;            /* 0x58 */
    float rate;         /* 0x5C */
} TrailStoreSampleSlot;

typedef struct {
    char pad0[0x18];
    short index;        /* 0x18 */
    short id;           /* 0x1A */
} Source;

extern int g_spherical_world_l00 MACRO_ADDR;
extern int g_trail_sample_count __attribute__((sda));
extern char *level_get_slot_body(int, int);
extern int *level_get_slot_header(int, int);

/* Starts a new trail slot for a moby: builds its axes from the source direction and the camera (PAL: sample count at 50 Hz). */
void trail_store_sample_pal(Moby *self)
{
    TrailStoreSampleSlot *slots;
    Source *source;
    Vec4 forward, up, side;
    char *base;

    source = self->pvars;
    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) return;
    base = level_get_slot_body(0x5CB, source->id);
    slots = (TrailStoreSampleSlot *)(base + *level_get_slot_header(0x5CB, source->id));
    vec_scale_to_length(&forward, source, 1.0f);
    up.q = 0;
    up.f[2] = 1.0f;
    up.f[3] = 1.0f;
    if (g_spherical_world_l00) gravity_get_up_direction(self->position, &up, 1);
    FastVecCross(&side, &forward, &up);
    vec_scale_to_length(&side, &side, 1.0f);
    FastVecCross(&slots[source->index].d, &side, &forward);
    qcopy_nc(&slots[source->index].c, &forward);
    qcopy_nc(&slots[source->index].pos, self->position);
    FastVecAdd(&slots[source->index].a, self->position, source);
    qcopy_nc(&slots[source->index].b, &slots[source->index].a);
    slots[source->index].count = PAL_FRAMES(g_trail_sample_count);
    slots[source->index].rate = 1.0f / slots[source->index].count;
    slots[source->index].t = 0;
    slots[source->index].u = 0;
    slots[source->index].flag = 1;
}
