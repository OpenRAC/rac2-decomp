/* racer_update_bike_animation_pal, the PAL copy of racer_update_bike_animation: the same C, where the 60 Hz
 * times and rates become their 50 Hz values and the calls take PAL's own callees.
 * It needs -G8 and -g (the line labels give the nop pair before its div.s), so it has a
 * unit of its own; see config/cflags.txt. */
#include "common.h"
#include "enums/cheat.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/animation.h"
#include "pvars/hoverbike_racer.h"
typedef struct { char pad0[0x24]; float scale; } Model1006;
typedef struct {
 char pad0[0x10];
 VecQuad pos;
 char pad20[0x4];
 Model1006 * model;
 char pad28[0x4];
 float scale;
 u8 state;
 u8 enabled;
 s16 opacity;
 u16 flags;
 char pad36[0xc];
 u8 anim_state;
 u8 anim;
 char pad44[0x4];
 float animSpeed;
 char pad4c[0x14];
 u8 flags60;
 char pad61[0x5f];
 VecQuad axis0;
 VecQuad axis1;
 VecQuad axis2;
 VecQuad rotation;
} Object1006;


extern int g_race_bike_mode __attribute__((sda));
extern char *g_moby_l04_pool;
extern float g_stick_axis_scaled NOT_SDA;
/* Read as g_cheats[1]: an sda array at a nonzero offset is one unsplit lui+lbu pair. */
extern unsigned char g_cheats[] __attribute__((sda));
extern unsigned char g_bike_variant_flag NOT_SDA;
extern int g_race_time_ticks __attribute__((sda));
extern Object1006 *g_race_bike_child_moby __attribute__((sda));
extern void func_PAL_002A0F68(void *);
extern void anim_start_blended_pal(void *,int,int,int);
extern void racer_spawn_exhaust_effects_pal(void *);
extern void emit_trail_effects_pal(char *,void *,void *,float);

