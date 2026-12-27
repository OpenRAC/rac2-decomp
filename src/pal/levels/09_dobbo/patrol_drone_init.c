#include "common.h"
#include "structs/path.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/audio.h"


#include "pvars/patrol_drone.h"
#include "structs/voice.h"
#include "structs/moby.h"

extern unsigned char *moby_get_target_info(unsigned char *);
extern void moby_set_state(unsigned char *, int, int);
extern int track_count_entries(unsigned char *);
extern void DeleteMoby(unsigned char *);
extern void path_measure_start_followers(unsigned char *);
extern unsigned char *g_patrol_drone_sound_primary __attribute__((sda));
extern LevelPath *g_paths_l09[];

/* Initializes the record channels and selects its initial track state. */
void patrol_drone_init_pal(Moby *obj) {
 PatrolDroneVars *vars = obj->pvars;
 moby_get_target_info(obj)[14] = 1;
 vars->reaction.state=2; vars->reaction.behavior=2; vars->reaction.small_anim=1; vars->reaction.big_anim=1; vars->reaction.death_anim=1; vars->reaction.tumble_anim=1;
 vars->reaction.speed=PAL_SPEED(PER_SEC(1)); vars->reaction.rise_speed=PAL_SPEED(PER_SEC(1));
 vars->reaction.gravity=0.006f; vars->reaction.fall_gravity=0.012f;
 vars->reaction.drag=0.006f; vars->reaction.radius=1.0f;
 vars->reaction.height=-0.25f; vars->reaction.bounce=0.4f;

 vars->reaction.small_top_time=7; vars->reaction.small_land_time=12; vars->reaction.big_top_time=3; vars->reaction.big_land_time=5;
 vars->reaction.death_top_time=10; vars->reaction.death_land_time=17; vars->reaction.no_motion=1; vars->is_diving=0;
 if (vars->turn_kind==1) {
  obj->collision=0; obj->update_dist=255;
  obj->flags=(obj->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xEFFF;
  moby_set_state(obj,5,-1);
  vars->info.look_range=FloatToInt(17.0f); vars->info.look_height=FloatToInt(6.0f);
  vars->entry_count=track_count_entries(obj);
 } else {
  if (vars->start_path==-1 || !g_paths_l09[vars->start_path]->count || vars->path==-1 || !g_paths_l09[vars->path]->count) {DeleteMoby(obj);return;}
  vars->info.weight=3;
  qcopy_nc(obj->position,(unsigned char *)g_paths_l09[vars->start_path]->points);
  qcopy_nc(vars->point,(unsigned char *)g_paths_l09[vars->path]->points);
  path_measure_start_followers(obj);
  vars->is_new=1; vars->start_distance=-1.0f;
  vars->wobble=vars->wobble_y=vars->wobble_z=
  vars->spring_speed=vars->velocity_x=vars->velocity_y=vars->velocity_z=0.0f;
  vars->drone_flags=0;
  vars->roll_speed=vars->roll_offset=vars->pitch_speed=vars->pitch_offset=vars->wobble_time=0.0f;
  vars->yaw_goal=obj->rot[2]; vars->turn_delay=0; vars->target=0;
  vars->spring_z=vars->spring_y=vars->yaw_speed=0.0f;
  moby_set_state(obj,1,-1);
  {VoicePoolRow *sound_entry = VOICE_ROW(vars->sound);
   if ((unsigned char *)sound_entry->voice.moby!=obj || !sound_entry->voice.state) vars->sound=PlayMobySound(g_patrol_drone_sound_primary,4,obj);
  }
 }
}
