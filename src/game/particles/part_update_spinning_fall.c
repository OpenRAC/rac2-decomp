/* Particles that fly and fall: a turning piece, a ring in a box, one that breaks on the floor and one that gives off
   sparks. */
#include "structs/particle.h"

typedef int TI128 __attribute__((mode(TI)));

/* FastVecAdd */
extern void func_00282CC0_17(void *out, void *a, void *b);
extern float IntToFloat(int value);
extern float math_random_float_range(float low, float high);
extern int math_random_int_below(int limit);
extern int math_random_int_range(int low, int high);

/* The type's own data, at Particle.data. */
typedef struct {
    f32 velocity[4];
    f32 floor_z; /* it is gone below this */
    u8 spin_speed;
    u8 unk_15[3];
    f32 gravity; /* works from the end of the timer on */
} SpinningFall;

extern u8 *g_part_tex_spinning_fall_table[];
extern float g_falling_spin_param __attribute__((sda));

/* Moves a spinning particle, which falls once its timer is over, and removes it when it sinks too low. With the first
   of its pictures it also grows. */
void part_update_spinning_fall(Particle *particle)
{
    SpinningFall *fall = (SpinningFall *)particle->data;

    if (FastDecTimer(&particle->timer)) {
        fall->velocity[2] -= fall->gravity;
    }
    func_00282CC0_17(particle->position, particle->position, fall->velocity);
    particle->spin += fall->spin_speed;
    if (particle->texture == g_part_tex_spinning_fall_table[0][0]) {
        particle->size += g_falling_spin_param * 3500.0002f;
    }
    if (particle->position[2] < fall->floor_z) {
        part_kill(particle);
    }
}

/* The type's own data, at Particle.data. */
typedef struct {
    f32 velocity[4];
    f32 size_rate; /* added to the size each frame */
    f32 *surface_z; /* it stays at this height, or 0 */
} BoundedFade;

/* It is taken away outside of this box. */
#define BOX_MIN 2.0f
#define BOX_MAX 1021.0f

extern float g_bounded_fade_offset __attribute__((sda));

/* Moves a particle inside a fixed box and fades it out in steps. It disappears when it leaves the box or has faded
   away. */
void part_update_bounded_fade(Particle *particle)
{
    BoundedFade *fade = (BoundedFade *)particle->data;

    func_00282CC0_17(particle->position, particle->position, fade->velocity);
    if ((particle->position[0] < BOX_MIN) || (particle->position[0] > BOX_MAX) ||
        (particle->position[1] < BOX_MIN) || (particle->position[1] > BOX_MAX) ||
        (particle->position[2] < BOX_MIN) || (particle->position[2] > BOX_MAX)) {
        part_kill(particle);
        return;
    }
    particle->size += fade->size_rate;
    particle->spin++;
    if (fade->surface_z) {
        particle->position[2] = *fade->surface_z + g_bounded_fade_offset;
    }
    if (--particle->timer == 0) {
        particle->color -= 0x01000000; /* 1 less alpha */
        particle->timer = 4;
    }
    if (((u32)particle->color & 0xFF000000) == 0) {
        part_kill(particle);
    }
}

/* The type's own data, at Particle.data. */
typedef struct {
    f32 velocity[4];
    f32 floor_z;
    f32 gravity; /* works from the end of the timer on */
    s32 end_color; /* of the sparks it breaks into */
} BouncingSplit;

extern int g_bounce_split_chance __attribute__((sda));
extern void *part_spawn_spark(void *position, void *velocity, int color, int end_color, int life, int has_trail,
                              int texture, int blend, int position_w, float size);

/* Moves a falling particle. When it hits the floor a smaller spark takes its place; now and then that one is
   bigger, flies faster and lasts longer. */
void part_update_bouncing_split(Particle *particle)
{
    BouncingSplit *split = (BouncingSplit *)particle->data;
    f32 *position;
    int life;

    if (FastDecTimer(&particle->timer)) {
        split->velocity[2] -= split->gravity;
    }
    position = particle->position;
    func_00282CC0_17(position, position, split->velocity);
    particle->spin += 2;
    if (particle->position[2] < split->floor_z) {
        if (math_random_int_below(g_bounce_split_chance - 1) == 0) {
            particle->position[2] = split->floor_z;
            split->velocity[0] *= math_random_float_range(1.0f, 3.5f);
            split->velocity[1] *= math_random_float_range(1.0f, 3.5f);
            split->velocity[2] *= math_random_float_range(-1.0f, -1.5f);
            life = math_random_int_range(60, 120);
            part_spawn_spark(position, split->velocity, particle->color, split->end_color, life, 0, particle->texture,
                             particle->blend, 0, particle->size * 0.5f);
        } else {
            particle->position[2] = split->floor_z;
            split->velocity[0] += math_random_float_range(-5.0f, 5.0f) * (1.0f / 60);
            split->velocity[1] += math_random_float_range(-5.0f, 5.0f) * (1.0f / 60);
            split->velocity[2] *= math_random_float_range(-0.5f, -1.0f);
            life = math_random_int_range(30, 60);
            part_spawn_spark(position, split->velocity, particle->color, split->end_color, life, 0, particle->texture,
                             particle->blend, 0, particle->size * 0.25f);
        }
        part_kill(particle);
    }
}

/* The type's own data, at Particle.data. */
typedef struct {
    f32 velocity[4];
    f32 scale;
    f32 full_size; /* the size at scale 1, as a part of PARTICLE_SIZE_ONE */
    s16 age; /* in frames */
    u8 spin_speed;
    u8 unk_1B;
    f32 surface_z;
} SparkEmitting;

#define PARTICLE_SIZE_ONE 210000.0f

extern float g_spark_random_range __attribute__((sda));
extern float g_spark_pull_base __attribute__((sda));
extern void *part_spawn_drifting(void *position, int surface_z, int color, float size, float size_rate);
extern void *part_spawn_spark_2(void *position, void *velocity, int kind, int life);

/* Updates a falling particle that grows. After a while it gives off sparks now and then, and below its surface it
   leaves rings that drift. */
void part_update_spark_emitting(Particle *particle)
{
    SparkEmitting *emitter = (SparkEmitting *)particle->data;
    f32 *position = particle->position;
    TI128 velocity;
    float size;
    float gravity;
    float velocity_z;
    float scale;

    size = math_random_float_range(-g_spark_random_range, g_spark_random_range);
    gravity = g_spark_pull_base + size;
    scale = emitter->scale + 0.0075f;
    velocity_z = emitter->velocity[2] - gravity;
    size = emitter->full_size * scale * PARTICLE_SIZE_ONE;
    emitter->scale = scale;
    emitter->velocity[2] = velocity_z;
    velocity = *(TI128 *)particle->data;
    particle->size = size;
    ((s32 *)&velocity)[3] = 0;
    IntToFloat(particle->timer);
    particle->color = 0x55503020;
    particle->spin += emitter->spin_speed;
    func_00282CC0_17(position, position, &velocity);
    if (particle->position[2] <= emitter->surface_z) {
        if (math_random_int_below(6) == 1) {
            part_spawn_drifting(position, 0, -1, 0.4f, PARTICLE_SIZE_ONE * 0.15f);
        }
    }
    if (math_random_int_below(6) == 1) {
        if (emitter->age >= 50) {
            part_spawn_spark_2(particle->position, &velocity, 1, 20);
        }
    }
    emitter->age++;
    if (FastDecTimer(&particle->timer)) {
        part_kill(particle);
    }
}
