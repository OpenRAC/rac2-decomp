#include "common.h"
#include "vector_math.h"
#include "structs/particle.h"

extern unsigned char *SpawnSpinningSparkParticle_pal(void *,float,float,float,int,void *,float,unsigned int,int);
struct SparkPayloadPrefix {
    unsigned char reserved00[4];
    unsigned int mode;
    unsigned char reserved08[2];
    unsigned char alpha;
    unsigned char lifetime;
};

/* Spawns a small spray of sparks below the object, going up or down. */
void part_spawn_spark_spray_l12_pal(unsigned char *object,int positive)
{
    float velocity[4] __attribute__((aligned(16)));
    float position[4] __attribute__((aligned(16)));
    int rotation;
    Particle *first;
    unsigned char*particle;
    velocity[0]=0.0f;
    velocity[2]=positive?0.5f:-0.5f;
    velocity[1]=0.0f;
    velocity[3]=1.0f;
    rotation=math_random_int_below(16);
    if(math_random_int_below(2))
        rotation=-rotation;
    qcopy(position,object+0x10);
    position[2]-=0.25f;
    first=SpawnSpinningSparkParticle_pal(position,0.1f,1.0f,0.9f,rotation,velocity,420000.0f,0xDF204080,0);
    if(first) {
        unsigned char *state;
        first->timer=8;
        state=first->data;
        first->draw_range=FloatToInt(4.0f)+0x70;
        *(int *)(state+4)=2;
        state[0xA]=0xDF;
        state[0xB]=((u8 *)first)[0xA];
    }
    {
        unsigned char *second_spark=SpawnSpinningSparkParticle_pal(position,0.1f,1.0f,0.9f,rotation,velocity,420000.0f,0xDF204080,0);
        if(second_spark) {
            unsigned char *state=second_spark+0x20;
            /* The retail second_spark allocation updates the first_spark header. */
            first->timer=8;
            first->draw_range=FloatToInt(4.0f)+0x70;
            *(int *)(state+4)=2;
            state[0xA]=0xDF;
            state[0xB]=((u8 *)first)[0xA];
        }
    }
    particle=SpawnSpinningSparkParticle_pal(position,0.05f,1.0f,0.97f,16,velocity,210000.0f,0xDFFFFFFF,0);
    if(particle) {
        struct SparkPayloadPrefix *state=(struct SparkPayloadPrefix *)(particle+0x20);
        int brightness=FloatToInt(4.0f);
        *(unsigned short *)(particle+0xA)=4;
        particle[9]=brightness+0x70;
        particle[8]=math_random_int_below(255);
        state->mode=2;
        state->alpha=0xDF;
        state->lifetime=((u8 *)first)[0xA];
    }
}
