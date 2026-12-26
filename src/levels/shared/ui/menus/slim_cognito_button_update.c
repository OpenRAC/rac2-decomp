#include "names.h"
/* The state timer is a 16-bit field incremented through a wider local; its old value decides
   case 4. The rest is the door pair: a child object at index s+8 and an optional push volume. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SlimCognitoVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 cuboid_index_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 cuboid_index_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ s32 link_index;
} SlimCognitoVars;

extern u8 *g_moby_record_base[] MACRO_ADDR;
extern u8 *D_L03_001B2A1C_gp SDATA(D_L03_001B2A1C);
extern u8 g_game_flag_table[];
extern int g_current_map_index[] MACRO_ADDR;
extern int g_pad_held_flags __attribute__((nosda));
extern int g_hero_l03_mode[] MACRO_ADDR;
extern u8 g_str_clank_scene_key[];
typedef struct { u8 pad[0x158]; float yaw; u8 pad2[0x34]; u8 *camera; } CameraState;
extern CameraState g_hero_l03_state_alias;
extern void moby_set_state(u8 *,int,int);
extern void level_set_bit_in_flag_table(int,int);
extern int IsPointInCuboid(u8 *,int);
extern int TryClaimNotice(int,int,int);
extern int hero_is_allowed_for_mode(int);
extern int req_push_queue(u8 *,int);
extern s32 req_launch_queued(u8 *);
extern int flag_set_first_pending(u8 *);
extern void vec_scale_to_length(float *,u8 *,float);
extern void FastVecAdd(void *,void *,void *);
extern float FastAddRotations(float,float);
extern void hero_start_target_state(float *,int,float);
extern float fast_arc_tan(float,float);
extern float fast_subtract_rotations(float,float);
extern float math_approach_target_with_direction_mode(float *,float,float *,int,float,float,float);
extern float FastDiffRots(float,float);
extern void moby_start_drop(u8 *,int);
extern int hero_get_target_state_kind(void);
extern int moby_is_at_stored_height(u8 *);
extern void hero_start_loader_state(int);
extern int request_begin_slot(int,int,u8 *,int,int);
extern void FastVecSub(void *,void *,void *);
extern float FastVecLength(void *);
extern void clamp_vector_length(void *,void *,float);
/* Runs the Slim Cognito button that opens a door: it watches the player, plays the camera when pressed, and opens the linked door. */
void slim_cognito_button_update(Moby *moby) {
 float vec[4], angle, delta, interpolated[4];
 SlimCognitoVars *vars=moby->pvars;
 u8 *other, *camera_block, *camera_record;
 int link_index;
 switch(moby->state) {
 case 0:
  if (*(int *)vars) {moby_set_state(moby,3,-1);break;}
  moby_set_state(moby,1,-1);
  {u8 *base=g_moby_record_base[0]; Moby *child;
  moby->collision=0; moby->flags=(moby->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xefff;
  child=base+(vars->unk_08<<8);
  child->collision=0; child->flags=(child->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xefff;}
  break;
 case 1:
  level_set_bit_in_flag_table(g_current_map_index[0],1);
  if (g_hero.state.current!=HERO_STATE_RIDE) {
   if(IsPointInCuboid(&g_hero.motion,vars->cuboid_index_04)) {
    TryClaimNotice(1,0x2799,1);
    if(hero_is_allowed_for_mode(1) && (g_pad_held_flags&0x10)) moby_set_state(moby,2,-1);
   }
   if(!g_game_flag_table[0x8c] && IsPointInCuboid(&g_hero.motion,vars->cuboid_index_0C)) {
    link_index=-1;
    switch(g_current_map_index[0]) {case 3:link_index=0x35;break;case 8:link_index=0x5c;break;case 13:link_index=0x79;break;}
    if(link_index!=-1 && req_push_queue(g_str_clank_scene_key,link_index)) {req_launch_queued(g_str_clank_scene_key);g_game_flag_table[0x8c]=1;moby_set_state(moby,4,-1);}
   }
  }
  moby->collision=0; moby->flags=(moby->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xefff;
  break;
 case 2:
  if(flag_set_first_pending(moby)) {
   vec_scale_to_length(vec,moby->rot_rows,3.0f);FastVecAdd(vec,vec,moby->position);
   angle=FastAddRotations(moby->rot[2],3.1415927f);hero_start_target_state(vec,0,angle);
  }
  camera_record=*(u8 **)(g_hero_l03_state_alias.camera+0x70);camera_block=camera_record+0x1c0;
  *(int *)(camera_block+0x10)|=3;
  angle=fast_arc_tan(*(float *)(camera_record+0x160),*(float *)(camera_record+0x164));
  interpolated[0]=fast_subtract_rotations(moby->rot[2],angle);
  math_approach_target_with_direction_mode(interpolated,0.0f,&vars->unk_10,0,0.00096962746f,0.00096962746f,0.05817765f);
  *(float *)(camera_block+0x1c)=1.0f;*(float *)(camera_block+0x14)=-vars->unk_10;
  delta=FastDiffRots(g_hero_l03_state_alias.yaw,moby->rot[2]);
  other=g_moby_record_base[0]+(vars->unk_08<<8);
  if(delta>1.5707964f)moby_start_drop(other,0);
  if(hero_get_target_state_kind()==2 && delta>3.135f && moby_is_at_stored_height(other)) {
   moby_set_state(moby,1,-1);hero_start_loader_state(0);request_begin_slot(5,1,moby,0,0);
  } else if((unsigned)(g_hero.state.current-0x62)>=3)moby_set_state(moby,1,-1);
  break;
 case 4:
  {unsigned timer=moby->state_time,old=timer++;
  moby->state_time=timer;
  if(old>20 && !g_hero_l03_mode[0]) {
   moby_start_drop(g_moby_record_base[0]+(vars->unk_08<<8),1);request_begin_slot(5,1,moby,0,0);
  }}break;
 case 3:
  if(g_hero_l03_mode[0]==2){moby->in_view=0;moby->flags|=MOBY_HIDDEN;}
  else {moby->in_view=1;moby->flags&=~MOBY_HIDDEN;}
  break;
 }
 link_index=vars->link_index;
 if(link_index!=-1 && g_hero.state.current!=HERO_STATE_RIDE) {
  other=D_L03_001B2A1C_gp+(link_index<<8)+0x10;
  FastVecSub(vec,other,moby->position);
  if(FastVecLength(vec)<20.0f){if(vec[0]!=0.0f)vec[0]=20.0f/vec[0];if(vec[1]!=0.0f)vec[1]=20.0f/vec[1];vec[2]=0.0f;clamp_vector_length(vec,vec,1.0f/6.0f);FastVecAdd(other,other,vec);}
 }
}
