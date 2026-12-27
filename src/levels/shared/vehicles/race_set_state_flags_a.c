#include "common.h"
#include "pvars/hoverbike_racer.h"
#include "pvars/enemy_hoverbike.h"
#include "pvars/race_item_box.h"
#include "units.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/animation.h"
#include "game/particles.h"
#include "structs/pad.h"
#include "globals/race_challenge_entry.h"
#include "globals/attack_choices.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/vehicles.h"

/* Bodies whose retail bytes reach their globals through $gp: this file is built -G8.
   Measured here: cc1 emits `sw $r,SYM` as a macro and GAS expands it. Outside a delay
   slot it always becomes `lui $at,%hi ; sw %lo($at)` (HI16/LO16) whatever the attribute;
   inside a delay slot (.set nomacro: one instruction only) it becomes the $gp-relative
   form with a GPREL16 relocation, whose symbol must therefore be named GP + the retail
   displacement. `sda` only adds `.extern SYM,size`. */

extern unsigned int g_race_state_flags;

extern unsigned int g_race_state_request __attribute__((sda));

/* Sets two level-04 race state flags. */
void race_set_state_flags_a(void)
{
    g_race_state_flags = 2;
    g_race_state_request = 1;
}

extern unsigned int g_race_state_flag_b __attribute__((sda));

/* Sets one level-04 race state flag. */
void race_set_state_flag_b(void)
{
    g_race_state_flag_b = 1;
}

/* racer_release_link_state reaches its globals off $gp too, but its body is not matched
   yet; its marker stays in bike_animate_boost_flame_streak.c and the attempt is in the wave-8 drafts. */

/* 0x001A8ED0 is absolute in race_set_state_flags_a and $gp-relative here, so it is
   reached under a second name, declared small data.  The store to 0x001A8EE4 is
   written last in the source: cc1 emits the last store of a straight-line run
   first and then the source order, which is the order retail has. */

extern unsigned int g_race_state_flag_c_l04;

/* Sets three level-04 race state flags. */
void race_set_state_flags_c(void)
{
    g_race_state_flag_c_l04 = 1;
    g_race_state_flags = 2;
    g_race_state_request = 2;
}

/* 0x001A7B90 is the boot's resident data, reached off $gp in the delay slot. */
extern int g_is_pal_video __attribute__((sda));

extern int g_race_time_ticks;

/* Updates the record's flag from the two point tests, prints the message when the
   record has one and its counter runs, then advances the counter and the value. */
void racer_update_checkpoint_progress(Moby *racer, EnemyHoverbikeVars *vars)
{
    char *racerPos = (char *)racer->position;
    int counter;

    if (IsPointInCuboid(racerPos, vars->checkpoint_area)) {
        vars->passed_checkpoint = 1;
    }
    if (!IsPointInCuboid(racerPos, vars->finish_area)) {
        return;
    }
    if (vars->passed_checkpoint == 0) {
        return;
    }
    counter = vars->lap;
    if (vars->rider && counter > 0) {
        anim_start_blended(vars->rider, 9, 0, 0xC);
        counter = vars->lap;
    }
    if (counter < 4) {
        float frames = (float)vars->place_penalty;
        float seconds;
        float newValue;

        if (g_is_pal_video != 0) {
            seconds = frames * 0.02f;
        } else {
            seconds = frames * PER_SEC(1);
        }
        newValue = vars->extra_speed + vars->lap_time - seconds;
        vars->extra_speed = newValue;
        if (newValue < 0.0f) {
            vars->extra_speed = 0.0f;
        }
        vars->place_penalty = 0;
        vars->passed_checkpoint = 0;
        vars->lap = vars->lap + 1;
        if (vars->lap != 3) {
            return;
        }
        if (vars->target->state == 2) {
            vars->finish_time = g_race_time_ticks;
        }
    }
}

extern AttackChoices g_attack_choices;
extern RaceChallengeEntry g_race_challenge_table[];

