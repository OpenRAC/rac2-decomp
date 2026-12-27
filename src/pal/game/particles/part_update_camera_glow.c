#include "common.h"
#include "structs/particle.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"

/* Particle tick: age, fade the alpha by 0.01 a frame and drift; dead at zero. */
void part_update_camera_glow_pal(Particle *particle)
{
    float *pl = particle->data;
    float a;
    if (FastDecTimer(&particle->timer) != 0) goto kill;
    particle->size += pl[4];
    particle->spin++;
    a = pl[5] - 0.012f;
    pl[5] = a > 0.0f ? a : 0.0f;
    particle->color &= 0xFFFFFF;
    particle->color |= FloatToInt(pl[5] * 255.0f) << 24;
    if (pl[5] <= 0.0f) {
kill:
        part_kill(particle);
    } else {
        FastVecAdd(particle->position, particle->position, pl);
        FastVecScale(pl, pl, 0.976f);
    }
}
