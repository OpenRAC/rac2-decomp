#include "common.h"
#include "moby_classes.h"
#include "units.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "structs/pad.h"
#include "globals/race_challenge_entry.h"
#include "globals/attack_choices.h"
#include "structs/hero.h"
/* racer_update_item_use_pal, the PAL copy of racer_update_item_use: the same C, where rename racer_update_boost becomes racer_update_boost_pal; rename part_spawn_burst_l04 becomes part_spawn_burst_l04_pal; rename SpawnHomingShot becomes SpawnHomingShot_pal; rename homing_rocket_spawn becomes homing_rocket_spawn_pal; rename shield_dome_spawn becomes shield_dome_spawn_pal; lit 3 becomes 2. */

/* Bodies whose retail bytes reach their globals through $gp: this file is built -G8.
   Measured here: cc1 emits `sw $r,SYM` as a macro and GAS expands it. Outside a delay
   slot it always becomes `lui $at,%hi ; sw %lo($at)` (HI16/LO16) whatever the attribute;
   inside a delay slot (.set nomacro: one instruction only) it becomes the $gp-relative
   form with a GPREL16 relocation, whose symbol must therefore be named GP + the retail
   displacement. `sda` only adds `.extern SYM,size`. */

/* racer_release_link_state reaches its globals off $gp too, but its body is not matched
   yet; its marker stays in bike_animate_boost_flame_streak.c and the attempt is in the wave-8 drafts. */

/* 0x001A8ED0 is absolute in race_set_state_flags_a and $gp-relative here, so it is
   reached under a second name, declared small data.  The store to 0x001A8EE4 is
   written last in the source: cc1 emits the last store of a straight-line run
   first and then the source order, which is the order retail has. */
/* The record racer_update_checkpoint_progress walks: the fields it uses, at the retail's offsets. */
/* 0x001A7B90 is the boot's resident data, reached off $gp in the delay slot. */
/* Updates the record's flag from the two point tests, prints the message when the
   record has one and its counter runs, then advances the counter and the value. */
#include "structs/moby.h"
#include "structs/vector.h"
extern AttackChoices g_attack_choices;
typedef struct {
 unsigned char pad0[0x260]; int trigger_list;
 unsigned char pad264[0x10]; short elevated;
 unsigned char pad276[6]; float height;
 unsigned char pad280[4]; float tilt;
 unsigned char pad288[8]; float offset[4];
 unsigned char pad2a0[0x6c]; float length;
 unsigned char pad310[0x50]; int state, duration, timer;
 unsigned char pad36c[0x16c]; int alternate, alternate_timer;
 unsigned char pad4e0[0x284]; int cooldown, ready;
} AttackState;
extern RaceChallengeEntry g_race_challenge_table[];

extern unsigned char *g_nearby_mobys_l04[];
extern int g_current_race_index __attribute__((sda));
extern int coll_process_hit(void *,float,int,void *,int);
extern void racer_update_boost_pal(void *);
extern void part_spawn_burst_l04_pal(void *,void *,int,int);
extern unsigned char *SpawnHomingShot_pal(void *,void *,void *,int);
extern unsigned char *bike_find_aim_target(void *,void *,void *,void *,void *,void *,float,float);
extern void * homing_rocket_spawn_pal(void *,void *,void *,float,float,float,float,float);
extern void * shield_dome_spawn_pal(void *,void *);
/* Handles the racer item use each frame: collects item boxes, then fires the current weapon (shot,
   homing rocket or shield dome) when the fire button is pressed (PAL: 50 Hz timings). */
