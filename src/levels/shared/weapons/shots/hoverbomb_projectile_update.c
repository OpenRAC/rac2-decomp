#include "common.h"
#include "structs/moby.h"
typedef int Quadword __attribute__((mode(TI)));
#define F(p,o) (*(float *)((char *)(p)+(o)))
#define I(p,o) (*(int *)((char *)(p)+(o)))
#define H(p,o) (*(short *)((char *)(p)+(o)))
#define B(p,o) (*(unsigned char *)((char *)(p)+(o)))
extern void gravity_get_up_direction(void *,void *,int);
extern void part_steer_effect_direction(int,void *,int);
extern void FastVecAdd(void *,void *,void *),FastVecSub(void *,void *,void *);
extern void FastVecScale(void *,void *,float),vec_scale_to_length(void *,void *,float);
extern void lerp_vector(void *,void *,void *,float),reflect_vector(void *,void *,void *);
extern float FastVecLength(void *),FastVecDot(void *,void *);
extern float IntToFloat(int),FastAddRotations(float,float),FastSin(float),math_fabs(float);
extern int FastDecTimer(void *),fast_dec_word_timer(void *),math_random_int_below(int);
extern void LerpVector4(void *,void *,void *,float);
extern char *SpawnSpinningSparkParticle(void *,float,float,float,int,void *,float,unsigned int,int);
extern int CollLine(void *,void *,int,void *,int),coll_test_point(void *,int,int,float);
extern int PlayMobySound(int,int,void *);
extern void snd_stop_voice(int),cam_flag_entry_for_hero_mode(void),table_clear_entry_flag(int),DeleteMoby(void *),vec_transform_or_copy(void *,void *),part_queue_ground_shadow(void *,float);
extern void projectile_damage_nearby_on_hit(void *,void *,void *,int);
extern char *SpawnExplosion(void *,int,int,int,int,int,int,int,int,int,int,int,float,float);
typedef struct { char pad0[10]; union { short lifetime; unsigned char bytes[2]; } age; } Particle9C58;
typedef struct { char pad0[4]; int type; char pad8[2]; unsigned char alpha,life; } SparkParticleData;
extern char g_default_vector[] MACRO_ADDR;
extern char g_hero_l00_position[] MACRO_ADDR;
typedef struct { char pad0[0x18]; char *hit; char pad1C[0x14]; float position[4],normal[4]; } Collision9C58;
extern Collision9C58 g_collision_result;
extern char g_scratch_vec_pair[];
typedef struct {
 char pad0[0x1E0]; short control_state; char pad1E2[0x1230-0x1E2];
 int control_mask; char pad1234[0x1248-0x1234]; int state;
 char pad124C[0x2290-0x124C]; int collision_flags; int weapon;
} Hero9C58;
extern Hero9C58 g_hero_state;
typedef struct {
 char pad0[0x108]; float axis_x,axis_y; char pad110[0x1A0-0x110];
 int held,pressed;
} PadState;
extern PadState g_pad_state;
extern char g_sound_state[];
extern int g_active_tether_object __attribute__((sda));
/* Updates the Hoverbomb projectile: it flies with a wobble, bounces off what it hits and can be
   steered with the pad. Pressing the button again, letting go after 20 frames of steering, or
   the hero leaving the throwing states makes it explode (once it is old enough, after its fuse
   delay). Leaving the level bounds removes it without a blast. */
