#include "common.h"
#include "pal_units.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"


extern Particle *part_alloc(int);
extern unsigned char *g_spinning_particle_bytes;

/* Spawns a spinning particle at position with the given velocity, colour and size. */
Particle *part_spawn_spinning_particle_pal(float life,float rotation,VecQuad *position,VecQuad *velocity,int color,int value,int size,int extra,int texture,int flags,int weight)
{
    Particle *particle;
    if(!size) return 0;
    particle=part_alloc(0x5b);
    if(particle) {
        float *out;
        (*(VecQuad *)particle->position)=*position;
        particle->position[3]=IntToFloat(weight);
        particle->color=color;
        particle->draw_range=FloatToInt(4.0f)-96;
        if(flags!=-1) particle->blend=flags; else particle->blend=0x48;
        particle->shape=0;
        particle->size=life;
        particle->spin=rand();
        if(texture==-1) particle->texture=*g_spinning_particle_bytes; else particle->texture=g_spinning_particle_bytes[texture];
        out=particle->data;
        particle->timer=size;
        *(short *)((char*)out+0x18)=size;
        out[7]=life;
        *(int *)(out+4)=color;
        *(int *)(out+5)=value;
        *(short *)((char*)out+0x1a)=extra;
        *(VecQuad *)out=*velocity;
        out[3]=rotation*PAL_ACCEL(PER_SEC_SQ(1));
    }
    return particle;
}
