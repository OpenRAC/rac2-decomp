#include "common.h"
#include "units.h"
#include "pvars/siberius_boss.h"
#include "structs/moby.h"
#include "game/math.h"
#include "vector_math.h"
#include "globals/shooter_mount_entry.h"
#include "structs/camera.h"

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
extern CameraSystem g_camera_l07_state;
extern ShooterMountEntry *g_shooter_mount_table;
/* Works out where a flying enemy should drift next. In one mode it follows its parent; in the other it picks a new circling direction around the player every so often and bobs up and down. */
void flyer_steer(Moby *moby)
{
 f32 offset[4];
 SiberiusBossVars *vars=moby->pvars;
 s32 needs_new_heading;
 f32 distance,angle,turn_step;
 if (!moby->behavior) {
  FastVecSub(offset,vars->aim.position,vars->target->position);
  vec_transform_by_object_or_given((void *)vars->target,offset,offset,0);
  if (vars->tier) ApproachValue(vars->move_goal,offset[0]-g_flyer_offset_range,1.0f/6.0f);
  else ApproachValue(vars->move_goal,offset[0]+g_flyer_offset_range,1.0f/6.0f);
  if (vars->move_goal[0]>g_flyer_velocity_max) vars->move_goal[0]=g_flyer_velocity_max;
  else if (vars->move_goal[0]<g_boss_move_tier_table) vars->move_goal[0]=g_boss_move_tier_table;
  ApproachValue(&vars->move_goal[1],offset[1],1.0f/6.0f);
  if (vars->move_goal[1]>5.0f) vars->move_goal[1]=5.0f;
  else if (vars->move_goal[1]<-5.0f) vars->move_goal[1]=-5.0f;
 } else {
  if (vars->turn_side<0) vars->turn_side=-vars->turn_side;
  else if (vec_distance_xy(moby->position,vars->move_goal)<2.0f) {
   needs_new_heading=0;
   distance=vec_distance_xy(vars->aim.position,moby->position);
   if(distance<g_flyer_min_distance) needs_new_heading=1;
   else if(distance>g_flyer_max_distance) needs_new_heading=1;
   if(fast_dec_word_timer((s32 *)&vars->turn_side)) {
    needs_new_heading=1;
    vars->turn_side=FloatToInt(math_interpolate_between_limits(5,15,(f32)g_flyer_interp_min,(f32)g_flyer_interp_max));
    vars->turn_side+=math_random_int_range(0,60);
   }
   if(needs_new_heading) {
    turn_step=math_random_float_range(10.0f,40.0f)*DEG(1);
    angle=fast_arc_tan(moby->position[0]-g_camera_l07_state.pos[0],moby->position[1]-g_camera_l07_state.pos[1]);
    if(fast_subtract_rotations(angle,g_camera_l07_state.rot[2])*turn_step>0.0f) turn_step=-turn_step;
    angle=FastAddRotations(g_camera_l07_state.rot[2],turn_step);
    vars->move_goal[0]=FastCos(angle)*g_flyer_l07_speed;
    vars->move_goal[1]=FastSin(angle)*g_flyer_l07_speed;
    vars->move_goal[2]=0.0f;
    FastVecAdd(vars->move_goal,vars->move_goal,vars->aim.position);
   }
  }
  vars->hover_phase=FastAddRotations(vars->hover_phase,g_flyer_turn_rate*DEG_PER_SEC(1));
  angle=FastSin(vars->hover_phase);
  vars->move_goal[2]=g_shooter_mount_table[vars->mount_index].z+g_flyer_height_offset+g_flyer_height_angle_scale*angle;
 }
}
