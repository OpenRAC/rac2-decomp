#include "structs/particle.h"
#include "names.h"
#include "structs/particles/fading_effect.h"
#include "vector_math.h"

extern void vec_pack_to_word(float *vector, s32 *out);
extern void vec_unpack_from_word(void *out, void *packed);
extern u8 *g_particle_texture_table[];
extern u8 *g_part_tex_trail;

/* The texture argument. */
#define TEXTURE_DEFAULT -1
#define TEXTURE_INDEX 0xFFFF /* into g_particle_texture_table */
#define TEXTURE_ADDS 0x10000 /* PARTICLE_ADDS */

/* Spawns a particle with three phases (ThreePhase) that goes from one velocity to another. The w of start_velocity and
   end_velocity is the size there. It returns the particle, or 0 when none is free. */
Particle *part_spawn_trail(void *position, float *start_velocity, float *end_velocity, int start_color, int end_color,
                           int in_frames, int mid_frames, int out_frames, int texture)
{
    Particle *particle = part_alloc(PARTICLE_FADING_EFFECT);
    float decoded_start[4], decoded_end[4];
    ThreePhase *phases;

    if (particle != 0) {
        qcopy(particle->position, position);
        particle->color = start_color;
        particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 4);
        particle->size = 0.0f;
        particle->shape = 0;
        particle->blend = PARTICLE_BLENDS;
        /* KEPT: the size, which is 0, for the lower limit: retail reads it again. */
        particle->spin = FloatToInt(math_random_float_range(particle->size, 255.0f));
        if (texture == TEXTURE_DEFAULT) {
            particle->texture = g_part_tex_trail[0];
        } else {
            particle->texture = *g_particle_texture_table[texture & TEXTURE_INDEX];
            if (texture & TEXTURE_ADDS) {
                particle->blend = PARTICLE_ADDS;
            }
        }
        particle->timer = in_frames;
        phases = (ThreePhase *)particle->data;
        phases->size_start = FloatToInt(start_velocity[3] * (PARTICLE_SIZE_ONE * 0.001f));
        phases->size_end = FloatToInt(end_velocity[3] * (PARTICLE_SIZE_ONE * 0.001f));
        vec_pack_to_word(start_velocity, &phases->velocity_start);
        vec_pack_to_word(end_velocity, &phases->velocity_end);
        /* Nothing reads these two results. */
        vec_unpack_from_word(decoded_start, &phases->velocity_start);
        vec_unpack_from_word(decoded_end, &phases->velocity_end);
        phases->color_start = start_color;
        phases->color_end = end_color;
        phases->in_frames = in_frames;
        phases->mid_frames = mid_frames;
        phases->out_frames = out_frames;
    }
    return particle;
}
