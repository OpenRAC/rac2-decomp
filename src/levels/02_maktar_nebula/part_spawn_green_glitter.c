#include "common.h"
#include "units.h"
#include "pvars/brawler_legs.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/particles.h"

/* part_spawn_green_glitter is a unit of its own: it needs the opt-in quadword-copy profile and its
   scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier, config/cflags.txt), which give retail's grouped `lq`/`sq`
   with register addresses and keep the instructions around the copy on their own side of it. */


extern Moby *g_moby_pool_start_l02[] __attribute__((sda));

/* Throws bursts of green glitter particles out from a part of the actor,
   drifting outward and upward. */
void part_spawn_green_glitter(Moby *actor, char *baseVel) {
    float startPos[4];
    float vel[4];
    float endVel[4];
    int burst;
    int i;
    float angle;
    float radius;
    float lift;
    int colorA;
    int colorB;

    for (burst = 0; burst < 30; burst++) {
        moby_transform_joint_to_world(&g_moby_pool_start_l02[0][((BrawlerLegsVars *)actor->pvars)->body], 4, startPos);
        vec_add_random_offset(startPos, 0.5f);
        startPos[2] += 0.25f;
        angle = math_random_angle();
        radius = math_random_float_range(3.0f, 16.0f);
        lift = math_random_float_range(3.0f, 12.0f);
        FastVecScale(vel, baseVel, math_random_float_range(0.0f, 0.0f) * PER_SEC(1));
        vel[0] += FastCos(angle) * PER_SEC(1) * radius;
        vel[1] += FastSin(angle) * PER_SEC(1) * radius;
        vel[2] += lift * PER_SEC(1);
        vec_copy(endVel, vel);
        endVel[2] -= PER_SEC(20);
        for (i = 0; i < 20; i++) {
            float scale = math_random_float_range(0.5f, 1.5f);

            vel[3] = scale * 0.25f;
            endVel[3] = scale * 0.125f;
            vec_add_random_offset(startPos, 0.25f);
            vec_add_random_offset(endVel, PER_SEC(1));
            colorA = FastTweenColor(0x80FF00EA, 0x80FF00EA, math_random_float_range(0.0f, 1.0f));
            colorB = FastTweenColor(0x00FF0020, 0x00FF00AA, math_random_float_range(0.0f, 1.0f));
            part_spawn_trail(startPos, vel, endVel, colorA, colorB, 20, 60, FloatToInt(math_random_float_range(10.0f, 50.0f)), -1);
        }
    }
}
