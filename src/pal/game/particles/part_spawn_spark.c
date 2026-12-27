#include "common.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"

extern unsigned char *g_part_tex_spark;

/* The effect-record initialiser of part_spawn_spinning_particle, without the rotation argument. */
/* Spawns a spark particle with a velocity, colour and size; PAL's version of the initialiser, without a rotation argument. */
Particle *part_spawn_spark_pal(float life,VecQuad *position,VecQuad *velocity,int color,int value,int size,int extra,int texture,int flags,int weight)
{
    Particle *particle;
    if(!size) return 0;
    particle=part_alloc(PARTICLE_SPARK);
    if(particle) {
        float *motion;
        (*(VecQuad *)particle->position)=*position;
        particle->position[3]=IntToFloat(weight);
        particle->color=color;
        particle->draw_range=FloatToInt(4.0f)-96;
        if(flags!=-1) particle->blend=flags; else particle->blend=PARTICLE_ADDS;
        particle->shape=0;
        particle->size=life;
        particle->spin=rand();
        if(texture==-1) particle->texture=*g_part_tex_spark; else particle->texture=texture;
        motion=particle->data;
        particle->timer=size;
        *(short *)((char*)motion+0x18)=size;
        motion[7]=life;
        *(int *)(motion+4)=color;
        *(int *)(motion+5)=value;
        *(short *)((char*)motion+0x1a)=extra;
        *(VecQuad *)motion=*velocity;
        motion[3]=0.00584f;
    }
    return particle;
}
