#include "common.h"
#include "structs/particle.h"
#include "structs/camera.h"
#include "game/render.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"

#include "structs/vector.h"
extern float g_frame_time_scale __attribute__((sda));
extern CameraSystem g_camera;
typedef struct { float v[4]; } GravityTable;
extern GravityTable g_falling_drop_gravity;

/* Updates a falling drop. It falls, fades near the end and near the camera, and splashes into a small drop when it lands (PAL: 50 Hz timings). */
void part_update_falling_drop_pal(char *particle)
{
 char *drop=particle+32,*pos;
 struct { VecQuad saved; GravityTable gravity; } local;
 float amount,camera_distance,size;
 int color,alpha,other,kind;
 local.gravity=g_falling_drop_gravity;
 if(*(short *)(drop+0x1A)==3 && g_frame_time_scale>0.95f) FastDecTimer(particle+10);
 if(FastDecTimer(particle+10)) {part_kill(particle);return;}
 pos=particle+16;
 amount=IntToFloat(*(short *)(particle+0xA));
 *(int *)(particle+4)=color_tween(*(int *)(drop+0x14),*(int *)(drop+0x10),amount/IntToFloat(*(short *)(drop+0x18)));
 alpha=*(int *)(particle+4)>>24;
 camera_distance=fast_vec_dist(pos,(char *)g_camera.pos);
 if(*(short *)(particle+0xA)<5) alpha=alpha* *(short *)(particle+0xA)/5;
 if(camera_distance<4.0f) {part_kill(particle);return;}
 if(camera_distance<8.0f) alpha=FloatToInt(IntToFloat(alpha)*(camera_distance-4.0f)*0.25f);
 *(int *)(particle+4)=(alpha<<24)|(*(int *)(particle+4)&PARTICLE_RGB);
 FastVecAdd(pos,pos,drop);
 kind=*(short *)(drop+0x1A);
 *(float *)(drop+8)-=local.gravity.v[kind];
 qcopy(&local.saved,pos);
 if(*(float *)(particle+0x18)<*(float *)(drop+0xC)) {
  if(kind==1) {
   amount=math_random_float_range(0.25f,1.0f);
   color=color_tween(0x7f000000,0x7f182030,amount);
   amount=math_random_float_range(0.5f,1.0f);
   other=color_tween(0,0x5f5f5f,amount);
   *(float *)(drop+8)=0.0f;
   size=math_random_float_range(200000.0f,300000.0f);
   part_spawn_falling_drop(pos,drop,color,other,size,math_random_int_range(75,125),3);
  }
  part_kill(particle);
 } else particle[8]=(unsigned char)particle[8]+1;
}
