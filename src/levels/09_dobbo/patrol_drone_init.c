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
 vars->reaction.death_top_time=10; vars->reaction.death_land_time=17; vars->reaction.no_motion=1; vars->is_diving=0;
 if (vars->turn_kind==1) {
  moby->collision=0; moby->update_dist=255;
  moby->flags=(moby->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xEFFF;
  moby_set_state(moby,5,-1);
  vars->info.look_range=FloatToInt(17.0f); vars->info.look_height=FloatToInt(6.0f);
  vars->entry_count=track_count_entries(moby);
 } else {
  if (vars->start_path==-1 || !*(int *)g_path_l09_table[vars->start_path] || vars->path==-1 || !*(int *)g_path_l09_table[vars->path]) {DeleteMoby(moby);return;}
  vars->info.weight=3;
  qcopy_nc(moby->position,g_path_l09_table[vars->start_path]+0x10);
  qcopy_nc(vars->point,g_path_l09_table[vars->path]+0x10);
  path_measure_start_followers(moby);
  vars->is_new=1; vars->start_distance=-1.0f;
  vars->wobble=vars->wobble_y=vars->wobble_z=
  vars->spring_speed=vars->velocity_x=vars->velocity_y=vars->velocity_z=0.0f;
  vars->drone_flags=0;
  vars->roll_speed=vars->roll_offset=vars->pitch_speed=vars->pitch_offset=vars->wobble_time=0.0f;
  vars->yaw_goal=moby->rot[2]; vars->turn_delay=0; *(s32 *)&vars->target=0;
  vars->spring_z=vars->spring_y=vars->yaw_speed=0.0f;
  moby_set_state(moby,1,-1);
  {VoicePoolRow *sound_entry = VOICE_ROW(vars->sound);
   if ((unsigned char *)sound_entry->voice.moby!=moby || !sound_entry->voice.state) vars->sound=PlayMobySound(g_patrol_drone_sound_primary,4,moby);
  }
 }
}
