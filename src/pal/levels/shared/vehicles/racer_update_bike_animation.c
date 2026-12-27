#include "names.h"
/* racer_update_bike_animation_pal, the PAL copy of racer_update_bike_animation: the same C, where the 60 Hz
 * times and rates become their 50 Hz values and the calls take PAL's own callees.
 * It needs -G8 and -g (the line labels give the nop pair before its div.s), so it has a
 * unit of its own; see config/cflags.txt. */
#include "common.h"
#include "pal_units.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/pad.h"
#include "enums/cheat.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/animation.h"
#include "pvars/hoverbike_racer.h"

extern int g_race_bike_mode __attribute__((sda));
extern Moby *g_moby_pool_start_l04;
/* Read as g_cheats[1]: an sda array at a nonzero offset is one unsplit lui+lbu pair. */
extern unsigned char g_cheats[] __attribute__((sda));
extern unsigned char g_bike_variant_flag NOT_SDA;
extern int g_race_time_ticks __attribute__((sda));
extern Moby *g_race_bike_child_moby __attribute__((sda));
extern void func_PAL_002A0F68(void *);
extern void anim_start_blended_pal(void *,int,int,int);
extern void racer_spawn_exhaust_effects_pal(void *);
extern void emit_trail_effects_pal(char *,void *,void *,float);

/* Updates the racer bike animation: leans the bike, plays the rider animation and spawns the effects (PAL: 50 Hz timings). */
void racer_update_bike_animation_pal(Moby *moby,HoverbikeRacerVars *vars) {
 float v[4] __attribute__((aligned(16)));
 float matrix[16] __attribute__((aligned(16)));
 float speed_sum,lean_squared,speed_blend,target,scale,lean_curve,angle,period=0.6f; Moby *obj;
 if(!moby->command) return;
 speed_sum=vars->speed+vars->boost_speed;
 if(speed_sum<PER_SEC(6)) speed_sum=PER_SEC(6);
 lean_squared=vars->yaw_change*11.459153f;
 speed_blend=speed_sum*2.4999998f;
 lean_curve=vars->yaw_change*19.09859f;
 lean_squared*=math_fabs(lean_squared);
 lean_curve=1.0f-(1.0f-lean_curve)*(1.0f-lean_curve);
 if(speed_blend>1.0f) speed_blend=1.0f;
 if(vars->bump_roll!=0.0f) {
  if(math_fabs(moby->rot[0]-vars->bump_roll)<0.003f) vars->bump_roll=0;
  scale=5.0f;
  target=vars->bump_roll;
 } else {
  scale=1.0f;
  target=(1.0f-speed_blend)*lean_squared+speed_blend*lean_curve;
  if(target>1.0f) target=1.0f;
  if(target<-1.0f) target=-1.0f;
  target*=-DEG(30);
  if(moby->state!=3 && g_hero.stick_magnitude<0.2f) target=0;
 }
 math_approach_with_velocity(moby->rot,target,&vars->unk_300,scale*PAL_ACCEL(0.035f),0.648f,scale*DEG(1.9f),0);
 obj=&g_moby_pool_start_l04[vars->linked_moby];
 if(obj) {
  obj->scale=obj->pclass->scale*0.25f;
  obj->draw_dist=127; obj->in_view=1;
  vec_copy(obj->position, moby->position); vec_copy(obj->rot, moby->rot);
  obj->update_dist=0;
  func_PAL_002A0F68(obj);refresh_moby_spatial_bounds(obj);
  obj->flags|=6;
  if((obj->anim_flags&2) && (unsigned)(obj->seq-2)<4) anim_start_blended_pal(obj,0,0,2);
  if(!vars->rider_lean_frames) {
   if(vars->is_airborne && (obj->next_seq==0 || obj->next_seq==2)) anim_start_blended_pal(obj,1,0,10);
   if(!vars->is_airborne && obj->next_seq==1) {
    if(vars->air_frames>=13) anim_start_blended_pal(obj,2,0,2);
    else anim_start_blended_pal(obj,0,0,5);
   }
  } else fast_dec_word_timer(&vars->rider_lean_frames);
  if(obj->next_seq<2) {
   obj->anim_speed=vars->speed*3.0f/period;
   if(vars->speed>PER_SEC(24)) obj->anim_speed*=3.0f;
  }
  if(moby->command==5) {
   *(float *)((u8 *)vars + 0x428)=g_pad_state.analog[LEFT_X]*-0.5f;
   *(float *)((u8 *)vars + 0x424)=math_fabs(moby->rot[0])*-0.6f-moby->rot[1];
  } else { *(float *)((u8 *)vars + 0x424)=*(float *)((u8 *)vars + 0x428)=0; }
  if(vars->unk_3B0 && g_race_time_ticks>=101) {
   FastVecSub(v,(char *)*(void **)(&vars->unk_3B0)+0x10,moby->position);
   if(vector_length_sq(v)<9.0f) {
    angle=fast_arc_tan(v[0],v[1]);
    angle=fast_subtract_rotations(moby->rot[2],angle);
    if(math_fabs(angle)<(PI / 2)) {
     if(vars->unk_3B4<180) { *(int *)((u8 *)vars + 0x424)=0; *(float *)((u8 *)vars + 0x428)=-angle; }
     vars->unk_3B4++;
    }
    if(vars->unk_3B4>=601) vars->unk_3B4=0;
   }
  }
  if(g_cheats[CHEAT_BIG_HEAD_RATCHET]) *(float *)((u8 *)vars + 0x430)=2.5f; else *(float *)((u8 *)vars + 0x430)=1.0f;
  joint_turn_update(obj,vars->pad_3C0,0,PAL_ACCEL(0.08f),0.72f);
  if(!g_race_bike_child_moby) {
   if(g_bike_variant_flag) g_race_bike_child_moby=CreateMoby(0x12df); else g_race_bike_child_moby=CreateMoby(MOBY_CLASS_PILOTS_HELMET);
   if(g_race_bike_child_moby) {
    moby_init_child_from_parent(g_race_bike_child_moby,obj);
    g_race_bike_child_moby->scale=g_race_bike_child_moby->pclass->scale*0.25f;
    g_race_bike_child_moby->flags|=0x106;
   }
  } else {
   moby_copy_joint_transform_to_object(obj,g_race_bike_child_moby,1,0);
   moby_transform_joint_point(obj,1,matrix);
   FastVecScale(v,matrix+8,-0.03f);
   FastVecAdd(g_race_bike_child_moby->position,g_race_bike_child_moby->position,v);
   qcopy_nc(g_race_bike_child_moby->rot_rows[0],matrix);
   qcopy_nc(g_race_bike_child_moby->rot_rows[1],matrix+4);
   qcopy_nc(g_race_bike_child_moby->rot_rows[2],matrix+8);
   func_PAL_002A0F68(g_race_bike_child_moby);refresh_moby_spatial_bounds(g_race_bike_child_moby);
  }
 }
  if(g_race_bike_mode) {
   vec_copy(v, moby->position);v[2]=g_hero.ground_z;vec_copy(matrix, moby->position);
   emit_trail_effects_pal(moby,matrix,vars->velocity,vars->speed+vars->boost_speed);
  }
  vars->vec_6C0[0]=FastAddRotations(vars->vec_6C0[0],(vars->speed+vars->boost_speed*4.0f)*0.2f+0.01f);
  mat_build_rotation_from_angles(&vars->pad_442[14],vars->vec_6C0);
  racer_spawn_exhaust_effects_pal(moby);
}
