#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "pvars/backdrop.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/hero.h"
extern int g_backdrop_grid_enabled __attribute__((sda));
extern Moby *g_moby_pool_start_l15 __attribute__((sda));
extern void DrawScrollingGridLayers(void *,int);
extern char *part_spawn_timed_effect_between_points(void *,void *);
extern void gorn_part_spawn_spark_burst(void *,int,int);
/* Draws the backdrop's scrolling grid and, each time a random timer of 90 to 350 frames runs
   out, spawns one or two effects between heights 800 and 400 around the tracked moby. If that
   moby is then at or above height 565 or at or below 415, it also throws sparks just ahead of
   it, plays a sound and damages the hero by 40. */
void backdrop_update_effects(Moby *moby) {
 BackdropVars *pvars=moby->pvars;
 Moby *tracked_moby,*forward,*position,*up;
 float start_point[4],end_point[4],spark_point[4];
 float far_distance;
 if(!g_backdrop_grid_enabled) return;
 DrawScrollingGridLayers(moby,0);
 if(!fast_dec_word_timer(&pvars->timer)) return;
 tracked_moby=&g_moby_pool_start_l15[*(int *)pvars];
 forward=tracked_moby->rot_rows[0];
 qcopy(start_point,forward);
 up=tracked_moby->rot_rows[2];
 position=tracked_moby->position;
 far_distance=800.0f;
 math_apply_axis_rotation_to_quat(start_point,start_point,up,math_random_float_range(-20.0f,20.0f)*DEG(1));
 vec_scale_to_length(start_point,start_point,far_distance);
 FastVecAdd(start_point,start_point,position);
 start_point[2]=far_distance;
 qcopy(end_point,start_point);
 end_point[2]=400.0f;
 part_spawn_timed_effect_between_points(start_point,end_point);
 if(math_random_int_below(2)) part_spawn_timed_effect_between_points(start_point,end_point);
 pvars->timer=FloatToInt(math_random_float_range(90.0f,350.0f));
 if(tracked_moby->position[2]>=565.0f) {
  qcopy(start_point,position); qcopy(end_point,start_point);
  start_point[2]=far_distance;
  end_point[2]=tracked_moby->position[2]-100.0f;
  part_spawn_timed_effect_between_points(start_point,end_point);
  qcopy(spark_point,forward);
  vec_scale_to_length(spark_point,spark_point,10.0f);
  FastVecAdd(spark_point,position,spark_point);
  spark_point[2]-=1.25f;
  gorn_part_spawn_spark_burst(spark_point,40,0);
  snd_play_from_class_bank(16,0,moby,0xFBF);
  hero_apply_damage(40.0f);
 }
 if(tracked_moby->position[2]<=415.0f) {
  qcopy(spark_point,forward);
  vec_scale_to_length(spark_point,spark_point,10.0f);
  FastVecAdd(spark_point,position,spark_point);
  spark_point[2]-=1.25f;
  gorn_part_spawn_spark_burst(spark_point,40,0);
  snd_play_from_class_bank(16,0,moby,0xFBF);
  hero_apply_damage(40.0f);
 }
}
