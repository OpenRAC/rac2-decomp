#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/siberius_boss.h"

extern void flyer_steer(u8 *);
extern void func_2E47D0(void *,void *,void *);
extern void func_2E4310(void *,void *,void *);
extern u8 *func_316FD8(void *);
extern void func_316638(void *,f32);
extern f32 func_2E5318(f32,f32);
extern f32 func_2E49C8(f32,f32);
extern void func_3144F0(void *,void *,f32,f32,f32,f32,s32);
extern void func_2E4340(void *,void *,void *);
extern f32 func_2E4458(void *);
extern f32 func_2E4248(f32);
extern void func_2E45F0(void *,void *,f32);
extern f32 func_2E4418(void *,void *);
/* Level-07 copy of func_002AA548, which returns float (result unused here). */
extern f32 func_314038(f32 *,f32 *,f32,f32,f32,f32);
extern f32 g_boss_rate_normal __attribute__((sda));
extern f32 g_boss_speed_normal __attribute__((sda));
extern f32 g_boss_rate_alt __attribute__((sda));
extern f32 g_boss_speed_alt __attribute__((sda));
extern f32 g_boss_angle_scale __attribute__((sda));
extern f32 g_boss_l07_turn_rate __attribute__((sda));
extern f32 g_boss_turn_speed __attribute__((sda));
extern f32 g_boss_bank_scale __attribute__((sda));
/* Moves the boss toward its target point, either riding its platform or facing the player, with limited speed. It also tilts the boss as it moves. */
void boss_move_toward_target(Moby *obj,f32 limit)
{
 f32 target[4],delta[4],move[4],accel[4];
 SiberiusBossVars *vars=obj->pvars;
 u8 *platform_root;
 f32 rate,speed,distance,step_length,angle,bank,turnRate,turnSpeed;
 f32 *yaw;
 flyer_steer(obj);
 if(!obj->behavior) {
  func_2E47D0(target,vars->unk_3E0,((u8 *)(void *)vars->target)+0xc0);
  func_2E4310(target,target,((u8 *)(void *)vars->target)+0x10);
  platform_root=func_316FD8((void *)vars->target);
  if(limit>=0.0f) {
   qcopy(delta,platform_root+0x10);
   func_316638(delta,limit);
   func_2E4310(obj->position,obj->position,delta);
  } else func_2E4310(obj->position,obj->position,platform_root+0x10);
  obj->rot[2]=func_2E5318(*(f32 *)(((u8 *)(void *)vars->target)+0xf8),3.1415927f);
 } else {
  qcopy(target,vars->unk_3E0);
  yaw=&obj->rot[2];
  angle=func_2E49C8(g_hero.motion.pos[0]-obj->position[0],g_hero.motion.pos[1]-obj->position[1]);
  func_3144F0(yaw,(u8 *)vars+0x424,angle,0.0034906589426100254f,0.0034906589426100254f,0.20943955f,0);
 }
 func_2E4340(delta,target,obj->position);
 rate=(obj->behavior?g_boss_rate_alt:g_boss_rate_normal)*0.00027777778f;
 speed=(obj->behavior?g_boss_speed_alt:g_boss_speed_normal)*(1.0f/60.0f);
 distance=func_2E4458(delta);
 step_length=func_2E4248(distance*rate*0.5f);
 if(limit>=0.0f && limit<speed) speed=limit;
 if(speed<step_length) step_length=speed;
 if(step_length<distance) func_2E45F0(move,delta,step_length);
 else qcopy(move,delta);
 func_2E4340(accel,move,(u8 *)vars+0x3f0);
 func_316638(accel,rate);
 func_2E4310((u8 *)vars+0x3f0,(u8 *)vars+0x3f0,accel);
 func_2E4310(obj->position,obj->position,(u8 *)vars+0x3f0);
 angle=func_2E4418(obj->rot_rows[1],(u8 *)vars+0x3f0)*g_boss_angle_scale;
 if(angle>1.5707965f) angle=1.5707965f;
 else if(angle< -1.5707965f) angle= -1.5707965f;
 turnRate=g_boss_l07_turn_rate;
 turnSpeed=g_boss_turn_speed;
 turnRate*=0.0000048481375f;
 turnSpeed*=0.000290888245f;
 func_314038(obj->rot,(f32 *)((u8 *)vars+0x428),angle,turnRate,turnRate,turnSpeed);
 bank=obj->rot[0]*g_boss_bank_scale;
 if(obj->next_seq>=8) vars->bank_2C0=bank;
 else vars->bank_2C4=bank;
}
