#include "common.h"
#include "structs/particle.h"
#include "structs/camera.h"
#include "units.h"
#include "pvars/hoverbomb_projectile.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/collision.h"
#include "enums/item_id.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/collision.h"
#include "game/particles.h"
#include "game/moby.h"
#include "structs/pad.h"

extern void reflect_vector(void *,void *,void *);
extern Particle *SpawnSpinningSparkParticle(void *,float,float,float,int,void *,float,unsigned int,int);
extern void cam_flag_entry_for_hero_mode(void),effect_slot_free(int);
extern void projectile_damage_nearby_on_hit(void *,void *,void *,int);
extern char *SpawnExplosion(void *, float, int, int, int, int, int, int, int, int, int, int, int, float);
typedef struct { char pad0[4]; int type; char pad8[2]; unsigned char alpha,life; } SparkParticleData;
extern Vec4 g_zero_vector_l00 MACRO_ADDR;
extern CollisionHit g_collision_hit_l00;
extern CameraSystem g_camera_l00;
extern PadState g_pad_state;
extern int g_turret_target_moby_l00 __attribute__((sda));
/* Updates the Hoverbomb projectile: it flies with a wobble, bounces off what it hits and can be
   steered with the pad. Pressing the button again, letting go after 20 frames of steering, or
   the hero leaving the throwing states makes it explode (once it is old enough, after its fuse
   delay). Leaving the level bounds removes it without a blast. */
