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
 PatrolDroneVars *s = obj->pvars;
 moby_get_target_info(obj)[14] = 1;
 s->reaction.state=2; s->reaction.behavior=2; s->reaction.small_anim=1; s->reaction.big_anim=1; s->reaction.death_anim=1; s->reaction.tumble_anim=1;
 s->reaction.speed=PAL_SPEED(PER_SEC(1)); s->reaction.rise_speed=PAL_SPEED(PER_SEC(1));
 s->reaction.gravity=0.006f; s->reaction.fall_gravity=0.012f;
 s->reaction.drag=0.006f; s->reaction.radius=1.0f;
 s->reaction.height=-0.25f; s->reaction.bounce=0.4f;

 s->reaction.small_top_time=7; s->reaction.small_land_time=12; s->reaction.big_top_time=3; s->reaction.big_land_time=5;
 s->reaction.death_top_time=10; s->reaction.death_land_time=17; s->reaction.no_motion=1; s->is_diving=0;
 if (s->turn_kind==1) {
  obj->collision=0; obj->update_dist=255;
  obj->flags=(obj->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xEFFF;
  moby_set_state(obj,5,-1);
  s->info.look_range=FloatToInt(17.0f); s->info.look_height=FloatToInt(6.0f);
  s->entry_count=track_count_entries(obj);
 } else {
  if (s->start_path==-1 || !g_paths_l09[s->start_path]->count || s->path==-1 || !g_paths_l09[s->path]->count) {DeleteMoby(obj);return;}
  s->info.weight=3;
  qcopy_nc(obj->position,(unsigned char *)g_paths_l09[s->start_path]->points);
  qcopy_nc(s->point,(unsigned char *)g_paths_l09[s->path]->points);
  path_measure_start_followers(obj);
  s->is_new=1; s->start_distance=-1.0f;
  s->wobble=s->wobble_y=s->wobble_z=
  s->spring_speed=s->velocity_x=s->velocity_y=s->velocity_z=0.0f;
  s->drone_flags=0;
  s->roll_speed=s->roll_offset=s->pitch_speed=s->pitch_offset=s->wobble_time=0.0f;
  s->yaw_goal=obj->rot[2]; s->turn_delay=0; s->target=0;
  s->spring_z=s->spring_y=s->yaw_speed=0.0f;
  moby_set_state(obj,1,-1);
  {VoicePoolRow *r = VOICE_ROW(s->sound);
   if ((unsigned char *)r->voice.moby!=obj || !r->voice.state) s->sound=PlayMobySound(g_patrol_drone_sound_primary,4,obj);
  }
 }
}
