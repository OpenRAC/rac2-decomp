#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
/* UpdateOozlaTiltingLift_pal, the PAL copy of UpdateOozlaTiltingLift: the same C, with 50 Hz timestep and angle constants. */
#include "structs/hero.h"
#include "structs/vector.h"

extern f32 level_get_water_height_pal(void);
extern f32 g_muckdweller_ease_offset __attribute__((sda));
extern f32 g_muckdweller_back_speed __attribute__((sda));
extern f32 g_muckdweller_forward_speed __attribute__((sda));
extern f32 g_muckdweller_scale_param __attribute__((sda));
extern f32 g_muckdweller_angle_x_degrees __attribute__((sda));
extern f32 g_muckdweller_angle_y_degrees __attribute__((sda));
extern f32 g_muckdweller_tilt_gain __attribute__((sda));
extern f32 g_muckdweller_side_gain __attribute__((sda));
extern f32 g_muckdweller_approach_accel_a __attribute__((sda));
extern f32 g_muckdweller_approach_accel_b __attribute__((sda));
extern f32 g_muckdweller_approach_accel_c __attribute__((sda));
extern f32 g_muckdweller_settle_accel_a __attribute__((sda));
extern f32 g_muckdweller_settle_accel_b __attribute__((sda));
extern f32 g_muckdweller_settle_accel_c __attribute__((sda));
typedef struct {
 u8 pad0[0x60];
 f32 field60;
 f32 field64;
 f32 field68;
 f32 field6C;
 u8 pad70[0x8];
 f32 field78;
 f32 field7C;
 f32 field80;
 f32 field84;
 u8 pad88[0x18];
 s32 fieldA0;
 u8 padA4[0x8];
 f32 fieldAC;
} OozlaTiltingLiftState;
typedef struct {
 u8 pad0[0x10]; f32 position[4];
 u8 state; u8 slot; u8 pad22[2];
 struct ObjectClass { u8 pad0[0x10]; s32 flags; } *classData;
 u8 pad28[4]; f32 field2C;
 u8 pad30; u8 field31; u8 pad32[2]; u16 flags34;
 u8 pad36[0xD]; u8 animation;
 u8 pad44[0x24]; OozlaTiltingLiftState *stateData;
 u8 pad6C[0xC]; u32 color;
 u8 pad7C[0x1C]; s32 collisionFlags;
 u8 pad9C[0x24]; f32 matrix[12]; f32 rotation[4];
} OozlaTiltingLiftObject;
/* Tilting lift: initializes its height range, moves while the hero rides it,
 * and tilts toward the hero's offset projected on the object's axes. */
