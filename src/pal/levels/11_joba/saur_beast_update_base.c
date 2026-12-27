#include "common.h"
#include "moby_classes.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "game/moby.h"
#include "game/collision.h"
#include "game/render.h"
#include "vector_math.h"

#include "pvars/saur_beast.h"
#include "structs/moby.h"

extern int g_active_rider_count;
extern int g_enemy_spawn_enabled;
extern CameraSystem g_camera_l11;
extern void anim_play_on_self_and_owner(void *, int, int, int, int);
extern int moby_apply_damage_to_object_pal(void *, void *, int);
extern void anim_start_blended_pal(void *, int, int, int);
extern void saur_beast_flag_id_list(void *);
extern int hero_check_distance_zones(void *, void *, int, int, float, float, int);

/* Runs the Saur-Beast's basic setup and per-frame checks: sets its stats on the first frame,
   keeps it on the ground, and reacts when it is hit (PAL: 50 Hz timings). */
void saur_beast_update_base_pal(Moby *obj) {
 SaurBeastVars *d=obj->pvars; int hit_state; Moby *target_moby;
 if (!obj->state) {
  float height;
  g_active_rider_count++;
  height=coll_probe_ground_height_below(obj->position,0,0.5f);
  d->blocks.move=&d->move.radius;
  obj->position[2]=height;
  d->roar_count=0;
  d->info.look_range=FloatToInt(20.0f);
  d->info.look_height=FloatToInt(12.8f);
  d->reaction.state=26; d->reaction.small_anim=11; d->reaction.big_anim=11; d->reaction.death_anim=13;
  d->reaction.speed=0.120000005f; d->reaction.rise_speed=PAL_SPEED(PER_SEC(4)); d->reaction.gravity=0.006f;
  d->reaction.fall_gravity=0.012f; d->reaction.drag=0.006f;
  d->reaction.behavior=3; d->reaction.radius=0.5f; d->reaction.height=0.5f; d->reaction.bounce=0.4f;
  d->reaction.small_top_time=-1; d->reaction.small_land_time=-1; d->reaction.big_top_time=-1; d->reaction.big_land_time=-1;
  d->reaction.death_top_time=-1; d->reaction.death_land_time=-1; d->reaction.ignores_small=1;
  d->move.radius=1; d->move.clearance=0.25f; d->move.max_step_up=0.6f; d->move.max_step_down=0.6f; d->move.max_slope=DEG(85);
  d->move.walk_angle=DEG(85); d->move.gravity=PAL_ACCEL(PER_SEC_SQ(5));
  moby_set_controller_speed_limits(obj,PAL_ACCEL(PER_SEC_SQ(8)),PAL_SPEED(PER_SEC(4)),PAL_ACCEL(DEG_PER_SEC(4)),PAL_SPEED(PER_SEC(DEG(360))));
  qcopy(d->home,obj->position);
  d->beam_width=1.25f; d->glow_size=d->start_glow_size; d->glow_frames=10;
  d->timer=math_random_int_range(100,583);
  d->info.weight=3; d->info.is_living=1; d->hit_damage=d->info.damage; d->beam_damage=d->info.attack_damage[1]; d->info.aim_height=0.75f;
  moby_set_state(obj,SAUR_BEAST_STANDS,SAUR_BEAST_IS_CALM); anim_play_on_self_and_owner(obj,4,1,0,0);
  obj->anim_speed=math_random_float_range(0.5f,1.25f);
  if (d->linked_moby!=-1) moby_set_state(obj,SAUR_BEAST_STARTS_FIGHT,-1);
 }
 if(obj->in_view && fast_vec_dist(obj->position,g_camera_l11.pos)<24.0f) {moby_update_ground_check(obj);obj->shadow_range=22;}
 if(obj->behavior!=SAUR_BEAST_WAS_HIT) {
  float height=coll_probe_ground_height_below(obj->position,0,0.5f);
  obj->position[2]-=PAL_SPEED(1.1466668f);
  if(obj->position[2]<height) obj->position[2]=height;
 }
 hit_state=moby_apply_damage_to_object_pal(obj,&d->reaction.fade.timer,0);
 if(hit_state) {
  target_moby=(void *)d->info.attacker;
  if(target_moby) {int type=target_moby->oclass; if(type!=MOBY_CLASS_WRENCH && type!=MOBY_CLASS_SHOT_2 && type!=MOBY_CLASS_THROWN_PROJECTILE && type!=MOBY_CLASS_HERO_LIGHTNING_BURST && type!=MOBY_CLASS_JOBIAN_SAUR_BEAST && type) g_enemy_spawn_enabled=0;}
  d->roar_count=0;
  if(d->light_slot>=0) {gfx_free_point_light(d->light_slot);d->light_slot=-1;}
  if(hit_state==5) {*(s32 *)d->reaction.spin=0;d->reaction.spin[1]=PAL_SPEED(PER_SEC(DEG(2880)));}
  if((int)d->target) {
   switch(hit_state) {
   case 1: break;
   case 2: case 3: anim_start_blended_pal(d->target,8,0,2);break;
   case 4: case 5: anim_start_blended_pal(d->target,9,0,2); *(int *)(d->target->pvars+0x26c)=0;break;
   }
  }
  saur_beast_flag_id_list(obj);
  if(!obj->behavior) {
   if(d->start_path!=-1) {moby_set_state(obj,SAUR_BEAST_STARTS_PATH,SAUR_BEAST_IS_ALERT);anim_play_on_self_and_owner(obj,4,3,0,10);}
   else {moby_set_state(obj,SAUR_BEAST_ROAMS,SAUR_BEAST_IS_ALERT);d->call_delay=PAL_FRAMES(math_random_int_range(580,600));anim_play_on_self_and_owner(obj,6,5,0,8);}
  }
 }
 d->attack_kind=hero_check_distance_zones(obj,&d->zone_target,d->far_zone,d->near_zone,d->pos_override,d->near_distance,0);
}
