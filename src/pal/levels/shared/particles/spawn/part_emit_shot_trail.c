#include "common.h"
#include "structs/particle.h"
/* func_PAL_L00_003B0230, the PAL copy of func_L00_003ACA60: emits randomized particles along the motion from the previous position. */
#include "pvars/homing_shot2.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
extern void FastVecSub(void *,void *,void *);
extern void vec_scale_to_length(void *,void *,float);
/* The EE assigns integer and floating-point arguments to independent register banks. */
extern void FastVecScale(float,void *,void *);
extern void FastVecAdd(void *,void *,void *);
extern float math_random_signed_float_range(float,float);
extern float math_random_float_range(float,float);
extern int math_random_int_range(int,int);
extern int func_001163B0(void);
extern float IntToFloat(int);
extern int FloatToInt(float);
typedef struct {char pad[0x5C]; unsigned char *data;} ParticleGlobals;
extern ParticleGlobals g_part_tex_l00_by_type;
extern char *part_spawn_cloud_pal(void *,void *,int,int,int,int,float,float,float,float,float);
/* Emits randomized smoke particles along the moby's motion since its previous position (PAL: lifetimes at 50 Hz). */
void part_emit_shot_trail_pal(Moby *moby,void *previous)
{
 float initial[4],velocity[4],position[4],step[4];
 float scale, speed, ratio;
 float *start=initial;
 float *point;
 float *vel;
 float *cursor;
 int n,type,time,flags,color;
 Particle *particle;
 *(VecQuad *)start=*(VecQuad *)previous;
 scale=((HomingShot2Vars *)moby->pvars)->trail_length;
 n=FloatToInt(scale*10.0f);
 point=position;
 qcopy(point,start);
 FastVecSub(step,moby->position,initial);
 ratio=IntToFloat(n);
 ratio=scale/ratio;
 vec_scale_to_length(step,step,ratio);
 if(n>0) do {
 type=FloatToInt(math_random_signed_float_range(1.0f,3.0f));
 FastVecScale(-(math_random_float_range(0.2f,1.0f)*0.020000001f),velocity,g_hero.gravity_dir);
 time=math_random_int_range(30,45);
 speed=math_random_float_range(200.0f,1000.0f);
 if(func_001163B0()&2) {flags=32;color=0x404040;speed+=speed;}
 else {flags=64;color=0x7F7F7F;}
 vel=velocity;
 cursor=position;
 particle=part_spawn_cloud_pal(cursor,vel,(time*5+2)/6,flags,color,type,21000.0f,speed,1.0f,0,0);
 FastVecAdd(cursor,cursor,step);
 if(particle) {particle->texture=g_part_tex_l00_by_type.data[0];particle->blend=flags==64?0x48:0x44;}
 n--;
 } while(n);
}
