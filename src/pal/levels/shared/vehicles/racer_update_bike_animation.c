/* func_PAL_L04_0041AF28, the PAL copy of func_L04_004167B0: the same C, where the 60 Hz
 * times and rates become their 50 Hz values and the calls take PAL's own callees.
 * It needs -G8 and -g (the line labels give the nop pair before its div.s), so it has a
 * unit of its own; see config/cflags.txt. */
#include "common.h"
#include "structs/moby.h"
typedef int Quadword __attribute__((mode(TI)));
typedef struct { char pad0[0x24]; float scale; } Model1006;
typedef struct {
 char pad0[0x10];
 Quadword pos;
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
 Quadword axis0;
 Quadword axis1;
 Quadword axis2;
 Quadword rotation;
} Object1006;

#define F(p,o) (*(float *)((char *)(p)+(o)))
#define I(p,o) (*(int *)((char *)(p)+(o)))
#define P(p,o) (*(void **)((char *)(p)+(o)))
#define B(p,o) (*(unsigned char *)((char *)(p)+(o)))
#define H(p,o) (*(short *)((char *)(p)+(o)))

extern int g_race_bike_mode __attribute__((sda));
extern float fast_arc_tan(float,float);
extern float FastAddRotations(float,float);
extern void FastVecScale(void *,void *,float);
extern void FastVecAdd(void *,void *,void *);
extern float math_fabs(float);
extern float fast_subtract_rotations(float,float);
extern float math_approach_with_velocity(void *,float,void *,float,float,float,int);
extern char *g_moby_l04_pool;
extern float g_bike_speed_ratio NOT_SDA;
extern float g_stick_axis_scaled NOT_SDA;
extern float g_height_threshold NOT_SDA;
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
 if(!B(moby,0xbc)) return;
 a=F(s,0x30c)+F(s,0x27c);
 if(a<0.10000001f) a=0.10000001f;
 b=F(s,0x308)*11.459153f;
 c=a*2.4999998f;
 d=F(s,0x308)*19.09859f;
 b*=math_fabs(b);
 d=1.0f-(1.0f-d)*(1.0f-d);
 if(c>1.0f) c=1.0f;
 if(F(s,0x4c8)!=0.0f) {
  if(math_fabs(F(moby,0xf0)-F(s,0x4c8))<0.003f) F(s,0x4c8)=0;
  scale=5.0f;
  target=F(s,0x4c8);
 } else {
  scale=1.0f;
  target=(1.0f-c)*b+c*d;
  if(target>1.0f) target=1.0f;
  if(target<-1.0f) target=-1.0f;
  target*=-0.52359885f;
  if(B(moby,0x20)!=3 && g_bike_speed_ratio<0.2f) target=0;
 }
 math_approach_with_velocity(moby->rot,target,s+0x300,scale*0.050400004f,0.648f,scale*0.03316126f,0);
 obj=(Object1006 *)(g_moby_l04_pool+(I(s,0x1dc)<<8));
 if(obj) {
  obj->scale=obj->model->scale*0.25f;
  obj->opacity=127; obj->enabled=1;
  obj->pos=*(Quadword *)moby->position; obj->rotation=*(Quadword *)moby->rot;
  obj->state=0;
  func_PAL_002A0F68(obj);func_002A0F48(obj);
  obj->flags|=6;
  if((obj->flags60&2) && (unsigned)(obj->anim_state-2)<4) anim_start_blended_pal(obj,0,0,2);
  if(!I(s,0x36c)) {
   if(H(s,0x274) && (obj->anim==0 || obj->anim==2)) anim_start_blended_pal(obj,1,0,10);
   if(!H(s,0x274) && obj->anim==1) {
    if(H(s,0x276)>=13) anim_start_blended_pal(obj,2,0,2);
    else anim_start_blended_pal(obj,0,0,5);
   }
  } else fast_dec_word_timer(s+0x36c);
  if(obj->anim<2) {
   obj->animSpeed=F(s,0x30c)*3.0f/period;
   if(F(s,0x30c)>0.40000004f) obj->animSpeed*=3.0f;
  }
  if(B(moby,0xbc)==5) {
   F(s,0x428)=g_stick_axis_scaled*-0.5f;
   F(s,0x424)=math_fabs(F(moby,0xf0))*-0.6f-F(moby,0xf4);
  } else { F(s,0x424)=F(s,0x428)=0; }
  if(P(s,0x3b0) && g_race_time_ticks>=101) {
   FastVecSub(v,(char *)P(s,0x3b0)+0x10,moby->position);
   if(func_L00_002EE290(v)<9.0f) {
    angle=fast_arc_tan(v[0],v[1]);
    angle=fast_subtract_rotations(F(moby,0xf8),angle);
    if(math_fabs(angle)<1.5707964f) {
     if(I(s,0x3b4)<180) { I(s,0x424)=0; F(s,0x428)=-angle; }
     I(s,0x3b4)++;
    }
    if(I(s,0x3b4)>=601) I(s,0x3b4)=0;
   }
  }
  if(g_unlocked_item_flags[1]) F(s,0x430)=2.5f; else F(s,0x430)=1.0f;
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
   *(Quadword *)v=*(Quadword *)moby->position;v[2]=g_height_threshold;*(Quadword *)mat=*(Quadword *)moby->position;
   emit_trail_effects_pal(moby,mat,s+0x290,F(s,0x30c)+F(s,0x27c));
  }
  F(s,0x6c0)=FastAddRotations(F(s,0x6c0),(F(s,0x30c)+F(s,0x27c)*4.0f)*0.2f+0.01f);
  mat_build_rotation_from_angles(s+0x450,s+0x6c0);
  racer_spawn_exhaust_effects_pal(moby);
}
