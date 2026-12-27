#include "common.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"
#include "structs/particle.h"
extern u8 *g_particle_color_table;
typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ u8 pad_08[0x4];
    /* 0x0C */ s32 unk_0C;
} PartSpawnFadingState;

/* Creates a small glowing particle on an object that fades out over its lifetime. */
u8 *part_spawn_fading_l17(u8 *object,int color,int lifetime,float size)
{
    Particle *particle=part_alloc(PARTICLE_PULSING_2);
    PartSpawnFadingState *state;
    if (particle) {
        state=particle->data;
        *(u8 **)state=object;
        state->unk_06=lifetime;
        state->unk_0C=color>>24;
        state->unk_04=lifetime;
        vec_copy(particle->position, object+0x10);
        particle->spin=rand();
        particle->color=color;
        particle->draw_range=FloatToInt(4.0f)+0x70;
        ((u8 *)particle)[3]=0x48;*(float *)((u8 *)particle+0xc)=size;((u8 *)particle)[1]=0;
        particle->texture=g_particle_color_table[0];
    }
    return particle;
}
