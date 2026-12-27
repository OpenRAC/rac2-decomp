#include "common.h"
#include "structs/vector.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/audio.h"

#include "moby_classes.h"
#include "pvars/aranos_prison_swing.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern void lift_clamp_group_riders_wide_pal(void *);
extern void UpdateLaunchVolume_pal(void *);
extern void swing_apply_to_object(void *);
extern unsigned short g_swing_id NOT_SDA;
extern Vec4 g_zero_vector_l14 __attribute__((sda));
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
 float max_angle,acceleration,velocity,position,restitution;
 switch ((unsigned char)(s8)self->state) {
 case 0:
  moby_set_state(self,1,-1);
  vars->ride.flags |= 1;
  qcopy(vars->position,self->position);
  vars->position[2] += g_swing_offset;
  child=CreateMoby(MOBY_CLASS_SWING);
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
  if(flag_set_first_pending(self))moby_ride_from_poses(&vars->ride,&g_zero_vector_l14,self->rot,self->rot);
  if(g_hero.ground_moby==self)lift_clamp_group_riders_wide_pal(self);
  if(flag_is_third_pending_set(self)) {
   moby_set_state(self,2,-1);
   moby_set_flag_bit(self,0);
   UpdateLaunchVolume_pal(self);
  }
  break;
 case 2:
  if(flag_set_first_pending(self))vars->swing_angle=g_swing_start_angle*PAL_SPEED(DEG_PER_SEC(1));
  acceleration=g_swing_angle_speed*PAL_ACCEL(DEG_PER_SEC_SQ(1));
  velocity=vars->swing_angle-acceleration;
  max_angle=g_swing_max_angle*DEG(1);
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
   if(vars->swing_angle<=g_swing_stop_angle*PAL_SPEED(DEG_PER_SEC(1)))moby_set_state(self,1,-1);
  }
  g_swing_id=-1;
  swing_apply_to_object(self);
  break;
 }
}
