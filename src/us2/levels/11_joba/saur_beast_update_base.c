#include "names.h"
/* func_US2_L11_00433090, the USA v2.00 copy of func_L11_00431860: the same C, where the
   counter increment is guarded by the release-only D_US2_001A9050 and type 0xed8 is also tested. */
#include "common.h"
#include "pvars/saur_beast.h"
#include "structs/moby.h"

extern int g_level_event_state;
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
extern int moby_apply_damage_to_object(void *, void *, int);
extern void gfx_free_point_light(int);
extern void anim_start_blended(void *, int, int, int);
extern void saur_beast_flag_id_list(void *);
extern int hero_check_distance_zones(void *, void *, int, int, float, float, int);
/* Runs the Saur-Beast's basic setup and per-frame checks: sets its stats on the first frame, keeps it on the ground, and reacts when it is hit. (USA v2.00) */
/* Runs the Saur-Beast's basic setup and per-frame checks: sets its stats on the first frame, keeps it on the ground, and reacts when it is hit. (USA v2.00) */
void saur_beast_update_base_us2(Moby *obj) {
 SaurBeastVars *d=obj->pvars; int state; Moby *p;
 if (!obj->state) {
  float height;
  if(!g_level_event_state) g_active_rider_count++;
  height=coll_probe_ground_height_below(obj->position,0,0.5f);
  d->blocks.move=&d->move.radius;
  obj->position[2]=height;
  d->roar_count=0;
  d->info.look_range=FloatToInt(20.0f);
  d->info.look_height=FloatToInt(12.8f);
  d->reaction.state=26; d->reaction.small_anim=11; d->reaction.big_anim=11; d->reaction.death_anim=13;
  d->reaction.speed=0.10000000894f; d->reaction.rise_speed=0.0666666701f; d->reaction.gravity=0.00416666688f;
  d->reaction.fall_gravity=0.00833333377f; d->reaction.drag=0.00416666688f;
  d->reaction.behavior=3; d->reaction.radius=0.5f; d->reaction.height=0.5f; d->reaction.bounce=0.4f;
  d->reaction.small_top_time=-1; d->reaction.small_land_time=-1; d->reaction.big_top_time=-1; d->reaction.big_land_time=-1;
  d->reaction.death_top_time=-1; d->reaction.death_land_time=-1; d->reaction.ignores_small=1;
  d->move.radius=1; d->move.clearance=0.25f; d->move.max_step_up=0.6f; d->move.max_step_down=0.6f; d->move.max_slope=1.48353004f;
  d->move.walk_angle=1.48353004f; d->move.gravity=0.00138888892f;
  moby_set_controller_speed_limits(obj,0.00222222228f,0.0666666701f,0.0011635529808700085f,0.10471977293491364f);
  qcopy(d->home,obj->position);
  d->beam_width=1.25f; d->glow_size=d->start_glow_size; d->glow_frames=10;
  d->timer=math_random_int_range(120,700);
  d->info.weight=3; d->info.unk_09=1; d->hit_damage=d->info.damage; d->beam_damage=d->info.attack_damage[1]; d->info.aim_height=0.75f;
  moby_set_state(obj,1,0); anim_play_on_self_and_owner(obj,4,1,0,0);
  obj->anim_speed=math_random_float_range(0.5f,1.25f);
  if (d->linked_moby!=-1) moby_set_state(obj,2,-1);
 }
 if(obj->in_view && fast_vec_dist(obj->position,g_camera_l11_position)<24.0f) {moby_update_ground_check(obj);obj->shadow_range=22;}
 if(obj->behavior!=3) {
  float height=coll_probe_ground_height_below(obj->position,0,0.5f);
  obj->position[2]-=1.146666765f;
  if(obj->position[2]<height) obj->position[2]=height;
 }
 state=moby_apply_damage_to_object(obj,&d->reaction.fade.timer,0);
 if(state) {
  p=(void *)d->info.attacker;
  if(p) {int type=p->oclass; if(type!=0xed8 && type!=0x47 && type!=0xdd9 && type!=0xd1b && type!=0xce7 && type!=0xd07 && type) g_enemy_spawn_enabled=0;}
  d->roar_count=0;
  if(d->light_slot>=0) {gfx_free_point_light(d->light_slot);d->light_slot=-1;}
  if(state==5) {*(s32 *)d->reaction.spin=0;d->reaction.spin[1]=0.837758183f;}
  if((int)d->target) {
   switch(state) {
   case 1: break;
   case 2: case 3: anim_start_blended(d->target,8,0,3);break;
   case 4: case 5: anim_start_blended(d->target,9,0,3); *(int *)(*(u8 **)(((u8 *)d->target)+0x68)+0x26c)=0;break;
   }
  }
  saur_beast_flag_id_list(obj);
  if(!obj->behavior) {
   if(d->start_path!=-1) {moby_set_state(obj,12,1);anim_play_on_self_and_owner(obj,4,3,0,12);}
   else {moby_set_state(obj,11,1);d->call_delay=math_random_int_range(580,600);anim_play_on_self_and_owner(obj,6,5,0,10);}
  }
 }
 d->attack_kind=hero_check_distance_zones(obj,&d->zone_target,d->far_zone,d->near_zone,d->pos_override,d->near_distance,0);
}
