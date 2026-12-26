#include "common.h"
#include "pvars/particle_burst_emitter.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"

/* particle_burst_emitter_update_pal, the PAL copy of particle_burst_emitter_update: the same C, where the frame counts
 * scale to 50 Hz (20 becomes 17, 300 becomes 250, and both math_random_int_range draws take
 * ((s32)(x) * 5 + 2) / 6) and the speed 0.41666669f becomes 0.50000006f. */

/* EE integer and floating-point argument banks retain their independent order. */
extern void *aranos_spark_spawn(void *, void *, int, float, int, int);

/* Emits bursts of small particles from the object, waiting a random time between bursts (PAL: 50 Hz timings). */
void particle_burst_emitter_update_pal(Moby *p) {
    float v[4], pos[4];
    float radius, second_radius, z;
    ParticleBurstEmitterVars *vars = p->pvars;
    unsigned char *base;

    if (p->state == 0) {
        p->update_dist = 0x80;
        p->state = 1;
        vars->spark_delay = 17;
        vars->burst_delay = 0;
    }
    if (p->state == 1) {
        if (fast_dec_word_timer(vars)) {
            p->state = 2;
            vars->burst_delay = ((s32)math_random_int_range(50, 120) * 5 + 2) / 6;
        }
    }
    if (p->state == 2) {
        if (fast_dec_word_timer((int *)&vars->spark_delay)) {
            p->state = 1;
            vars->spark_delay = ((s32)math_random_int_range(10, 25) * 5 + 2) / 6;
        } else {
            v[0] = FastCos(p->rot[2] - 1.570796489715576171875f)
                   * 0.50000006f;
            v[1] = FastSin(p->rot[2] - 1.570796489715576171875f)
                   * 0.50000006f;
            v[2] = 0.0f;
            base = p->position;
            qcopy(pos, base);
            z = v[2];
            pos[2] += math_random_signed_float_range(z, 0.5f);
            radius = math_random_float_range(0.1f, 3.0f);
            aranos_spark_spawn(pos, v, 250, radius,
                             FloatToInt(math_random_signed_float_range(1.0f, 4.0f)), 0x40808080);
            qcopy(pos, base);
            pos[2] += math_random_signed_float_range(z, 0.5f);
            second_radius = math_random_float_range(0.1f, 3.0f);
            aranos_spark_spawn(pos, v, 250, second_radius,
                             FloatToInt(math_random_signed_float_range(1.0f, 4.0f)), 0x40808080);
        }
    }
}
