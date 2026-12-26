#include "common.h"
#include "pvars/homing_shot2748.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
extern float math_random_float_range(float, float);
extern float math_random_signed_float_range(float, float);
extern int math_random_int_below(int);
extern float IntToFloat(int);
extern int FloatToInt(float);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern float FastVecDot(void *, void *);
extern void vec_scale_to_length(char *, char *, float);
extern void math_apply_axis_rotation_to_quat(void *, void *, void *, float);
extern int fast_dec_word_timer(void *);
extern float vec_length_xy(void *);
extern float fast_arc_tan(float, float);
extern void vec_set_length_xy(void *, void *, float);
extern int CollLine(void *, void *, int, void *, void *);
extern char g_spark_origin_quad[];
extern char g_scratch_direction_quad[];
extern char g_effect_default_params[];
extern void reflect_vector(void *, void *, void *);
extern float FastVecLength(void *);
extern int math_random_int_range(int, int);
extern u8 *part_spawn_velocity_particle(void *, void *, unsigned int, int, float);
extern void *SpawnJointFollowParticle(void *, unsigned int, int, int, float);
extern unsigned char *part_spawn_random_effect_record(void *, void *, int, float);
extern void moby_destroy_effects_with_burst(void *, int);
extern void DeleteMoby(void *);
extern float cubic_hermite_scalar(float, float, float, float, float);
extern char g_homing_turn_record[];
extern char g_camera_l04_position[];
extern char g_homing_cross_vec[];
extern float vec_distance_xy(void *, void *);
extern int GetCollHitMaterial(void);
extern float FastAddRotations(float, float);
extern void FastVecScale(void *, void *, float);
extern void FastVecCross(void *, void *, void *);
typedef struct __attribute__((packed, aligned(4))) { long a; int b; } TurnRecord;

/* Moves a homing shot with its trail of followers; breaks up on contact, on timeout or out of bounds. */
void homing_l04_shot_update(Moby *moby)
{
    float prev_pos[4];
    TurnRecord turn = *(TurnRecord *)g_homing_turn_record;
    HitInfo probe;
    float delta[4], spark_dir[4], spark[4], velocity[4];
    HomingShot2748Vars *vars = moby->pvars;
    unsigned char *particle;
    int i, trail_index, shot_age;
    unsigned char **trail;
    float scale, length;
    qcopy(prev_pos, moby->position);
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
    *(VecQuad *)probe.push.f = *(VecQuad *)vars->unk_00;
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
    if (CollLine(prev_pos, moby->position, 0, (void *)vars->owner, &probe)) {
        if (!GetCollHitMaterial()) {
            if (vars->timer >= 4) vars->timer = 3;
        } else {
            qcopy(moby->position, g_spark_origin_quad);
            for (i = 4; i >= 0; i--) {
                *(VecQuad *)spark_dir = 0;
                spark_dir[0] = math_random_float_range(-1, 1);
                spark_dir[1] = math_random_float_range(-1, 1);
                spark_dir[2] = math_random_float_range(-1, 1);
                *(VecQuad *)delta = *(VecQuad *)spark_dir;
                reflect_vector(spark_dir, vars, g_scratch_direction_quad);
                vec_scale_to_length((char *)delta, (char *)delta, FastVecLength(spark_dir) * 0.5f);
                FastVecAdd(spark_dir, spark_dir, delta);
                vec_scale_to_length((char *)spark_dir, (char *)spark_dir, math_random_float_range(0.050000004f, 0.10000001f));
                part_spawn_velocity_particle(moby->position, spark_dir, 0x7F2F4F6F, math_random_int_range(10, 15), 30000);
            }
            moby_destroy_effects_with_burst(moby, 0);
            DeleteMoby(moby);
            return;
        }
    }
    moby->rot[1] = FastAddRotations(moby->rot[1], ((float *)&turn)[1]);
    shot_age = vars->shot_age - vars->timer;
    if (shot_age < 13) scale = (IntToFloat(shot_age) / IntToFloat(13)) * 0.15f;
    else scale = 0.15f;
    FastVecSub(delta, prev_pos, moby->position);
    vec_scale_to_length((char *)delta, (char *)delta, scale);
    qcopy(spark_dir, moby->position);
    { unsigned char *head = (void *)vars->target;
      if (head) qcopy(head + 0x10, spark_dir); }
    for (trail_index = 0; trail_index < 16; trail_index++) {
        particle = ((unsigned char **)((u8 *)vars + 0x20))[trail_index];
        if (particle) {
            FastVecAdd(particle + 0x10, spark_dir, delta);
            qcopy(spark_dir, (particle + 0x10));
            *(float *)(particle + 0x10) += math_random_signed_float_range(0, 0.075f);
            *(float *)(particle + 0x14) += math_random_signed_float_range(0, 0.075f);
            *(float *)(particle + 0x18) += math_random_signed_float_range(0, 0.075f);
            FastVecScale(delta, delta, 0.85f);
        }
    }
    if (math_random_int_below(5) == 0) {
        FastVecCross(spark, delta, g_homing_cross_vec);
        math_apply_axis_rotation_to_quat(spark, spark, delta, math_random_signed_float_range(0, 3.1415927f));
        length = FastVecLength(spark);
        if (length != 0) {
            FastVecScale(velocity, spark, math_random_float_range(0.008333334f, 0.033333335f) / length);
            part_spawn_velocity_particle(moby->position, velocity, 0x7F2F4F6F, math_random_int_range(10, 15), 30000);
        }
    }
}
