#include "common.h"
#include "units.h"
#include "enums/level.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"
#include "vector_math.h"
#include "globals/d_l00001b8c801.h"

extern DL00001b8c801 D_L00_001B8C80_1;
/* Bank order as the callers set it up: the object pointer travels in a0 either way. */
extern float math_step_spring_damper_stored(float, float, char *, float, float, float);
extern f32 ApproachValue(char *,float,float);
extern int FastDecTimer(char *);
extern int g_current_map_index MACRO_ADDR;
extern short *g_moby_group_lists_l00[];
extern Moby *g_moby_pool_start_l00 MACRO_ADDR;
/* Updates the swingshot camera each frame. It turns towards the nearest swingshot node the hero is facing, then places the camera behind the hero. */
void cam_swingshot_update(Camera *camera)
{
 char out[16] __attribute__((aligned(16)));
 char diff[16] __attribute__((aligned(16)));
 char unit[16] __attribute__((aligned(16)));
 float axis[4] __attribute__((aligned(16)));
 TargetCameraState *vars=camera->state_buf;
 char *cfg=&vars->distance;
 TargetCameraFollow *part=&vars->follow;
 char *angle=&vars->yaw;
 Moby *swing;
 Moby *best_node;
 char *turn;
 Moby *node;
 float height,dist,aim_dot,score,closest;
 short *list;
 if(g_hero.swing_target_moby && g_hero.state.current==HERO_STATE_GRAPPLE_SWING) {
  float aim_dot=g_hero.swing_target_moby->position[2]-g_hero.motion.pos[2];
  if(aim_dot>g_hero.swing_rest_length) aim_dot=g_hero.swing_rest_length;
  else if(aim_dot<0.0f) aim_dot=0.0f;
  aim_dot/=g_hero.swing_rest_length;
  height=aim_dot+3.65f; dist=aim_dot+aim_dot;
 } else {height=4.64f;dist=2.0f;}
 ApproachValue(*(char **)(D_L00_001B8C80_1.follow+0x70)+0xA0,height,PER_SEC(8));
 ApproachValue(*(char **)(D_L00_001B8C80_1.follow+0x70)+0xB0,dist,PER_SEC(4));
 ApproachValue(*(char **)(D_L00_001B8C80_1.follow+0x70)+0x8C,dist-0.5f,PER_SEC(8));
 if(g_hero.state.current==HERO_STATE_GRAPPLE_SWING) {
  if((g_current_map_index!=LEVEL_ARANOS_PRISON && g_current_map_index!=LEVEL_SIBERIUS && g_current_map_index!=LEVEL_DOBBO) || (g_hero.swing_target_moby && g_hero.swing_target_moby->group==255)) {
   *(float *)angle=math_step_spring_damper_stored(*(float *)angle,g_hero.motion.rot[2],angle+4,0.00125f,0.175f,0.0f);
  } else {
   turn=angle+4; best_node=0; closest=1000.0f;
   swing=g_hero.swing_target_moby;
   list=g_moby_group_lists_l00[swing->group];
   if(list) do {
    node=&g_moby_pool_start_l00[*list&0x7FFF];
    if(node!=swing && (*(short *)(&node->oclass)==MOBY_CLASS_SWINGSHOT_NODE_2 || *(short *)(&node->oclass)==MOBY_CLASS_SWINGSHOT_NODE)) {
     FastVecSub(diff,node->position,swing->position);
     vec_scale_to_length(unit,diff,1.0f);
     axis[0]=FastCos(g_hero.motion.rot[2]);
     axis[1]=FastSin(g_hero.motion.rot[2]);axis[2]=0.0f;
     aim_dot=FastVecDot(unit,axis);
     if(aim_dot>0.0f) {score=FastVecLength(diff)-aim_dot*10.0f;if(score<closest){best_node=node;closest=score;}}
    }
   } while(*list++>=0);
   if(best_node) {
    FastVecSub(diff,best_node->position,swing->position);
    *(float *)angle=math_step_spring_damper_stored(*(float *)angle,fast_arc_tan(*(float *)diff,*(float *)(diff+4)),turn,0.00125f,0.175f,0.0f);
   } else if(part->use_hero_moby_yaw==1)
    *(float *)angle=math_step_spring_damper_stored(*(float *)angle,part->hero_moby->rot[2],turn,0.00125f,0.175f,0.0f);
   else
    *(float *)angle=math_step_spring_damper_stored(*(float *)angle,g_hero.motion.rot[2],turn,0.00125f,0.175f,0.0f);
  }
 } else if(g_hero.state.current==HERO_STATE_GRAPPLE_PULL) {
  if(part->use_hero_moby_yaw==1)
   *(float *)angle=math_step_spring_damper_stored(*(float *)angle,part->hero_moby->rot[2],angle+4,0.00125f,0.175f,0.0f);
  else
   *(float *)angle=math_step_spring_damper_stored(*(float *)angle,g_hero.motion.rot[2],angle+4,0.00125f,0.175f,0.0f);
 }
 part->dir[0]=FastCos(*(float *)angle);
 part->dir[1]=FastSin(*(float *)angle);
 part->dir[2]=0.0f;part->dir[3]=part->dir[2];
 vec_scale_to_length(out,part->dir,-*(float *)cfg);
 *(float *)(out+8)+=*(float *)(cfg+0x10);
 FastVecAdd(out,out,g_hero.motion.pos);
 if(FastDecTimer(&vars->unk_1E)) {qcopy(camera->pos,out);} else {qcopy(camera->pos,out);}
}
