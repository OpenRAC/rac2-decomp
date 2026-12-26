#include "common.h"
#include "structs/moby.h"
#include "pvars/backdrop.h"
extern int g_backdrop_grid_enabled __attribute__((sda));
extern char *g_moby_base __attribute__((sda));
extern void DrawScrollingGridLayers(void *,int);
extern int fast_dec_word_timer(void *);
extern float math_random_float_range(float,float);
extern void math_apply_axis_rotation_to_quat(void *,void *,void *,float);
extern void vec_scale_to_length(void *,void *,float);
extern void FastVecAdd(void *,void *,void *);
extern char *part_spawn_timed_effect_between_points(void *,void *);
extern int math_random_int_below(int);
extern int FloatToInt(float);
extern void gorn_part_spawn_spark_burst(void *,int,int);
extern int snd_play_from_class_bank(int,int,void *,int);
extern void hero_apply_damage(float);
/* Draws the backdrop's scrolling grid and, each time a random timer of 90 to 350 frames runs
   out, spawns one or two effects between heights 800 and 400 around the tracked moby. If that
   moby is then at or above height 565 or at or below 415, it also throws sparks just ahead of
   it, plays a sound and damages the hero by 40. */
void backdrop_update_effects(Moby *moby) {
 BackdropVars *pvars=moby->pvars;
 char *tracked_moby,*forward,*position,*up;
 float start_point[4],end_point[4],spark_point[4];
 float far_distance;
 if(!g_backdrop_grid_enabled) return;
 DrawScrollingGridLayers(moby,0);
 if(!fast_dec_word_timer(&pvars->timer)) return;
 tracked_moby=g_moby_base+(*(int *)pvars<<8);
 forward=tracked_moby+0xC0;
 qcopy(start_point,forward);
 up=tracked_moby+0xE0;
 position=tracked_moby+0x10;
 far_distance=800.0f;
 math_apply_axis_rotation_to_quat(start_point,start_point,up,math_random_float_range(-20.0f,20.0f)*0.01745329424738884f);
 vec_scale_to_length(start_point,start_point,far_distance);
 FastVecAdd(start_point,start_point,position);
 start_point[2]=far_distance;
 qcopy(end_point,start_point);
 end_point[2]=400.0f;
 part_spawn_timed_effect_between_points(start_point,end_point);
 if(math_random_int_below(2)) part_spawn_timed_effect_between_points(start_point,end_point);
 pvars->timer=FloatToInt(math_random_float_range(90.0f,350.0f));
 if(*(float *)(tracked_moby+0x18)>=565.0f) {
  qcopy(start_point,position); qcopy(end_point,start_point);
  start_point[2]=far_distance;
  end_point[2]=*(float *)(tracked_moby+0x18)-100.0f;
  part_spawn_timed_effect_between_points(start_point,end_point);
  qcopy(spark_point,forward);
  vec_scale_to_length(spark_point,spark_point,10.0f);
  FastVecAdd(spark_point,position,spark_point);
  spark_point[2]-=1.25f;
  gorn_part_spawn_spark_burst(spark_point,40,0);
  snd_play_from_class_bank(16,0,moby,0xFBF);
  hero_apply_damage(40.0f);
 }
 if(*(float *)(tracked_moby+0x18)<=415.0f) {
  qcopy(spark_point,forward);
  vec_scale_to_length(spark_point,spark_point,10.0f);
  FastVecAdd(spark_point,position,spark_point);
  spark_point[2]-=1.25f;
  gorn_part_spawn_spark_burst(spark_point,40,0);
  snd_play_from_class_bank(16,0,moby,0xFBF);
  hero_apply_damage(40.0f);
 }
}
