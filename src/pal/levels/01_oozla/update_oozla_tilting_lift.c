#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
/* UpdateOozlaTiltingLift_pal, the PAL copy of UpdateOozlaTiltingLift: the same C, with 50 Hz timestep and angle constants. */
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/moby_blocks.h"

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
typedef struct OozlaTiltingLiftVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ MobyRide ride;
    /* 0x60 */ f32 top; /* heights above the water */
    /* 0x64 */ f32 bottom;
    /* 0x68 */ f32 speed;
    /* 0x6C */ f32 height; /* now */
    /* 0x70 */ u8 pad_70[0x8];
    /* 0x78 */ f32 wobble_x;
    /* 0x7C */ f32 wobble_y;
    /* 0x80 */ f32 tilt[4];
    /* 0x90 */ f32 tilt_speed[4];
    /* 0xA0 */ s32 sinks; /* under the hero; 0: it tilts */
    /* 0xA4 */ u8 pad_A4[0x8];
    /* 0xAC */ f32 glow_phase;
} OozlaTiltingLiftVars;
/* Tilting lift: initializes its height range, moves while the hero rides it,
 * and tilts toward the hero's offset projected on the object's axes. */
void UpdateOozlaTiltingLift_pal(Moby *obj) {
 f32 oldpos[4] __attribute__((aligned(16)));
 f32 oldrot[4] __attribute__((aligned(16)));
 f32 delta[4] __attribute__((aligned(16)));
 f32 local[4] __attribute__((aligned(16)));
 f32 oldstate[4] __attribute__((aligned(16)));
 f32 current[4] __attribute__((aligned(16)));
 f32 out[4] __attribute__((aligned(16)));
 OozlaTiltingLiftVars *p;
 f32 height0, height1, height2, x, y, speed, scaledX;
 f32 timestep;
 s32 trigger;
 if(!moby_is_in_selected_zone(obj->position)) return;
 p=obj->pvars;
 qcopy(oldpos,obj->position);
 qcopy(oldrot,obj->rot);
 switch(obj->state) {
 case 0:
  height0=level_get_water_height_pal();
  p->glow_phase=0;
  if(height0>100.0f) {
   p->wobble_x=math_random_angle();
   p->wobble_y=math_random_angle();
   p->height=obj->position[2]-height0;
   p->top=p->height;
   p->bottom=p->height-g_muckdweller_ease_offset;
   p->speed=0;
   qcopy(p->tilt,obj->rot);
   qzero(p->tilt_speed);
   if(!p->sinks) moby_set_state(obj,2,-1);
   else moby_set_state(obj,1,-1);
  }
  break;
 case 1:
  height1=level_get_water_height_pal();
  trigger=0;
  if(g_hero.state.control_mode==HERO_MODE_QUICKSAND && p->speed<0.0f &&
     g_hero.motion.pos[2]>obj->position[2]-0.2f &&
     obj->position[2]<height1+0.1f) trigger=1;
  if((g_hero.ground_moby==obj && !g_hero.air_frames) || trigger) {
   if(trigger) obj->collision=0;
   else obj->collision=obj->pclass->collision;
   x=math_ease_out_quad((p->height-p->bottom)/g_muckdweller_ease_offset);
   timestep=PAL_SPEED(PER_SEC(1));
   p->speed=-(g_muckdweller_back_speed*timestep)*x;
  } else {
   obj->collision=obj->pclass->collision;
   x=math_ease_out_quad((g_muckdweller_ease_offset-(p->height-p->bottom))/g_muckdweller_ease_offset);
   timestep=PAL_SPEED(PER_SEC(1));
   p->speed=g_muckdweller_forward_speed*(x*timestep);
  }
  p->height+=p->speed;
  obj->position[2]=height1+p->height;
  moby_wobble(obj,&p->wobble_x,&p->wobble_y,g_muckdweller_scale_param,g_muckdweller_angle_x_degrees*PAL_SPEED(DEG_PER_SEC(1)),g_muckdweller_angle_y_degrees*PAL_SPEED(DEG_PER_SEC(1)));
  FastVecSub(delta,obj->position,oldpos);
  moby_ride_from_poses(&p->ride,delta,oldrot,obj->rot);
  break;
 case 2:
  if(obj->in_view) {
   p->glow_phase=FastAddRotations(p->glow_phase,PAL_SPEED(PER_SEC(DEG(180))));
   obj->glow_color=FastTweenColor(0xFFEEFC0E,0xF03B4004,FastSin(p->glow_phase)*0.5f+0.5f);
  }
  height2=level_get_water_height_pal();
  if(!g_hero.air_frames && g_hero.ground_moby==obj) {
   FastVecSub(local,g_hero.motion.pos,obj->position);
   x=FastVecDot(local,obj->rot_rows);
   y=-g_muckdweller_tilt_gain * FastVecDot(local,obj->rot_rows[1]);
   scaledX=g_muckdweller_side_gain*x;
   vec_copy(oldstate, p->tilt);
   vec_copy(current, obj->position);
   math_approach_with_velocity(p->tilt,y,p->tilt_speed,g_muckdweller_approach_accel_a*1.44f,g_muckdweller_approach_accel_b*1.44f,g_muckdweller_approach_accel_c*1.2f,0);
   math_approach_with_velocity(&p->tilt[1],scaledX,&p->tilt_speed[1],g_muckdweller_approach_accel_a*1.44f,g_muckdweller_approach_accel_b*1.44f,g_muckdweller_approach_accel_c*1.2f,0);
   mat_transform_offset_two_matrices(g_hero.motion.pos,out,obj->position,oldstate,p->tilt);
  } else {
   math_approach_with_velocity(p->tilt,0.0f,p->tilt_speed,g_muckdweller_settle_accel_a*1.44f,g_muckdweller_settle_accel_b*1.44f,g_muckdweller_settle_accel_c*1.2f,0);
   math_approach_with_velocity(&p->tilt[1],0.0f,&p->tilt_speed[1],g_muckdweller_settle_accel_a*1.44f,g_muckdweller_settle_accel_b*1.44f,g_muckdweller_settle_accel_c*1.2f,0);
  }
  obj->position[2]=height2+p->height;
  moby_wobble(obj,&p->wobble_x,&p->wobble_y,g_muckdweller_scale_param,g_muckdweller_angle_x_degrees*PAL_SPEED(DEG_PER_SEC(1)),g_muckdweller_angle_y_degrees*PAL_SPEED(DEG_PER_SEC(1)));
  obj->rot[0]=FastAddRotations(p->tilt[0],obj->rot[0]);
  obj->rot[1]=FastAddRotations(p->tilt[1],obj->rot[1]);
  FastVecSub(delta,obj->position,oldpos);
  moby_ride_from_poses(&p->ride,delta,oldrot,obj->rot);
  break;
 }
}
