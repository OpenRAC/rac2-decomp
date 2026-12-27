#include "common.h"
#include "structs/moby_blocks.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/gameplay.h"
/* boss_move_toward_target_pal, the PAL copy of boss_move_toward_target: the same C, where flyer_steer
   becomes flyer_steer_pal; 0.003490659f becomes 0.005026549f; 0.20943955f becomes
   0.25132746f; 0.00027777778f becomes 0.00040000002f; 1.0f / 60.0f becomes 0.020000001f;
   4.8481375e-6f becomes 6.981318e - 06f; 0.00029088825f becomes 0.0003490659f. */

#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/siberius_boss.h"

extern void flyer_steer_pal(u8 *);
extern float math_approach_target_with_direction_mode(void *,void *,f32,f32,f32,f32,s32);
extern f32 g_boss_rate_normal __attribute__((sda));
extern f32 g_boss_speed_normal __attribute__((sda));
extern f32 g_boss_rate_alt __attribute__((sda));
extern f32 g_boss_speed_alt __attribute__((sda));
extern f32 g_boss_angle_scale __attribute__((sda));
extern f32 g_boss_l07_turn_rate __attribute__((sda));
extern f32 g_boss_turn_speed __attribute__((sda));
extern f32 g_boss_bank_scale __attribute__((sda));
/* Moves the boss toward its target point, either riding its platform or facing the player, with limited speed. It also tilts the boss as it moves. */
void boss_move_toward_target_pal(Moby *moby,f32 limit)
{
 f32 target[4],delta[4],move[4],correction[4];
 SiberiusBossVars *vars=moby->pvars;
 MobyRide *target_moby;
 f32 rate,speed,length,amount,angle,bank,turn_rate,turn_speed;
 f32 *yaw;
 flyer_steer_pal(moby);
 if(!moby->behavior) {
  matrix_mul_vec3(target,vars->move_goal,vars->target->rot_rows);
  FastVecAdd(target,target,vars->target->position);
  target_moby=moby_get_ride(vars->target);
  if(limit>=0.0f) {
   qcopy(delta,target_moby->step);
   vec_clamp_length(delta,limit);
   FastVecAdd(moby->position,moby->position,delta);
  } else FastVecAdd(moby->position,moby->position,target_moby->step);
  moby->rot[2]=FastAddRotations(vars->target->rot[2],PI);
 } else {
  qcopy(target,vars->move_goal);
  yaw=&moby->rot[2];
  angle=fast_arc_tan(g_hero.motion.pos[0]-moby->position[0],g_hero.motion.pos[1]-moby->position[1]);
  math_approach_target_with_direction_mode(yaw,&vars->yaw_velocity,angle,PAL_ACCEL(DEG(0.2f)),PAL_ACCEL(DEG(0.2f)),PAL_SPEED(PER_SEC(DEG(720))),0);
 }
 FastVecSub(delta,target,moby->position);
 rate=(moby->behavior?g_boss_rate_alt:g_boss_rate_normal)*PAL_ACCEL(PER_SEC_SQ(1));
 speed=(moby->behavior?g_boss_speed_alt:g_boss_speed_normal)*(0.020000001f);
 length=FastVecLength(delta);
 amount=square_root(length*rate*0.5f);
 if(limit>=0.0f && limit<speed) speed=limit;
 if(speed<amount) amount=speed;
 if(amount<length) vec_scale_to_length(move,delta,amount);
 else qcopy(move,delta);
 FastVecSub(correction,move,vars->up);
 vec_clamp_length(correction,rate);
 FastVecAdd(vars->up,vars->up,correction);
 FastVecAdd(moby->position,moby->position,vars->up);
 angle=FastVecDot(moby->rot_rows[1],vars->up)*g_boss_angle_scale;
 if(angle>DEG(90)) angle=DEG(90);
 else if(angle< -DEG(90)) angle= -DEG(90);
 turn_rate=g_boss_l07_turn_rate;
 turn_speed=g_boss_turn_speed;
 turn_rate*=PAL_ACCEL(DEG_PER_SEC_SQ(1));
 turn_speed*=PAL_SPEED(DEG_PER_SEC(1));
 math_step_value_toward_target(moby->rot,(f32 *)(&vars->rot_velocity),angle,turn_rate,turn_rate,turn_speed);
 bank=moby->rot[0]*g_boss_bank_scale;
 if(moby->next_seq>=8) vars->joint1_turn.goal[0]=bank;
 else vars->joint1_turn.goal[1]=bank;
}
