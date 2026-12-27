#include "common.h"
#include "units.h"
#include "pal_frames.h"
#include "pvars/particle_burst_emitter.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"

/* particle_burst_emitter_update_pal, the PAL copy of particle_burst_emitter_update: the same C, where the frame counts
 * scale to 50 Hz (20 becomes 17, 300 becomes 250, and both math_random_int_range draws take
 * ((s32)(x) * 5 + 2) / 6) and the speed 0.4166667f becomes 0.50000006f. */

/* EE integer and floating-point argument banks retain their independent order. */
extern void *aranos_spark_spawn(void *, void *, int, float, int, int);

/* Emits bursts of small particles from the object, waiting a random time between bursts (PAL: 50 Hz timings). */
void particle_burst_emitter_update_pal(Moby *moby) {
    float velocity[4], pos[4];
    float first_size, secondRadius, z;
    ParticleBurstEmitterVars *vars = moby->pvars;
    unsigned char *origin;

    if (moby->state == 0) {
        moby->update_dist = 0x80;
        moby->state = 1;
        vars->spark_delay = 17;
        vars->burst_delay = 0;
    }
    if (moby->state == 1) {
        if (fast_dec_word_timer(vars)) {
            moby->state = 2;
            vars->burst_delay = PAL_FRAMES(math_random_int_range(50, 120));
        }
    }
    if (moby->state == 2) {
        if (fast_dec_word_timer((int *)&vars->spark_delay)) {
            moby->state = 1;
            vars->spark_delay = PAL_FRAMES(math_random_int_range(10, 25));
        } else {
            velocity[0] = FastCos(moby->rot[2] - DEG(90))
                   * 0.50000006f;
            velocity[1] = FastSin(moby->rot[2] - DEG(90))
                   * 0.50000006f;
            velocity[2] = 0.0f;
            origin = moby->position;
            qcopy(pos, origin);
            z = velocity[2];
            pos[2] += math_random_signed_float_range(z, 0.5f);
            first_size = math_random_float_range(0.1f, 3.0f);
            aranos_spark_spawn(pos, velocity, 250, first_size,
                             FloatToInt(math_random_signed_float_range(1.0f, 4.0f)), 0x40808080);
            qcopy(pos, origin);
            pos[2] += math_random_signed_float_range(z, 0.5f);
            secondRadius = math_random_float_range(0.1f, 3.0f);
            aranos_spark_spawn(pos, velocity, 250, secondRadius,
                             FloatToInt(math_random_signed_float_range(1.0f, 4.0f)), 0x40808080);
        }
    }
}
