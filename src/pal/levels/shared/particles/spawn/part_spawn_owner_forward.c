#include "common.h"
#include "pal_frames.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"

/* part_spawn_owner_forward_pal, the PAL copy of part_spawn_owner_forward: the same C, where scale math_random_int_range(minimum, maximum). */
/* part_spawn_owner_forward_pal in its own unit (flags in config/cflags.txt: -O2 -G0 -ffunction-sections -frac2-qcopy -frac2-qcopy-barrier). */

typedef struct {
    unsigned char unknown_00[0x10];
    Vec4 position;
    unsigned char unknown_20[0xA0];
    float matrix[16];
} ParticleOwner;
extern u8 *g_forward_particle_byte; typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 timer;
} PartSpawnOwnerForwardMotion;

/* the picture */

unsigned char *part_spawn_owner_forward_pal(ParticleOwner *owner, VecQuad *position,
                              int flags, int minimum, int maximum, float scale) {
    union { VecQuad q; float f[4]; } direction;
    Particle *particle = part_alloc(PARTICLE_GROWING_FADING);
    PartSpawnOwnerForwardMotion *motion;
    Vec4 *origin;
    int gray;

    if (particle) {
        motion = particle->data;
        particle->draw_range = FloatToInt(4.0f) + 0x40;
        particle->blend = flags;
        particle->shape = 0;
        particle->spin = math_random_int_below(255);
        particle->texture = *g_forward_particle_byte;
        particle->timer = PAL_FRAMES(math_random_int_range(minimum, maximum));
        motion->timer = particle->timer;
        particle->size = scale * 630000.0f;
        if (((float *)position)[3] == -1.0f) {
            vec_clear_128(&direction.q);
            direction.f[3] = 1.0f;
            direction.f[0] = -0.3f;
            matrix_mul_vec3(&direction, &direction, owner->matrix);
            FastVecAdd(particle->position, &direction, &owner->position);
        } else {
            *(VecQuad *)particle->position = *position;
        }
        origin = &owner->position;
        particle->position[0] += math_random_float_range(-0.015f, 0.015f);
        particle->position[1] += math_random_float_range(-0.015f, 0.015f);
        particle->position[2] += math_random_float_range(-0.015f, 0.015f);
        moby_get_facing_direction(origin, &direction);
        FastVecScale(motion, &direction, math_random_float_range(0.01f, 0.015f));
        motion->unk_10 = math_random_int_range(80, 200);
        gray = math_random_int_range(96, 128);
        motion->unk_14 = gray + (gray << 8) + (gray << 16);
        particle->color = motion->unk_14 | (motion->unk_10 << 24);
    }
    return particle;
}
