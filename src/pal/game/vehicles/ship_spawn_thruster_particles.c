#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/effect_record.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "vector_math.h"
#include "globals/scene_playback_state.h"

extern void part_update_effect_records(void *);
extern void part_add_effect_record(void *, void *);
extern float g_thruster_offset_a __attribute__((sda));
extern float g_thruster_offset_b __attribute__((sda));
extern ScenePlaybackState g_scene_playback_state;

/* Spawns fire, glow and spark particles on the ship for its current scene. */
void ship_spawn_thruster_particles_pal(void *object)
{
 float pos[4], other[4], matrix[12], first[4], second[4], combined[4];
 EffectRecord effect, spark;
 char *ship = object;
 unsigned long long next;
 unsigned int color;
#ifdef OPENRAC_HOSTGEN
 /* OpenRAC: as in ship_spawn_engine_flame, the new records' colour and alpha now (+0x30, +0x38) are drawn once as
    the stack left them; retail's alpha byte 0 there, so that first draw changes no pixel. */
 effect.unknown = 0x001A0000;
 effect.unknown2 = 0x001C0000;
 spark.unknown = 0x001A0000;
 spark.unknown2 = 0x001C0000;
#endif
 next = *(unsigned long long *)(*(char **)(ship + 0x5c) + 0x10);
 vec_fast_helper_e(first, *(unsigned long long *)(*(char **)(ship + 0x58) + 0x10));
 vec_fast_helper_e(second, next);
 scale_vector(first, first, (1.0f - *(float *)(ship + 0x44)) * (1.0f / 32768.0f));
 scale_vector(second, second, *(float *)(ship + 0x44) * (1.0f / 32768.0f));
 vec_copy_helper_b(combined, first, second);
 quaternion_to_rotation_basis(combined, matrix);
 multiply_matrix3x3(matrix, ship + 0xc0, matrix);
 matrix_mul_vec3(pos, &g_thruster_offset_a, matrix);
 matrix_mul_vec3(other, &g_thruster_offset_b, matrix);
 FastVecAdd(pos, pos, ship + 0x10);
 FastVecAdd(other, other, ship + 0x10);
 part_update_effect_records(object);
 effect.max_alpha = math_random_int_range(95, 127);
 if (*(short *)(ship + 0xaa) == 0x128c)
  effect.start_color = FastTweenColor(0xff0f0f, 0xff3f3f, math_random_float_range(0.0f, 1.0f));
 else if (*(short *)(ship + 0xaa) == 0x128d)
  effect.start_color = FastTweenColor(0xf6fcf, 0x3fcfef, math_random_float_range(0.0f, 1.0f));
 else
  effect.start_color = FastTweenColor(0xf4fdf, 0x1f8fff, math_random_float_range(0.0f, 1.0f));
 effect.size = math_random_float_range(1.0f, 2.0f);
 if (*(short *)(ship + 0xaa) == 0x128c) qcopy(effect.position, pos);
 else qcopy(effect.position, ship + 0x10);
 if (*(short *)(ship + 0xaa) != 0x128c) {
  effect.position[0] += math_random_float_range(-0.25f, 0.25f);
  effect.position[1] += math_random_float_range(-0.25f, 0.25f);
  effect.position[2] += math_random_float_range(-0.25f, 0.25f);
 }
 vec_clear_128(effect.velocity);
 effect.angle = math_random_angle();
 effect.turn = math_random_float_range(90.0f, 180.0f) * PAL_SPEED(DEG_PER_SEC(1));
 effect.timer = effect.life = PAL_FRAMES(math_random_int_range(70, 90));
 effect.texture = 5;
 effect.flags = ((g_scene_playback_state.frame % 2 + 1) << 1) | 1;
 part_add_effect_record(object, &effect);
 if (*(short *)(ship + 0xaa) == 0x128c) {
  qcopy(effect.position, other);
  part_add_effect_record(object, &effect);
  if (*(short *)(ship + 0xaa) == 0x128c) {
   if (!(g_scene_playback_state.frame & 1)) {
   spark.max_alpha = math_random_int_range(127, 255);
   spark.start_color = 0x3fff;
   spark.size = math_random_float_range(0.0625f, 0.125f);
   qcopy(spark.position, ship + 0x10);
   spark.position[0] += math_random_float_range(-1.5f, 1.5f);
   spark.position[1] += math_random_float_range(-1.5f, 1.5f);
   spark.position[2] += math_random_float_range(-1.5f, 1.5f);
   vec_clear_128(spark.velocity);
   spark.angle = math_random_angle();
   spark.turn = math_random_float_range(90.0f, 180.0f) * PAL_SPEED(DEG_PER_SEC(1));
   spark.timer = spark.life = PAL_FRAMES(math_random_int_range(135, 160));
   spark.texture = 0;
   spark.flags = 0;
   part_add_effect_record(object, &spark);
   spark.start_color = 0xffffff;
   spark.size *= 0.8f;
   part_add_effect_record(object, &spark);
   }
   color = (math_random_int_range(32, 80) << 24) | 0xff1f1f;
   gfx_draw_billboard_quad(ship + 0x10, 5, color, 1, 5.0f, 1.0f, math_random_angle());
  }
 }
}
