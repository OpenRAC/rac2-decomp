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
extern void moby_destroy_effects_with_burst(void *, int);
extern void DeleteMoby(void *);
extern float cubic_hermite_scalar(float, float, float, float, float);

/* Spawns a shot moby at pos heading along velocity. If the sweep from the owner to pos is
 * blocked, it bursts into sparks and is deleted at once; otherwise it gets 17 trail particles.
 * The owner is kept as an int: a pointer parameter would let the start-vector load
 * be scheduled above the probe stores. */
/* Creates a homing shot at a position with a velocity, and builds its trail of followers. If the shot would start inside a wall it bursts into sparks at once and returns 0. */
unsigned char *SpawnHomingShot(int owner, float *pos, float *velocity, int life)
{
    float origin_buf[4], direction_buf[4];
    float *origin = origin_buf, *direction = direction_buf;
    HitInfo probe;
    float start[4], scratch[4], random[4];
    Moby *shot;
    HomingShot2748Vars *vars;
    unsigned char *particle;
    int i, trail_index;
    unsigned short kind;
    float fade, alpha, numerator, denominator;
    *(VecQuad *)origin = *(VecQuad *)pos;
    *(VecQuad *)direction = *(VecQuad *)velocity;
    shot = CreateMoby(0xABC /* moby class 2748 */);
    if (shot) {
        vars = shot->pvars;
        vars->owner = (void *)owner;
        shot->update_dist = 0x7F;
        shot->draw_dist = 0x7F;
        shot->in_view = 1;
        shot->light = *(long *)(owner + 0x38);
        shot->rot[0] = 0;
        shot->rot[1] = -fast_arc_tan(vec_length_xy(direction), direction[2]);
        shot->rot[2] = fast_arc_tan(direction[0], direction[1]);
        qcopy(shot->position, origin);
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
        kind = (u16)shot->oclass;
        *(VecQuad *)start = *(VecQuad *)(owner + 0x10);
        probe.source_class = kind;
        start[2] = origin[2];
        if (CollLine(start, origin, 0, (void *)owner, &probe)) {
            qcopy(shot->position, g_spark_origin_quad);
            for (i = 4; i >= 0; i--) {
                *(VecQuad *)random = 0;
                random[0] = math_random_float_range(-1, 1);
                random[1] = math_random_float_range(-1, 1);
                random[2] = math_random_float_range(-1, 1);
                *(VecQuad *)scratch = *(VecQuad *)random;
                reflect_vector(random, vars, g_scratch_direction_quad);
                vec_scale_to_length((char *)scratch, (char *)scratch, FastVecLength(random) * 0.5f);
                FastVecAdd(random, random, scratch);
                vec_scale_to_length((char *)random, (char *)random, math_random_float_range(0.050000004f, 0.10000001f));
                part_spawn_velocity_particle(shot->position, random, 0x7F2F4F6F, math_random_int_range(10, 15), 15000);
            }
            moby_destroy_effects_with_burst(shot, 0);
            DeleteMoby(shot);
            return 0;
        }
        SpawnJointFollowParticle(shot, 0x2F4F7F7F, vars->timer, -1, 100000);
        for (trail_index = 0; trail_index < 17; trail_index++) {
            particle = part_spawn_random_effect_record(shot->position, g_effect_default_params, 1, 0);
            if (particle) {
                *(float *)(particle + 0xC) = math_random_float_range(15000, 25000);
                numerator = IntToFloat(trail_index);
                denominator = IntToFloat(16);
                fade = cubic_hermite_scalar(-1.5f, 0, 1, 0, numerator / denominator);
                *(float *)(particle + 0xC) += (8000.0f - *(float *)(particle + 0xC)) * fade;
                alpha = fade * -64.0f + 128.0f;
                *(unsigned int *)(particle + 4) = (FloatToInt(alpha) << 24) | 0xFFFFFF;
                *(void **)(((unsigned char *)&vars->target) + trail_index * 4) = particle;
            } else *(void **)(((unsigned char *)&vars->target) + trail_index * 4) = 0;
        }
    }
    return shot;
}
