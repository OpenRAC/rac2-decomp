/* func_L04_004167B0 needs -G8 and -g (the line labels give the nop pair before its
 * div.s), so it has a unit of its own; see config/cflags.txt. */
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
 u8 animState;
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
extern void func_002A05A8(void *);
extern void func_002A0F48(void *);
extern void anim_start_blended(void *,int,int,int);
extern int fast_dec_word_timer(void *);
extern void FastVecSub(void *,void *,void *);
extern float func_L00_002EE290(void *);
extern void moby_update_eased_node(void *,void *,int,float,float);
extern void moby_init_child_from_parent(void *,void *);
extern void moby_copy_joint_transform_to_object(void *,void *,int,int);
extern void moby_transform_joint_point(void *,int,void *);
extern void mat_build_rotation_from_angles(void *,void *);
extern void racer_spawn_exhaust_effects(void *);
extern void EmitTrailEffects(char *,void *,void *,float);

/* Animates the racer bike and its rider each frame: leans the bike in turns, plays the rider animations, positions the second effect object and updates the trail effects. */
void racer_update_bike_animation(Moby *moby,char *vars) {
 float v[4] __attribute__((aligned(16)));
 float matrix[16] __attribute__((aligned(16)));
 float speed_sum,lean_squared,speed_blend,target,scale,lean_curve,angle,period=0.5f; Object1006 *obj;
 if(!*(unsigned char *)((u8 *)moby + 0xbc)) return;
 speed_sum=*(float *)((u8 *)vars + 0x30c)+*(float *)((u8 *)vars + 0x27c);
 if(speed_sum<0.083333336f) speed_sum=0.083333336f;
 lean_squared=*(float *)((u8 *)vars + 0x308)*13.750985f;
 speed_blend=speed_sum*3.0f;
 lean_curve=*(float *)((u8 *)vars + 0x308)*22.918308f;
 lean_squared*=math_fabs(lean_squared);
 lean_curve=1.0f-(1.0f-lean_curve)*(1.0f-lean_curve);
 if(speed_blend>1.0f) speed_blend=1.0f;
 if(*(float *)((u8 *)vars + 0x4c8)!=0.0f) {
  if(math_fabs(*(float *)((u8 *)moby + 0xf0)-*(float *)((u8 *)vars + 0x4c8))<0.003f) *(float *)((u8 *)vars + 0x4c8)=0;
  scale=5.0f;
  target=*(float *)((u8 *)vars + 0x4c8);
 } else {
  scale=1.0f;
  target=(1.0f-speed_blend)*lean_squared+speed_blend*lean_curve;
  if(target>1.0f) target=1.0f;
  if(target<-1.0f) target=-1.0f;
  target*=-0.52359885f;
  if(*(unsigned char *)((u8 *)moby + 0x20)!=3 && g_hero.stick_magnitude<0.2f) target=0;
 }
 math_approach_with_velocity(moby->rot,target,vars+0x300,scale*0.035f,0.45f,scale*0.027634384f,0);
 obj=(Object1006 *)(g_moby_l04_pool+(*(int *)((u8 *)vars + 0x1dc)<<8));
 if(obj) {
  obj->scale=obj->model->scale*0.25f;
  obj->opacity=127; obj->enabled=1;
  obj->pos=*(VecQuad *)moby->position; obj->rotation=*(VecQuad *)moby->rot;
  obj->state=0;
  func_002A05A8(obj);func_002A0F48(obj);
  obj->flags|=6;
  if((obj->flags60&2) && (unsigned)(obj->animState-2)<4) anim_start_blended(obj,0,0,3);
  if(!*(int *)((u8 *)vars + 0x36c)) {
   if(*(short *)((u8 *)vars + 0x274) && (obj->anim==0 || obj->anim==2)) anim_start_blended(obj,1,0,12);
   if(!*(short *)((u8 *)vars + 0x274) && obj->anim==1) {
    if(*(short *)((u8 *)vars + 0x276)>=16) anim_start_blended(obj,2,0,3);
    else anim_start_blended(obj,0,0,6);
   }
  } else fast_dec_word_timer(vars+0x36c);
  if(obj->anim<2) {
   obj->animSpeed=*(float *)((u8 *)vars + 0x30c)*3.0f/period;
   if(*(float *)((u8 *)vars + 0x30c)>0.33333334f) obj->animSpeed*=3.0f;
  }
  if(*(unsigned char *)((u8 *)moby + 0xbc)==5) {
   *(float *)((u8 *)vars + 0x428)=g_stick_axis_scaled*-0.5f;
   *(float *)((u8 *)vars + 0x424)=math_fabs(*(float *)((u8 *)moby + 0xf0))*-0.6f-*(float *)((u8 *)moby + 0xf4);
  } else { *(float *)((u8 *)vars + 0x424)=*(float *)((u8 *)vars + 0x428)=0; }
  if(*(void **)((u8 *)vars + 0x3b0) && g_race_time_ticks>=121) {
   FastVecSub(v,(char *)*(void **)((u8 *)vars + 0x3b0)+0x10,moby->position);
   if(func_L00_002EE290(v)<9.0f) {
    angle=fast_arc_tan(v[0],v[1]);
    angle=fast_subtract_rotations(*(float *)((u8 *)moby + 0xf8),angle);
    if(math_fabs(angle)<1.5707964f) {
     if(*(int *)((u8 *)vars + 0x3b4)<180) { *(int *)((u8 *)vars + 0x424)=0; *(float *)((u8 *)vars + 0x428)=-angle; }
     (*(int *)((u8 *)vars + 0x3b4))++;
    }
    if(*(int *)((u8 *)vars + 0x3b4)>=601) *(int *)((u8 *)vars + 0x3b4)=0;
   }
  }
  if(g_unlocked_item_flags[1]) *(float *)((u8 *)vars + 0x430)=2.5f; else *(float *)((u8 *)vars + 0x430)=1.0f;
  moby_update_eased_node(obj,vars+0x3c0,0,0.08f,0.5f);
  if(!g_race_bike_child_moby) {
   if(g_bike_variant_flag) g_race_bike_child_moby=CreateMoby(0x12df /* moby class 4831 */); else g_race_bike_child_moby=CreateMoby(0x50a /* moby class 1290 */);
   if(g_race_bike_child_moby) {
    moby_init_child_from_parent(g_race_bike_child_moby,obj);
    g_race_bike_child_moby->scale=g_race_bike_child_moby->model->scale*0.25f;
    g_race_bike_child_moby->flags|=0x106;
   }
  } else {
   moby_copy_joint_transform_to_object(obj,g_race_bike_child_moby,1,0);
   moby_transform_joint_point(obj,1,matrix);
   FastVecScale(v,matrix+8,-0.03f);
   FastVecAdd((char *)g_race_bike_child_moby+0x10,(char *)g_race_bike_child_moby+0x10,v);
   qcopy_nc((char *)g_race_bike_child_moby+0xc0,matrix);
   qcopy_nc((char *)g_race_bike_child_moby+0xd0,matrix+4);
   qcopy_nc((char *)g_race_bike_child_moby+0xe0,matrix+8);
   func_002A05A8(g_race_bike_child_moby);func_002A0F48(g_race_bike_child_moby);
  }
 }
  if(g_race_bike_mode) {
   *(VecQuad *)v=*(VecQuad *)moby->position;v[2]=g_hero.ground_z;*(VecQuad *)matrix=*(VecQuad *)moby->position;
   EmitTrailEffects(moby,matrix,vars+0x290,*(float *)((u8 *)vars + 0x30c)+*(float *)((u8 *)vars + 0x27c));
  }
  *(float *)((u8 *)vars + 0x6c0)=FastAddRotations(*(float *)((u8 *)vars + 0x6c0),(*(float *)((u8 *)vars + 0x30c)+*(float *)((u8 *)vars + 0x27c)*4.0f)*0.2f+0.01f);
  mat_build_rotation_from_angles(vars+0x450,vars+0x6c0);
  racer_spawn_exhaust_effects(moby);
}
