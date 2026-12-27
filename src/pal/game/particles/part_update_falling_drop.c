#include "common.h"
#include "structs/particle.h"
#include "structs/camera.h"
#include "game/render.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"

#include "structs/vector.h"
#include "structs/particles/water_drop.h"
extern float g_frame_time_scale __attribute__((sda));
extern CameraSystem g_camera;
typedef struct { float v[4]; } GravityTable;
extern GravityTable g_falling_drop_gravity;

/* Updates a falling drop. It falls, fades near the end and near the camera, and splashes into a small drop when it lands (PAL: 50 Hz timings). */
void part_update_falling_drop_pal(Particle *particle)
{
 WaterDrop *drop=particle->data;
    char*pos;
 struct { VecQuad saved; GravityTable gravity; } local;
 float amount,camera_distance,size;
 int color,alpha,other,kind;
 local.gravity=g_falling_drop_gravity;
 if(*(short *)((u8 *)drop+0x1A)==3 && g_frame_time_scale>0.95f) FastDecTimer((u8 *)particle+10);
 if(FastDecTimer((u8 *)particle+10)) {part_kill(particle);return;}
 pos=particle->position;
 amount=IntToFloat(particle->timer);
 particle->color=color_tween(drop->frames,drop->mode,amount/IntToFloat(*(short *)(&drop->floor_z)));
 alpha=particle->color>>24;
 camera_distance=fast_vec_dist(pos,(char *)g_camera.pos);
 if(particle->timer<5) alpha=alpha* particle->timer/5;
 if(camera_distance<4.0f) {part_kill(particle);return;}
 if(camera_distance<8.0f) alpha=FloatToInt(IntToFloat(alpha)*(camera_distance-4.0f)*0.25f);
 particle->color=(alpha<<24)|(particle->color&PARTICLE_RGB);
 FastVecAdd(pos,pos,drop);
 kind=*(short *)((u8 *)drop+0x1A);
 drop->velocity[2]-=local.gravity.v[kind];
 qcopy(&local.saved,pos);
 if(particle->position[2]<drop->velocity[3]) {
  if(kind==1) {
   amount=math_random_float_range(0.25f,1.0f);
   color=color_tween(0x7f000000,0x7f182030,amount);
   amount=math_random_float_range(0.5f,1.0f);
   other=color_tween(0,0x5f5f5f,amount);
   drop->velocity[2]=0.0f;
   size=math_random_float_range(200000.0f,300000.0f);
   part_spawn_falling_drop(pos,drop,color,other,size,math_random_int_range(75,125),3);
  }
  part_kill(particle);
 } else particle->spin=(unsigned char)particle->spin+1;
}
