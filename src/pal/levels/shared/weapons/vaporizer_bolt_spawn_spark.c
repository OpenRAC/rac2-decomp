#include "common.h"
#include "units.h"
#include "pal_frames.h"
#include "structs/moby.h"
#include "structs/vaporizer_spark.h"
#include "pvars/vaporizer_bolt.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/gameplay.h"


/* vaporizer_bolt_spawn_spark_pal, the PAL copy of vaporizer_bolt_spawn_spark: the same C, where scale math_random_int_range(g_vaporizer_spark_lifetime_min, g_vaporizer_spark_lifetime_max). */
extern int g_vaporizer_spark_lifetime_min __attribute__((sda));
extern int g_vaporizer_spark_lifetime_max __attribute__((sda));
extern float g_vaporizer_spark_spin_min __attribute__((sda));
extern float g_vaporizer_spark_spin_max __attribute__((sda));
extern float g_vaporizer_spark_u_min __attribute__((sda));
extern float g_vaporizer_spark_u_max __attribute__((sda));
extern float g_vaporizer_spark_v_min __attribute__((sda));
extern float g_vaporizer_spark_v_max __attribute__((sda));
extern float g_vaporizer_spark_angle_min __attribute__((sda));
extern float g_vaporizer_spark_angle_max __attribute__((sda));
extern float g_vaporizer_spark_scale_min __attribute__((sda));
extern float g_vaporizer_spark_scale_max __attribute__((sda));

void vaporizer_bolt_spawn_spark_pal(Moby *object, Vec4 *position) {
    VaporizerBoltVars *state = object->pvars;
    char *base = level_get_slot_body(MOBY_CLASS_VAPORIZER, state->weapon_slot);
    VaporizerSpark *spark;
    int i;
    base += *(int *)(level_get_slot_header(MOBY_CLASS_VAPORIZER, state->weapon_slot) + 4);
    spark = (VaporizerSpark *)base;
    for (i = 0; i < 120; i++, spark++) {
        if (spark->active == 0) {
            spark->active = 1;
            spark->position.q = (VecQuad)position->q;
            spark->time_left = PAL_FRAMES(math_random_int_range(g_vaporizer_spark_lifetime_min, g_vaporizer_spark_lifetime_max));
            spark->time_step = 1.0f / IntToFloat(spark->time_left);
            spark->angle = math_random_angle();
            spark->spin = math_random_signed_float_range(g_vaporizer_spark_spin_min, g_vaporizer_spark_spin_max) * DEG(1);
            spark->start_width = math_random_float_range(g_vaporizer_spark_u_min, g_vaporizer_spark_u_max);
            spark->end_width = math_random_float_range(g_vaporizer_spark_v_min, g_vaporizer_spark_v_max);
            spark->start_height = math_random_float_range(g_vaporizer_spark_u_min, g_vaporizer_spark_u_max);
            spark->end_height = math_random_float_range(g_vaporizer_spark_v_min, g_vaporizer_spark_v_max);
            spark->pulse_angle = 0;
            spark->pulse_turn = math_random_float_range(g_vaporizer_spark_angle_min, g_vaporizer_spark_angle_max) * DEG(1);
            spark->pulse_width = math_random_float_range(g_vaporizer_spark_scale_min, g_vaporizer_spark_scale_max);
            break;
        }
    }
}
