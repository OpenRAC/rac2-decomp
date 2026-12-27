#include "common.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"
#include "structs/particle.h"
extern u8 *g_particle_color_table;
/* Creates a small glowing particle on an object that fades out over its lifetime. */
u8 *part_spawn_fading_l17(u8 *object,int color,int lifetime,float size)
{
    Particle *particle=part_alloc(0x54);
    u8 *state;
    if (particle) {
        state=particle->data;
        *(u8 **)state=object;
        *(s16 *)(state+6)=lifetime;
        *(int *)(state+0xc)=color>>24;
        *(s16 *)(state+4)=lifetime;
        vec_copy(particle->position, object+0x10);
        particle->spin=rand();
        particle->color=color;
        particle->draw_range=FloatToInt(4.0f)+0x70;
        ((u8 *)particle)[3]=0x48;*(float *)((u8 *)particle+0xc)=size;((u8 *)particle)[1]=0;
        particle->texture=g_particle_color_table[0];
    }
    return particle;
}
