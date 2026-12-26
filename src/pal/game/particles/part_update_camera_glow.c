#include "common.h"
#include "structs/particle.h"
#include "vector_math.h"

extern int FastDecTimer(void *);
extern void part_kill(void *);

/* Particle tick: age, fade the alpha by 0.01 a frame and drift; dead at zero. */
void part_update_camera_glow_pal(Particle *p)
{
    float *pl = p->data;
    float a;
    if (FastDecTimer(&p->timer) != 0) goto kill;
    p->size += pl[4];
    p->spin++;
    a = pl[5] - 0.012f;
    pl[5] = a > 0.0f ? a : 0.0f;
    p->color &= 0xFFFFFF;
    p->color |= FloatToInt(pl[5] * 255.0f) << 24;
    if (pl[5] <= 0.0f) {
kill:
        part_kill(p);
    } else {
        FastVecAdd(p->position, p->position, pl);
        FastVecScale(pl, pl, 0.976f);
    }
}
