#include "common.h"
#include "structs/impact.h"
#include "structs/collision.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "structs/checkpoint.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/audio.h"
#include "game/moby.h"
#include "game/animation.h"
#include "game/math.h"

extern CheckpointState g_level_checkpoint_l19;
/* UpdateBreakablePickupSpawner_pal, the PAL copy of UpdateBreakablePickupSpawner: the same C, where EmitGrelbinGlowSprites
   becomes EmitGrelbinGlowSprites_pal; moby_update_aim_target_strength becomes moby_update_aim_target_strength_pal; gfx_start_color_fade becomes
   gfx_start_color_fade_pal; gfx_update_color_fade becomes gfx_update_color_fade_pal; 1.0f / 6.0f becomes 0.20000002f;
   0.15f becomes 0.18f; part_spawn_masked_debris becomes part_spawn_masked_debris_pal. */
#include "pvars/breakable_pickup_spawner.h"
#include "pvars/homing_collectible.h"
#include "structs/moby.h"

extern unsigned char g_moby_nibble_table[];
extern int g_current_map_index SDATA(D_001A79F0);
extern int g_moby_default_word __attribute__((sda));
extern CollisionHit g_collision_hit_l19;
extern void EmitGrelbinGlowSprites_pal(void *);
extern float moby_update_aim_target_strength_pal(void *, void *);
extern void gfx_start_color_fade_pal(void *, void *), gfx_update_color_fade_pal(void *, void *);
extern void part_spawn_masked_debris_pal(void *, int, void *, float, float, float, float, int);
/* Remove the object when its persistence state says so; otherwise apply hit damage
 * and spawn object kind 0x1266 when health runs out. */
void UpdateBreakablePickupSpawner_pal(Moby *moby)
{
 BreakablePickupSpawnerVars *vars;
 Impact *hit_info;
 Moby *drop_moby;
 float *health; ColorFade *color;
 float scratch_a[4] __attribute__((aligned(16))), scratch_b[4] __attribute__((aligned(16)));
 float damage;
 if (moby->mission!=MISSION_NONE) {
  unsigned short id=(unsigned short)moby->uid;
  int saved_count;
  if (g_level_checkpoint_l19.mobys.gone[(short)id] || (saved_count=g_moby_nibble_table[((short)id>>1)+(g_current_map_index<<10)], (id&1) ? ((saved_count>>4)&7) : (saved_count&7))) {DeleteMoby(moby);return;}
 }
 if (!moby_is_in_selected_zone(moby->position)) return;
 vars=moby->pvars;
 if (!moby->state) {
  moby->glow_color=g_moby_default_word;
  moby->position[2]=coll_probe_ground_height_below(moby->position,0,0.5f)-0.1f;
  moby->in_view=1; moby->flags|=MOBY_OWN_MATRIX; moby->anim_speed=0;
  qcopy(scratch_a,moby->position); qcopy(scratch_b,moby->position); scratch_a[2]+=1; scratch_b[2]-=10;
  CollLine(scratch_a,scratch_b,2,moby,0);
  mat_align_to_dir(moby->rot_rows,g_collision_hit_l19.normal.i,0); moby_set_state(moby,1,0);
 }
 if (moby->in_view) EmitGrelbinGlowSprites_pal(moby);
 if (moby->state!=1) return;
 hit_info=moby_get_hit(moby,0x230000,0);
 health=(float *)&vars->info.health;color=&vars->fade;
 damage=moby_update_aim_target_strength_pal(moby,hit_info);
 if(damage>0) {
  *health-=damage;
  color->color[0]=255; color->color[1]=255; color->color[2]=255;
  gfx_start_color_fade_pal(moby,color);
  anim_start_immediate(moby,0,FloatToInt(IntToFloat(vars->info.max_health)-*health)<8 ? FloatToInt(IntToFloat(vars->info.max_health)-*health):7);
  {int sound_index=math_random_int_range(0,2); if(*health>0)PlayMobySound(sound_index,0,moby);}
 }
 moby->hit_slot=MOBY_NO_HIT;gfx_update_color_fade_pal(moby,color);
 if(*health<=0) {
  qzero(scratch_a); scratch_a[2]=0.20000002f;
  if(hit_info)qcopy(scratch_b,hit_info);else {qcopy(scratch_b,moby->position); scratch_b[2]+=2;}
  qzero(scratch_a);scratch_a[2]=PAL_SPEED(0.15f);
  part_spawn_masked_debris_pal(moby, 15, scratch_a, 3, 6, 3, 6, 255);
  drop_moby=CreateMoby(MOBY_CLASS_HOMING_COLLECTIBLE);
  if(drop_moby) {
   drop_moby->alpha=0x50;drop_moby->flags|=0x800;
   drop_moby->scale=drop_moby->pclass->scale*0.65f;
   drop_moby->update_dist=255;drop_moby->draw_dist=255;drop_moby->in_view=1;drop_moby->state=0;drop_moby->command=0;
   qcopy(drop_moby->position,moby->position);refresh_moby_spatial_bounds(drop_moby);moby_copy_hero_light(drop_moby);PlayMobySound(3,0,moby);((HomingCollectibleVars *)drop_moby->pvars)->linked=moby;
  }
  moby->state=2;moby->flags=(moby->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xefff;moby->collision=0;
 }
}
