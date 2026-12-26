#include "include_asm.h"

#include "common.h"
#include "pvars/saur_beast.h"
#include "structs/moby.h"

extern int g_active_rider_count;
extern int g_enemy_spawn_enabled;
extern char g_camera_l11_position[];
extern float coll_probe_ground_height_below(void *, int, float);
extern int FloatToInt(float);
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern int math_random_int_range(int, int);
extern void moby_set_state(void *, int, int);
extern void anim_play_on_self_and_owner(void *, int, int, int, int);
extern float math_random_float_range(float, float);
extern float fast_vec_dist(void *, void *);
extern void moby_update_ground_check(void *);
extern int moby_apply_damage_to_object_pal(void *, void *, int);
extern void gfx_free_point_light(int);
extern void anim_start_blended_pal(void *, int, int, int);
extern void saur_beast_flag_id_list(void *);
extern int hero_check_distance_zones(void *, void *, int, int, float, float, int);

/* Runs the Saur-Beast's basic setup and per-frame checks: sets its stats on the first frame,
   keeps it on the ground, and reacts when it is hit (PAL: 50 Hz timings). */
void saur_beast_update_base_pal(Moby *moby) {
 SaurBeastVars *d=moby->pvars; int hit_state; Moby *target_moby;
 if (!moby->state) {
  float height;
  g_active_rider_count++;
  height=coll_probe_ground_height_below(moby->position,0,0.5f);
  d->blocks.move=&d->move.radius;
  moby->position[2]=height;
  d->roar_count=0;
  d->info.look_range=FloatToInt(20.0f);
  d->info.look_height=FloatToInt(12.8f);
  d->reaction.state=26; d->reaction.small_anim=11; d->reaction.big_anim=11; d->reaction.death_anim=13;
  d->reaction.speed=0.120000005f; d->reaction.rise_speed=0.080000006f; d->reaction.gravity=0.006f;
  d->reaction.fall_gravity=0.012f; d->reaction.drag=0.006f;
  d->reaction.behavior=3; d->reaction.radius=0.5f; d->reaction.height=0.5f; d->reaction.bounce=0.4f;
  d->reaction.small_top_time=-1; d->reaction.small_land_time=-1; d->reaction.big_top_time=-1; d->reaction.big_land_time=-1;
  d->reaction.death_top_time=-1; d->reaction.death_land_time=-1; d->reaction.ignores_small=1;
  d->move.radius=1; d->move.clearance=0.25f; d->move.max_step_up=0.6f; d->move.max_step_down=0.6f; d->move.max_slope=1.48353004f;
  d->move.walk_angle=1.48353004f; d->move.gravity=0.002f;
  moby_set_controller_speed_limits(moby,0.0032000002f,0.080000006f,0.0016755164f,0.12566373f);
  qcopy(d->home,moby->position);
  d->beam_width=1.25f; d->glow_size=d->start_glow_size; d->glow_frames=10;
  d->timer=math_random_int_range(100,583);
  d->info.weight=3; d->info.unk_09=1; d->hit_damage=d->info.damage; d->beam_damage=d->info.attack_damage[1]; d->info.aim_height=0.75f;
  moby_set_state(moby,1,0); anim_play_on_self_and_owner(moby,4,1,0,0);
  moby->anim_speed=math_random_float_range(0.5f,1.25f);
  if (d->linked_moby!=-1) moby_set_state(moby,2,-1);
 }
 if(moby->in_view && fast_vec_dist(moby->position,g_camera_l11_position)<24.0f) {moby_update_ground_check(moby);moby->shadow_range=22;}
 if(moby->behavior!=3) {
  float height=coll_probe_ground_height_below(moby->position,0,0.5f);
  moby->position[2]-=1.3760002f;
  if(moby->position[2]<height) moby->position[2]=height;
 }
 hit_state=moby_apply_damage_to_object_pal(moby,&d->reaction.fade.timer,0);
 if(hit_state) {
  target_moby=(void *)d->info.attacker;
  if(target_moby) {int type=target_moby->oclass; if(type!=0x47 && type!=0xdd9 && type!=0xd1b && type!=0xce7 && type!=MOBY_CLASS_JOBIAN_SAUR_BEAST && type) g_enemy_spawn_enabled=0;}
  d->roar_count=0;
  if(d->light_slot>=0) {gfx_free_point_light(d->light_slot);d->light_slot=-1;}
  if(hit_state==5) {*(s32 *)d->reaction.spin=0;d->reaction.spin[1]=1.0053098f;}
  if((int)d->target) {
   switch(hit_state) {
   case 1: break;
   case 2: case 3: anim_start_blended_pal(d->target,8,0,2);break;
   case 4: case 5: anim_start_blended_pal(d->target,9,0,2); *(int *)(*(u8 **)(((u8 *)d->target)+0x68)+0x26c)=0;break;
   }
  }
  saur_beast_flag_id_list(moby);
  if(!moby->behavior) {
   if(d->start_path!=-1) {moby_set_state(moby,12,1);anim_play_on_self_and_owner(moby,4,3,0,10);}
   else {moby_set_state(moby,11,1);d->call_delay=((s32)(math_random_int_range(580,600)) * 5 + 2) / 6;anim_play_on_self_and_owner(moby,6,5,0,8);}
  }
 }
 d->attack_kind=hero_check_distance_zones(moby,&d->zone_target,d->far_zone,d->near_zone,d->pos_override,d->near_distance,0);
}
