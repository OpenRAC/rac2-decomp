#include "common.h"
#include "pvars/spark_burst_on.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/particles.h"
extern void part_emit_rings(char *);
extern float g_spark_explode_param_c __attribute__((sda));
extern float g_spark_explode_param_b __attribute__((sda));
extern float g_spark_explode_param_a __attribute__((sda));
extern int g_spark_explode_color __attribute__((sda));

/* a moby's three states: idle, hit, and gone */
void spark_burst_on_hit_update_pal(char *moby_in)
{
    Moby *moby = moby_in;
    SparkBurstOnVars *vars;
    float scratch[4];

    vars = moby->pvars;

    switch (moby->state) {
    case 0:
        if (vars->hit_moby != 0)
            moby->flags |= MOBY_MIRRORED;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_get_hit(moby, 0x4010000, 0) != 0) {
            if (vars->has_exploded == 0)
                moby_set_state(moby, 2, -1);
        }
        moby->hit_slot = MOBY_NO_HIT;
        break;
    case 2:
        part_explode_object_into_pieces(moby, &g_spark_explode_param_a, &g_spark_explode_param_b, &g_spark_explode_param_c,
                          0xFFFF, 0, g_spark_explode_color, 6, 0xFFFF, 0xFF, 0);
        moby_compute_local_point(moby, scratch, 1.0f, 1.0f, 3.0f);
        part_emit_rings(moby);
        DeleteMoby(moby);
        break;
    }
}
