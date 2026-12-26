#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"

typedef struct CameraGlobals {char pad[0x190];char *follow;} CameraGlobals;
extern CameraGlobals D_L00_001B8C80_1;
/* Bank order as the callers set it up: the object pointer travels in a0 either way. */
extern float math_step_spring_damper_stored(float, float, char *, float, float, float);
extern void func_00282CC0_4(char *, char *, char *);
extern f32 ApproachValue(char *,float,float);
extern void FastVecSub(char *,char *,char *);
extern void vec_scale_to_length(char *,char *,float);
extern float FastCos(float);
extern float FastSin(float);
extern float FastVecDot(char *,char *);
extern float FastVecLength(char *);
extern float fast_arc_tan(float,float);
extern int FastDecTimer(char *);
extern int g_current_map_index MACRO_ADDR;
extern short *g_turn_state_table[];
extern char *g_moby_array_base MACRO_ADDR;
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
 char *swing,*best_node,*node,*turn;
 float height,dist,aim_dot,score,closest;
 short *list;
 if(g_hero.swing_target_moby && g_hero.state.current==HERO_STATE_GRAPPLE_SWING) {
  float aim_dot=g_hero.swing_target_moby->position[2]-g_hero.motion.pos[2];
  if(aim_dot>g_hero.swing_rest_length) aim_dot=g_hero.swing_rest_length;
  else if(aim_dot<0.0f) aim_dot=0.0f;
  aim_dot/=g_hero.swing_rest_length;
  height=aim_dot+3.65f; dist=aim_dot+aim_dot;
 } else {height=4.64f;dist=2.0f;}
 ApproachValue(*(char **)(D_L00_001B8C80_1.follow+0x70)+0xA0,height,0.13333334f);
 ApproachValue(*(char **)(D_L00_001B8C80_1.follow+0x70)+0xB0,dist,0.06666667f);
 ApproachValue(*(char **)(D_L00_001B8C80_1.follow+0x70)+0x8C,dist-0.5f,0.13333334f);
 if(g_hero.state.current==HERO_STATE_GRAPPLE_SWING) {
  if((g_current_map_index!=14 && g_current_map_index!=7 && g_current_map_index!=9) || (g_hero.swing_target_moby && g_hero.swing_target_moby->group==255)) {
   *(float *)angle=math_step_spring_damper_stored(*(float *)angle,g_hero.motion.rot[2],angle+4,0.00125f,0.175f,0.0f);
  } else {
   turn=angle+4; best_node=0; closest=1000.0f;
   swing=g_hero.swing_target_moby;
   list=g_turn_state_table[*(unsigned char *)(swing+0x21)];
   if(list) do {
    node=g_moby_array_base+(*list&0x7FFF)*0x100;
    if(node!=swing && (*(short *)(node+0xAA)==MOBY_CLASS_SWINGSHOT_NODE_2 || *(short *)(node+0xAA)==MOBY_CLASS_SWINGSHOT_NODE)) {
     FastVecSub(diff,node+0x10,swing+0x10);
     vec_scale_to_length(unit,diff,1.0f);
     axis[0]=FastCos(g_hero.motion.rot[2]);
     axis[1]=FastSin(g_hero.motion.rot[2]);axis[2]=0.0f;
     aim_dot=FastVecDot(unit,(char *)axis);
     if(aim_dot>0.0f) {score=FastVecLength(diff)-aim_dot*10.0f;if(score<closest){best_node=node;closest=score;}}
    }
   } while(*list++>=0);
   if(best_node) {
    FastVecSub(diff,best_node+0x10,swing+0x10);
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
 func_00282CC0_4(out,out,&g_hero.motion);
 if(FastDecTimer(&vars->unk_1E)) {qcopy(camera->pos,out);} else {qcopy(camera->pos,out);}
}
