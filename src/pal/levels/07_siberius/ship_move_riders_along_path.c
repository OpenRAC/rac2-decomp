#include "names.h"
/* func_PAL_L07_00413B40, the PAL copy of func_L07_0040EC08: the same C, where rename func_L07_0040F0D0 becomes func_PAL_L07_00414008; rename func_L00_002B30E8 becomes func_PAL_L00_002B3000. */
/* func_PAL_L07_00413B40: the five path riders' update (Siberius). A unit of its own for -G8 and
 * -frac2-frame-pointer-liveness (config/cflags.txt): without the option flow keeps $fp, which
 * holds the rider index here, live after the loop, and reorg annuls the slot of the first
 * player-mode test (bnel where retail has bne, docs/build/compiler-notes.md). */
#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SiberiusSiberiusShipVars {
    /* 0x00 */ u8 pad_00[0x90];
    /* 0x90 */ s32 pathid;
    /* 0x94 */ u8 pad_94[0x88];
    /* 0x11C */ f32 unk_11C;
    /* 0x120 */ u8 pad_120[0x8C];
    /* 0x1AC */ s32 sound;
} SiberiusSiberiusShipVars;

extern f32 ApproachValue(void *,f32,f32);
extern s32 PlayMobySound(s32,s32,void *);
extern void path_sample_position(void *,s32,void *,void *,s32,f32);
extern void path_compute_heading_and_tilt(void *,f32,void *,f32);
extern void func_002A0F48(void *);
extern f32 FastAddRotations(f32,f32);
extern void FastVecSub(void *,void *,void *);
extern void mat_combine_and_store(void *,void *,void *,void *);
extern void snow_emitter_update_effect(f32);
extern void cam_mode_noop(void *);
extern void swingshot_nodes_update_attached(void *);
extern void path_upload_points_to_world(void *,s32);
extern void moby_build_matrix(void *);
extern void ship_update_attached_parts_pal(void *);
extern void vec_transform_by_object_or_given(void *,void *,void *,s32);
extern void hero_record_play_counters_pal(void);
extern s32 *g_path_l07_table[];
extern u8 *g_snowfall_target_moby MACRO_ADDR;
extern SoundVoices g_sound_state;
extern u8 g_ship_sound_table[];
extern u8 g_hero_position_block[];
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
 SiberiusSiberiusShipVars *vars=moby->pvars;
 VoicePoolRow *sound_slot;
 s32 path_id=vars->pathid;
 s32 *path;
 State *ship_state=(State *)vars;
 g_snowfall_target_moby=0;
 path=g_path_l07_table[path_id];
 target=ship_state->target;
 speed=ship_state->speed;
 ApproachValue(&vars->unk_11C,target,speed);
 sound_slot=VOICE_ROW(vars->sound);
 if((u8 *)sound_slot->voice.moby!=moby || !sound_slot->voice.state) vars->sound=PlayMobySound(2,12,moby);
 sound_id=vars->sound;
 if(sound_id!=-1) qcopy(g_ship_sound_table+sound_id*0x70,g_hero_position_block);
 {
 s32 i;
 for(i=0;i<5;i++) {
  child=ship_state->objects[i];
  child_vars=child->pvars;
  qcopy_nc(old_position,child->position);
  qcopy_nc(old_rotation,child->rot);
  path_sample_position(path,1,child->position,child->rot,0,ship_state->pathpos[i]);
  bend=g_ship_rider_bend;
  child->position[2]+=g_ship_rider_height_step;
  path_compute_heading_and_tilt(path,ship_state->pathpos[i],child->rot,bend);
  func_002A0F48(child);
  ship_state->pathpos[i]+=vars->unk_11C;
  if(ship_state->pathpos[i]>=(f32)path[0]) ship_state->pathpos[i]-=(f32)path[0];
  step=g_ship_rider_turn_step*0.0003490659f;
  for(wheel=0;wheel<8;wheel++) *(f32 *)(child_vars+0x15b4+wheel*0x20)=FastAddRotations(*(f32 *)(child_vars+0x15b4+wheel*0x20),step);
  FastVecSub(delta,child->position,old_position);
  mat_combine_and_store(child_vars+0x20,delta,old_rotation,child->rot);
  if(g_hero.platform_moby==child || (*(u8 **)(child_vars+0x108) && g_hero.platform_moby==*(u8 **)(child_vars+0x108)) || (*(u8 **)(child_vars+0x10c) && g_hero.platform_moby==*(u8 **)(child_vars+0x10c))) {
   g_snowfall_target_moby=child;
   snow_emitter_update_effect(ship_state->pathpos[i]);
  }
  cam_mode_noop(child);
  swingshot_nodes_update_attached(child);
  path_upload_points_to_world(child,i);
  moby_build_matrix(child);
  if(child->oclass==0x11d9 || child->oclass==0x11db) ship_update_attached_parts_pal(child);
  if(g_snowfall_target_moby) {
   FastVecSub(relative,(&g_hero.motion),g_snowfall_target_moby+0x10);
   vec_transform_by_object_or_given(g_snowfall_target_moby,relative,relative,0);
   if(relative[2]<-3.0f && g_hero.ground_moby==0) hero_record_play_counters_pal();
  }
  if(g_hero.ground_moby==0 && g_hero.ground_distance<1.0f) hero_record_play_counters_pal();
 }
}
}
