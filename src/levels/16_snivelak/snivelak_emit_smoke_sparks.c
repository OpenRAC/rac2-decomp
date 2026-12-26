#include "common.h"
#include "units.h"
#include "structs/particle.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"

extern float g_smoke_spark_dir_min __attribute__((sda));
extern float g_smoke_spark_dir_max[] __attribute__((nosda));
extern float g_smoke_spark_speed_min[] __attribute__((nosda));
extern float g_smoke_spark_speed_max[] __attribute__((nosda));
extern float g_smoke_particle_scale_a __attribute__((sda));
extern float g_smoke_particle_scale_b[] __attribute__((nosda));
extern s32 g_smoke_particle_texture_a __attribute__((sda));
extern s32 g_smoke_particle_texture_b[] __attribute__((nosda));
extern s32 g_smoke_color_a_min __attribute__((sda));
extern s32 g_smoke_color_a_max[] __attribute__((nosda));
extern s32 g_smoke_color_b_min[] __attribute__((nosda));
extern s32 g_smoke_color_b_max[] __attribute__((nosda));
extern s32 g_smoke_spark_count __attribute__((sda));
extern u8 *part_spawn_hero_relative(void *, void *, s32, float, u32, u32, s32);
/* Emits a puff of smoke and a few sparks from the object each frame. */
void snivelak_emit_smoke_sparks(Moby *moby) {
  float velocity[4];
  float pos[4];
  float tick = PER_SEC(1);
  s32 i;
  u32 color;
  u32 random;
  Particle *particle;
  u8 *origin;
  u32 nv;
  origin = moby->position;
  vec_random_direction(velocity, g_smoke_spark_dir_min * tick, g_smoke_spark_dir_max[0] * tick);
  color = math_random_int_range(g_smoke_color_a_min, g_smoke_color_a_max[0]) & 255;
  random = math_random_int_below(255) & 255;
  particle = part_spawn_hero_relative(origin, velocity, g_smoke_particle_texture_a, g_smoke_particle_scale_a, color, random, 0);
  if (particle)
    particle->draw_range = FloatToInt(4.0f) - 16;
  vec_clear_128(velocity);
  for (i = 0; i < g_smoke_spark_count; i++) {
    origin = pos;
    vec_random_direction(origin, 0.0f, 0.25f);
    FastVecAdd(origin, origin, moby->position);
    velocity[2] = -(math_random_float_range(g_smoke_spark_speed_min[0], g_smoke_spark_speed_max[0]) * tick);
    color = math_random_int_range(g_smoke_color_b_min[0], g_smoke_color_b_max[0]) & 255;
    random = math_random_int_below(255) & 255;
    particle = part_spawn_hero_relative(origin, velocity, g_smoke_particle_texture_b[0], g_smoke_particle_scale_b[0], color, random, 0);
    if (particle)
      particle->draw_range = FloatToInt(4.0f) - 16;
  }

}
