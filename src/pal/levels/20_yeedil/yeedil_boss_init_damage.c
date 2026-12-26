#include "include_asm.h"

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
extern int weapon_select_aim_target(char *,int,float,float,int,int);
extern void euler_rotation_basis(char *,char *);
extern const float g_yeedil_boss_scale __attribute__((sda));
extern const float g_yeedil_boss_init_value __attribute__((sda));
extern char g_request_l20_queue[];

/* Sets up the big enemy when it first appears and handles its health. It reacts to hits, switches phase at low health and starts the death sequence. (PAL) */
void yeedil_boss_init_damage_pal(Moby *obj) {
 YeedilBossVars *vars=obj->pvars;
 char *effect;
 float health, strength;
 if (obj->state==0) {
  vars->unk_1854=-1;
  obj->draw_dist=255; obj->update_dist=255;
  { float scale=level_interpolate_by_counter(5,20,1.0f,0.5f);
  vars->health=vars->health*scale;
  vars->unk_24=FloatToInt((float)vars->unk_24*scale); }
  vars->unk_54=0.5f; vars->radius=4.0f;
  vars->unk_E0=coll_probe_ground_height_below(obj->position,0,0.5f);
  vars->unk_58=2.0f; vars->unk_5C=2.0f;
  vars->unk_60=3.1415927f; vars->unk_184C=15;
  health=IntToFloat(vars->unk_24);
  vars->unk_1828=(2.0f-(float)vars->unk_182C)*(health*0.33333f);
  yeedil_boss_init_group(obj); yeedil_boss_disable_hazards(obj,0);
  obj->position[2]+=5.0f;
  obj->position[2]=coll_probe_ground_height_below(obj->position,0,0.5f);
  obj->flags|=MOBY_HAS_SHADOW; obj->ray_collision=2;
  moby_set_state(obj,24,6);
  if (obj->next_seq!=1) anim_start_blended_pal(obj,1,0,0);
  vars->unk_48=FloatToInt(15.0f);
  vars->unk_4A=FloatToInt(12.8f);
  obj->flags|=MOBY_IS_TARGET;
  qcopy(vars->unk_17E0,obj->position);
 }
 if (obj->behavior==6) return;
 obj->scale=obj->pclass->scale*g_yeedil_boss_scale;
 vars->unk_30=g_yeedil_boss_init_value;
 effect=moby_get_hit(obj,0x10000,0);
 if(effect && (effect=*(char **)(effect+0x20))) {
  switch (*(short *)(effect+0xAA)) { case 0x5DE: case 0x3A6: case 0xD0F: obj->hit_slot=MOBY_NO_HIT; }
 }
 strength=moby_update_aim_target_strength_pal(obj,moby_get_hit(obj,0x10000,0));
 ApproachValue(&vars->health,0.0f,strength); obj->hit_slot=MOBY_NO_HIT;
 health=vars->health;
 if(health<=0.0f || vars->unk_2E==2) {
  vars->health=0.0f;
  if(!req_push_queue(g_request_l20_queue,0xA1)) goto done;
  if(vars->unk_2E!=2) SetDeathBits_pal(obj,0,3);
  req_push_queue(g_request_l20_queue,0xA0); req_launch_queued(g_request_l20_queue);
  moby_set_state(obj,17,6); game_set_stored_value_pair(moby_start_screen_effect_state,obj);
 } else if(health<=vars->unk_1828) {
  moby_set_state(obj,15,5); ++vars->unk_182C;
  health=IntToFloat(vars->unk_24);
  vars->unk_1804=0.0f; vars->unk_1800=0.0f;
  vars->unk_1828=(2.0f-(float)vars->unk_182C)*(health*0.33333f);
  if(vars->unk_182C==2) group_activate_waiting_members(vars->group_244,-1.0f);
 } else if(strength!=0.0f && (effect=vars->unk_38) && *(short *)(effect+0xAA)==0x12D3) {
  moby_set_state(obj,15,5); vars->unk_1804=0.0f; vars->unk_1800=0.0f; obj->unk_BC=1;
 }
done:
 vars->unk_2E=1;
 weapon_select_aim_target(obj,vars->unk_220,64.0f,0.0f,0,0);
 qcopy(obj->position,vars->unk_17E0);
 if(obj->rot[0]!=0.0f || obj->rot[1]!=0.0f) {
  obj->rot[1]=0.0f; obj->rot[0]=0.0f; euler_rotation_basis(obj->rot_rows,obj->rot);
 }
}