void hoverbomb_projectile_update(Moby *moby)
{
 float previous_position[4],view_direction[4],a[4],b[4],c[4];
 HoverbombProjectileVars *vars=moby->pvars;
 VoicePoolRow *voice;
 int i,n,previous_fuse;float radius,speed,t,bounce;
 gravity_get_up_direction(moby->position,view_direction,1);
 vars->frames++;
 qcopy(previous_position,moby->position);
 part_steer_effect_direction(vars->effect_slot,vars,0);
 radius=0.45f;
 FastVecAdd(moby->position,moby->position,vars);
 FastDecTimer(&vars->timer_2C);
 if(vars->timer_2C) {
 short life=50;
 for(i=0;i<3;i++) {
   float third=0.3333f; float one=1.0f; int type=2;
   vec_copy(b, moby->position);
   LerpVector4(a,previous_position,b,IntToFloat(i)*third);
   n=math_random_int_below(6);if(math_random_int_below(2))n=-n;
   t=vars->timer_2C/IntToFloat(50)*70000.0f+10000.0f;
   { Particle *particle=SpawnSpinningSparkParticle(a,0.025f,one,one,n,&g_zero_vector_l00,t,0x80808080,1);
   if(particle) {
     SparkParticleData *payload;
     particle->timer=life;
     payload=(SparkParticleData *)particle->data;
     payload->type=type;payload->alpha=127;
     { int l=particle->timer&0xFF; payload->life=l; }
   } }
 }
 }
 if(vars->frames<7) {radius=IntToFloat(vars->frames)/IntToFloat(7);radius*=0.45f;
 qcopy(a,moby->position);
 FastVecScale(b,view_direction,vars->camera_distance);FastVecSub(c,moby->position,b);
 if(CollLine(a,c,18,moby,0))FastVecAdd(moby->position,g_collision_hit_l00.point.i,b);
 }
 vars->wobble_phase=FastAddRotations(vars->wobble_phase,0.025f);
 FastVecScale(a,view_direction,vars->camera_step);FastVecSub(moby->position,moby->position,a);
 vars->camera_step=FastSin(vars->wobble_phase)*0.25f;
 FastVecScale(a,view_direction,vars->camera_step);FastVecAdd(moby->position,moby->position,a);
 moby->rot[0]=FastAddRotations(moby->rot[0],vars->roll_speed);
 moby->rot[1]=FastAddRotations(moby->rot[1],vars->pitch_speed);
 moby->rot[2]=FastAddRotations(moby->rot[2],vars->yaw_speed);
 fast_dec_word_timer(&vars->timer_44);
 if(coll_test_point(moby->position,0,(int)g_hero.moby,radius)) {
   qcopy(moby->position,g_collision_hit_l00.pushed.f);
   speed=FastVecLength(vars);bounce=speed*0.25f;if(bounce<PER_SEC(2))bounce=PER_SEC(2);
   if(g_collision_hit_l00.moby) {
     FastVecSub(a,moby->position,(char *)g_collision_hit_l00.moby+0x10);
     t=FastVecDot(view_direction,a);FastVecScale(b,view_direction,t);
     FastVecAdd(c,(char *)g_collision_hit_l00.moby+0x10,b);
     FastVecSub(a,moby->position,c);reflect_vector(vars,vars,a);
   } else {
     FastVecScale(a,g_collision_hit_l00.normal.f,0.0009765625f);vec_scale_to_length(a,a,1.0f);
     t=FastVecDot(a,view_direction);t=math_fabs(t);if(t>=0.8f)bounce=speed;
     reflect_vector(vars,vars,a);
   }
   if(!vars->timer_44) {PlayMobySound(2,0,moby);vars->timer_44=15;}
   vec_scale_to_length(vars,vars,bounce);
 }
 lerp_vector(vars,vars,vars->target_velocity,0.01f);
 voice=VOICE_ROW(vars->sound);
 if((char *)voice->voice.moby!=moby || !voice->voice.state) vars->sound=PlayMobySound(0,4,moby);
 if ((g_pad_state.pressed&g_hero.items[0].button_mask) ||
       (!(g_pad_state.held&g_hero.items[0].button_mask) && vars->held_frames>20) ||
       ((g_hero.items[0].item_id!=ITEM_HOVERBOMB_GUN && g_hero.items[0].item_id!=70) || moby->state==1)) {
     if(vars->frames>=21) {
       moby->state=1;previous_fuse=vars->previous_fuse;
       if(FastDecTimer(&vars->previous_fuse)) {
         snd_stop_voice(vars->sound);PlayMobySound(1,0,moby);
         if(!previous_fuse)SpawnExplosion(moby->position, 1.5f, 1, 40, 20, 30, 40, 50, 1, 1, 1, 0, g_turret_target_moby_l00, 20.0f);
         else SpawnExplosion(moby->position, 0.6f, 1, 20, 15, 30, 15, 30, 1, 1, 0, 0, g_turret_target_moby_l00, 20.0f);
         projectile_damage_nearby_on_hit(moby,vars,moby->position,1);goto destroy;
       }
     }
 }
 if(g_pad_state.held&g_hero.items[0].button_mask) {
   vars->held_frames++;
   if(g_hero.state.current!=HERO_STATE_RIDE)g_hero.move_lock_timer=2;
   cam_flag_entry_for_hero_mode();
   if(g_pad_state.analog[2]!=0 || g_pad_state.analog[3]!=0) {
     float speed2=FastVecLength(vars);
     if(speed2!=0) {
       FastVecScale(a,g_camera_l00.matrix[1],-g_pad_state.analog[2]*PER_SEC_SQ(15));FastVecAdd(vars,vars,a);
       FastVecScale(a,g_camera_l00.matrix[2],-g_pad_state.analog[3]*0.0008333334f);FastVecAdd(vars,vars,a);
       vec_scale_to_length(vars,vars,speed2);
     }
   }
 }
 if(moby->position[0]<2 || moby->position[0]>1021 || moby->position[1]<2 || moby->position[1]>1021 || moby->position[2]<2 || moby->position[2]>1021) {
destroy:
   effect_slot_free(vars->effect_slot);DeleteMoby(moby);
 } else {vec_transform_or_copy(moby->position,moby->position);part_queue_ground_shadow(moby,0.5f);}
}
