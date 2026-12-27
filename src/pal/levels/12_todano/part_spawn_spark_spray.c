#include "common.h"
#include "vector_math.h"
#include "structs/particle.h"
#include "structs/moby.h"

extern unsigned char *SpawnSpinningSparkParticle_pal(void *,float,float,float,int,void *,float,unsigned int,int);
struct SparkPayloadPrefix {
    unsigned char reserved00[4];
    unsigned int mode;
    unsigned char reserved08[2];
    unsigned char alpha;
    unsigned char lifetime;
};

/* Spawns a small spray of sparks below the object, going up or down. */
void part_spawn_spark_spray_l12_pal(Moby *object,int positive)
{
    float velocity[4] __attribute__((aligned(16)));
    float position[4] __attribute__((aligned(16)));
    int rotation;
    Particle *first;
    Particle *particle;
    velocity[0]=0.0f;
    velocity[2]=positive?0.5f:-0.5f;
    velocity[1]=0.0f;
    velocity[3]=1.0f;
    rotation=math_random_int_below(16);
    if(math_random_int_below(2))
        rotation=-rotation;
    qcopy(position,object->position);
    position[2]-=0.25f;
    first=SpawnSpinningSparkParticle_pal(position,0.1f,1.0f,0.9f,rotation,velocity,420000.0f,0xDF204080,0);
    if(first) {
        unsigned char *state;
        first->timer=8;
        state=first->data;
        first->draw_range=FloatToInt(4.0f)+0x70;
        *(int *)(state+4)=2;
        state[0xA]=0xDF;
        state[0xB]=first->timer;
    }
    {
        Particle *second=SpawnSpinningSparkParticle_pal(position,0.1f,1.0f,0.9f,rotation,velocity,420000.0f,0xDF204080,0);
        if(second) {
            unsigned char *state=second->data;
            /* The retail second allocation updates the first header. */
            first->timer=8;
            first->draw_range=FloatToInt(4.0f)+0x70;
            *(int *)(state+4)=2;
            state[0xA]=0xDF;
            state[0xB]=first->timer;
        }
    }
    particle=SpawnSpinningSparkParticle_pal(position,0.05f,1.0f,0.97f,16,velocity,210000.0f,0xDFFFFFFF,0);
    if(particle) {
        struct SparkPayloadPrefix *state=(struct SparkPayloadPrefix *)particle->data;
        int brightness=FloatToInt(4.0f);
        particle->timer=4;
        particle->draw_range=brightness+0x70;
        particle->spin=math_random_int_below(255);
        state->mode=2;
        state->alpha=0xDF;
        state->lifetime=first->timer;
    }
}
