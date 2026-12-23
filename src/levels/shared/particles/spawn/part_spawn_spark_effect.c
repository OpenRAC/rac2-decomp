#include "common.h"

extern char *part_alloc(int);
extern float math_random_float_range(float, float);
extern int func_001163B0(void);
extern void copy_matrix_rotation(void *, void *);
extern void transform_vector(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern int FloatToInt(float);
extern char *g_spark_effect_byte;

#define FI(p, o) (*(int *)((char *)(p) + (o)))
#define FF(p, o) (*(float *)((char *)(p) + (o)))
#define FS(p, o) (*(short *)((char *)(p) + (o)))
#define FB(p, o) (*(unsigned char *)((char *)(p) + (o)))

/* Spawns a small spark that drifts away from a position with a random color. */
void part_spawn_spark_effect(char *position, char *matrix, float speed)
{
    float local[4], offset[4], velocity[4], inverse[16];

    char *effect=part_alloc(28);
    int red,green,blue;
    char *payload;
    if (effect) {
        payload=effect+32;
        offset[0]=math_random_float_range(-0.03f,0.03f);
        offset[1]=math_random_float_range(-0.03f,0.03f);
        offset[2]=0;
        if (matrix) {
            copy_matrix_rotation(inverse,matrix);
            transform_vector(local,offset,inverse);
            FastVecAdd(effect+16,local,position);
        } else FastVecAdd(effect+16,offset,position);
        FF(effect,24)-=0.05f;
        red=func_001163B0()%96; if (!red) red=1;
        green=(func_001163B0()%red)%64; if (!green) green=1;
        blue=(func_001163B0()%green)%48;
        FI(effect,4)=(red+143)|((green+143)<<8)|((blue+111)<<16);
        FB(effect,9)=FloatToInt(4.0f)+64;
        FB(effect,3)=72; FB(effect,1)=0; FB(effect,8)=0;
        FB(effect,2)=FB(g_spark_effect_byte,0);
        FF(payload,4)=math_random_float_range(0.0f,0.02234560064971447f)+0.00001f;
        FF(effect,12)=math_random_float_range(10080.0f,19950.0f);
        FF(payload,8)=0.0f; FS(effect,10)=252; FF(payload,12)=1.0f;
        qzero_nc(velocity);
        if (matrix) {
            velocity[0]=speed; velocity[2]=-0.0025f;
            matrix_mul_vec3(payload+16,velocity,matrix);
        } else {
            FF(payload,16)=math_random_float_range(-speed,speed);
            FF(payload,20)=math_random_float_range(-speed,speed);
            FF(payload,24)=-0.0025f;
        }
    }
}