/* Updates the racer bike animation: leans the bike, plays the rider animation and spawns the effects (PAL: 50 Hz timings). */
void racer_update_bike_animation_pal(Moby *moby,HoverbikeRacerVars *s) {
 float v[4] __attribute__((aligned(16)));
 float mat[16] __attribute__((aligned(16)));
 float a,b,c,target,scale,d,angle,period=0.6f; Object1006 *obj;
 if(!moby->command) return;
 a=s->speed+s->boost_speed;
 if(a<0.10000001f) a=0.10000001f;
 b=s->yaw_change*11.459153f;
 c=a*2.4999998f;
 d=s->yaw_change*19.09859f;
 b*=math_fabs(b);
 d=1.0f-(1.0f-d)*(1.0f-d);
 if(c>1.0f) c=1.0f;
 if(*(float *)(s->pad_4C8)!=0.0f) {
  if(math_fabs(moby->rot[0]-*(float *)(s->pad_4C8))<0.003f) *(float *)(s->pad_4C8)=0;
  scale=5.0f;
  target=*(float *)(s->pad_4C8);
 } else {
  scale=1.0f;
  target=(1.0f-c)*b+c*d;
  if(target>1.0f) target=1.0f;
  if(target<-1.0f) target=-1.0f;
  target*=-0.52359885f;
  if(moby->state!=3 && g_hero.stick_magnitude<0.2f) target=0;
 }
 math_approach_with_velocity(moby->rot,target,&s->unk_300,scale*0.050400004f,0.648f,scale*0.03316126f,0);
 obj=(Object1006 *)(g_moby_l04_pool+(s->linked_moby<<8));
 if(obj) {
  obj->scale=obj->model->scale*0.25f;
  obj->opacity=127; obj->enabled=1;
  obj->pos=*(VecQuad *)moby->position; obj->rotation=*(VecQuad *)moby->rot;
  obj->state=0;
  func_PAL_002A0F68(obj);refresh_moby_spatial_bounds(obj);
  obj->flags|=6;
  if((obj->flags60&2) && (unsigned)(obj->anim_state-2)<4) anim_start_blended_pal(obj,0,0,2);
  if(!s->rider_lean_frames) {
   if(s->is_airborne && (obj->anim==0 || obj->anim==2)) anim_start_blended_pal(obj,1,0,10);
   if(!s->is_airborne && obj->anim==1) {
    if(*(short *)(((u8 *)s) + 0x276)>=13) anim_start_blended_pal(obj,2,0,2);
    else anim_start_blended_pal(obj,0,0,5);
   }
  } else fast_dec_word_timer(&s->rider_lean_frames);
  if(obj->anim<2) {
   obj->animSpeed=s->speed*3.0f/period;
   if(s->speed>0.40000004f) obj->animSpeed*=3.0f;
  }
  if(moby->command==5) {
   *(float *)((u8 *)s + 0x428)=g_stick_axis_scaled*-0.5f;
   *(float *)((u8 *)s + 0x424)=math_fabs(moby->rot[0])*-0.6f-moby->rot[1];
  } else { *(float *)((u8 *)s + 0x424)=*(float *)((u8 *)s + 0x428)=0; }
  if(s->unk_3B0 && g_race_time_ticks>=101) {
   FastVecSub(v,(char *)*(void **)(&s->unk_3B0)+0x10,moby->position);
   if(vector_length_sq(v)<9.0f) {
    angle=fast_arc_tan(v[0],v[1]);
    angle=fast_subtract_rotations(moby->rot[2],angle);
    if(math_fabs(angle)<1.5707964f) {
     if(s->unk_3B4<180) { *(int *)((u8 *)s + 0x424)=0; *(float *)((u8 *)s + 0x428)=-angle; }
     (s->unk_3B4)++;
    }
    if(s->unk_3B4>=601) s->unk_3B4=0;
   }
  }
  if(g_cheats[CHEAT_BIG_HEAD_RATCHET]) *(float *)((u8 *)s + 0x430)=2.5f; else *(float *)((u8 *)s + 0x430)=1.0f;
  joint_turn_update(obj,s->pad_3C0,0,0.115200005f,0.72f);
  if(!g_race_bike_child_moby) {
   if(g_bike_variant_flag) g_race_bike_child_moby=CreateMoby(0x12df); else g_race_bike_child_moby=CreateMoby(0x50a);
   if(g_race_bike_child_moby) {
    moby_init_child_from_parent(g_race_bike_child_moby,obj);
    g_race_bike_child_moby->scale=g_race_bike_child_moby->model->scale*0.25f;
    g_race_bike_child_moby->flags|=0x106;
   }
  } else {
   moby_copy_joint_transform_to_object(obj,g_race_bike_child_moby,1,0);
   moby_transform_joint_point(obj,1,mat);
   FastVecScale(v,mat+8,-0.03f);
   FastVecAdd(&g_race_bike_child_moby->pos,&g_race_bike_child_moby->pos,v);
   qcopy_nc(&g_race_bike_child_moby->axis0,mat);
   qcopy_nc(&g_race_bike_child_moby->axis1,mat+4);
   qcopy_nc(&g_race_bike_child_moby->axis2,mat+8);
   func_PAL_002A0F68(g_race_bike_child_moby);refresh_moby_spatial_bounds(g_race_bike_child_moby);
  }
 }
  if(g_race_bike_mode) {
   *(VecQuad *)v=*(VecQuad *)moby->position;v[2]=g_hero.ground_z;*(VecQuad *)mat=*(VecQuad *)moby->position;
   emit_trail_effects_pal(moby,mat,s->velocity,s->speed+s->boost_speed);
  }
  s->vec_6C0[0]=FastAddRotations(s->vec_6C0[0],(s->speed+s->boost_speed*4.0f)*0.2f+0.01f);
  mat_build_rotation_from_angles(&s->pad_442[14],s->vec_6C0);
  racer_spawn_exhaust_effects_pal(moby);
}
