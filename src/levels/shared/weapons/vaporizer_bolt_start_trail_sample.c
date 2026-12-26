/* func_L00_003F5F90: store a fresh trail sample in the source's slot (sibling of func_L00_003A8E28). */
#include "common.h"
typedef int qword __attribute__((mode(TI)));
typedef union { qword q; float f[4]; } Vec;

typedef struct {
    Vec pos;            /* 0x00 */
    Vec a;              /* 0x10 */
    Vec b;              /* 0x20 */
    Vec c;              /* 0x30 */
    Vec d;              /* 0x40 */
    short flag;         /* 0x50 */
    short count;        /* 0x52 */
    float t;            /* 0x54 */
    float u;            /* 0x58 */
    float rate;         /* 0x5C */
} Slot;

typedef struct {
    char pad0[0x18];
    short index;        /* 0x18 */
    short id;           /* 0x1A */
} Source;

typedef struct {
    char pad0[0x10];
    Vec pos;            /* 0x10 */
    char pad20[0x48];
    Source *source;     /* 0x68 */
} Actor;

extern int g_hero_current_state __attribute__((nosda));
extern int g_hero_locked_flag MACRO_ADDR;
extern short g_vaporizer_trail_sample_count __attribute__((sda));
extern char *level_get_slot_body(int, int);
extern int *level_get_slot_header(int, int);
extern void vec_scale_to_length(void *, void *, float);
extern void gravity_get_up_direction(void *, void *, int);
extern void FastVecCross(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);

/* Writes a fresh trail record for a bolt, with its position, side directions and fade timer,
   so its trail starts here. */
void vaporizer_bolt_start_trail_sample(Actor *self)
{
    Slot *slots;
    Source *source;
    Vec m, dir, tmp;
    char *base;

    source = self->source;
    if (g_hero_current_state == 0x1D) return;
    base = level_get_slot_body(MOBY_CLASS_VAPORIZER, source->id);
    slots = (Slot *)(base + *level_get_slot_header(MOBY_CLASS_VAPORIZER, source->id));
    vec_scale_to_length(&m, source, 1.0f);
    dir.q = 0;
    dir.f[2] = 1.0f;
    dir.f[3] = 1.0f;
    if (g_hero_locked_flag) gravity_get_up_direction(&self->pos, &dir, 1);
    FastVecCross(&tmp, &m, &dir);
    vec_scale_to_length(&tmp, &tmp, 1.0f);
    FastVecCross(&slots[source->index].d, &tmp, &m);
    qcopy_nc(&slots[source->index].c, &m);
    qcopy_nc(&slots[source->index].pos, &self->pos);
    FastVecAdd(&slots[source->index].a, &self->pos, source);
    qcopy_nc(&slots[source->index].b, &slots[source->index].a);
    slots[source->index].count = g_vaporizer_trail_sample_count;
    slots[source->index].rate = 1.0f / slots[source->index].count;
    slots[source->index].t = 0;
    slots[source->index].u = 0;
    slots[source->index].flag = 1;
}
