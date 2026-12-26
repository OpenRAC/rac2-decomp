/* func_PAL_L04_0041AF28, the PAL copy of func_L04_004167B0: the same C, where the 60 Hz
 * times and rates become their 50 Hz values and the calls take PAL's own callees.
 * It needs -G8 and -g (the line labels give the nop pair before its div.s), so it has a
 * unit of its own; see config/cflags.txt. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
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
extern float fast_arc_tan(float,float);
extern float FastAddRotations(float,float);
extern void FastVecScale(void *,void *,float);
extern void FastVecAdd(void *,void *,void *);
extern float math_fabs(float);
extern float fast_subtract_rotations(float,float);
extern float math_approach_with_velocity(void *,float,void *,float,float,float,int);
extern char *g_moby_l04_pool;
extern float g_stick_axis_scaled NOT_SDA;
/* Read as D_001A7A40[1]: an sda array at a nonzero offset is one unsplit lui+lbu pair. */
extern unsigned char g_unlocked_item_flags[] __attribute__((sda));
extern unsigned char g_bike_variant_flag NOT_SDA;
extern int g_race_time_ticks __attribute__((sda));
extern Object1006 *g_race_bike_child_moby __attribute__((sda));
extern void func_PAL_002A0F68(void *);
extern void func_002A0F48(void *);
extern void anim_start_blended_pal(void *,int,int,int);
extern int fast_dec_word_timer(void *);
extern void FastVecSub(void *,void *,void *);
extern float func_L00_002EE290(void *);
extern void moby_update_eased_node(void *,void *,int,float,float);
extern void moby_init_child_from_parent(void *,void *);
extern void moby_copy_joint_transform_to_object(void *,void *,int,int);
extern void moby_transform_joint_point(void *,int,void *);
extern void mat_build_rotation_from_angles(void *,void *);
extern void racer_spawn_exhaust_effects_pal(void *);
extern void emit_trail_effects_pal(char *,void *,void *,float);

