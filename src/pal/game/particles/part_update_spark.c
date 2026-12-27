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
void part_update_spark_pal(char *particle) {
 char *motion=particle+32,*position,*child;
 float f,speed,denom;
 float unused[4] __attribute__((aligned(16)));
 float gravity[4] __attribute__((aligned(16)));
 float child_velocity[4] __attribute__((aligned(16)));
 float random_dir[4] __attribute__((aligned(16)));
 int life;
 if (FastDecTimer(particle+10)) { part_kill(particle); return; }
  f=IntToFloat(*(short *)(particle+0xA));
 denom=IntToFloat(*(short *)(motion+0x18));
 f=f* *(float *)(motion+0x1C); f=f/denom;
 *(float *)(particle+0xC)=f;
 *(int *)(particle+4)=color_tween(*(int *)(motion+0x14),*(int *)(motion+0x10),IntToFloat(*(short *)(particle+0xA))/IntToFloat(*(short *)(motion+0x18)));
 FastVecAdd(particle+16,particle+16,motion);
 position=particle+16;
 if (g_spherical_world) {
  gravity_get_up_direction(position,gravity,0);
  FastVecScale(gravity,gravity,*(float *)(motion+0xC));
  FastVecAdd(motion,motion,gravity);
 } else *(float *)(motion+8)-=*(float *)(motion+0xC);
 qcopy(unused,position);
 if (*(float *)(particle+0x1C)!=0.0f) {
  if (*(float *)(particle+0x1C)==2.0f) vec_transform_or_copy(position,position);
  *(float *)(particle+0x1C)=2.0f;
 }
 if (*(short *)(motion+0x1A) && (g_level_frame_count&1)) {
  *(VecQuad *)random_dir=0;
  random_dir[0]=math_random_float_range(-1.0f,1.0f);
  random_dir[1]=math_random_float_range(-1.0f,1.0f);
  random_dir[2]=math_random_float_range(-1.0f,1.0f);
  vec_copy(child_velocity, random_dir);
  speed=FastVecLength(motion);
  child=(char *)child_velocity;
  speed*=math_random_float_range(0.15f,0.25f);
  vec_scale_to_length(child,child,speed);
  FastVecAdd(child,child,motion);
  FastVecScale(child,child,math_random_float_range(0.75f,0.95f));
  life=PAL_FRAMES(math_random_int_range(15,30));
  part_spawn_spark_pal(position,child,*(int *)(particle+4),*(int *)(motion+0x14),*(float *)(particle+0xC),life,0,(unsigned char)particle[2],(unsigned char)particle[3],FloatToInt(*(float *)(particle+0x1C)));
 } else FastVecScale(motion,motion,0.96f);
}
