#include "common.h"
#include "structs/particle.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"

extern char *g_spark_effect_byte;

/* Spawns a spark particle at position with a random colour and velocity (PAL). */
void part_spawn_spark_effect_pal(char *position, char *matrix, float speed)
{
    float local[4], offset[4], velocity[4], rotation[16];

    Particle *particle=part_alloc(PARTICLE_GLOW_PULSE);
    int red,green,blue;
    char *glow;
    if (particle) {
        glow=particle->data;
        offset[0]=math_random_float_range(-0.03f,0.03f);
        offset[1]=math_random_float_range(-0.03f,0.03f);
        offset[2]=0;
        if (matrix) {
            copy_matrix_rotation(rotation,matrix);
            transform_vector(local,offset,rotation);
            FastVecAdd(particle->position,local,position);
        } else FastVecAdd(particle->position,offset,position);
        *(float *)((char *)particle + 24)-=0.05f;
        red=rand()%96; if (!red) red=1;
        green=(rand()%red)%64; if (!green) green=1;
        blue=(rand()%green)%48;
        *(int *)((char *)particle + 4)=(red+143)|((green+143)<<8)|((blue+111)<<16);
        *(unsigned char *)((char *)particle + 9)=FloatToInt(4.0f)+64;
        *(unsigned char *)((char *)particle + 3)=72; *(unsigned char *)((char *)particle + 1)=0; *(unsigned char *)((char *)particle + 8)=0;
        *(unsigned char *)((char *)particle + 2)=*(unsigned char *)((char *)g_spark_effect_byte + 0);
        *(float *)((char *)glow + 4)=math_random_float_range(0.0f,0.0223456f)+0.00001f;
        *(float *)((char *)particle + 12)=math_random_float_range(10080.0f,19950.0f);
        *(float *)((char *)glow + 8)=0.0f; *(short *)((char *)particle + 10)=210; *(float *)((char *)glow + 12)=1.0f;
        qzero_nc(velocity);
        if (matrix) {
            velocity[0]=speed; velocity[2]=-0.0025f;
            matrix_mul_vec3(glow+16,velocity,matrix);
        } else {
            *(float *)((char *)glow + 16)=math_random_float_range(-speed,speed);
            *(float *)((char *)glow + 20)=math_random_float_range(-speed,speed);
            *(float *)((char *)glow + 24)=-0.0025f;
        }
    }
}
