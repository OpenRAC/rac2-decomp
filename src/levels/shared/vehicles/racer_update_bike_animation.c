/* racer_update_bike_animation needs -G8 and -g (the line labels give the nop pair before its
 * div.s), so it has a unit of its own; see config/cflags.txt. */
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
extern char *g_moby_l04_pool;
extern float g_stick_axis_scaled NOT_SDA;
/* Read as g_cheats[1]: an sda array at a nonzero offset is one unsplit lui+lbu pair. */
extern unsigned char g_cheats[] __attribute__((sda));
extern unsigned char g_bike_variant_flag NOT_SDA;
extern int g_race_time_ticks __attribute__((sda));
extern Object1006 *g_race_bike_child_moby __attribute__((sda));
extern void racer_spawn_exhaust_effects(void *);
extern void EmitTrailEffects(char *,void *,void *,float);

/* Animates the racer bike and its rider each frame: leans the bike in turns, plays the rider animations, positions the second effect object and updates the trail effects. */
void racer_update_bike_animation(Moby *moby,HoverbikeRacerVars *vars) {
 float v[4] __attribute__((aligned(16)));
 float matrix[16] __attribute__((aligned(16)));
 float speed_sum,lean_squared,speed_blend,target,scale,lean_curve,angle,period=0.5f; Object1006 *obj;
 if(!moby->command) return;
 speed_sum=vars->speed+vars->boost_speed;
 if(speed_sum<0.083333336f) speed_sum=0.083333336f;
 lean_squared=vars->yaw_change*13.750985f;
 speed_blend=speed_sum*3.0f;
 lean_curve=vars->yaw_change*22.918308f;
 lean_squared*=math_fabs(lean_squared);
 lean_curve=1.0f-(1.0f-lean_curve)*(1.0f-lean_curve);
 if(speed_blend>1.0f) speed_blend=1.0f;
 if(*(float *)(vars->pad_4C8)!=0.0f) {
  if(math_fabs(moby->rot[0]-*(float *)(vars->pad_4C8))<0.003f) *(float *)(vars->pad_4C8)=0;
  scale=5.0f;
  target=*(float *)(vars->pad_4C8);
 } else {
  scale=1.0f;
  target=(1.0f-speed_blend)*lean_squared+speed_blend*lean_curve;
  if(target>1.0f) target=1.0f;
  if(target<-1.0f) target=-1.0f;
  target*=-0.52359885f;
  if(moby->state!=3 && g_hero.stick_magnitude<0.2f) target=0;
 }
 math_approach_with_velocity(moby->rot,target,&vars->unk_300,scale*0.035f,0.45f,scale*0.027634384f,0);
 obj=(Object1006 *)(g_moby_l04_pool+(vars->linked_moby<<8));
 if(obj) {
  obj->scale=obj->model->scale*0.25f;
  obj->opacity=127; obj->enabled=1;
  obj->pos=*(VecQuad *)moby->position; obj->rotation=*(VecQuad *)moby->rot;
  obj->state=0;
  MobyAnimAdvance(obj);refresh_moby_spatial_bounds(obj);
  obj->flags|=6;
  if((obj->flags60&2) && (unsigned)(obj->animState-2)<4) anim_start_blended(obj,0,0,3);
  if(!vars->rider_lean_frames) {
   if(vars->is_airborne && (obj->anim==0 || obj->anim==2)) anim_start_blended(obj,1,0,12);
   if(!vars->is_airborne && obj->anim==1) {
    if(*(short *)(((u8 *)vars) + 0x276)>=16) anim_start_blended(obj,2,0,3);
    else anim_start_blended(obj,0,0,6);
   }
  } else fast_dec_word_timer(&vars->rider_lean_frames);
  if(obj->anim<2) {
   obj->animSpeed=vars->speed*3.0f/period;
   if(vars->speed>0.33333334f) obj->animSpeed*=3.0f;
  }
  if(moby->command==5) {
   *(float *)((u8 *)vars + 0x428)=g_stick_axis_scaled*-0.5f;
   *(float *)((u8 *)vars + 0x424)=math_fabs(moby->rot[0])*-0.6f-moby->rot[1];
  } else { *(float *)((u8 *)vars + 0x424)=*(float *)((u8 *)vars + 0x428)=0; }
  if(vars->unk_3B0 && g_race_time_ticks>=121) {
   FastVecSub(v,(char *)*(void **)(&vars->unk_3B0)+0x10,moby->position);
   if(vector_length_sq(v)<9.0f) {
    angle=fast_arc_tan(v[0],v[1]);
    angle=fast_subtract_rotations(moby->rot[2],angle);
    if(math_fabs(angle)<1.5707964f) {
     if(vars->unk_3B4<180) { *(int *)((u8 *)vars + 0x424)=0; *(float *)((u8 *)vars + 0x428)=-angle; }
     (vars->unk_3B4)++;
    }
    if(vars->unk_3B4>=601) vars->unk_3B4=0;
   }
  }
  if(g_cheats[CHEAT_BIG_HEAD_RATCHET]) *(float *)((u8 *)vars + 0x430)=2.5f; else *(float *)((u8 *)vars + 0x430)=1.0f;
  joint_turn_update(obj,vars->pad_3C0,0,0.08f,0.5f);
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
   FastVecAdd(&g_race_bike_child_moby->pos,&g_race_bike_child_moby->pos,v);
   qcopy_nc(&g_race_bike_child_moby->axis0,matrix);
   qcopy_nc(&g_race_bike_child_moby->axis1,matrix+4);
   qcopy_nc(&g_race_bike_child_moby->axis2,matrix+8);
   MobyAnimAdvance(g_race_bike_child_moby);refresh_moby_spatial_bounds(g_race_bike_child_moby);
  }
 }
  if(g_race_bike_mode) {
   *(VecQuad *)v=*(VecQuad *)moby->position;v[2]=g_hero.ground_z;*(VecQuad *)matrix=*(VecQuad *)moby->position;
   EmitTrailEffects(moby,matrix,vars->velocity,vars->speed+vars->boost_speed);
  }
  vars->vec_6C0[0]=FastAddRotations(vars->vec_6C0[0],(vars->speed+vars->boost_speed*4.0f)*0.2f+0.01f);
  mat_build_rotation_from_angles(&vars->pad_442[14],vars->vec_6C0);
  racer_spawn_exhaust_effects(moby);
}
