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
typedef struct { char pad0[4]; int type; char pad8[2]; unsigned char alpha,life; } Payload9C58;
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
} Pad9C58;
extern Pad9C58 g_pad_state;
extern char g_sound_state[];
extern int g_active_tether_object __attribute__((sda));
/* Updates a hoverbomb-style projectile: flies and trails sparks, bounces off walls, can be steered, and explodes on button release or when its timer runs out. */
void hoverbomb_projectile_update_pal(Moby *moby)
{
 float old[4],direction[4],vec_a[4],vec_b[4],vec_c[4];
 char *vars=moby->pvars,*sound_entry;
 int i,n,prior;float scale,speed,t,bounce;
 gravity_get_up_direction(moby->position,direction,1);
 H(vars,0x14)++;
 qcopy(old,moby->position);
 part_steer_effect_direction(I(vars,0x48),vars,0);
 scale=0.45f;
 FastVecAdd(moby->position,moby->position,vars);
 FastDecTimer(vars+0x2C);
 if(H(vars,0x2C)) {
 short life=42;
 for(i=0;i<3;i++) {
   float third=0.3333f; float one=1.0f; int type=2;
   *(Quadword *)vec_b=*(Quadword *)moby->position;
   LerpVector4(vec_a,old,vec_b,IntToFloat(i)*third);
   n=math_random_int_below(6);if(math_random_int_below(2))n=-n;
   t=H(vars,0x2C)/IntToFloat(42)*70000.0f+10000.0f;
   { Particle9C58 *particle=(Particle9C58 *)SpawnSpinningSparkParticle(vec_a,0.025f,one,one,n,g_default_vector,t,0x80808080,1);
   if(particle) {
     Payload9C58 *payload;
     particle->age.lifetime=life;
     payload=(Payload9C58 *)((char *)particle+32);
     payload->type=type;payload->alpha=127;
     { int l=particle->age.lifetime&0xFF; payload->life=l; }
   } }
 }
 }
 if(H(vars,0x14)<6) {scale=IntToFloat(H(vars,0x14))/IntToFloat(6);scale*=0.45f;
 qcopy(vec_a,moby->position);
 FastVecScale(vec_b,direction,F(vars,0x20));FastVecSub(vec_c,moby->position,vec_b);
 if(CollLine(vec_a,vec_c,18,moby,0))FastVecAdd(moby->position,g_hero_l00_position,vec_b);
 }
 F(vars,0x24)=FastAddRotations(F(vars,0x24),0.025f);
 FastVecScale(vec_a,direction,F(vars,0x28));FastVecSub(moby->position,moby->position,vec_a);
 F(vars,0x28)=FastSin(F(vars,0x24))*0.25f;
 FastVecScale(vec_a,direction,F(vars,0x28));FastVecAdd(moby->position,moby->position,vec_a);
 F(moby,0xF0)=FastAddRotations(F(moby,0xF0),F(vars,0x30));
 F(moby,0xF4)=FastAddRotations(F(moby,0xF4),F(vars,0x34));
 F(moby,0xF8)=FastAddRotations(F(moby,0xF8),F(vars,0x38));
 fast_dec_word_timer(vars+0x44);
 if(coll_test_point(moby->position,0,g_hero_state.collision_flags,scale)) {
   qcopy(moby->position,g_collision_result.position);
   speed=FastVecLength(vars);bounce=speed*0.25f;if(bounce<0.04000000283122063f)bounce=0.04000000283122063f;
   if(g_collision_result.hit) {
     FastVecSub(vec_a,moby->position,g_collision_result.hit+0x10);
     t=FastVecDot(direction,vec_a);FastVecScale(vec_b,direction,t);
     FastVecAdd(vec_c,g_collision_result.hit+0x10,vec_b);
     FastVecSub(vec_a,moby->position,vec_c);reflect_vector(vars,vars,vec_a);
   } else {
     FastVecScale(vec_a,g_collision_result.normal,0.0009765625f);vec_scale_to_length(vec_a,vec_a,1.0f);
     t=FastVecDot(vec_a,direction);t=math_fabs(t);if(t>=0.8f)bounce=speed;
     reflect_vector(vars,vars,vec_a);
   }
   if(!I(vars,0x44)) {PlayMobySound(2,0,moby);I(vars,0x44)=12;}
   vec_scale_to_length(vars,vars,bounce);
 }
 lerp_vector(vars,vars,vars+0x50,0.01f);
 sound_entry=g_sound_state+I(vars,0x40)*0x70;
 if(*(char **)(sound_entry+0x88)!=moby || !B(sound_entry,0x74)) I(vars,0x40)=PlayMobySound(0,4,moby);
 if(!((g_pad_state.pressed&g_hero_state.control_mask) ||
       (!(g_pad_state.held&g_hero_state.control_mask) && H(vars,0x2E)>17) ||
       ((g_hero_state.state!=25 && g_hero_state.state!=70) || B(moby,0x20)==1)))goto steer;
 if(H(vars,0x14)>=18) {
   B(moby,0x20)=1;prior=H(vars,0x16);
   if(FastDecTimer(vars+0x16)) {
     snd_stop_voice(I(vars,0x40));PlayMobySound(1,0,moby);
     if(!prior)SpawnExplosion(moby->position,1,40,20,30,40,50,1,1,1,0,g_active_tether_object,1.5f,20.0f);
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
       FastVecScale(vec_a,g_scratch_vec_pair,-g_pad_state.axis_x*0.005000000353902578f);FastVecAdd(vars,vars,vec_a);
       FastVecScale(vec_a,g_scratch_vec_pair+16,-g_pad_state.axis_y*0.0010000000474974513f);FastVecAdd(vars,vars,vec_a);
       vec_scale_to_length(vars,vars,speed2);
     }
   }
 }
 if(F(moby,0x10)<2 || F(moby,0x10)>1021 || F(moby,0x14)<2 || F(moby,0x14)>1021 || F(moby,0x18)<2 || F(moby,0x18)>1021) {
destroy:
   table_clear_entry_flag(I(vars,0x48));DeleteMoby(moby);
 } else {vec_transform_or_copy(moby->position,moby->position);part_queue_ground_shadow(moby,0.5f);}
}
