#include "common.h"
#include "pvars/homing_shot2748.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
extern float math_random_float_range(float, float);
extern float IntToFloat(int);
extern int FloatToInt(float);
extern void FastVecAdd(void *, void *, void *);
extern void vec_scale_to_length(char *, char *, float);
extern float vec_length_xy(void *);
extern float fast_arc_tan(float, float);
extern void vec_set_length_xy(void *, void *, float);
extern int CollLine(void *, void *, int, void *, void *);
extern char g_spark_origin_quad[];
extern char g_scratch_direction_quad[];
extern char g_effect_default_params[] __attribute__((sda));
extern void reflect_vector(void *, void *, void *);
extern float FastVecLength(void *);
extern int math_random_int_range(int, int);
extern u8 *part_spawn_velocity_particle(void *, void *, unsigned int, int, float);
extern void *SpawnJointFollowParticle(void *, unsigned int, int, int, float);
extern unsigned char *part_spawn_random_effect_record(void *, void *, int, float);
extern void moby_destroy_effects_with_burst_pal(void *, int);
extern void DeleteMoby(void *);
extern float cubic_hermite_scalar(float, float, float, float, float);

/* func_PAL_L04_003FD4F8, the PAL copy of func_L04_003F9320: the same C, where the spark speed
 * range 0.05-0.1 becomes 0.06-0.12, the spark life 10-15 becomes 8-12, and the callee
 * func_L04_003F9C60 becomes func_PAL_L04_003FDE38. */

/* Spawns a shot moby at pos heading along velocity. If the sweep from the owner to pos is
 * blocked, it bursts into sparks and is deleted at once; otherwise it gets 17 trail particles.
 * The owner is kept as an int: a pointer parameter would let the start-vector load
 * be scheduled above the probe stores. */
unsigned char *SpawnHomingShot_pal(int owner, float *pos, float *velocity, int life)
{
    float origin_buf[4], direction_buf[4];
    float *origin = origin_buf, *direction = direction_buf;
    HitInfo probe;
    float start[4], temp[4], random[4];
    Moby *moby;
    HomingShot2748Vars *vars;
    unsigned char *particle;
    int i, j;
    unsigned short kind;
    float t, alpha, numerator, denominator;
    *(VecQuad *)origin = *(VecQuad *)pos;
    *(VecQuad *)direction = *(VecQuad *)velocity;
    moby = CreateMoby(0xABC);
    if (moby) {
        vars = moby->pvars;
        vars->owner = (void *)owner;
        moby->update_dist = 0x7F;
        moby->draw_dist = 0x7F;
        moby->in_view = 1;
        moby->light = *(long *)(owner + 0x38);
        moby->rot[0] = 0;
        moby->rot[1] = -fast_arc_tan(vec_length_xy(direction), direction[2]);
        moby->rot[2] = fast_arc_tan(direction[0], direction[1]);
        qcopy(moby->position, origin);
        qcopy(vars, direction);
        vars->timer = life;
        vars->shot_age = life;
        probe.source = (void *)vars->owner;
        probe.flags = 0x30000;
        probe.damage = 13.0f;
        probe.has_push = 1;
        *(VecQuad *)probe.push.f = *(VecQuad *)vars->velocity;
        vec_set_length_xy(&probe, &probe, 1.0f);
        probe.push.f[2] = 1;
        probe.push.f[3] = HIT_PUSH_MARK;
        probe.kind = 1;
        probe.strength = 1;
        kind = (u16)moby->oclass;
        *(VecQuad *)start = *(VecQuad *)(owner + 0x10);
        probe.source_class = kind;
        start[2] = origin[2];
        if (CollLine(start, origin, 0, (void *)owner, &probe)) {
            qcopy(moby->position, g_spark_origin_quad);
            for (i = 4; i >= 0; i--) {
                *(VecQuad *)random = 0;
                random[0] = math_random_float_range(-1, 1);
                random[1] = math_random_float_range(-1, 1);
                random[2] = math_random_float_range(-1, 1);
                *(VecQuad *)temp = *(VecQuad *)random;
                reflect_vector(random, vars, g_scratch_direction_quad);
                vec_scale_to_length((char *)temp, (char *)temp, FastVecLength(random) * 0.5f);
                FastVecAdd(random, random, temp);
                vec_scale_to_length((char *)random, (char *)random, math_random_float_range(0.060000002f, 0.120000005f));
                part_spawn_velocity_particle(moby->position, random, 0x7F2F4F6F, math_random_int_range(8, 12), 15000);
            }
            moby_destroy_effects_with_burst_pal(moby, 0);
            DeleteMoby(moby);
            return 0;
        }
        SpawnJointFollowParticle(moby, 0x2F4F7F7F, vars->timer, -1, 100000);
        for (j = 0; j < 17; j++) {
            particle = part_spawn_random_effect_record(moby->position, g_effect_default_params, 1, 0);
            if (particle) {
                *(float *)(particle + 0xC) = math_random_float_range(15000, 25000);
                numerator = IntToFloat(j);
                denominator = IntToFloat(16);
                t = cubic_hermite_scalar(-1.5f, 0, 1, 0, numerator / denominator);
                *(float *)(particle + 0xC) += (8000.0f - *(float *)(particle + 0xC)) * t;
                alpha = t * -64.0f + 128.0f;
                *(unsigned int *)(particle + 4) = (FloatToInt(alpha) << 24) | 0xFFFFFF;
                *(void **)(((unsigned char *)&vars->target) + j * 4) = particle;
            } else *(void **)(((unsigned char *)&vars->target) + j * 4) = 0;
        }
    }
    return moby;
}
