#include "common.h"
#include "globals/request_queue.h"
#include "units.h"
#include "enums/level.h"
#include "structs/pad.h"
#include "enums/game_mode.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/save.h"

#include "pvars/slim_cognito.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"

extern Moby *g_moby_pool_start_l03[] MACRO_ADDR;
extern Moby *g_moby_record_base_gp SDATA(D_L03_001B2A1C);
extern u8 g_game_flag_table[];
extern int g_current_map_index[] MACRO_ADDR;
extern int g_current_game_mode_l03[] MACRO_ADDR;
extern RequestQueue g_request_queue_l03;
extern CameraSystem g_camera_l03;
extern void level_set_bit_in_flag_table(int,int);
extern float math_approach_target_with_direction_mode(float *,float,float *,int,float,float,float);
extern void moby_start_drop(u8 *,int);
extern int moby_is_at_stored_height(u8 *);

/* Runs the Slim Cognito button that opens a door: it watches the player, plays the camera when pressed, and opens the linked door (USA v2.00). */
void slim_cognito_button_update_us2(Moby *moby) {
 float position[4], angle, delta, interpolated[4];
 SlimCognitoVars *vars=moby->pvars;
 Moby *other;
 u8 *camera_vars, *cam;
 int scene_index;
 switch(moby->state) {
 case 0:
  if (vars->is_pressed) {moby_set_state(moby,3,-1);break;}
  moby_set_state(moby,1,-1);
  {Moby *base=g_moby_pool_start_l03[0]; Moby *child;
  moby->collision=0; moby->flags=(moby->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xefff;
  child=(unsigned char *)&base->bsphere[vars->linked_moby * 64];
  child->collision=0; child->flags=(child->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xefff;}
  break;
 case 1:
  level_set_bit_in_flag_table(g_current_map_index[0],1);
  if (g_hero.state.current!=HERO_STATE_RIDE) {
   if(IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index_04)) {
    TryClaimNotice(1,0x12EB,1);
    if(hero_is_allowed_for_mode(1) && (g_pad_state.pressed&PAD_TRIANGLE)) moby_set_state(moby,2,-1);
   }
   if(!g_game_flag_table[0x8c] && IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index_0C)) {
    scene_index=-1;
    switch(g_current_map_index[0]) {case LEVEL_ENDAKO:scene_index=0x35;break;case LEVEL_TABORA:scene_index=0x5c;break;case LEVEL_BOLDAN:scene_index=0x79;break;}
    if(scene_index!=-1 && req_push_queue(&g_request_queue_l03,scene_index)) {req_launch_queued(&g_request_queue_l03);g_game_flag_table[0x8c]=1;moby_set_state(moby,4,-1);}
   }
  }
  moby->collision=0; moby->flags=(moby->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xefff;
  break;
 case 2:
  if(flag_set_first_pending(moby)) {
   vec_scale_to_length(position,moby->rot_rows,3.0f);FastVecAdd(position,position,moby->position);
   angle=FastAddRotations(moby->rot[2],PI);hero_start_target_state(position,0,angle);
  }
  cam=g_camera_l03.current->state_buf;camera_vars=cam+0x1c0;
  *(int *)(camera_vars+0x10)|=3;
  angle=fast_arc_tan(*(float *)(cam+0x160),*(float *)(cam+0x164));
  interpolated[0]=fast_subtract_rotations(moby->rot[2],angle);
  math_approach_target_with_direction_mode(interpolated,0.0f,&vars->camera_turn,0,DEG_PER_SEC_SQ(200),DEG_PER_SEC_SQ(200),DEG_PER_SEC(200));
  *(float *)(camera_vars+0x1c)=1.0f;*(float *)(camera_vars+0x14)=-vars->camera_turn;
  delta=FastDiffRots(g_camera_l03.rot[2],moby->rot[2]);
  other=&g_moby_pool_start_l03[0][vars->linked_moby];
  if(delta>(PI / 2))moby_start_drop(other,0);
  if(hero_get_target_state_kind()==2 && delta>3.135f && moby_is_at_stored_height(other)) {
   moby_set_state(moby,1,-1);hero_start_loader_state(0);game_mode_begin(GAME_MODE_VENDOR, GAME_MODE_COMES_BACK,moby,0,0);
  } else if((unsigned)(g_hero.state.current-0x62)>=3)moby_set_state(moby,1,-1);
  break;
 case 4:
  {unsigned timer=moby->state_time,old=timer++;
  moby->state_time=timer;
  if(old>20 && !g_current_game_mode_l03[0]) {
   moby_start_drop(&g_moby_pool_start_l03[0][vars->linked_moby],1);game_mode_begin(GAME_MODE_VENDOR, GAME_MODE_COMES_BACK,moby,0,0);
  }}break;
 case 3:
  if(g_current_game_mode_l03[0]==GAME_MODE_CUTSCENE){moby->in_view=0;moby->flags|=MOBY_HIDDEN;}
  else {moby->in_view=1;moby->flags&=~MOBY_HIDDEN;}
  break;
 }
 scene_index=vars->link_index;
 if(scene_index!=-1 && g_hero.state.current!=HERO_STATE_RIDE) {
  other=g_moby_record_base_gp[scene_index].position;
  FastVecSub(position,other,moby->position);
  if(FastVecLength(position)<20.0f){if(position[0]!=0.0f)position[0]=20.0f/position[0];if(position[1]!=0.0f)position[1]=20.0f/position[1];position[2]=0.0f;clamp_vector_length(position,position,1.0f/6.0f);FastVecAdd(other,other,position);}
 }
}