void hoverbomb_projectile_update(Moby *moby)
{
 float previous_position[4],view_direction[4],a[4],b[4],c[4];
 char *vars=moby->pvars,*voice;
 int i,n,previous_fuse;float radius,speed,t,bounce;
 gravity_get_up_direction(moby->position,view_direction,1);
 H(vars,0x14)++;
 qcopy(previous_position,moby->position);
 part_steer_effect_direction(I(vars,0x48),vars,0);
 radius=0.45f;
 FastVecAdd(moby->position,moby->position,vars);
 FastDecTimer(vars+0x2C);
 if(H(vars,0x2C)) {
 short life=50;
 for(i=0;i<3;i++) {
   float third=0.3333f; float one=1.0f; int type=2;
   *(Quadword *)b=*(Quadword *)moby->position;
   LerpVector4(a,previous_position,b,IntToFloat(i)*third);
   n=math_random_int_below(6);if(math_random_int_below(2))n=-n;
   t=H(vars,0x2C)/IntToFloat(50)*70000.0f+10000.0f;
   { Particle9C58 *particle=(Particle9C58 *)SpawnSpinningSparkParticle(a,0.025f,one,one,n,g_default_vector,t,0x80808080,1);
   if(particle) {
     SparkParticleData *payload;
     particle->age.lifetime=life;
     payload=(SparkParticleData *)((char *)particle+32);
     payload->type=type;payload->alpha=127;
     { int l=particle->age.lifetime&0xFF; payload->life=l; }
   } }
 }
 }
 if(H(vars,0x14)<7) {radius=IntToFloat(H(vars,0x14))/IntToFloat(7);radius*=0.45f;
 qcopy(a,moby->position);
 FastVecScale(b,view_direction,F(vars,0x20));FastVecSub(c,moby->position,b);
 if(CollLine(a,c,18,moby,0))FastVecAdd(moby->position,g_hero_l00_position,b);
 }
 F(vars,0x24)=FastAddRotations(F(vars,0x24),0.025f);
 FastVecScale(a,view_direction,F(vars,0x28));FastVecSub(moby->position,moby->position,a);
 F(vars,0x28)=FastSin(F(vars,0x24))*0.25f;
 FastVecScale(a,view_direction,F(vars,0x28));FastVecAdd(moby->position,moby->position,a);
 F(moby,0xF0)=FastAddRotations(F(moby,0xF0),F(vars,0x30));
 F(moby,0xF4)=FastAddRotations(F(moby,0xF4),F(vars,0x34));
 F(moby,0xF8)=FastAddRotations(F(moby,0xF8),F(vars,0x38));
 fast_dec_word_timer(vars+0x44);
 if(coll_test_point(moby->position,0,g_hero_state.collision_flags,radius)) {
   qcopy(moby->position,g_collision_result.position);
   speed=FastVecLength(vars);bounce=speed*0.25f;if(bounce<0.033333335f)bounce=0.033333335f;
   if(g_collision_result.hit) {
     FastVecSub(a,moby->position,g_collision_result.hit+0x10);
     t=FastVecDot(view_direction,a);FastVecScale(b,view_direction,t);
     FastVecAdd(c,g_collision_result.hit+0x10,b);
     FastVecSub(a,moby->position,c);reflect_vector(vars,vars,a);
   } else {
     FastVecScale(a,g_collision_result.normal,0.0009765625f);vec_scale_to_length(a,a,1.0f);
     t=FastVecDot(a,view_direction);t=math_fabs(t);if(t>=0.8f)bounce=speed;
     reflect_vector(vars,vars,a);
   }
   if(!I(vars,0x44)) {PlayMobySound(2,0,moby);I(vars,0x44)=15;}
   vec_scale_to_length(vars,vars,bounce);
 }
 lerp_vector(vars,vars,vars+0x50,0.01f);
 voice=g_sound_state+I(vars,0x40)*0x70;
 if(*(char **)(voice+0x88)!=moby || !B(voice,0x74)) I(vars,0x40)=PlayMobySound(0,4,moby);
 if(!((g_pad_state.pressed&g_hero_state.control_mask) ||
       (!(g_pad_state.held&g_hero_state.control_mask) && H(vars,0x2E)>20) ||
       ((g_hero_state.state!=25 && g_hero_state.state!=70) || B(moby,0x20)==1)))goto steer;
 if(H(vars,0x14)>=21) {
   B(moby,0x20)=1;previous_fuse=H(vars,0x16);
   if(FastDecTimer(vars+0x16)) {
     snd_stop_voice(I(vars,0x40));PlayMobySound(1,0,moby);
     if(!previous_fuse)SpawnExplosion(moby->position,1,40,20,30,40,50,1,1,1,0,g_active_tether_object,1.5f,20.0f);
     else SpawnExplosion(moby->position,1,20,15,30,15,30,1,1,0,0,g_active_tether_object,0.6f,20.0f);
     projectile_damage_nearby_on_hit(moby,vars,moby->position,1);goto destroy;
   }
 }
steer:
 if(g_pad_state.held&g_hero_state.control_mask) {
   H(vars,0x2E)++;
   if(g_hero_state.weapon!=49)g_hero_state.control_state=2;
   cam_flag_entry_for_hero_mode();
   if(g_pad_state.axis_x!=0 || g_pad_state.axis_y!=0) {
     float speed2=FastVecLength(vars);
     if(speed2!=0) {
       FastVecScale(a,g_scratch_vec_pair,-g_pad_state.axis_x*0.004166667f);FastVecAdd(vars,vars,a);
       FastVecScale(a,g_scratch_vec_pair+16,-g_pad_state.axis_y*0.00083333341f);FastVecAdd(vars,vars,a);
       vec_scale_to_length(vars,vars,speed2);
     }
   }
 }
 if(F(moby,0x10)<2 || F(moby,0x10)>1021 || F(moby,0x14)<2 || F(moby,0x14)>1021 || F(moby,0x18)<2 || F(moby,0x18)>1021) {
destroy:
   table_clear_entry_flag(I(vars,0x48));DeleteMoby(moby);
 } else {vec_transform_or_copy(moby->position,moby->position);part_queue_ground_shadow(moby,0.5f);}
}
