#include "common.h"
#include "enums/text_id.h"
#include "enums/progress_flag.h"
#include "globals/request_queue.h"
#include "units.h"
#include "enums/level.h"
#include "structs/pad.h"
#include "enums/game_mode.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/moby.h"
#include "game/save.h"
/* The state timer is a 16-bit field incremented through a wider local; its old value decides
   case 4. The rest is the door pair: a child object at index s+8 and an optional push volume. */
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
extern float math_approach_target_with_direction_mode(float *, float, float *, float, float, float, int);
typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 pad_18[0x4];
    /* 0x1C */ f32 unk_1C;
} SlimCognitoButtonUpdateCameraBlock;

typedef struct {
    /* 0x000 */ u8 pad_000[0x160];
    /* 0x160 */ f32 unk_160;
    /* 0x164 */ f32 unk_164;
} SlimCognitoButtonUpdateCameraRecord;

/* Runs the Slim Cognito button that opens a door: it watches the player, plays the camera when pressed, and opens the linked door. */
void slim_cognito_button_update(Moby *moby) {
 float vec[4], angle, delta, interpolated[4];
 SlimCognitoVars *vars=moby->pvars;
 Moby *other;
 SlimCognitoButtonUpdateCameraBlock *camera_block;
    SlimCognitoButtonUpdateCameraRecord *camera_record;
 int link_index;
 switch(moby->state) {
 case 0:
  if (vars->is_pressed) {moby_set_state(moby,SLIM_BUTTON_IS_DONE,-1);break;}
  moby_set_state(moby,SLIM_BUTTON_WAITS,-1);
  {Moby *base=g_moby_pool_start_l03[0]; Moby *child;
  moby->collision=0; moby->flags=(moby->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xefff;
  child=(unsigned char *)&base->bsphere[vars->linked_moby * 64];
  child->collision=0; child->flags=(child->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xefff;}
  break;
 case SLIM_BUTTON_WAITS:
  level_set_bit_in_flag_table(g_current_map_index[0],1);
  if (g_hero.state.current!=HERO_STATE_RIDE) {
   if(IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index_04)) {
    TryClaimNotice(1,TEXT_ACTIVATE_VENDOR,1);
    if(hero_is_allowed_for_mode(1) && (g_pad_state.pressed&PAD_TRIANGLE)) moby_set_state(moby,SLIM_BUTTON_IS_PRESSED,-1);
   }
   if(!g_game_flag_table[PROGRESS_SLIM_COGNITO_MET] && IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index_0C)) {
    link_index=-1;
    switch(g_current_map_index[0]) {case LEVEL_ENDAKO:link_index=0x35;break;case LEVEL_TABORA:link_index=0x5c;break;case LEVEL_BOLDAN:link_index=0x79;break;}
    if(link_index!=-1 && req_push_queue(&g_request_queue_l03,link_index)) {req_launch_queued(&g_request_queue_l03);g_game_flag_table[PROGRESS_SLIM_COGNITO_MET]=1;moby_set_state(moby,4,-1);}
   }
  }
  moby->collision=0; moby->flags=(moby->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xefff;
  break;
 case SLIM_BUTTON_IS_PRESSED:
  if(moby_enters_state(moby)) {
   vec_scale_to_length(vec,moby->rot_rows,3.0f);FastVecAdd(vec,vec,moby->position);
   angle=FastAddRotations(moby->rot[2],PI);hero_start_target_state(vec,0,angle);
  }
  camera_record=g_camera_l03.current->state_buf;camera_block=(u8 *)camera_record+0x1c0;
  camera_block->unk_10|=3;
  angle=fast_arc_tan(camera_record->unk_160,camera_record->unk_164);
  interpolated[0]=fast_subtract_rotations(moby->rot[2],angle);
  math_approach_target_with_direction_mode(interpolated, 0.0f, &vars->camera_turn, DEG_PER_SEC_SQ(200), DEG_PER_SEC_SQ(200), DEG_PER_SEC(200), 0);
  camera_block->unk_1C=1.0f;camera_block->unk_14=-vars->camera_turn;
  delta=FastDiffRots(g_camera_l03.rot[2],moby->rot[2]);
  other=&g_moby_pool_start_l03[0][vars->linked_moby];
  if(delta>(PI / 2))moby_start_drop(other,0);
  if(hero_get_target_state_kind()==2 && delta>3.135f && moby_is_at_stored_height(other)) {
   moby_set_state(moby,SLIM_BUTTON_WAITS,-1);hero_start_loader_state(0);game_mode_begin(GAME_MODE_VENDOR, GAME_MODE_COMES_BACK,moby,0,0);
  } else if((unsigned)(g_hero.state.current-0x62)>=3)moby_set_state(moby,SLIM_BUTTON_WAITS,-1);
  break;
 case 4:
  {unsigned timer=moby->state_time,old=timer++;
  moby->state_time=timer;
  if(old>20 && !g_current_game_mode_l03[0]) {
   moby_start_drop(&g_moby_pool_start_l03[0][vars->linked_moby],1);game_mode_begin(GAME_MODE_VENDOR, GAME_MODE_COMES_BACK,moby,0,0);
  }}break;
 case SLIM_BUTTON_IS_DONE:
  if(g_current_game_mode_l03[0]==GAME_MODE_CUTSCENE){moby->in_view=0;moby->flags|=MOBY_HIDDEN;}
  else {moby->in_view=1;moby->flags&=~MOBY_HIDDEN;}
  break;
 }
 link_index=vars->link_index;
 if(link_index!=-1 && g_hero.state.current!=HERO_STATE_RIDE) {
  other=g_moby_record_base_gp[link_index].position;
  FastVecSub(vec,other,moby->position);
  if(FastVecLength(vec)<20.0f){if(vec[0]!=0.0f)vec[0]=20.0f/vec[0];if(vec[1]!=0.0f)vec[1]=20.0f/vec[1];vec[2]=0.0f;clamp_vector_length(vec,vec,1.0f/6.0f);FastVecAdd(other,other,vec);}
 }
}
