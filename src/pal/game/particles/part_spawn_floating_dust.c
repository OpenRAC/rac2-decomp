#include "common.h"
#include "pal_frames.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "vector_math.h"

/* part_spawn_floating_dust_pal, the PAL copy of part_spawn_floating_dust: the same C, where scale lifetime / 2; wrap particle PAL_FRAMES({e}); rewrap math_random_int_below(255); rewrap lifetime. */
extern u8 *g_part_tex_floating_dust;

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u8 pad_10[0x4];
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
} PartSpawnFloatingDustMotion;

/* Spawns a spinning spark particle at position with velocity that lasts lifetime frames
   (PAL: scaled to 50 Hz). */
unsigned char *part_spawn_floating_dust_pal(VecQuad *position, VecQuad *velocity, int lifetime) {
    Particle *particle = part_alloc(PARTICLE_FLOATING_DUST);
    PartSpawnFloatingDustMotion *motion;
    if (particle) {
        motion = particle->data;
        particle->draw_range = FloatToInt(2.0f) + 0x40;
        particle->blend = PARTICLE_BLENDS;
        particle->shape = 0;
        particle->texture = g_part_tex_floating_dust[0];
        particle->size = math_random_float_range(0.05f, 0.2f) * PARTICLE_SIZE_ONE;
        particle->spin = math_random_int_below(255);
        particle->timer = PAL_FRAMES(lifetime);
        *(VecQuad *)particle->position = *position;
        *(VecQuad *)motion = *velocity;
        motion->unk_0C = math_random_float_range(0.6f, 2.6f) * 0.00040000002f;
        motion->unk_18 = particle->size * 2.0f;
        motion->unk_16 = math_random_int_range(0, 3);
        motion->unk_14 = (((int)(lifetime / 2) * 5 + 2) / 6);
        motion->unk_1C = math_random_angle();
    }
    return particle;
}
