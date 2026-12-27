#include "common.h"
#include "units.h"
#include "pal_frames.h"
#include "structs/moby.h"
#include "pvars/vaporizer_bolt.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/gameplay.h"

typedef struct {
    Vec4 position;
    short lifetime, active;
    float inverseLifetime, phase, angularSpeed;
    float u0, v0, u1, v1;
    int reserved;
    float angle, scale;
    int tail;
} EffectRecord64;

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
    EffectRecord64 *record;
    int i;
    base += *(int *)(level_get_slot_header(MOBY_CLASS_VAPORIZER, state->weapon_slot) + 4);
    record = (EffectRecord64 *)base;
    for (i = 0; i < 120; i++, record++) {
        if (record->active == 0) {
            record->active = 1;
            record->position.q = (VecQuad)position->q;
            record->lifetime = PAL_FRAMES(math_random_int_range(g_vaporizer_spark_lifetime_min, g_vaporizer_spark_lifetime_max));
            record->inverseLifetime = 1.0f / IntToFloat(record->lifetime);
            record->phase = math_random_angle();
            record->angularSpeed = math_random_signed_float_range(g_vaporizer_spark_spin_min, g_vaporizer_spark_spin_max) * DEG(1);
            record->u0 = math_random_float_range(g_vaporizer_spark_u_min, g_vaporizer_spark_u_max);
            record->v0 = math_random_float_range(g_vaporizer_spark_v_min, g_vaporizer_spark_v_max);
            record->u1 = math_random_float_range(g_vaporizer_spark_u_min, g_vaporizer_spark_u_max);
            record->v1 = math_random_float_range(g_vaporizer_spark_v_min, g_vaporizer_spark_v_max);
            record->reserved = 0;
            record->angle = math_random_float_range(g_vaporizer_spark_angle_min, g_vaporizer_spark_angle_max) * DEG(1);
            record->scale = math_random_float_range(g_vaporizer_spark_scale_min, g_vaporizer_spark_scale_max);
            break;
        }
    }
}
