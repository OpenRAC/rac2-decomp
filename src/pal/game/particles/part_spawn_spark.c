#include "common.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"


extern Particle *part_alloc(int);
extern unsigned char *g_part_tex_spark;

/* The effect-record initialiser of part_spawn_spinning_particle, without the rotation argument. */
/* Spawns a spark particle with a velocity, colour and size; PAL's version of the initialiser, without a rotation argument. */
Particle *part_spawn_spark_pal(float life,VecQuad *position,VecQuad *velocity,int color,int value,int size,int extra,int texture,int flags,int weight)
{
    Particle *p;
    if(!size) return 0;
    p=part_alloc(0xF);
    if(p) {
        float *out;
        (*(VecQuad *)p->position)=*position;
        p->position[3]=IntToFloat(weight);
        p->color=color;
        p->draw_range=FloatToInt(4.0f)-96;
        if(flags!=-1) p->blend=flags; else p->blend=0x48;
        p->shape=0;
        p->size=life;
        p->spin=rand();
        if(texture==-1) p->texture=*g_part_tex_spark; else p->texture=texture;
        out=p->data;
        p->timer=size;
        *(short *)((char*)out+0x18)=size;
        out[7]=life;
        *(int *)(out+4)=color;
        *(int *)(out+5)=value;
        *(short *)((char*)out+0x1a)=extra;
        *(VecQuad *)out=*velocity;
        out[3]=0.00584f;
    }
    return p;
}
