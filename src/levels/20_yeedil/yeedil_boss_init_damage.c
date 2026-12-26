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
extern void anim_start_blended(char *,int,int,int);
extern char *moby_get_hit(char *,int,int);
extern float moby_update_aim_target_strength(char *,char *);
extern f32 ApproachValue(char *,float,float);
extern int req_push_queue(char *,int);
extern s32 req_launch_queued(char *);
extern void SetDeathBits(char *,int,int);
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
void yeedil_boss_init_damage(Moby *moby) {
 YeedilBossVars *pvars=moby->pvars;
 char *other;
 float health, damage;
 if (moby->state==0) {
  pvars->unk_1854=-1;
  moby->draw_dist=255; moby->update_dist=255;
  { float scale=level_interpolate_by_counter(5,20,1.0f,0.5f);
  pvars->health=pvars->health*scale;
  pvars->unk_24=FloatToInt((float)pvars->unk_24*scale); }
  pvars->unk_54=0.5f; pvars->radius=4.0f;
  pvars->unk_E0=coll_probe_ground_height_below(moby->position,0,0.5f);
  pvars->unk_58=2.0f; pvars->unk_5C=2.0f;
  pvars->unk_60=3.1415927f; pvars->unk_184C=15;
  health=IntToFloat(pvars->unk_24);
  pvars->unk_1828=(2.0f-(float)pvars->unk_182C)*(health*0.33333f);
  yeedil_boss_init_group(moby); yeedil_boss_disable_hazards(moby,0);
  moby->position[2]+=5.0f;
  moby->position[2]=coll_probe_ground_height_below(moby->position,0,0.5f);
  moby->flags|=MOBY_HAS_SHADOW; moby->ray_collision=2;
  moby_set_state(moby,24,6);
  if (moby->next_seq!=1) anim_start_blended(moby,1,0,0);
  pvars->unk_48=FloatToInt(15.0f);
  pvars->unk_4A=FloatToInt(12.8f);
  moby->flags|=MOBY_IS_TARGET;
  qcopy(pvars->unk_17E0,moby->position);
 }
 if (moby->behavior==6) return;
 moby->scale=moby->pclass->scale*g_yeedil_boss_scale;
 pvars->unk_30=g_yeedil_boss_init_value;
 other=moby_get_hit(moby,0x10000,0);
 if(other && (other=*(char **)(other+0x20))) {
  switch (*(short *)(other+0xAA)) { case 0x5DE: case 0x3A6: case MOBY_CLASS_MEGACORP_TROOPER_LEGS: moby->hit_slot=MOBY_NO_HIT; }
 }
 damage=moby_update_aim_target_strength(moby,moby_get_hit(moby,0x10000,0));
 ApproachValue(&pvars->health,0.0f,damage); moby->hit_slot=MOBY_NO_HIT;
 health=pvars->health;
 if(health<=0.0f || pvars->unk_2E==2) {
  pvars->health=0.0f;
  if(!req_push_queue(g_request_l20_queue,0xA1)) goto done;
  if(pvars->unk_2E!=2) SetDeathBits(moby,0,3);
  req_push_queue(g_request_l20_queue,0xA0); req_launch_queued(g_request_l20_queue);
  moby_set_state(moby,17,6); game_set_stored_value_pair(moby_start_screen_effect_state,moby);
 } else if(health<=pvars->unk_1828) {
  moby_set_state(moby,15,5); ++pvars->unk_182C;
  health=IntToFloat(pvars->unk_24);
  pvars->unk_1804=0.0f; pvars->unk_1800=0.0f;
  pvars->unk_1828=(2.0f-(float)pvars->unk_182C)*(health*0.33333f);
  if(pvars->unk_182C==2) group_activate_waiting_members(pvars->group_244,-1.0f);
 } else if(damage!=0.0f && (other=pvars->unk_38) && *(short *)(other+0xAA)==0x12D3) {
  moby_set_state(moby,15,5); pvars->unk_1804=0.0f; pvars->unk_1800=0.0f; moby->unk_BC=1;
 }
done:
 pvars->unk_2E=1;
 weapon_select_aim_target(moby,pvars->unk_220,64.0f,0.0f,0,0);
 qcopy(moby->position,pvars->unk_17E0);
 if(moby->rot[0]!=0.0f || moby->rot[1]!=0.0f) {
  moby->rot[1]=0.0f; moby->rot[0]=0.0f; euler_rotation_basis(moby->rot_rows,moby->rot);
 }
}