extern unsigned char *g_nearby_mobys_l04[];
extern int g_current_race_index __attribute__((sda));
extern int coll_process_hit(void *,float,int,void *,int);
extern unsigned char *bike_find_aim_target(void *,void *,void *,void *,void *,void *,float,float);
extern void * shield_dome_spawn(void *,void *);
/* Lets the racer pick up item boxes and fire its chosen weapon: shots, homing rockets or a dome blast. */
void racer_update_item_use(Moby *racer)
{
 AttackChoices choices;
 float origin[4],dir[4],delta[4],probe[4],temp[4];
 Moby *target; float pitch,yaw,aimPitch,aimYaw,extra; HoverbikeRacerVars *vars=racer->pvars; RaceItemBoxVars *box; int count,i,state,choice;
 choices=g_attack_choices;
 FastVecScale(probe,vars->velocity,3);
 FastVecAdd(probe,probe,g_hero.motion.body_center);
 count=coll_process_hit(probe,0.7f,0,g_hero.moby,0);
 if(count) {
  FastVecScale(delta,vars->velocity,7);
  for(i=0;i<count;i++) if(moby_is_in_special_class_range(g_nearby_mobys_l04[i]) || *(short *)((g_nearby_mobys_l04[i]) + 0xaa)==0x85 /* moby class 133 */)
   moby_queue_hit(g_nearby_mobys_l04[i],g_hero.moby,0x10000,g_hero.motion.pos,delta,1);
 }
 racer_update_boost(racer);
 if((g_race_challenge_table[g_current_race_index].flags&RACE_HAS_WEAPONS) && vars->item_box_group!=-1) {
  GetFirstMobyInGroup(&target,vars->item_box_group,0,0);
  while(target) {
   if(target->oclass==MOBY_CLASS_HOVERBIKE_RACE_ITEM_BOX) {
    box=target->pvars;FastVecSub(delta,target->position,racer->position);
    if(!box->hidden_time && vector_length_sq(delta)<1) {
     choice=vars->weapon;state=choice;
     if(box->weapon==-1) do {choice=math_random_int_range(RACE_WEAPON_SHOTS,RACE_WEAPON_SHIELD);} while(state==choice && box->weapon==-1);
     if(choice==RACE_WEAPON_SHIELD) {vars->has_shield=1;vars->shield_time=choices.durations[RACE_WEAPON_SHIELD];}
     else {int duration; vars->weapon=choice;duration=choices.durations[choice];vars->shot_delay=0;vars->shots_left=duration;}
     if(racer->state!=3)snd_play_from_class_bank(0,0,racer,MOBY_CLASS_HOVERBIKE_RACE_ITEM_BOX);
     part_spawn_burst_l04(target->position,vars->velocity,8,0);box->hidden_time=300;
    }
   }
   GetNextMobyInGroup(&target,target,0,0);
  }
 }
 if(vars->has_shield) {
  vars->has_glow=0;
  if(fast_dec_word_timer(&vars->shield_time)) {vars->has_shield=0;vars->has_glow=1;}
 }
 if(vars->has_glow && fast_dec_word_timer(&vars->glow_time)) {vars->has_glow=0;vars->glow_time=40;}
 if(racer->state==3)return;
 switch(vars->weapon) {
 case RACE_WEAPON_NONE: break;
 case RACE_WEAPON_SHOTS:
  if(fast_dec_word_timer(&vars->shot_delay) && (g_pad_state.held&(PAD_L2 | PAD_L1))) {
   vars->shot_delay=3;moby_transform_joint_to_world(racer,((vars->shots_left^1)&1),origin);
   if(vars->is_airborne)vec_build_spherical_offset(dir,vars->speed+0.5f,racer->rot[2],-vars->tilt);
   else vec_build_spherical_offset(dir,vars->speed+0.5f,racer->rot[2],-racer->rot[1]);
   add_vectors(temp,origin,dir);SpawnHomingShot(racer,origin,dir,120);PlayMobySound(7,0,racer);
   if(fast_dec_word_timer(&vars->shots_left))vars->weapon=RACE_WEAPON_NONE;
  }return;
 case RACE_WEAPON_ROCKETS: {
  Moby *target; float tilt;
  if(fast_dec_word_timer(&vars->shot_delay) && (g_pad_state.pressed&(PAD_L2 | PAD_L1))) {
   yaw=0;extra=0;vars->shot_delay=30;moby_transform_joint_to_world(racer,((vars->shots_left^1)&1),origin);tilt=racer->rot[2];
   if(vars->is_airborne)vec_build_spherical_offset(dir,vars->speed+0.5f+vars->boost_speed,tilt,yaw);
   else {vec_build_spherical_offset(dir,vars->speed+0.5f+vars->boost_speed,tilt,-racer->rot[1]);yaw=racer->rot[1];}
   pitch=tilt;yaw-=DEG(20);
   target=bike_find_aim_target(racer,origin,dir,&aimPitch,&aimYaw,&extra,DEG(45),30);
   if(target) {
    FastVecSub(delta,origin,target->position);
    if(vector_length_sq(delta)<25) {pitch=aimPitch;yaw=aimYaw;}
   } else {aimPitch=pitch;aimYaw=yaw;extra=0.2f;}
   actuator_play_pattern(47);add_vectors(temp,origin,dir);
   homing_rocket_spawn(racer,origin,target,aimPitch,aimYaw,extra,pitch,yaw);PlayMobySound(8,0,racer);
   if(fast_dec_word_timer(&vars->shots_left))vars->weapon=RACE_WEAPON_NONE;
  }return; }
 case RACE_WEAPON_BLAST:
  if(fast_dec_word_timer(&vars->shot_delay) && (g_pad_state.pressed&(PAD_L2 | PAD_L1))) {
   vars->shot_delay=30;FastVecAdd(temp,racer->position,vars->velocity);vec_copy(origin, temp);shield_dome_spawn(racer,origin);
   if(fast_dec_word_timer(&vars->shots_left))vars->weapon=RACE_WEAPON_NONE;
  }
  break;
 }
}
