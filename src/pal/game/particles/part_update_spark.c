#include "common.h"
#include "pal_frames.h"
#include "game/render.h"
#include "game/collision.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/particles.h"

#include "structs/vector.h"

extern int g_level_frame_count SDATA(D_001B1688);
extern void *part_spawn_spark_pal(void *,void *,int,int,float,int,int,int,int,int);
extern int g_spherical_world;

/* Updates a spark particle: it falls, fades, and now and then spawns a smaller trailing spark (PAL: 50 Hz timings). */
void part_update_spark_pal(char *p) {
 char *q=p+32,*position,*child;
 float f,speed,denom;
 float unused[4] __attribute__((aligned(16)));
 float gravity[4] __attribute__((aligned(16)));
 float child_velocity[4] __attribute__((aligned(16)));
 float random_dir[4] __attribute__((aligned(16)));
 int life;
 if (FastDecTimer(p+10)) { part_kill(p); return; }
  f=IntToFloat(*(short *)(p+0xA));
 denom=IntToFloat(*(short *)(q+0x18));
 f=f* *(float *)(q+0x1C); f=f/denom;
 *(float *)(p+0xC)=f;
 *(int *)(p+4)=color_tween(*(int *)(q+0x14),*(int *)(q+0x10),IntToFloat(*(short *)(p+0xA))/IntToFloat(*(short *)(q+0x18)));
 FastVecAdd(p+16,p+16,q);
 position=p+16;
 if (g_spherical_world) {
  gravity_get_up_direction(position,gravity,0);
  FastVecScale(gravity,gravity,*(float *)(q+0xC));
  FastVecAdd(q,q,gravity);
 } else *(float *)(q+8)-=*(float *)(q+0xC);
 qcopy(unused,position);
 if (*(float *)(p+0x1C)!=0.0f) {
  if (*(float *)(p+0x1C)==2.0f) vec_transform_or_copy(position,position);
  *(float *)(p+0x1C)=2.0f;
 }
 if (*(short *)(q+0x1A) && (g_level_frame_count&1)) {
  *(VecQuad *)random_dir=0;
  random_dir[0]=math_random_float_range(-1.0f,1.0f);
  random_dir[1]=math_random_float_range(-1.0f,1.0f);
  random_dir[2]=math_random_float_range(-1.0f,1.0f);
  vec_copy(child_velocity, random_dir);
  speed=FastVecLength(q);
  child=(char *)child_velocity;
  speed*=math_random_float_range(0.15f,0.25f);
  vec_scale_to_length(child,child,speed);
  FastVecAdd(child,child,q);
  FastVecScale(child,child,math_random_float_range(0.75f,0.95f));
  life=PAL_FRAMES(math_random_int_range(15,30));
  part_spawn_spark_pal(position,child,*(int *)(p+4),*(int *)(q+0x14),*(float *)(p+0xC),life,0,(unsigned char)p[2],(unsigned char)p[3],FloatToInt(*(float *)(p+0x1C)));
 } else FastVecScale(q,q,0.96f);
}
