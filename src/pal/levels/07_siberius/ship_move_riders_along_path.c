#include "common.h"
#include "structs/path.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/particles.h"
#include "game/moby.h"
#include "game/camera.h"
/* ship_move_riders_along_path_pal, the PAL copy of ship_move_riders_along_path: the same C, where rename ship_update_attached_parts becomes ship_update_attached_parts_pal; rename hero_record_play_counters becomes hero_record_play_counters_pal. */
/* ship_move_riders_along_path_pal: the five path riders' update (Siberius). A unit of its own for -G8 and
 * -frac2-frame-pointer-liveness (config/cflags.txt): without the option flow keeps $fp, which
 * holds the rider index here, live after the loop, and reorg annuls the slot of the first
 * player-mode test (bnel where retail has bne, docs/build/compiler-notes.md). */
#include "moby_classes.h"
#include "pvars/siberius_ship.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern void path_compute_heading_and_tilt(void *,f32,void *,f32);
extern void snow_emitter_update_effect(f32);
extern void swingshot_nodes_update_attached(void *);
extern void path_upload_points_to_world(void *,s32);
extern void ship_update_attached_parts_pal(void *);
extern void hero_record_play_counters_pal(void);
extern LevelPath *g_paths_l07[];
extern u8 *g_turret_target_moby_l07 MACRO_ADDR;
extern u8 g_ship_sound_table[];
extern CameraSystem g_camera_l07;
extern f32 g_ship_rider_height_step __attribute__((sda));
extern f32 g_ship_rider_turn_step __attribute__((sda));
extern f32 g_ship_rider_bend __attribute__((sda));
typedef struct {u8 pad[0xe0];f32 pathpos[5];u8 *objects[5];u8 pad108[0x1a0-0x108];f32 target;f32 speed;} State;
/* Moves the five path riders along their path every frame and updates their sounds and effects. Also handles the player standing on one of them (PAL: 50 Hz timings). */
void ship_move_riders_along_path_pal(Moby *moby)
{
 f32 old_position[4],old_rotation[4],delta[4],relative[4];
 s32 wheel,sound_id;
 f32 step,target,speed,bend;
 Moby *child;
 u8 *child_vars;
 SiberiusShipVars *vars=moby->pvars;
 VoicePoolRow *sound_slot;
 s32 path_id=vars->pathid;
 LevelPath *path;
 State *ship_state=(State *)vars;
 g_turret_target_moby_l07=0;
 path=(int *)g_paths_l07[path_id];
 target=ship_state->target;
 speed=ship_state->speed;
 ApproachValue(&vars->fly_height,target,speed);
 sound_slot=VOICE_ROW(vars->sound);
 if((u8 *)sound_slot->voice.moby!=moby || !sound_slot->voice.state) vars->sound=PlayMobySound(2,12,moby);
 sound_id=vars->sound;
 if(sound_id!=-1) qcopy(g_ship_sound_table+sound_id*0x70,g_camera_l07.pos);
 {
 s32 i;
 for(i=0;i<5;i++) {
  child=ship_state->objects[i];
  child_vars=child->pvars;
  qcopy_nc(old_position,child->position);
  qcopy_nc(old_rotation,child->rot);
  path_sample_position((int *)path,1,child->position,child->rot,0,ship_state->pathpos[i]);
  bend=g_ship_rider_bend;
  child->position[2]+=g_ship_rider_height_step;
  path_compute_heading_and_tilt((int *)path,ship_state->pathpos[i],child->rot,bend);
  refresh_moby_spatial_bounds(child);
  ship_state->pathpos[i]+=vars->fly_height;
  if(ship_state->pathpos[i]>=(f32)path->count) ship_state->pathpos[i]-=(f32)path->count;
  step=g_ship_rider_turn_step*PAL_SPEED(DEG_PER_SEC(1));
  for(wheel=0;wheel<8;wheel++) *(f32 *)(child_vars+0x15b4+wheel*0x20)=FastAddRotations(*(f32 *)(child_vars+0x15b4+wheel*0x20),step);
  FastVecSub(delta,child->position,old_position);
  moby_ride_from_poses(child_vars+0x20,delta,old_rotation,child->rot);
  if(g_hero.platform_moby==child || (*(u8 **)(child_vars+0x108) && g_hero.platform_moby==*(u8 **)(child_vars+0x108)) || (*(u8 **)(child_vars+0x10c) && g_hero.platform_moby==*(u8 **)(child_vars+0x10c))) {
   g_turret_target_moby_l07=child;
   snow_emitter_update_effect(ship_state->pathpos[i]);
  }
  cam_mode_noop(child);
  swingshot_nodes_update_attached(child);
  path_upload_points_to_world(child,i);
  moby_build_matrix(child);
  if(child->oclass==MOBY_CLASS_SIBERIUS_SHIP || child->oclass==MOBY_CLASS_SIBERIUS_SHIP_3) ship_update_attached_parts_pal(child);
  if(g_turret_target_moby_l07) {
   FastVecSub(relative,g_hero.motion.pos,g_turret_target_moby_l07+0x10);
   vec_transform_by_object_or_given(g_turret_target_moby_l07,relative,relative,0);
   if(relative[2]<-3.0f && g_hero.ground_moby==0) hero_record_play_counters_pal();
  }
  if(g_hero.ground_moby==0 && g_hero.ground_distance<1.0f) hero_record_play_counters_pal();
 }
}
}
