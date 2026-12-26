#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct AranosPrisonSwingVars {
    /* 0x00 */ u8 pad_00[0x5C];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ u8 pad_60[0x10];
    /* 0x70 */ f32 unk_70[4];
    /* 0x80 */ f32 angle;
    /* 0x84 */ f32 unk_84;
} AranosPrisonSwingVars;

/* func_L14_003CB258: a three-state moby update (spawn and link a 0xF4D moby, wait for the
   animation, then swing through a bounded angle with restitution). Its tuning floats are
   read through $gp, and its switch table and float constants are this unit's .rodata. */
extern void moby_set_state(void *, int, int);
extern void moby_init_child_from_parent(void *, void *);
extern int flag_set_first_pending(void *);
extern int flag_is_third_pending_set(void *);
extern void moby_set_flag_bit(void *, int);
extern void mat_combine_and_store(void *, void *, void *, void *);
extern void lift_clamp_group_riders_wide(void *);
extern void UpdateLaunchVolume(void *);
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
/* Updates a swinging object: state 0 sets it up and spawns a moby of class 3917, state 1 waits
   to be triggered, and state 2 lets it swing down, bouncing with restitution between 0 and the
   maximum angle until it settles back into state 1. */
void swing_update(Moby *self) {
 AranosPrisonSwingVars *vars = self->pvars;
 Moby *child;
 float max_angle,acceleration,velocity,angle,restitution;
 switch ((unsigned char)(s8)self->state) {
 case 0:
  moby_set_state(self,1,-1);
  vars->unk_5C |= 1;
  qcopy(vars->unk_70,self->position);
  vars->unk_70[2] += g_swing_offset;
  child=CreateMoby(0xF4D /* moby class 3917 */);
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
  if(flag_set_first_pending(self))mat_combine_and_store((char *)vars+0x20,g_identity_l14_matrix,self->rot,self->rot);
  if(g_hero.ground_moby==self)lift_clamp_group_riders_wide(self);
  if(flag_is_third_pending_set(self)) {
   moby_set_state(self,2,-1);
   moby_set_flag_bit(self,0);
   UpdateLaunchVolume(self);
  }
  break;
 case 2:
  if(flag_set_first_pending(self))vars->unk_84=g_swing_start_angle*0.0002908882452175021f;
  acceleration=g_swing_angle_speed*4.848137450608192e-06f;
  velocity=vars->unk_84-acceleration;
  max_angle=g_swing_max_angle*0.01745329424738884f;
  angle=vars->angle;
  angle+=velocity;
  vars->unk_84=velocity;
  vars->angle=angle;
  if(vars->angle>max_angle) {
   restitution=g_swing_restitution;
   vars->angle=max_angle;
   vars->unk_84*=restitution;
   PlayMobySound(0,0,self);
  } else if(vars->angle<0.0f) {
   restitution=g_swing_restitution;
   vars->angle=0.0f;
   vars->unk_84*=restitution;
   PlayMobySound(0,0,self);
   if(vars->unk_84<=g_swing_stop_angle*0.0002908882452175021f)moby_set_state(self,1,-1);
  }
  g_swing_id=-1;
  swing_apply_to_object(self);
  break;
 }
}