void UpdateOozlaTiltingLift_pal(OozlaTiltingLiftObject *obj) {
 f32 oldpos[4] __attribute__((aligned(16)));
 f32 oldrot[4] __attribute__((aligned(16)));
 f32 delta[4] __attribute__((aligned(16)));
 f32 local[4] __attribute__((aligned(16)));
 f32 oldstate[4] __attribute__((aligned(16)));
 f32 current[4] __attribute__((aligned(16)));
 f32 out[4] __attribute__((aligned(16)));
 OozlaTiltingLiftState *p;
 f32 height0, height1, height2, x, y, speed, scaledX;
 f32 timestep;
 s32 trigger;
 if(!moby_is_in_selected_zone(obj->position)) return;
 p=obj->stateData;
 qcopy(oldpos,obj->position);
 qcopy(oldrot,obj->rotation);
 switch(obj->state) {
 case 0:
  height0=level_get_water_height_pal();
  *(s32 *)((u8 *)p+0xAC)=0;
  if(height0>100.0f) {
   p->field78=math_random_angle();
   p->field7C=math_random_angle();
   p->field6C=obj->position[2]-height0;
   p->field60=p->field6C;
   p->field64=p->field6C-g_muckdweller_ease_offset;
   p->field68=0;
   qcopy((u8 *)p+0x80,obj->rotation);
   qzero((u8 *)p+0x90);
   if(!p->fieldA0) moby_set_state(obj,2,-1);
   else moby_set_state(obj,1,-1);
  }
  break;
 case 1:
  height1=level_get_water_height_pal();
  trigger=0;
  if(g_hero.state.control_mode==HERO_MODE_QUICKSAND && p->field68<0.0f &&
     g_hero.motion.pos[2]>obj->position[2]-0.2f &&
     obj->position[2]<height1+0.1f) trigger=1;
  if((g_hero.ground_moby==obj && !g_hero.air_frames) || trigger) {
   if(trigger) obj->collisionFlags=0;
   else obj->collisionFlags=obj->classData->flags;
   x=math_ease_out_quad((p->field6C-p->field64)/g_muckdweller_ease_offset);
   timestep=PAL_SPEED(PER_SEC(1));
   p->field68=-(g_muckdweller_back_speed*timestep)*x;
  } else {
   obj->collisionFlags=obj->classData->flags;
   x=math_ease_out_quad((g_muckdweller_ease_offset-(p->field6C-p->field64))/g_muckdweller_ease_offset);
   timestep=PAL_SPEED(PER_SEC(1));
   p->field68=g_muckdweller_forward_speed*(x*timestep);
  }
  p->field6C+=p->field68;
  obj->position[2]=height1+p->field6C;
  moby_wobble(obj,(u8 *)p+0x78,(u8 *)p+0x7C,g_muckdweller_scale_param,g_muckdweller_angle_x_degrees*PAL_SPEED(DEG_PER_SEC(1)),g_muckdweller_angle_y_degrees*PAL_SPEED(DEG_PER_SEC(1)));
  FastVecSub(delta,obj->position,oldpos);
  moby_ride_from_poses((u8 *)p+0x20,delta,oldrot,obj->rotation);
  break;
 case 2:
  if(obj->field31) {
   p->fieldAC=FastAddRotations(p->fieldAC,PAL_SPEED(PER_SEC(DEG(180))));
   obj->color=FastTweenColor(0xFFEEFC0E,0xF03B4004,FastSin(p->fieldAC)*0.5f+0.5f);
  }
  height2=level_get_water_height_pal();
  if(!g_hero.air_frames && g_hero.ground_moby==obj) {
   FastVecSub(local,g_hero.motion.pos,obj->position);
   x=FastVecDot(local,obj->matrix);
   y=-g_muckdweller_tilt_gain * FastVecDot(local,obj->matrix+4);
   scaledX=g_muckdweller_side_gain*x;
   vec_copy(oldstate, (u8 *)p+0x80);
   vec_copy(current, obj->position);
   math_approach_with_velocity((u8 *)p+0x80,y,(u8 *)p+0x90,g_muckdweller_approach_accel_a*1.44f,g_muckdweller_approach_accel_b*1.44f,g_muckdweller_approach_accel_c*1.2f,0);
   math_approach_with_velocity((u8 *)p+0x84,scaledX,(u8 *)p+0x94,g_muckdweller_approach_accel_a*1.44f,g_muckdweller_approach_accel_b*1.44f,g_muckdweller_approach_accel_c*1.2f,0);
   mat_transform_offset_two_matrices(g_hero.motion.pos,out,obj->position,oldstate,(u8 *)p+0x80);
  } else {
   math_approach_with_velocity((u8 *)p+0x80,0.0f,(u8 *)p+0x90,g_muckdweller_settle_accel_a*1.44f,g_muckdweller_settle_accel_b*1.44f,g_muckdweller_settle_accel_c*1.2f,0);
   math_approach_with_velocity((u8 *)p+0x84,0.0f,(u8 *)p+0x94,g_muckdweller_settle_accel_a*1.44f,g_muckdweller_settle_accel_b*1.44f,g_muckdweller_settle_accel_c*1.2f,0);
  }
  obj->position[2]=height2+p->field6C;
  moby_wobble(obj,(u8 *)p+0x78,(u8 *)p+0x7C,g_muckdweller_scale_param,g_muckdweller_angle_x_degrees*PAL_SPEED(DEG_PER_SEC(1)),g_muckdweller_angle_y_degrees*PAL_SPEED(DEG_PER_SEC(1)));
  obj->rotation[0]=FastAddRotations(p->field80,obj->rotation[0]);
  obj->rotation[1]=FastAddRotations(p->field84,obj->rotation[1]);
  FastVecSub(delta,obj->position,oldpos);
  moby_ride_from_poses((u8 *)p+0x20,delta,oldrot,obj->rotation);
  break;
 }
}
