#include "include_asm.h"

#include "common.h"
#include "pvars/sliding_door4526.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern int g_frame_l18_counter[] __attribute__((sda));
extern u8 *g_moby_l18_table;
extern void vec_scale_to_length(void *,void *,float);
extern void FastVecSub(void *,void *,void *);
extern void FastVecAdd(void *,void *,void *);
extern void moby_set_state(void *,int,int);
extern int flag_is_third_pending_set(void *);
extern int door_check_open_condition(u8 *,u8 *);
extern int door_check_close_condition(u8 *,u8 *);

/* Slides the object along a straight line in one of two directions, switching direction when a trigger fires or the hero's presence changes. (PAL: 50 Hz timings) */
void sliding_l18_door_update_pal(Moby *moby) {
 SlidingDoor4526Vars *state=moby->pvars;
 switch(moby->state) {
 case 0:
  qcopy(state->home,moby->position);
  state->total_frames=(int)(state->distance/(state->speed*0.020000001f));
  vec_scale_to_length(state->step,state->direction,state->distance/(float)state->total_frames);
  moby_set_state(moby,1,-1);
  state->frames_open=0; state->is_open=0;
  break;
 case 1:
  if(state->frames_open>=2) {
   FastVecSub(moby->position,moby->position,state->step);
   state->frames_open--;
  } else if(state->frames_open>0) {
   qcopy_nc(moby->position,state->home); state->frames_open--;
  }
  if(!(g_frame_l18_counter[0]&15)) {
   if(door_check_open_condition(moby,state->linked_moby!=-1?g_moby_l18_table+(state->linked_moby<<8)+0x10:&g_hero.motion))
    moby_set_state(moby,2,-1);
  }
  if(flag_is_third_pending_set(moby)) { moby->pending_flags&=0xfb; moby_set_state(moby,2,-1); }
  break;
 case 2:
  if(state->frames_open<state->total_frames) {
   FastVecAdd(moby->position,moby->position,state->step); state->frames_open++;
  }
  if(!(g_frame_l18_counter[0]&15)) {
   if(door_check_close_condition(moby,state->linked_moby!=-1?g_moby_l18_table+(state->linked_moby<<8)+0x10:&g_hero.motion))
    moby_set_state(moby,1,-1);
  }
  if(flag_is_third_pending_set(moby)) { moby->pending_flags&=0xfb; moby_set_state(moby,1,-1); }
  break;
 }
 if(moby->state_time<=0xfffe) ++moby->state_time;
}