void racer_update_item_use_pal(Moby *racer)
{
 AttackChoices choices;
 float origin[4],dir[4],delta[4],probe[4],temp[4];
 unsigned char *target; float pitch,yaw,aim_pitch,aim_yaw,extra; AttackState *racerState=racer->pvars; unsigned char *item_box_vars; int count,i,state,choice;
 choices=g_attack_choices;
 FastVecScale(probe,racerState->offset,3);
 FastVecAdd(probe,probe,((&g_hero)->motion.body_center));
 count=coll_process_hit(probe,0.7f,0,g_hero.moby,0);
 if(count) {
  FastVecScale(delta,racerState->offset,7);
  for(i=0;i<count;i++) if(moby_is_in_special_class_range(g_nearby_mobys_l04[i]) || *(short *)((g_nearby_mobys_l04[i]) + 0xaa)==0x85)
   moby_queue_hit(g_nearby_mobys_l04[i],g_hero.moby,0x10000,g_hero.motion.pos,delta,1);
 }
 racer_update_boost_pal(racer);
 if((g_race_challenge_table[g_current_race_index].flags&1) && racerState->trigger_list!=-1) {
  GetFirstMobyInGroup(&target,racerState->trigger_list,0,0);
  while(target) {
   if(*(short *)(target + 0xaa)==MOBY_CLASS_HOVERBIKE_RACE_ITEM_BOX) {
    item_box_vars=*(unsigned char **)(target + 0x68);FastVecSub(delta,target+16,racer->position);
    if(!*(int *)item_box_vars && vector_length_sq(delta)<1) {
     choice=racerState->state;state=choice;
     if(*(int *)(item_box_vars + 4)==-1) do {choice=math_random_int_range(1,4);} while(state==choice && *(int *)(item_box_vars + 4)==-1);
     if(choice==4) {racerState->alternate=1;racerState->alternate_timer=choices.durations[4];}
     else {int duration; racerState->state=choice;duration=choices.durations[choice];racerState->timer=0;racerState->duration=duration;}
     if(racer->state!=3)snd_play_from_class_bank(0,0,racer,MOBY_CLASS_HOVERBIKE_RACE_ITEM_BOX);
     part_spawn_burst_l04_pal(target+16,racerState->offset,8,0);*(int *)item_box_vars=250;
    }
   }
   GetNextMobyInGroup(&target,target,0,0);
  }
 }
 if(racerState->alternate) {
  racerState->ready=0;
  if(fast_dec_word_timer(&racerState->alternate_timer)) {racerState->alternate=0;racerState->ready=1;}
 }
 if(racerState->ready && fast_dec_word_timer(&racerState->cooldown)) {racerState->ready=0;racerState->cooldown=33;}
 if(racer->state==3)return;
 switch(racerState->state) {
 case 0: break;
 case 1:
  if(fast_dec_word_timer(&racerState->timer) && (g_pad_state.held&(PAD_L2 | PAD_L1))) {
   racerState->timer=2;moby_transform_joint_to_world(racer,((racerState->duration^1)&1),origin);
   if(racerState->elevated)vec_build_spherical_offset(dir,racerState->length+0.6f,racer->rot[2],-racerState->tilt);
   else vec_build_spherical_offset(dir,racerState->length+0.6f,racer->rot[2],-racer->rot[1]);
   add_vectors(temp,origin,dir);SpawnHomingShot_pal(racer,origin,dir,100);PlayMobySound(7,0,racer);
   if(fast_dec_word_timer(&racerState->duration))racerState->state=0;
  }return;
 case 2: {
  unsigned char *target; float tilt;
  if(fast_dec_word_timer(&racerState->timer) && (g_pad_state.pressed&(PAD_L2 | PAD_L1))) {
   yaw=0;extra=0;racerState->timer=25;moby_transform_joint_to_world(racer,((racerState->duration^1)&1),origin);tilt=racer->rot[2];
   if(racerState->elevated)vec_build_spherical_offset(dir,racerState->length+0.6f+racerState->height,tilt,yaw);
   else {vec_build_spherical_offset(dir,racerState->length+0.6f+racerState->height,tilt,-racer->rot[1]);yaw=racer->rot[1];}
   pitch=tilt;yaw-=DEG(20);
   target=bike_find_aim_target(racer,origin,dir,&aim_pitch,&aim_yaw,&extra,DEG(45),30);
   if(target) {
    FastVecSub(delta,origin,target+16);
    if(vector_length_sq(delta)<25) {pitch=aim_pitch;yaw=aim_yaw;}
   } else {aim_pitch=pitch;aim_yaw=yaw;extra=0.2f;}
   actuator_play_pattern(47);add_vectors(temp,origin,dir);
   homing_rocket_spawn_pal(racer,origin,target,aim_pitch,aim_yaw,extra,pitch,yaw);PlayMobySound(8,0,racer);
   if(fast_dec_word_timer(&racerState->duration))racerState->state=0;
  }return; }
 case 3:
  if(fast_dec_word_timer(&racerState->timer) && (g_pad_state.pressed&(PAD_L2 | PAD_L1))) {
   racerState->timer=25;FastVecAdd(temp,racer->position,racerState->offset);vec_copy(origin, temp);shield_dome_spawn_pal(racer,origin);
   if(fast_dec_word_timer(&racerState->duration))racerState->state=0;
  }
  break;
 }
}
