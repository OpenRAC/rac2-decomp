#include "include_asm.h"

#include "common.h"
#include "pvars/aranos_prison_swing.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern void moby_set_state(void *, int, int);
extern void moby_init_child_from_parent(void *, void *);
extern int flag_set_first_pending(void *);
extern int flag_is_third_pending_set(void *);
extern void moby_set_flag_bit(void *, int);
extern void mat_combine_and_store(void *, void *, void *, void *);
extern void lift_clamp_group_riders_wide_pal(void *);
extern void UpdateLaunchVolume_pal(void *);
extern void swing_apply_to_object(void *);
extern int PlayMobySound(int, int, void *);
extern unsigned short g_swing_id NOT_SDA;
extern char g_identity_l14_matrix[] __attribute__((sda));
extern float g_swing_angle_speed __attribute__((sda));
extern float g_swing_start_angle __attribute__((sda));
extern float g_swing_restitution __attribute__((sda));
extern float g_swing_max_angle __attribute__((sda));
extern float g_swing_stop_angle __attribute__((sda));
extern float g_swing_offset __attribute__((sda));

/* Swinging platform: starts a child object, then swings back and forth about its pivot, bouncing off both ends with a sound until it rests. */
void swing_update_pal(Moby *self) {
 AranosPrisonSwingVars *vars = self->pvars;
 Moby *child;
 float max_angle,delta,velocity,position,restitution;
 switch ((unsigned char)(s8)self->state) {
 case 0:
  moby_set_state(self,1,-1);
  vars->ride.flags |= 1;
  qcopy(vars->position,self->position);
  vars->position[2] += g_swing_offset;
  child=CreateMoby(0xF4D);
  if(child) {
   unsigned short flags,link;
   moby_init_child_from_parent(child,self);
   flags=child->flags;
   link=(u16)self->draw_dist;
   child->draw_dist=link;
   child->flags=flags|2;
   child->ray_collision=0x80000001;
   child->update_dist=0;
   child->parts_left=0x8001;
   self->ray_collision=6;
  }
  break;
 case 1:
  if(flag_set_first_pending(self))mat_combine_and_store(&vars->ride,g_identity_l14_matrix,self->rot,self->rot);
  if(g_hero.ground_moby==self)lift_clamp_group_riders_wide_pal(self);
  if(flag_is_third_pending_set(self)) {
   moby_set_state(self,2,-1);
   moby_set_flag_bit(self,0);
   UpdateLaunchVolume_pal(self);
  }
  break;
 case 2:
  if(flag_set_first_pending(self))vars->swing_angle=g_swing_start_angle*0.0003490659f;
  delta=g_swing_angle_speed*6.981318e-06f;
  velocity=vars->swing_angle-delta;
  max_angle=g_swing_max_angle*0.01745329424738884f;
  position=vars->angle;
  position+=velocity;
  vars->swing_angle=velocity;
  vars->angle=position;
  if(vars->angle>max_angle) {
   restitution=g_swing_restitution;
   vars->angle=max_angle;
   vars->swing_angle*=restitution;
   PlayMobySound(0,0,self);
  } else if(vars->angle<0.0f) {
   restitution=g_swing_restitution;
   vars->angle=0.0f;
   vars->swing_angle*=restitution;
   PlayMobySound(0,0,self);
   if(vars->swing_angle<=g_swing_stop_angle*0.0003490659f)moby_set_state(self,1,-1);
  }
  g_swing_id=-1;
  swing_apply_to_object(self);
  break;
 }
}
