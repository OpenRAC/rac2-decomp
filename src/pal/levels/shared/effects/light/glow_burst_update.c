#include "common.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "structs/camera.h"
#include "vector_math.h"
#include "game/particles.h"
#include "game/audio.h"
#include "game/math.h"

extern int gfx_swap_packed_color_channels(unsigned int color, int mask);
/* glow_burst_update_pal, the PAL copy of space_explosion_draw_slot: the same C, where rename part_reset_emitter_slot_effect becomes part_reset_emitter_slot_effect_pal; rename-macro SpawnSpinningSparkParticle becomes SpawnSpinningSparkParticle_pal; rename-macro part_spawn_spark becomes part_spawn_spark_pal; rename func_003067D8 becomes fast_vec_dist; rename func_003719A8 becomes snd_play_from_class_bank; rename func_003062A0 becomes fast_dec_word_timer; rename func_003068F8 becomes vec_scale_to_length; rename func_00306630 becomes FastVecAdd; rename func_00332B50 becomes math_random_float_range; rename func_00332AF8 becomes math_random_int_range; rename func_00347040 becomes SpawnSpinningSparkParticle_pal; rename func_00332AB8 becomes math_random_int_below; .... */
#include "structs/moby.h"
#include "pvars/space_explosion.h"

/* The private data of the object, as far as this file uses it. */

extern void part_reset_emitter_slot_effect_pal(char *);
extern char *SpawnSpinningSparkParticle_pal(void *,int,float,void *,int,int,float,float,float);
extern char *part_spawn_spark_pal(void *,void *,int,int,int,int,int,int,int,float);
extern void gfx_add_draw_callback_third(void *,void *),DrawAnimatedMeshAndGlowEffect(void);
extern int g_effect_timers[] __attribute__((sda));
extern CameraSystem g_camera_l05;
extern char g_emitter_group_positions[];
extern float g_effect_scale_base __attribute__((sda));
typedef struct {
    /* 0x00 */ u8 pad_00[0x3];
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 pad_04[0x4];
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 pad_09[0x1];
    /* 0x0A */ u16 unk_0A;
} GlowBurstUpdateEffect;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad_08[0x2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ f32 unk_0C;
} GlowBurstUpdateRecord;

/* Updates the glow burst: on its first frame it starts the emitters and picks a strength from the distance to the hero, then throws sparks and streaks and queues the draw callback (PAL: 50 Hz timings). */
void glow_burst_update_pal(Moby *moby)
{
 Vec4 base,step,offset,pos,velocity;
 SpaceExplosionVars *state=moby->pvars;
 int *timers=g_effect_timers;
 int color1,color2,duration;
 float scale,angle_a,angle_b;
 if (moby->state==0) {
  part_reset_emitter_slot_effect_pal(moby);moby->state=1;
  timers[*(int *)state]=4;
  if(fast_vec_dist(moby->position,g_camera_l05.pos)>200.0f) state->detail_step=4;
  else if(fast_vec_dist(moby->position,g_camera_l05.pos)>100.0f) state->detail_step=2;
  else if(fast_vec_dist(moby->position,g_camera_l05.pos)>25.0f) state->detail_step=1;
  else if(fast_vec_dist(moby->position,g_camera_l05.pos)>0.0f) state->detail_step=0.5f;
  snd_play_from_class_bank(10,0,moby,0xFBF);
 }
 if(!fast_dec_word_timer(&g_effect_timers[*(int *)state]) && !state->is_done) {
  int i;
  Vec4 *step_ptr=&step;
  Vec4 *pos_ptr=&pos;
  for(i=0;i<4;i++) {
   int j;
   GlowBurstUpdateEffect *effect;
    char*record;
   float lim;
   scale=g_effect_scale_base*8.0f;
   qcopy(&base,g_emitter_group_positions+*(int *)state*64+i*16);
   base.f[0]+=0.1f;
   vec_scale_to_length(step_ptr,g_camera_l05.matrix[0],0.24000001f);
   vec_scale_to_length(&offset,g_camera_l05.matrix[0],0.5f);
   FastVecAdd(&base,&base,&offset);
   scale*=3.0f;
   lim=10.0f;
   for(j=0;(float)j<(lim=10.0f);j++) {
    pos.f[0]=base.f[0];pos.f[1]=base.f[1];pos.f[2]=base.f[2];
    velocity.f[0]=(math_random_float_range(0,0.1f)+ -0.05f)*state->detail_step;
    velocity.f[1]=(math_random_float_range(0,0.1f)+ -0.05f)*state->detail_step;
    velocity.f[2]=(math_random_float_range(0,0.1f)+ -0.05f)*state->detail_step;
    duration=math_random_int_range(-3,3);
    effect=SpawnSpinningSparkParticle_pal(pos_ptr,duration,0,&velocity,0x7F204080,0,1,1.02f,scale*210000.0f);
    if(effect) {
     record=(u8 *)effect+0x20;
     effect->unk_0A=83;
     effect->unk_08=math_random_int_below(255);
     effect->unk_03=0x48;
     ((GlowBurstUpdateRecord *)record)->unk_04=2;((GlowBurstUpdateRecord *)record)->unk_0A=127;
     ((GlowBurstUpdateRecord *)record)->unk_0B=*(unsigned char *)((u8 *)effect+0xA);
    }
   }
  }
  if(!state->is_done) {
   int k;
   for(k=0;k<10;k++) {
    Particle *effect;
    char *record;
    float lim;
    base.f[0]=math_random_float_range(-0.3f,0.3f)*state->detail_step;
    base.f[1]=math_random_float_range(-0.3f,0.3f)*state->detail_step;
    base.f[2]=math_random_float_range(-0.3f,0.3f)*state->detail_step;base.f[3]=0;
    effect=part_spawn_streak_effect(moby->position,&base);
    if(effect) {
     record=(char *)&effect->data[16];
     vec_scale_to_length(&base,&base,1.0f);FastVecAdd(effect->position,moby->position,&base);
     qcopy(effect->data,moby->position);
     ((GlowBurstUpdateRecord *)record)->unk_0C=1;effect->position[3]=0.05f;*(float *)&effect->data[12]=0.25f;
    }
   }
   for(k=0;k<10;k++) {
    Particle *effect;
    angle_a=math_random_angle();angle_b=math_random_angle();
    vec_build_spherical_offset(&base,math_random_float_range(7,10.5f)*(state->detail_step*0.020000001f),angle_b,angle_a);
    base.f[2]+=0.060000002f;
    color1=gfx_swap_packed_color_channels(0x4F007FFF,0);color2=gfx_swap_packed_color_channels(0x1F00007F,0);
    duration=math_random_int_range(50,100);
    effect=part_spawn_spark_pal(moby->position,&base,color1,color2,duration,1,-1,-1,0,40000.0f);
    if(effect) *(int *)&effect->data[12]=0;
   }
  }
 }
 gfx_add_draw_callback_third(DrawAnimatedMeshAndGlowEffect,moby);
}
