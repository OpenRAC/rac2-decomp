#include "common.h"
#include "pal_units.h"
#include "structs/particle.h"
#include "pvars/homing_shot2748.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/moby.h"

extern struct Particle *part_spawn_velocity_particle(void *position, void *velocity, int color, int life, float size);
extern char g_spark_origin_quad[];
extern char g_scratch_direction_quad[];
extern char g_effect_default_params[];
extern unsigned char *part_spawn_random_effect_record(void *, void *, int, float);
extern void moby_destroy_effects_with_burst(void *, int);
extern char g_homing_turn_record[];
extern char g_camera_l04_position[];
extern char g_homing_cross_vec[];
typedef struct __attribute__((packed, aligned(4))) { long a; int b; } TurnRecord;

/* Moves a homing shot with its trail of followers; breaks up on contact, on timeout or out of bounds. */
void homing_l04_shot_update_pal(Moby *moby)
{
    float old[4];
    TurnRecord turn = *(TurnRecord *)g_homing_turn_record;
    HitInfo probe;
    float delta[4], random[4], spark[4], velocity[4];
    HomingShot2748Vars *vars = moby->pvars;
    Particle *particle;
    int i, count, age;
    unsigned char **trail;
    float scale, length;
    qcopy(old, moby->position);
    FastVecAdd(moby->position, moby->position, vars);
    if (moby->position[0] < 0 || moby->position[1] < 0 ||
        moby->position[2] < 0 || 64.0f < vec_distance_xy(moby->position, g_camera_l04_position)) {
        moby_destroy_effects_with_burst(moby, 0);
        DeleteMoby(moby);
        return;
    }
    probe.source = (void *)vars->owner;
    probe.flags = 0x30000;
    probe.damage = 13;
    probe.has_push = 1;
    vec_copy(probe.push.f, vars->velocity);
    vec_set_length_xy(&probe, &probe, 1);
    probe.push.f[2] = 1;
    probe.push.f[3] = HIT_PUSH_MARK;
    probe.kind = 1;
    probe.strength = 1;
    probe.source_class = (u16)moby->oclass;
    if (fast_dec_word_timer(&vars->timer)) {
        moby_destroy_effects_with_burst(moby, 0);
        DeleteMoby(moby);
        return;
    }
    if (CollLine(old, moby->position, 0, (void *)vars->owner, &probe)) {
        if (!GetCollHitMaterial()) {
            if (vars->timer >= 3) vars->timer = 2;
        } else {
            qcopy(moby->position, g_spark_origin_quad);
            for (i = 4; i >= 0; i--) {
                *(VecQuad *)random = 0;
                random[0] = math_random_float_range(-1, 1);
                random[1] = math_random_float_range(-1, 1);
                random[2] = math_random_float_range(-1, 1);
                vec_copy(delta, random);
                reflect_vector(random, vars, g_scratch_direction_quad);
                vec_scale_to_length((char *)delta, (char *)delta, FastVecLength(random) * 0.5f);
                FastVecAdd(random, random, delta);
                vec_scale_to_length((char *)random, (char *)random, math_random_float_range(0.060000002f, 0.120000005f));
                part_spawn_velocity_particle(moby->position, random, 0x7F2F4F6F, math_random_int_range(8, 12), 30000);
            }
            moby_destroy_effects_with_burst(moby, 0);
            DeleteMoby(moby);
            return;
        }
    }
    moby->rot[1] = FastAddRotations(moby->rot[1], ((float *)&turn)[1]);
    age = vars->shot_age - vars->timer;
    if (age < 11) scale = (IntToFloat(age) / IntToFloat(11)) * 0.15f;
    else scale = 0.15f;
    FastVecSub(delta, old, moby->position);
    vec_scale_to_length((char *)delta, (char *)delta, scale);
    qcopy(random, moby->position);
    { unsigned char *head = (void *)vars->target;
      if (head) qcopy(head + 0x10, random); }
    for (count = 0; count < 16; count++) {
        particle = ((unsigned char **)((u8 *)vars + 0x20))[count];
        if (particle) {
            FastVecAdd(particle->position, random, delta);
            qcopy(random, particle->position);
            particle->position[0] += math_random_signed_float_range(0, 0.075f);
            particle->position[1] += math_random_signed_float_range(0, 0.075f);
            particle->position[2] += math_random_signed_float_range(0, 0.075f);
            FastVecScale(delta, delta, 0.85f);
        }
    }
    if (math_random_int_below(5) == 0) {
        FastVecCross(spark, delta, g_homing_cross_vec);
        math_apply_axis_rotation_to_quat(spark, spark, delta, math_random_signed_float_range(0, PI));
        length = FastVecLength(spark);
        if (length != 0) {
            FastVecScale(velocity, spark, math_random_float_range(PAL_SPEED(PER_SEC_SQ(30)), PAL_SPEED(PER_SEC(2))) / length);
            part_spawn_velocity_particle(moby->position, velocity, 0x7F2F4F6F, math_random_int_range(8, 12), 30000);
        }
    }
}
