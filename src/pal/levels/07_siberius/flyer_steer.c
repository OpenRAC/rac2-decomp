/* flyer_steer_pal, the PAL copy of flyer_steer: the same C, where 1.0f / 6.0f becomes
   0.20000002f; 0.000290888245f becomes 0.0003490659f; and the two timer values stored at 0x440 take
   the 50 Hz scale. */
#include "common.h"
#include "pvars/siberius_boss.h"
#include "structs/moby.h"
#include "game/math.h"
#include "vector_math.h"

extern f32 g_flyer_offset_range __attribute__((sda));
extern f32 g_flyer_velocity_max;
extern f32 g_boss_move_tier_table __attribute__((sda));
extern f32 g_flyer_min_distance __attribute__((sda));
extern f32 g_flyer_max_distance __attribute__((sda));
extern f32 g_flyer_l07_speed __attribute__((sda));
extern f32 g_flyer_height_offset __attribute__((sda));
extern f32 g_flyer_height_angle_scale __attribute__((sda));
extern f32 g_flyer_turn_rate __attribute__((sda));
extern s32 g_flyer_interp_min __attribute__((sda));
extern s32 g_flyer_interp_max;
typedef struct { u8 pad[0x140]; f32 pos[6]; f32 angle; } Target;
extern Target g_hero_l07_state_block;
typedef struct {u8 pad[0x38];f32 value;u8 rest[0x80-0x3c];} Record;
extern Record *g_shooter_mount_table;
/* Works out where a flying enemy should drift next. In one mode it follows its parent; in the other it picks a new circling direction around the player every so often and bobs up and down (PAL: 50 Hz timings). */
void flyer_steer_pal(Moby *moby)
{
 f32 offset[4];
 SiberiusBossVars *vars=moby->pvars;
 s32 change;
 f32 distance,angle,step;
 if (!moby->behavior) {
  FastVecSub(offset,vars->aim.position,vars->target->position);
  vec_transform_by_object_or_given((void *)vars->target,offset,offset,0);
  if (vars->tier) ApproachValue(vars->move_goal,offset[0]-g_flyer_offset_range,0.20000002f);
  else ApproachValue(vars->move_goal,offset[0]+g_flyer_offset_range,0.20000002f);
  if (vars->move_goal[0]>g_flyer_velocity_max) vars->move_goal[0]=g_flyer_velocity_max;
  else if (vars->move_goal[0]<g_boss_move_tier_table) vars->move_goal[0]=g_boss_move_tier_table;
  ApproachValue(&vars->move_goal[1],offset[1],0.20000002f);
  if (vars->move_goal[1]>5.0f) vars->move_goal[1]=5.0f;
  else if (vars->move_goal[1]<-5.0f) vars->move_goal[1]=-5.0f;
 } else {
  if (vars->turn_side<0) vars->turn_side=-vars->turn_side;
  else if (vec_distance_xy(moby->position,vars->move_goal)<2.0f) {
   change=0;
   distance=vec_distance_xy(vars->aim.position,moby->position);
   if(distance<g_flyer_min_distance) change=1;
   else if(distance>g_flyer_max_distance) change=1;
   if(fast_dec_word_timer((s32 *)&vars->turn_side)) {
    change=1;
    vars->turn_side=((s32)(FloatToInt(math_interpolate_between_limits(5,15,(f32)g_flyer_interp_min,(f32)g_flyer_interp_max))) * 5 + 2) / 6;
    vars->turn_side+=((s32)(math_random_int_range(0,60)) * 5 + 2) / 6;
   }
   if(change) {
    step=math_random_float_range(10.0f,40.0f)*0.017453294f;
    angle=fast_arc_tan(moby->position[0]-g_hero_l07_state_block.pos[0],moby->position[1]-g_hero_l07_state_block.pos[1]);
    if(fast_subtract_rotations(angle,g_hero_l07_state_block.angle)*step>0.0f) step=-step;
    angle=FastAddRotations(g_hero_l07_state_block.angle,step);
    vars->move_goal[0]=FastCos(angle)*g_flyer_l07_speed;
    vars->move_goal[1]=FastSin(angle)*g_flyer_l07_speed;
    vars->move_goal[2]=0.0f;
    FastVecAdd(vars->move_goal,vars->move_goal,vars->aim.position);
   }
  }
  vars->hover_phase=FastAddRotations(vars->hover_phase,g_flyer_turn_rate*0.0003490659f);
  angle=FastSin(vars->hover_phase);
  vars->move_goal[2]=g_shooter_mount_table[vars->mount_index].value+g_flyer_height_offset+g_flyer_height_angle_scale*angle;
 }
}
