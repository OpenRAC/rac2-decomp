#include "common.h"
#include "structs/moby.h"
#include "pvars/yeedil_boss.h"
extern float level_interpolate_by_counter(int,int,float,float);
extern int FloatToInt(float);
extern float IntToFloat(int);
extern float coll_probe_ground_height_below(char *,int,float);
extern void yeedil_boss_init_group(char *);
extern void yeedil_boss_disable_hazards(char *,int);
extern void moby_set_state(char *,int,int);
extern void anim_start_blended_pal(char *,int,int,int);
extern char *moby_get_hit(char *,int,int);
extern float moby_update_aim_target_strength_pal(char *,char *);
extern f32 ApproachValue(char *,float,float);
extern int req_push_queue(char *,int);
extern s32 req_launch_queued(char *);
extern void SetDeathBits_pal(char *,int,int);
extern void game_set_stored_value_pair(void (*)(int),char *);
extern void moby_start_screen_effect_state(int);
extern void group_activate_waiting_members(int,float);
/* EE keeps integer and floating arguments in independent register banks. */
extern int weapon_select_aim_target(char *,int,float,float,int,int);
extern void euler_rotation_basis(char *,char *);
extern const float g_yeedil_boss_scale __attribute__((sda));
extern const float g_yeedil_boss_init_value __attribute__((sda));
extern char g_request_l20_queue[];
/* Sets up the big enemy when it first appears and handles its health. It reacts to hits, switches phase at low health and starts the death sequence. */
void yeedil_boss_init_damage_pal(Moby *moby) {
 YeedilBossVars *pvars=moby->pvars;
 char *other;
 float health, damage;
 if (moby->state==0) {
  pvars->sound=-1;
  moby->draw_dist=255; moby->update_dist=255;
  { float scale=level_interpolate_by_counter(5,20,1.0f,0.5f);
  pvars->info.health=pvars->info.health*scale;
  pvars->info.max_health=FloatToInt((float)pvars->info.max_health*scale); }
  pvars->move.clearance=0.5f; pvars->move.radius=4.0f;
  pvars->move.ground_height=coll_probe_ground_height_below(moby->position,0,0.5f);
  pvars->move.max_step_up=2.0f; pvars->move.max_step_down=2.0f;
  pvars->move.max_slope=3.1415927f; pvars->attack_mask=15;
  health=IntToFloat(pvars->info.max_health);
  pvars->next_health=(2.0f-(float)pvars->stage)*(health*0.33333f);
  yeedil_boss_init_group(moby); yeedil_boss_disable_hazards(moby,0);
  moby->position[2]+=5.0f;
  moby->position[2]=coll_probe_ground_height_below(moby->position,0,0.5f);
  moby->flags|=MOBY_HAS_SHADOW; moby->ray_collision=2;
  moby_set_state(moby,24,6);
  if (moby->next_seq!=1) anim_start_blended_pal(moby,1,0,0);
  pvars->info.look_range=FloatToInt(15.0f);
  pvars->info.look_height=FloatToInt(12.8f);
  moby->flags|=MOBY_IS_TARGET;
  qcopy(pvars->home,moby->position);
 }
 if (moby->behavior==6) return;
 moby->scale=moby->pclass->scale*g_yeedil_boss_scale;
 pvars->info.aim_height=g_yeedil_boss_init_value;
 other=moby_get_hit(moby,0x10000,0);
 if(other && (other=*(char **)(other+0x20))) {
  switch (*(short *)(other+0xAA)) { case 0x5DE: case 0x3A6: case MOBY_CLASS_MEGACORP_TROOPER_LEGS: moby->hit_slot=MOBY_NO_HIT; }
 }
 damage=moby_update_aim_target_strength_pal(moby,moby_get_hit(moby,0x10000,0));
 ApproachValue(&pvars->info.health,0.0f,damage); moby->hit_slot=MOBY_NO_HIT;
 health=pvars->info.health;
 if(health<=0.0f || pvars->info.morph==2) {
  pvars->info.health=0.0f;
  if (req_push_queue(g_request_l20_queue,0xA1)) {
      if(pvars->info.morph!=2) SetDeathBits_pal(moby,0,3);
      req_push_queue(g_request_l20_queue,0xA0); req_launch_queued(g_request_l20_queue);
      moby_set_state(moby,17,6); game_set_stored_value_pair(moby_start_screen_effect_state,moby);
  }
 } else if(health<=pvars->next_health) {
  moby_set_state(moby,15,5); ++pvars->stage;
  health=IntToFloat(pvars->info.max_health);
  pvars->grab_turn=0.0f; pvars->tilt=0.0f;
  pvars->next_health=(2.0f-(float)pvars->stage)*(health*0.33333f);
  if(pvars->stage==2) group_activate_waiting_members(pvars->group_244,-1.0f);
 } else if(damage!=0.0f && (other=(void *)pvars->info.attacker) && *(short *)(other+0xAA)==0x12D3) {
  moby_set_state(moby,15,5); pvars->grab_turn=0.0f; pvars->tilt=0.0f; moby->command=1;
 }
 pvars->info.morph=1;
 weapon_select_aim_target(moby,pvars->aim_target,64.0f,0.0f,0,0);
 qcopy(moby->position,pvars->home);
 if(moby->rot[0]!=0.0f || moby->rot[1]!=0.0f) {
  moby->rot[1]=0.0f; moby->rot[0]=0.0f; euler_rotation_basis(moby->rot_rows,moby->rot);
 }
}
