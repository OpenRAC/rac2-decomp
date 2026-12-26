#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SlidingDoorVars {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ f32 unk_30[4];
    /* 0x40 */ f32 unk_40[4];
    /* 0x50 */ f32 unk_50[4];
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ s32 unk_74;
} SlidingDoorVars;

extern int g_frame_l18_counter[] __attribute__((sda));
extern u8 *g_moby_l18_table;
extern void vec_scale_to_length(void *,void *,float);
extern void FastVecSub(void *,void *,void *);
extern void FastVecAdd(void *,void *,void *);
extern void moby_set_state(void *,int,int);
extern int flag_is_third_pending_set(void *);
extern int door_check_open_condition(u8 *,u8 *);
extern int door_check_close_condition(u8 *,u8 *);
/* Slides the object along a straight line in one of two directions, switching
   direction when a trigger fires or the hero's presence changes. */
void sliding_l18_door_update(Moby *moby) {
 SlidingDoorVars *vars=moby->pvars;
 switch(moby->state) {
 case 0:
  qcopy(vars->unk_40,moby->position);
  vars->unk_6C=(int)(vars->unk_60/(vars->unk_64*0.0166666675f));
  vec_scale_to_length(vars->unk_50,vars->unk_30,vars->unk_60/(float)vars->unk_6C);
  moby_set_state(moby,1,-1);
  vars->unk_68=0; vars->unk_74=0;
  break;
 case 1:
  if(vars->unk_68>=2) {
   FastVecSub(moby->position,moby->position,vars->unk_50);
   vars->unk_68--;
  } else if(vars->unk_68>0) {
   qcopy_nc(moby->position,vars->unk_40); vars->unk_68--;
  }
  if(!(g_frame_l18_counter[0]&15)) {
   if(door_check_open_condition(moby,vars->unk_70!=-1?g_moby_l18_table+(vars->unk_70<<8)+0x10:&g_hero.motion))
    moby_set_state(moby,2,-1);
  }
  if(flag_is_third_pending_set(moby)) { moby->pending_flags&=0xfb; moby_set_state(moby,2,-1); }
  break;
 case 2:
  if(vars->unk_68<vars->unk_6C) {
   FastVecAdd(moby->position,moby->position,vars->unk_50); vars->unk_68++;
  }
  if(!(g_frame_l18_counter[0]&15)) {
   if(door_check_close_condition(moby,vars->unk_70!=-1?g_moby_l18_table+(vars->unk_70<<8)+0x10:&g_hero.motion))
    moby_set_state(moby,1,-1);
  }
  if(flag_is_third_pending_set(moby)) { moby->pending_flags&=0xfb; moby_set_state(moby,1,-1); }
  break;
 }
 if(moby->state_time<=0xfffe) ++moby->state_time;
}
