#include "common.h"
#include "pvars/patrol_drone.h"
#include "structs/voice.h"
#include "structs/moby.h"

extern unsigned char *moby_get_private_value_0(unsigned char *);
extern void moby_set_state(unsigned char *, int, int);
extern int FloatToInt(float);
extern int track_count_entries(unsigned char *);
extern void DeleteMoby(unsigned char *);
extern void path_measure_start_followers(unsigned char *);
extern int PlayMobySound(void *, int, unsigned char *);
extern unsigned char *g_patrol_drone_sound_primary __attribute__((sda));
extern unsigned char *g_path_l09_table[];
extern SoundVoices g_sound_state;
/* Initializes the record channels and selects its initial track state. */
/* Sets up the moby's starting values, then either prepares it as a parent object or starts it at the first point of its path. */
void patrol_drone_init(Moby *moby) {
 PatrolDroneVars *vars = moby->pvars;
 moby_get_private_value_0(moby)[14] = 1;
 vars->reaction.state=2; vars->reaction.behavior=2; vars->reaction.small_anim=1; vars->reaction.big_anim=1; vars->reaction.death_anim=1; vars->reaction.tumble_anim=1;
 vars->reaction.speed=0.016666668f; vars->reaction.rise_speed=0.016666668f;
 vars->reaction.gravity=0.004166667f; vars->reaction.fall_gravity=0.008333334f;
 vars->reaction.drag=0.004166667f; vars->reaction.radius=1.0f;
 vars->reaction.height=-0.25f; vars->reaction.bounce=0.4f;

 vars->reaction.small_top_time=7; vars->reaction.small_land_time=12; vars->reaction.big_top_time=3; vars->reaction.big_land_time=5;
 vars->reaction.death_top_time=10; vars->reaction.death_land_time=17; vars->reaction.no_motion=1; vars->unk_441=0;
 if (vars->unk_3D6==1) {
  moby->collision=0; moby->update_dist=255;
  moby->flags=(moby->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xEFFF;
  moby_set_state(moby,5,-1);
  vars->info.look_range=FloatToInt(17.0f); vars->info.look_height=FloatToInt(6.0f);
  vars->unk_424=track_count_entries(moby);
 } else {
  if (vars->unk_314==-1 || !*(int *)g_path_l09_table[vars->unk_314] || vars->unk_318==-1 || !*(int *)g_path_l09_table[vars->unk_318]) {DeleteMoby(moby);return;}
  vars->info.weight=3;
  qcopy_nc(moby->position,g_path_l09_table[vars->unk_314]+0x10);
  qcopy_nc(vars->point,g_path_l09_table[vars->unk_318]+0x10);
  path_measure_start_followers(moby);
  vars->unk_328=1; vars->unk_43C=-1.0f;
  vars->unk_380=vars->unk_3B4=vars->unk_3B8=
  vars->unk_3BC=vars->unk_3A0=vars->unk_3A4=vars->unk_3A8=0.0f;
  vars->unk_42C=0;
  vars->unk_3CC=vars->unk_3C8=vars->unk_3C4=vars->unk_3C0=vars->unk_384=0.0f;
  vars->unk_3D0=moby->rot[2]; vars->unk_3D4=0; *(s32 *)&vars->target=0;
  vars->unk_3E8=vars->unk_3E4=vars->unk_3D8=0.0f;
  moby_set_state(moby,1,-1);
  {VoicePoolRow *sound_entry = VOICE_ROW(vars->sound);
   if ((unsigned char *)sound_entry->voice.moby!=moby || !sound_entry->voice.state) vars->sound=PlayMobySound(g_patrol_drone_sound_primary,4,moby);
  }
 }
}
