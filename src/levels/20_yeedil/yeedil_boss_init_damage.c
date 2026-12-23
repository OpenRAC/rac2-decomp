#include "common.h"
extern float level_interpolate_by_counter(int,int,float,float);
extern int FloatToInt(float);
extern float IntToFloat(int);
extern float coll_probe_ground_height_below(char *,int,float);
extern void yeedil_boss_init_group(char *);
extern void yeedil_boss_disable_hazards(char *,int);
extern void moby_set_state(char *,int,int);
extern void anim_start_blended(char *,int,int,int);
extern char *part_find_owned_effect_slot(char *,int,int);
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
void yeedil_boss_init_damage(char *moby) {
 char *pvars=*(char **)(moby+0x68), *other;
 float health, damage;
 if (*(u8 *)(moby+0x20)==0) {
  *(int *)(pvars+0x1854)=-1;
  *(short *)(moby+0x32)=255; *(u8 *)(moby+0x30)=255;
  { float scale=level_interpolate_by_counter(5,20,1.0f,0.5f);
  *(float *)(pvars+0x20)=*(float *)(pvars+0x20)*scale;
  *(short *)(pvars+0x24)=FloatToInt((float)*(short *)(pvars+0x24)*scale); }
  *(float *)(pvars+0x54)=0.5f; *(float *)(pvars+0x50)=4.0f;
  *(float *)(pvars+0xE0)=coll_probe_ground_height_below(moby+0x10,0,0.5f);
  *(float *)(pvars+0x58)=2.0f; *(float *)(pvars+0x5C)=2.0f;
  *(float *)(pvars+0x60)=3.1415927f; *(int *)(pvars+0x184C)=15;
  health=IntToFloat(*(short *)(pvars+0x24));
  *(float *)(pvars+0x1828)=(2.0f-(float)*(int *)(pvars+0x182C))*(health*0.33333f);
  yeedil_boss_init_group(moby); yeedil_boss_disable_hazards(moby,0);
  *(float *)(moby+0x18)+=5.0f;
  *(float *)(moby+0x18)=coll_probe_ground_height_below(moby+0x10,0,0.5f);
  *(u16 *)(moby+0x34)|=0x400; *(int *)(moby+0x9C)=2;
  moby_set_state(moby,24,6);
  if (*(u8 *)(moby+0x43)!=1) anim_start_blended(moby,1,0,0);
  *(u8 *)(pvars+0x48)=FloatToInt(15.0f);
  *(u8 *)(pvars+0x4A)=FloatToInt(12.8f);
  *(u16 *)(moby+0x34)|=0x1000;
  qcopy(pvars+0x17E0,moby+0x10);
 }
 if (*(u8 *)(moby+0x95)==6) return;
 *(float *)(moby+0x2C)=*(float *)(*(char **)(moby+0x24)+0x24)*g_yeedil_boss_scale;
 *(float *)(pvars+0x30)=g_yeedil_boss_init_value;
 other=part_find_owned_effect_slot(moby,0x10000,0);
 if(other && (other=*(char **)(other+0x20))) {
  switch (*(short *)(other+0xAA)) { case 0x5DE: case 0x3A6: case MOBY_CLASS_MEGACORP_TROOPER_LEGS: *(u8 *)(moby+0xA8)=255; }
 }
 damage=moby_update_aim_target_strength(moby,part_find_owned_effect_slot(moby,0x10000,0));
 ApproachValue(pvars+0x20,0.0f,damage); *(u8 *)(moby+0xA8)=255;
 health=*(float *)(pvars+0x20);
 if(health<=0.0f || *(u8 *)(pvars+0x2E)==2) {
  *(float *)(pvars+0x20)=0.0f;
  if(!req_push_queue(g_request_l20_queue,0xA1)) goto done;
  if(*(u8 *)(pvars+0x2E)!=2) SetDeathBits(moby,0,3);
  req_push_queue(g_request_l20_queue,0xA0); req_launch_queued(g_request_l20_queue);
  moby_set_state(moby,17,6); game_set_stored_value_pair(moby_start_screen_effect_state,moby);
 } else if(health<=*(float *)(pvars+0x1828)) {
  moby_set_state(moby,15,5); ++*(int *)(pvars+0x182C);
  health=IntToFloat(*(short *)(pvars+0x24));
  *(float *)(pvars+0x1804)=0.0f; *(float *)(pvars+0x1800)=0.0f;
  *(float *)(pvars+0x1828)=(2.0f-(float)*(int *)(pvars+0x182C))*(health*0.33333f);
  if(*(int *)(pvars+0x182C)==2) group_activate_waiting_members(*(int *)(pvars+0x244),-1.0f);
 } else if(damage!=0.0f && (other=*(char **)(pvars+0x38)) && *(short *)(other+0xAA)==0x12D3) {
  moby_set_state(moby,15,5); *(float *)(pvars+0x1804)=0.0f; *(float *)(pvars+0x1800)=0.0f; *(u8 *)(moby+0xBC)=1;
 }
done:
 *(u8 *)(pvars+0x2E)=1;
 weapon_select_aim_target(moby,*(int *)(pvars+0x220),64.0f,0.0f,0,0);
 qcopy(moby+0x10,pvars+0x17E0);
 if(*(float *)(moby+0xF0)!=0.0f || *(float *)(moby+0xF4)!=0.0f) {
  *(float *)(moby+0xF4)=0.0f; *(float *)(moby+0xF0)=0.0f; euler_rotation_basis(moby+0xC0,moby+0xF0);
 }
}
