#include "common.h"
typedef int EffectQuad __attribute__((mode(TI)));
#define FI(p,o) (*(int *)((char *)(p)+(o)))
#define FF(p,o) (*(float *)((char *)(p)+(o)))
#define FS(p,o) (*(short *)((char *)(p)+(o)))
#define FB(p,o) (*(unsigned char *)((char *)(p)+(o)))
extern int FastDecTimer(short *);
extern void part_kill(void *);
extern float IntToFloat(int);
extern int FloatToInt(float);
extern int math_lerp_int_fraction(int,int,float);
extern void FastVecAdd(void *,void *,void *);
extern void vec_transform_or_copy(char *,char *);
extern float math_random_float_range(float,float);
extern float FastVecLength(void *);
extern void vec_scale_to_length(void *,void *,float);
extern void FastVecScale(void *,void *,float);
extern int math_random_int_range(int,int);
extern void *part_spawn_spark(void *,void *,int,int,int,int,int,int,float,int);
extern int g_frame_l00_counter MACRO_ADDR;
/* Moves a particle and fades its color over its life. It can also throw off small sparks in random directions. */
void part_update_spark_shedder(char *particle)
{
    float old_position[4], spark_velocity[4], random_direction[4];
    char *payload=particle+32;
    char *position;
    char *initial;
    float life_ratio, speed;
    int spark_lifetime;
    if (FastDecTimer((short *)(particle+10))) { part_kill(particle); return; }
    initial=particle+16;
    life_ratio=IntToFloat(FS(particle,10));
    life_ratio=life_ratio/IntToFloat(FS(payload,24));
    FI(particle,4)=math_lerp_int_fraction(FI(payload,20),FI(payload,16),life_ratio);
    FastVecAdd(initial,initial,payload);
    FF(payload,8)-=FF(payload,12);
    qcopy(old_position,initial);
    position=initial;
    if (FF(particle,28)!=0.0f) {
        if (FF(particle,28)==2.0f) vec_transform_or_copy(position,position);
        FF(particle,28)=2.0f;
    }
    if (FS(payload,26) && (g_frame_l00_counter&1)) {
        *(EffectQuad *)random_direction=0;
        random_direction[0]=math_random_float_range(-1.0f,1.0f);
        random_direction[1]=math_random_float_range(-1.0f,1.0f);
        random_direction[2]=math_random_float_range(-1.0f,1.0f);
        *(EffectQuad *)spark_velocity=*(EffectQuad *)random_direction;
        speed=FastVecLength(payload);
        vec_scale_to_length(spark_velocity,spark_velocity,speed*math_random_float_range(0.15f,0.25f));
        FastVecAdd(spark_velocity,spark_velocity,payload);
        FastVecScale(spark_velocity,spark_velocity,math_random_float_range(0.75f,0.95f));
        spark_lifetime=math_random_int_range(15,30);
        part_spawn_spark(position,spark_velocity,FI(particle,4),FI(payload,20),spark_lifetime,0,FB(particle,2),FB(particle,3),FF(particle,12),FloatToInt(FF(particle,28)));
    } else FastVecScale(payload,payload,0.96f);
}