/* Updates the racer bike animation: leans the bike, plays the rider animation and spawns the effects (PAL: 50 Hz timings). */
void racer_update_bike_animation_pal(Moby *moby,char *s) {
 float v[4] __attribute__((aligned(16)));
 float mat[16] __attribute__((aligned(16)));
 float a,b,c,target,scale,d,angle,period=0.6f; Object1006 *obj;
 if(!*(unsigned char *)((u8 *)moby + 0xbc)) return;
 a=*(float *)((u8 *)s + 0x30c)+*(float *)((u8 *)s + 0x27c);
 if(a<0.10000001f) a=0.10000001f;
 b=*(float *)((u8 *)s + 0x308)*11.459153f;
 c=a*2.4999998f;
 d=*(float *)((u8 *)s + 0x308)*19.09859f;
 b*=math_fabs(b);
 d=1.0f-(1.0f-d)*(1.0f-d);
 if(c>1.0f) c=1.0f;
 if(*(float *)((u8 *)s + 0x4c8)!=0.0f) {
  if(math_fabs(*(float *)((u8 *)moby + 0xf0)-*(float *)((u8 *)s + 0x4c8))<0.003f) *(float *)((u8 *)s + 0x4c8)=0;
  scale=5.0f;
  target=*(float *)((u8 *)s + 0x4c8);
 } else {
  scale=1.0f;
  target=(1.0f-c)*b+c*d;
  if(target>1.0f) target=1.0f;
  if(target<-1.0f) target=-1.0f;
  target*=-0.52359885f;
  if(*(unsigned char *)((u8 *)moby + 0x20)!=3 && g_hero.stick_magnitude<0.2f) target=0;
 }
 math_approach_with_velocity(moby->rot,target,s+0x300,scale*0.050400004f,0.648f,scale*0.03316126f,0);
 obj=(Object1006 *)(g_moby_l04_pool+(*(int *)((u8 *)s + 0x1dc)<<8));
 if(obj) {
  obj->scale=obj->model->scale*0.25f;
  obj->opacity=127; obj->enabled=1;
  obj->pos=*(VecQuad *)moby->position; obj->rotation=*(VecQuad *)moby->rot;
  obj->state=0;
  func_PAL_002A0F68(obj);func_002A0F48(obj);
  obj->flags|=6;
  if((obj->flags60&2) && (unsigned)(obj->anim_state-2)<4) anim_start_blended_pal(obj,0,0,2);
  if(!*(int *)((u8 *)s + 0x36c)) {
   if(*(short *)((u8 *)s + 0x274) && (obj->anim==0 || obj->anim==2)) anim_start_blended_pal(obj,1,0,10);
   if(!*(short *)((u8 *)s + 0x274) && obj->anim==1) {
    if(*(short *)((u8 *)s + 0x276)>=13) anim_start_blended_pal(obj,2,0,2);
    else anim_start_blended_pal(obj,0,0,5);
   }
  } else fast_dec_word_timer(s+0x36c);
  if(obj->anim<2) {
   obj->animSpeed=*(float *)((u8 *)s + 0x30c)*3.0f/period;
   if(*(float *)((u8 *)s + 0x30c)>0.40000004f) obj->animSpeed*=3.0f;
  }
  if(*(unsigned char *)((u8 *)moby + 0xbc)==5) {
   *(float *)((u8 *)s + 0x428)=g_stick_axis_scaled*-0.5f;
   *(float *)((u8 *)s + 0x424)=math_fabs(*(float *)((u8 *)moby + 0xf0))*-0.6f-*(float *)((u8 *)moby + 0xf4);
  } else { *(float *)((u8 *)s + 0x424)=*(float *)((u8 *)s + 0x428)=0; }
  if(*(void **)((u8 *)s + 0x3b0) && g_race_time_ticks>=101) {
   FastVecSub(v,(char *)*(void **)((u8 *)s + 0x3b0)+0x10,moby->position);
   if(func_L00_002EE290(v)<9.0f) {
    angle=fast_arc_tan(v[0],v[1]);
    angle=fast_subtract_rotations(*(float *)((u8 *)moby + 0xf8),angle);
    if(math_fabs(angle)<1.5707964f) {
     if(*(int *)((u8 *)s + 0x3b4)<180) { *(int *)((u8 *)s + 0x424)=0; *(float *)((u8 *)s + 0x428)=-angle; }
     (*(int *)((u8 *)s + 0x3b4))++;
    }
    if(*(int *)((u8 *)s + 0x3b4)>=601) *(int *)((u8 *)s + 0x3b4)=0;
   }
  }
  if(g_unlocked_item_flags[1]) *(float *)((u8 *)s + 0x430)=2.5f; else *(float *)((u8 *)s + 0x430)=1.0f;
  moby_update_eased_node(obj,s+0x3c0,0,0.115200005f,0.72f);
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
   FastVecAdd((char *)g_race_bike_child_moby+0x10,(char *)g_race_bike_child_moby+0x10,v);
   qcopy_nc((char *)g_race_bike_child_moby+0xc0,mat);
   qcopy_nc((char *)g_race_bike_child_moby+0xd0,mat+4);
   qcopy_nc((char *)g_race_bike_child_moby+0xe0,mat+8);
   func_PAL_002A0F68(g_race_bike_child_moby);func_002A0F48(g_race_bike_child_moby);
  }
 }
  if(g_race_bike_mode) {
   *(VecQuad *)v=*(VecQuad *)moby->position;v[2]=g_hero.ground_z;*(VecQuad *)mat=*(VecQuad *)moby->position;
   emit_trail_effects_pal(moby,mat,s+0x290,*(float *)((u8 *)s + 0x30c)+*(float *)((u8 *)s + 0x27c));
  }
  *(float *)((u8 *)s + 0x6c0)=FastAddRotations(*(float *)((u8 *)s + 0x6c0),(*(float *)((u8 *)s + 0x30c)+*(float *)((u8 *)s + 0x27c)*4.0f)*0.2f+0.01f);
  mat_build_rotation_from_angles(s+0x450,s+0x6c0);
  racer_spawn_exhaust_effects_pal(moby);
}
