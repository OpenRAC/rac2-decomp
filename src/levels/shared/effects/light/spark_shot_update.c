#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SparkShotVars {
    /* 0x00 */ u8 pad_00[0x12];
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
} SparkShotVars;

extern void FastVecAdd(void *,void *,void *),FastVecScale(void *,void *,float),make_hit_descriptor(void *,u8 *,int,void *,float),moby_set_state(u8 *,u8,int),part_l00_spawn_spark_burst_3(void *,int,int),vec_random_direction(float *,float,float),DeleteMoby(u8 *);
extern int CollLine(void *,void *,int,int,void *),FastDecTimer(void *),math_random_int_below(int);
extern float math_random_float_range(float,float);
extern void *part_spawn_gravity_fade(void *,void *,int,int,int,int,int,float,float,float,int);
extern u8 g_effect_descriptor_default[] __attribute__((sda));
extern u8 g_collision_start_point[];
/* Moves a fired shot, leaves sparkles behind it, and removes it when it hits something or runs out of time. */
void spark_l03_shot_update(Moby *moby) {
 float next[4],matrix[12],pos[4],step[4],particle[4];
 SparkShotVars *vars=moby->pvars;int i,color;float size;
 switch(moby->state) {
 case 0:
 FastVecAdd(next,moby->position,vars);
 if(vars->unk_12<12)(vars->unk_12)++;
 make_hit_descriptor(matrix,moby,0x10001,g_effect_descriptor_default,(float)vars->unk_18);
 if(CollLine(moby->position,next,0,vars->unk_14,matrix)){
 moby->collision=0;moby->flags=(moby->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xEFFF;moby_set_state(moby,1,-1);
 part_l00_spawn_spark_burst_3(g_collision_start_point,10,1);goto finishmove;
 }
 if(FastDecTimer((u8 *)vars+0x10)){
 moby->collision=0;moby->flags=(moby->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xEFFF;moby_set_state(moby,1,-1);goto finishmove;
 }
 qcopy(pos,moby->position);FastVecScale(step,vars,0.2f);
 for(i=4;i>=0;i--){
 size=math_random_float_range(0.1f,0.3f);color=math_random_int_below(255);
 vec_random_direction(particle,0.0f,0.1f);FastVecAdd(particle,particle,pos);
 part_spawn_gravity_fade(particle,g_effect_descriptor_default,15,0x808080,color,32,0,size*210000.0f,size*42000.0f,0.0f,0);
 FastVecAdd(pos,pos,step);
 }
 finishmove:
 qcopy(moby->position,next);break;
 case 1:
 if(--vars->unk_12==-1)DeleteMoby(moby);break;
 }
}
