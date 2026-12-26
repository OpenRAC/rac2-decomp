/* KEPT: the qcopy options (config/cflags.txt) keep retail's 16-byte copies. */
#include "common.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "vector_math.h"


/* Particle.data of PARTICLE_STEP_FADE. */
typedef struct {
    s16 fade_step; /* taken off the alpha each frame */
    u8 mode; /* 1: it does not fade; 2: it keeps its place beside a moby */
    u8 transforms; /* its position goes through vec_transform_or_copy each frame */
} StepFade;

#define STEP_FADE_PICTURES 2

extern u8 *g_part_tex_bluish_fade_table;

/* Spawns a bluish particle that fades out over its life. It returns the particle, or 0 when none is free. */
Particle *part_spawn_bluish_fade(VecQuad *position, int life, int mode, int transforms)
{
    Particle *particle = part_alloc(PARTICLE_STEP_FADE);

    if (particle != 0) {
        StepFade *fade = (StepFade *)particle->data;

        *(VecQuad *)particle->position = *position;
        particle->color = 0x7F7F4040;
        particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 4);
        particle->shape = 0;
        particle->blend = PARTICLE_ADDS;
        particle->size = 30000.0f;
        particle->spin = math_random_int_below(255);
        fade->mode = mode;
        fade->transforms = transforms;
        if (mode >= STEP_FADE_PICTURES) {
            mode = 0;
        }
        particle->texture = g_part_tex_bluish_fade_table[mode];
        fade->fade_step = FloatToInt(127.0f / IntToFloat(life));
        particle->timer = life;
    }
    return particle;
}
