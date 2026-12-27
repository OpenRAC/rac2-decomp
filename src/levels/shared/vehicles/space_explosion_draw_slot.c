#include "common.h"
#include "structs/particle.h"
#include "structs/camera.h"
#include "units.h"
#include "pvars/space_explosion.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/particles.h"
#include "game/audio.h"
#include "game/math.h"

extern Particle *SpawnSpinningSparkParticle(void *, float, float, float, int, void *, float, int, int);
extern int gfx_swap_packed_color_channels(int,int);
extern char *part_spawn_spark(void *, void *, int, int, float, int, int, int, int, int);
extern void gfx_add_draw_callback_third(void *,void *),DrawAnimatedMeshAndGlowEffect(void);
extern int g_effect_timers[] __attribute__((sda));
extern CameraSystem g_camera_l05;
extern char g_emitter_group_positions[];
extern float g_effect_scale_base __attribute__((sda));
typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad_08[0x2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ f32 unk_0C;
} SpaceExplosionDrawSlotParticleData;

/* On its first frame picks a particle speed scale from its distance to g_camera_eye_l05 and plays a
   sound. Until the slot's 5-frame timer runs out it then bursts out sparks, debris and smoke,
   and every frame it queues its mesh and glow for drawing. */
void space_explosion_draw_slot(Moby *moby)
{
 Vec4 point,small,offset,particle_position,particle_velocity;
 SpaceExplosionVars *pvars=moby->pvars;
 int *timers=g_effect_timers;
 int color1,color2,duration;
 float scale,angle_a,angle_b;
 if (moby->state==0) {
  part_reset_emitter_slot_effect(moby);moby->state=1;
  timers[pvars->slot]=5;
  if(fast_vec_dist(moby->position,g_camera_l05.pos)>200.0f) pvars->detail_step=4;
  else if(fast_vec_dist(moby->position,g_camera_l05.pos)>100.0f) pvars->detail_step=2;
  else if(fast_vec_dist(moby->position,g_camera_l05.pos)>25.0f) pvars->detail_step=1;
  else if(fast_vec_dist(moby->position,g_camera_l05.pos)>0.0f) pvars->detail_step=0.5f;
  snd_play_from_class_bank(10,0,moby,0xFBF);
 }
 if(!fast_dec_word_timer(&g_effect_timers[pvars->slot]) && !pvars->is_done) {
  int i;
  Vec4 *small_ptr=&small;
  Vec4 *position_ptr=&particle_position;
  for(i=0;i<4;i++) {
   int j;
   Particle *particle;
   char *particle_data;
   float lim;
   scale=g_effect_scale_base*8.0f;
   qcopy(&point,g_emitter_group_positions+pvars->slot*64+i*16);
   point.f[0]+=0.1f;
   vec_scale_to_length(small_ptr,g_camera_l05.matrix[0],PER_SEC(12));
   vec_scale_to_length(&offset,g_camera_l05.matrix[0],0.5f);
   FastVecAdd(&point,&point,&offset);
   scale*=3.0f;
   lim=10.0f;
   for(j=0;(float)j<(lim=10.0f);j++) {
    particle_position.f[0]=point.f[0];particle_position.f[1]=point.f[1];particle_position.f[2]=point.f[2];
    particle_velocity.f[0]=(math_random_float_range(0,0.1f)+ -0.05f)*pvars->detail_step;
    particle_velocity.f[1]=(math_random_float_range(0,0.1f)+ -0.05f)*pvars->detail_step;
    particle_velocity.f[2]=(math_random_float_range(0,0.1f)+ -0.05f)*pvars->detail_step;
    duration=math_random_int_range(-3,3);
    particle=SpawnSpinningSparkParticle(position_ptr, 0, 1, 1.02f, duration, &particle_velocity, scale*210000.0f, 0x7F204080, 0);
    if(particle) {
     particle_data=(char *)particle->data;
     particle->timer=100;
     particle->spin=math_random_int_below(255);
     particle->blend=0x48;
     ((SpaceExplosionDrawSlotParticleData *)particle_data)->unk_04=2;((SpaceExplosionDrawSlotParticleData *)particle_data)->unk_0A=127;
     ((SpaceExplosionDrawSlotParticleData *)particle_data)->unk_0B=particle->timer;
    }
   }
  }
  if(!pvars->is_done) {
   int k;
   for(k=0;k<10;k++) {
    Particle *particle;
    char *particle_data;
    float lim;
    point.f[0]=math_random_float_range(-0.3f,0.3f)*pvars->detail_step;
    point.f[1]=math_random_float_range(-0.3f,0.3f)*pvars->detail_step;
    point.f[2]=math_random_float_range(-0.3f,0.3f)*pvars->detail_step;point.f[3]=0;
    particle=part_spawn_streak_effect(moby->position,&point);
    if(particle) {
     particle_data=(char *)&particle->data[16];
     vec_scale_to_length(&point,&point,1.0f);FastVecAdd(particle->position,moby->position,&point);
     qcopy(particle->data,moby->position);
     ((SpaceExplosionDrawSlotParticleData *)particle_data)->unk_0C=1;particle->position[3]=0.05f;*(float *)&particle->data[12]=0.25f;
    }
   }
   for(k=0;k<10;k++) {
    Particle *particle;
    angle_a=math_random_angle();angle_b=math_random_angle();
    vec_build_spherical_offset(&point,math_random_float_range(7,10.5f)*(pvars->detail_step*PER_SEC(1)),angle_b,angle_a);
    point.f[2]+=PER_SEC(3);
    color1=gfx_swap_packed_color_channels(0x4F007FFF,0);color2=gfx_swap_packed_color_channels(0x1F00007F,0);
    duration=math_random_int_range(60,120);
    particle=part_spawn_spark(moby->position, &point, color1, color2, 40000.0f, duration, 1, -1, -1, 0);
    if(particle) *(int *)&particle->data[12]=0;
   }
  }
 }
 gfx_add_draw_callback_third(DrawAnimatedMeshAndGlowEffect,moby);
}
