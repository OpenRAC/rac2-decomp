#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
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
extern char *g_platform_actor_ref NOT_SDA;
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
 char *vars = self->pvars;
 Moby *child;
 float max_angle,delta,velocity,position,restitution;
 switch ((unsigned char)(s8)self->state) {
 case 0:
  moby_set_state(self,1,-1);
  *(int *)(vars+0x5C) |= 1;
  qcopy(vars+0x70,self->position);
  *(float *)(vars+0x78) += g_swing_offset;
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
  if(flag_set_first_pending(self))mat_combine_and_store(vars+0x20,g_identity_l14_matrix,self->rot,self->rot);
  if(g_platform_actor_ref==self)lift_clamp_group_riders_wide_pal(self);
  if(flag_is_third_pending_set(self)) {
   moby_set_state(self,2,-1);
   moby_set_flag_bit(self,0);
   UpdateLaunchVolume_pal(self);
  }
  break;
 case 2:
  if(flag_set_first_pending(self))*(float *)(vars+0x84)=g_swing_start_angle*0.0003490659f;
  delta=g_swing_angle_speed*6.981318e-06f;
  velocity=*(float *)(vars+0x84)-delta;
  max_angle=g_swing_max_angle*0.01745329424738884f;
  position=*(float *)(vars+0x80);
  position+=velocity;
  *(float *)(vars+0x84)=velocity;
  *(float *)(vars+0x80)=position;
  if(*(float *)(vars+0x80)>max_angle) {
   restitution=g_swing_restitution;
   *(float *)(vars+0x80)=max_angle;
   *(float *)(vars+0x84)*=restitution;
   PlayMobySound(0,0,self);
  } else if(*(float *)(vars+0x80)<0.0f) {
   restitution=g_swing_restitution;
   *(float *)(vars+0x80)=0.0f;
   *(float *)(vars+0x84)*=restitution;
   PlayMobySound(0,0,self);
   if(*(float *)(vars+0x84)<=g_swing_stop_angle*0.0003490659f)moby_set_state(self,1,-1);
  }
  g_swing_id=-1;
  swing_apply_to_object(self);
  break;
 }
}
