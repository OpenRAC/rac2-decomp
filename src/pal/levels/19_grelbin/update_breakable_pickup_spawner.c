#include "names.h"
/* func_PAL_L19_00425AE0, the PAL copy of func_L19_004203F0: the same C, where func_L19_00423270
   becomes func_PAL_L19_004289C0; func_002A96A0 becomes func_PAL_002AA108; func_002AB800 becomes
   func_PAL_002AC290; func_002AB8C0 becomes func_PAL_002AC3C0; 1.0f / 6.0f becomes 0.20000002f;
   0.15f becomes 0.18f; func_002B0A68 becomes func_PAL_002B15D8. */
#include "common.h"
#include "pvars/breakable_pickup_spawner.h"
#include "pvars/homing_collectible.h"
#include "structs/moby.h"
extern unsigned char g_moby_nibble_table[];
extern struct { char pad[0x464]; u8 state[0]; } g_trigger_active_table;
extern int g_current_map_index SDATA(D_001A79F0);
extern int g_moby_default_word __attribute__((sda));
extern char g_hit_matrix_buf[];
extern void DeleteMoby(void *);
extern int moby_is_in_selected_zone(void *);
extern float coll_probe_ground_height_below(void *, int, float);
extern int CollLine(void *, void *, int, void *, void *);
extern void mat_align_to_dir(void *, void *, void *), moby_set_state(void *, int, int), EmitGrelbinGlowSprites_pal(void *);
extern void *moby_get_hit(void *, int, int);
extern float moby_update_aim_target_strength_pal(void *, void *), IntToFloat(int);
extern int FloatToInt(float);
extern void gfx_start_color_fade_pal(void *, void *), anim_start_immediate(void *, int, int), gfx_update_color_fade_pal(void *, void *);
extern int math_random_int_range(int,int);
extern int PlayMobySound(int,int,void *);
extern void part_spawn_masked_debris_pal(void *, int, void *, float, float, float, float, int);
extern void func_002A0F48(void *), hero_copy_field_to_moby(void *);
/* Remove the object when its persistence state says so; otherwise apply hit damage
 * and spawn object kind 0x1266 when health runs out. */
void UpdateBreakablePickupSpawner_pal(Moby *moby)
{
 BreakablePickupSpawnerVars *vars;
 char *hit_info;
 Moby *drop_moby;
 float *health; char *color;
 float scratch_a[4] __attribute__((aligned(16))), scratch_b[4] __attribute__((aligned(16)));
 float damage;
 if (moby->mission!=255) {
  unsigned short id=(unsigned short)moby->uid;
  int saved_count;
  if (g_trigger_active_table.state[(short)id] || (saved_count=g_moby_nibble_table[((short)id>>1)+(g_current_map_index<<10)], (id&1) ? ((saved_count>>4)&7) : (saved_count&7))) {DeleteMoby(moby);return;}
 }
 if (!moby_is_in_selected_zone(moby->position)) return;
 vars=moby->pvars;
 if (!moby->state) {
  moby->glow_color=g_moby_default_word;
  moby->position[2]=coll_probe_ground_height_below(moby->position,0,0.5f)-0.1f;
  moby->in_view=1; moby->flags|=0x100; *(int *)&moby->anim_speed=0;
  qcopy(scratch_a,moby->position); qcopy(scratch_b,moby->position); scratch_a[2]+=1; scratch_b[2]-=10;
  CollLine(scratch_a,scratch_b,2,moby,0);
  mat_align_to_dir(moby->rot_rows,g_hit_matrix_buf,0); moby_set_state(moby,1,0);
 }
 if (moby->in_view) EmitGrelbinGlowSprites_pal(moby);
 if (moby->state!=1) return;
 hit_info=moby_get_hit(moby,0x230000,0);
 health=(float *)&vars->info.health;color=(char *)vars+0x50;
 damage=moby_update_aim_target_strength_pal(moby,hit_info);
 if(damage>0) {
  *health-=damage;
  *(u8 *)(color+7)=255; *(u8 *)(color+8)=255; *(u8 *)(color+9)=255;
  gfx_start_color_fade_pal(moby,color);
  anim_start_immediate(moby,0,FloatToInt(IntToFloat(vars->info.max_health)-*health)<8 ? FloatToInt(IntToFloat(vars->info.max_health)-*health):7);
  {int sound_index=math_random_int_range(0,2); if(*health>0)PlayMobySound(sound_index,0,moby);}
 }
 moby->hit_slot=255;gfx_update_color_fade_pal(moby,color);
 if(*health<=0) {
  qzero(scratch_a); scratch_a[2]=0.20000002f;
  if(hit_info)qcopy(scratch_b,hit_info);else {qcopy(scratch_b,moby->position); scratch_b[2]+=2;}
  qzero(scratch_a);scratch_a[2]=0.18f;
  part_spawn_masked_debris_pal(moby,15,scratch_a,3,6,3,6,255);
  drop_moby=CreateMoby(0x1266);
  if(drop_moby) {
   drop_moby->alpha=0x50;drop_moby->flags|=0x800;
   drop_moby->scale=drop_moby->pclass->scale*0.65f;
   drop_moby->update_dist=255;drop_moby->draw_dist=255;drop_moby->in_view=1;drop_moby->state=0;drop_moby->command=0;
   qcopy(drop_moby->position,moby->position);func_002A0F48(drop_moby);hero_copy_field_to_moby(drop_moby);PlayMobySound(3,0,moby);((HomingCollectibleVars *)drop_moby->pvars)->linked=moby;
  }
  moby->state=2;moby->flags=(moby->flags|0x41)&0xefff;moby->collision=0;
 }
}
