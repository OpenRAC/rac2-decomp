#include "names.h"
/* KEPT: the qcopy options (config/cflags.txt) keep retail's 16-byte copy. */
#include "common.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "structs/particles/delayed_size_alpha.h"
#include "vector_math.h"


extern u8 *g_part_tex_flash_puffs_table_l00; /* the pictures */
extern Vec4 g_camera_eye_alt;

/* Spawns a particle 0.9 nearer to the camera, which starts to move and change after a delay. turn is 0 for a quarter
   turn, 1 for 0x5A, 2 for random. Sizes are parts of PARTICLE_SIZE_ONE. */
Particle *part_spawn_pulled_particle(float end_size, float start_size, VecQuad *position, int life, int color, int turn,
                                     int spin_speed, float *velocity, int delay, int picture, short first_part,
                                     int position_w)
{
    Particle *particle = part_alloc(PARTICLE_DELAYED_SIZE_ALPHA);

    if (particle) {
        DelayedSizeAlpha *tween = (DelayedSizeAlpha *)particle->data;
        float to_camera[4] __attribute__((aligned(16)));

        *(VecQuad *)particle->position = *position;
        particle->position[3] = IntToFloat(position_w);
        particle->color = color;
        particle->blend = PARTICLE_ADDS;
        particle->draw_range = PARTICLE_DRAW_RANGE(0.1f, 2);
        particle->shape = 0;
        particle->texture = g_part_tex_flash_puffs_table_l00[picture];
        particle->timer = life;
        particle->size = end_size * PARTICLE_SIZE_ONE;
        if (turn == 0) {
            particle->spin = 0x40;
        } else if (turn == 1) {
            particle->spin = 0x5A;
        } else if (turn == 2) {
            particle->spin = math_random_int_below(255);
        }
        tween->end_size = particle->size;
        tween->life = life;
        tween->spin_speed = spin_speed;
        tween->start_size = start_size * PARTICLE_SIZE_ONE;
        tween->max_alpha = color >> 24;
        tween->delay = delay;
        tween->first_part = first_part;
        {
            float *velocity_out = tween->velocity;

            velocity_out[0] = velocity[0];
            velocity_out[1] = velocity[1];
            velocity_out[2] = velocity[2];
        }
        FastVecSub(to_camera, &g_camera_eye_alt, particle->position);
        vec_scale_to_length(to_camera, to_camera, 0.9f);
        FastVecAdd(particle->position, particle->position, to_camera);
    }
    return particle;
}
