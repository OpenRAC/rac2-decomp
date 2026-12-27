#include "common.h"
#include "structs/particle.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"

extern char *g_spark_effect_byte;
#define FI(p, o) (*(int *)((char *)(p) + (o)))
#define FF(p, o) (*(float *)((char *)(p) + (o)))
#define FS(p, o) (*(short *)((char *)(p) + (o)))
#define FB(p, o) (*(unsigned char *)((char *)(p) + (o)))

/* Spawns a spark particle at position with a random colour and velocity (PAL). */
void part_spawn_spark_effect_pal(char *position, char *matrix, float speed)
{
    float local[4], offset[4], velocity[4], rotation[16];

    Particle *particle=part_alloc(28);
    int r,green,blue;
    char *q;
    if (particle) {
        q=particle->data;
        offset[0]=math_random_float_range(-0.03f,0.03f);
        offset[1]=math_random_float_range(-0.03f,0.03f);
        offset[2]=0;
        if (matrix) {
            copy_matrix_rotation(rotation,matrix);
            transform_vector(local,offset,rotation);
            FastVecAdd(particle->position,local,position);
        } else FastVecAdd(particle->position,offset,position);
        FF(particle,24)-=0.05f;
        r=rand()%96; if (!r) r=1;
        green=(rand()%r)%64; if (!green) green=1;
        blue=(rand()%green)%48;
        FI(particle,4)=(r+143)|((green+143)<<8)|((blue+111)<<16);
        FB(particle,9)=FloatToInt(4.0f)+64;
        FB(particle,3)=72; FB(particle,1)=0; FB(particle,8)=0;
        FB(particle,2)=FB(g_spark_effect_byte,0);
        FF(q,4)=math_random_float_range(0.0f,0.0223456f)+0.00001f;
        FF(particle,12)=math_random_float_range(10080.0f,19950.0f);
        FF(q,8)=0.0f; FS(particle,10)=210; FF(q,12)=1.0f;
        qzero_nc(velocity);
        if (matrix) {
            velocity[0]=speed; velocity[2]=-0.0025f;
            matrix_mul_vec3(q+16,velocity,matrix);
        } else {
            FF(q,16)=math_random_float_range(-speed,speed);
            FF(q,20)=math_random_float_range(-speed,speed);
            FF(q,24)=-0.0025f;
        }
    }
}
