#include "common.h"
#include "pvars/in.h"
#include "pvars/in_spark.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/particles.h"

extern double g_fade_in_param_c __attribute__((sda));
extern double g_fade_in_param_b __attribute__((sda));
extern double g_fade_in_param_a __attribute__((sda));
extern double g_fade_in_spark_param_c __attribute__((sda));
extern double g_fade_in_spark_param_b __attribute__((sda));
extern double g_fade_in_spark_param_a __attribute__((sda));

extern void *SpawnExplosion(void *, float, int, int, int, int, int, int, int, int, int, int, int, float);

/* Updates a simple object that waits, then fades in and out while it is active. */
void fade_in_update(Moby *a0) {
    InVars *s1 = a0->pvars;

    switch (a0->state) {
    case 0:
        moby_set_state(a0, 1, -1);
        break;
    case 1:
        if (moby_get_hit(a0, 0x04010000, 0) != 0 && s1->unk_00 == 0)
            moby_set_state(a0, 2, -1);
        a0->hit_slot = MOBY_NO_HIT;
        break;
    case 2:
        part_explode_object_into_pieces(a0, &g_fade_in_param_a, &g_fade_in_param_b, &g_fade_in_param_c, 0xFFFF, 0, -1, 0,
                    0xFFFF, 0xFF, 0);
        DeleteMoby(a0);
        break;
    }
}

/* Updates a simple object like the one before it, and also throws sparks while it is active. */
void fade_in_spark_update(Moby *a0) {
    InSparkVars *s1 = a0->pvars;

    switch (a0->state) {
    case 0:
        moby_set_state(a0, 1, -1);
        break;
    case 1:
        if (moby_get_hit(a0, 0x04010000, 0) != 0 && s1->unk_00 == 0)
            moby_set_state(a0, 2, -1);
        a0->hit_slot = MOBY_NO_HIT;
        break;
    case 2:
        part_explode_object_into_pieces(a0, &g_fade_in_spark_param_a, &g_fade_in_spark_param_b, &g_fade_in_spark_param_c, 0xFFFF, 0, -1, 0,
                    0xFFFF, 0xFF, 0);
        SpawnExplosion(a0->position, 0.3f, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 1, 1, 0, 0, 20.0f);
        DeleteMoby(a0);
        break;
    }
}
