#include "structs/moby.h"
#include "structs/particle.h"
#include "vector_math.h"

#define STREAK_COUNT 20
#define SMOKE_COUNT 20

typedef int Quad __attribute__((mode(TI)));
typedef float Vector[4] __attribute__((aligned(16)));

/* The parts of the hero that this file reads. */
typedef struct {
    /* 0x000 */ u8 unk_000[0x110];
    /* 0x110 */ f32 velocity[4]; /* (assumed) */
    /* 0x120 */ u8 unk_120[0x220];
    /* 0x340 */ s32 unk_340; /* not 0: the smoke takes on the hero's speed */
    /* 0x344 */ u8 unk_344[0x3EC];
    /* 0x730 */ f32 aim[4]; /* where the hero aims (assumed) */
    /* 0x740 */ f32 aim_side[4]; /* at a right angle to it (assumed) */
    /* 0x750 */ u8 unk_750[0x1EB0];
} HeroState __attribute__((aligned(16)));

/* Particle.data of PARTICLE_STREAK: a line from Particle.position to `end`. */
typedef struct {
    f32 end[4]; /* end[3]: the width there (assumed) */
    f32 velocity[4]; /* velocity[3]: how much alpha it loses each frame */
} Streak;

extern HeroState g_hero_state;

extern float g_fragment_fan_angle __attribute__((sda)); /* degrees */
extern float g_fragment_jitter_range __attribute__((sda));
extern int g_fragment_burst_param_a __attribute__((sda)); /* the alpha */
extern int g_fragment_burst_param_b __attribute__((sda)); /* the colour */
extern unsigned int g_fragment_color __attribute__((sda)); /* not a colour: the life in frames */
extern float g_fragment_spawn_param_b __attribute__((sda)); /* what the speed is multiplied by each frame (assumed) */
extern float g_fragment_speed_min __attribute__((sda)); /* units a second */
extern float g_fragment_speed_max __attribute__((sda));
extern float g_fragment_size_min __attribute__((sda));
extern float g_fragment_size_max __attribute__((sda));
extern float g_fragment_spawn_param_a __attribute__((sda)); /* added to the size each frame (assumed) */

/* Turns vector around axis. */
extern void math_build_axis_angle_quat(void *quaternion, void *axis, float angle);
extern Particle *part_spawn_streak_effect(void *position, void *velocity);
extern Particle *part_spawn_burst(void *position, void *velocity, unsigned int life, int alpha, int rgb,
                                  int spin_speed, float size, float size_step, float velocity_scale,
                                  float up_speed, float carry);

/* Throws out 20 streaks and then 20 puffs of smoke from a place just beside the moby, both in a cone around where the
   hero aims. */
void part_spawn_fragment_fan_and_smoke(Moby *moby)
{
    Vector rotation, direction, base, origin, velocity, position, hero_velocity;
    float angle = 0.0f;
    int i;

    *(Quad *)base = 0;
    base[0] = 0.3f;
    base[1] = -1.0f;
    base[3] = 1.0f;
    matrix_mul_vec3(base, base, moby->rot_rows[0]);
    FastVecAdd(origin, moby->position, base);
    moby->unk_BC = 6;
    math_apply_axis_rotation_to_quat(base, g_hero_state.aim, g_hero_state.aim_side, 0.3490659f /* 20 degrees */);
    qcopy(direction, base);
    for (i = 0; i < STREAK_COUNT; i++) {
        Particle *particle;

        angle = FastAddRotations(angle, math_random_float_range(0.0f, 0.6283186f /* 36 degrees */));
        /* KEPT: 0.1000000089f is one step above 0.1f. */
        FastVecScale(velocity, direction, math_random_float_range(0.1000000089f, 0.3f));
        particle = part_spawn_streak_effect(origin, velocity);
        if (particle) {
            /* A longer, grey streak; velocity[0] to [2] stay as they were. */
            float *streak_velocity = ((Streak *)particle->data)->velocity;
            float fade = 2.0f;
            float width = 0.05f;
            float end_width = 0.5f;

            FastVecScale(velocity, direction, 0.75f);
            FastVecAdd(particle->position, origin, velocity);
            qcopy(((Streak *)particle->data)->end, origin);
            streak_velocity[3] = fade;
            particle->position[3] = width;
            ((Streak *)particle->data)->end[3] = end_width;
            particle->color = 0x307F7F7F;
            *(s32 *)&particle->size = 0x307F7F7F; /* the colour of the other end (assumed) */
        }
        if (math_fabs(angle) > 0.00001f) {
            math_build_axis_angle_quat(rotation, g_hero_state.aim, angle);
            vec_rotate_by_quaternion(direction, base, rotation);
        }
    }
    angle = 0.0f;
    math_apply_axis_rotation_to_quat(base, g_hero_state.aim, g_hero_state.aim_side,
                                     g_fragment_fan_angle * 0.017453294f);
    qcopy(direction, base);
    qzero_nc(hero_velocity);
    if (g_hero_state.unk_340) {
        FastVecScale(hero_velocity, g_hero_state.velocity, 1.7f);
    }
    for (i = 0; i < SMOKE_COUNT; i++) {
        unsigned int life;
        int spin_speed;
        float size;

        angle = FastAddRotations(angle, math_random_float_range(0.0f, 0.6283186f));
        FastVecScale(velocity, direction,
                     math_random_float_range(g_fragment_speed_min * (1.0f / 60.0f),
                                             g_fragment_speed_max * (1.0f / 60.0f)));
        FastVecAdd(velocity, velocity, hero_velocity);
        life = g_fragment_color;
        spin_speed = FloatToInt(math_random_signed_float_range(1.0f, 2.0f));
        position[0] = origin[0] + math_random_signed_float_range(0.0f, g_fragment_jitter_range);
        position[1] = origin[1] + math_random_signed_float_range(0.0f, g_fragment_jitter_range);
        position[2] = origin[2] + math_random_signed_float_range(0.0f, g_fragment_jitter_range);
        size = math_random_float_range(g_fragment_size_min, g_fragment_size_max) * PARTICLE_SIZE_ONE;
        FastVecSub(position, position, velocity);
        part_spawn_burst(position, velocity, life, g_fragment_burst_param_a, g_fragment_burst_param_b, spin_speed,
                         size, g_fragment_spawn_param_a, g_fragment_spawn_param_b, 0.0f, 0.0f);
        if (math_fabs(angle) > 0.00001f) {
            math_build_axis_angle_quat(rotation, g_hero_state.aim, angle);
            vec_rotate_by_quaternion(direction, base, rotation);
        }
    }
}
