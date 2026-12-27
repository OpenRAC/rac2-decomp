#include "common.h"
#include "pal_frames.h"
#include "game/math.h"
#include "game/audio.h"
#include "vector_math.h"

#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct GornBackdropGridUpdateVars {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ s32 timer;
} GornBackdropGridUpdateVars;

extern int g_backdrop_grid_enabled __attribute__((sda));
extern Moby *g_moby_pool_start_l15 __attribute__((sda));
extern void DrawScrollingGridLayers(void *,int);
extern char *part_spawn_timed_effect_between_points_pal(void *,void *);
extern void gorn_part_spawn_spark_burst_pal(void *,int,int);
extern void hero_apply_damage_pal(float);

/* Updates the scrolling grid backdrop: on a timer spawns effects around the tracked object, and hurts the hero with sparks and a sound when the object is at either edge of its range. */
void gorn_backdrop_grid_update_pal(Moby *self) {
 GornBackdropGridUpdateVars *state=self->pvars;
 char *basis, *pos, *axis;
 Moby *target_moby;
 float start_pos[4],end_pos[4],hit_pos[4];
 float distance;
 if(!g_backdrop_grid_enabled) return;
 DrawScrollingGridLayers(self,0);
 if(!fast_dec_word_timer(&state->timer)) return;
 target_moby=&g_moby_pool_start_l15[*(int *)state];
 basis=target_moby->rot_rows;
 qcopy(start_pos,basis);
 axis=target_moby->rot_rows[2];
 pos=target_moby->position;
 distance=800.0f;
 math_apply_axis_rotation_to_quat(start_pos,start_pos,axis,math_random_float_range(-20.0f,20.0f)*0.017453294f);
 vec_scale_to_length(start_pos,start_pos,distance);
 FastVecAdd(start_pos,start_pos,pos);
 start_pos[2]=distance;
 qcopy(end_pos,start_pos);
 end_pos[2]=400.0f;
 part_spawn_timed_effect_between_points_pal(start_pos,end_pos);
 if(math_random_int_below(2)) part_spawn_timed_effect_between_points_pal(start_pos,end_pos);
 state->timer=PAL_FRAMES(FloatToInt(math_random_float_range(90.0f,350.0f)));
 if(target_moby->position[2]>=565.0f) {
  qcopy(start_pos,pos); qcopy(end_pos,start_pos);
  start_pos[2]=distance;
  end_pos[2]=target_moby->position[2]-100.0f;
  part_spawn_timed_effect_between_points_pal(start_pos,end_pos);
  qcopy(hit_pos,basis);
  vec_scale_to_length(hit_pos,hit_pos,10.0f);
  FastVecAdd(hit_pos,pos,hit_pos);
  hit_pos[2]-=1.25f;
  gorn_part_spawn_spark_burst_pal(hit_pos,40,0);
  snd_play_from_class_bank(16,0,self,0xFBF);
  hero_apply_damage_pal(40.0f);
 }
 if(target_moby->position[2]<=415.0f) {
  qcopy(hit_pos,basis);
  vec_scale_to_length(hit_pos,hit_pos,10.0f);
  FastVecAdd(hit_pos,pos,hit_pos);
  hit_pos[2]-=1.25f;
  gorn_part_spawn_spark_burst_pal(hit_pos,40,0);
  snd_play_from_class_bank(16,0,self,0xFBF);
  hero_apply_damage_pal(40.0f);
 }
}
