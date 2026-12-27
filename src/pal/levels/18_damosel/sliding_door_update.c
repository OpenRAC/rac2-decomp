#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "vector_math.h"

#include "pvars/sliding_door4526.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern int g_level_frame_count_l18[] __attribute__((sda));
extern Moby *g_moby_pool_start_l18;
extern int door_check_open_condition(u8 *,u8 *);
extern int door_check_close_condition(u8 *,u8 *);

/* Slides the object along a straight line in one of two directions, switching direction when a trigger fires or the hero's presence changes. (PAL: 50 Hz timings) */
void sliding_door_update_l18_pal(Moby *moby) {
 SlidingDoor4526Vars *vars=moby->pvars;
 switch(moby->state) {
 case 0:
  qcopy(vars->home,moby->position);
  vars->total_frames=(int)(vars->distance/(vars->speed*PAL_SPEED(PER_SEC(1))));
  vec_scale_to_length(vars->step,vars->direction,vars->distance/(float)vars->total_frames);
  moby_set_state(moby,1,-1);
  vars->frames_open=0; vars->is_open=0;
  break;
 case 1:
  if(vars->frames_open>=2) {
   FastVecSub(moby->position,moby->position,vars->step);
   vars->frames_open--;
  } else if(vars->frames_open>0) {
   qcopy_nc(moby->position,vars->home); vars->frames_open--;
  }
  if(!(g_level_frame_count_l18[0]&15)) {
   if(door_check_open_condition(moby,vars->linked_moby!=-1?g_moby_pool_start_l18[vars->linked_moby].position:g_hero.motion.pos))
    moby_set_state(moby,2,-1);
  }
  if(moby_is_switched_on(moby)) { moby->state_flags&=~MOBY_SWITCHED_ON; moby_set_state(moby,2,-1); }
  break;
 case 2:
  if(vars->frames_open<vars->total_frames) {
   FastVecAdd(moby->position,moby->position,vars->step); vars->frames_open++;
  }
  if(!(g_level_frame_count_l18[0]&15)) {
   if(door_check_close_condition(moby,vars->linked_moby!=-1?g_moby_pool_start_l18[vars->linked_moby].position:g_hero.motion.pos))
    moby_set_state(moby,1,-1);
  }
  if(moby_is_switched_on(moby)) { moby->state_flags&=~MOBY_SWITCHED_ON; moby_set_state(moby,1,-1); }
  break;
 }
 if(moby->state_time<=0xfffe) ++moby->state_time;
}
