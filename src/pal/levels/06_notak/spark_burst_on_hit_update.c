#include "include_asm.h"
#include "common.h"
#include "pvars/spark_burst_on.h"
#include "structs/moby.h"
extern void moby_set_state(void *, int, int);
extern void *moby_get_hit(void *, int, int);
extern void part_explode_object_into_pieces(void *, void *, void *, void *, int, int, int, int,
                               int, int, int);
extern void moby_compute_local_point(char *, float *, float, float, float);
extern void part_emit_rings(char *);
extern void DeleteMoby(void *);
extern float g_spark_explode_param_c __attribute__((sda));
extern float g_spark_explode_param_b __attribute__((sda));
extern float g_spark_explode_param_a __attribute__((sda));
extern int g_spark_explode_color __attribute__((sda));

/* a moby's three states: idle, hit, and gone */
void spark_burst_on_hit_update_pal(char *obj)
{
    Moby *moby = obj;
    SparkBurstOnVars *state;
    float point[4];

    state = moby->pvars;

    switch (moby->state) {
    case 0:
        if (state->hit_moby != 0)
            moby->flags |= MOBY_MIRRORED;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_get_hit(moby, 0x4010000, 0) != 0) {
            if (state->has_exploded == 0)
                moby_set_state(moby, 2, -1);
        }
        moby->hit_slot = MOBY_NO_HIT;
        break;
    case 2:
        part_explode_object_into_pieces(moby, &g_spark_explode_param_a, &g_spark_explode_param_b, &g_spark_explode_param_c,
                          0xFFFF, 0, g_spark_explode_color, 6, 0xFFFF, 0xFF, 0);
        moby_compute_local_point(moby, point, 1.0f, 1.0f, 3.0f);
        part_emit_rings(moby);
        DeleteMoby(moby);
        break;
    }
}
