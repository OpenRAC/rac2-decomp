#include "common.h"
#include "structs/moby.h"
#include "pal_frames.h"
#include "vector_math.h"
/* emit_snivelak_falling_particles_pal, the PAL copy of EmitSnivelakFallingParticles: the same C, where scale math_random_int_range(g_spark_first_kind_min, g_spark_first_kind_max[0]); scale math_random_int_range(g_spark_second_kind_min[0], g_spark_second_kind_max[0]). */
extern f32 g_spark_dir_speed_min __attribute__((sda));
extern f32 g_spark_first_scale __attribute__((sda));
extern s32 g_spark_first_part_id __attribute__((sda));
extern s32 g_spark_first_kind_min __attribute__((sda));
extern s32 g_spark_count __attribute__((sda));
extern f32 g_spark_dir_speed_max[] MACRO_ADDR;
extern f32 g_spark_up_speed_min_l16 __attribute__((nosda));
extern f32 g_spark_up_speed_max_l16 __attribute__((nosda));
extern f32 g_spark_second_scale[] MACRO_ADDR;
extern s32 g_spark_second_part_id[] MACRO_ADDR;
extern s32 g_spark_first_kind_max[] MACRO_ADDR;
extern s32 g_spark_second_kind_min[] MACRO_ADDR;
extern s32 g_spark_second_kind_max[] MACRO_ADDR;
extern char *part_spawn_hero_relative(char *, char *, u32, u32, f32, u32, u32);

/* Emits one central particle and the configured ring of falling particles. */
void emit_snivelak_falling_particles_pal(Moby *self) {
    char velocity[16];
    char position[16];
    s32 i;
    s32 kind;
    s32 alpha;
    s32 first_kind;
    char *origin = (char *)self->position;
    vec_random_direction(velocity, g_spark_dir_speed_min * 0.020000001f,
                  g_spark_dir_speed_max[0] * 0.020000001f);
    first_kind = PAL_FRAMES(math_random_int_range(g_spark_first_kind_min, g_spark_first_kind_max[0])) & 255;
    alpha = math_random_int_below(255);
    part_spawn_hero_relative(origin, velocity, g_spark_first_part_id, first_kind, g_spark_first_scale, alpha & 255, 0);
    vec_clear_128(velocity);
    for (i = 0; i < g_spark_count; i++) {
        vec_random_direction(position, 0.0f, 0.25f);
        FastVecAdd(position, position, self->position);
        *(f32 *)(velocity + 8) = -(math_random_float_range(g_spark_up_speed_min_l16, g_spark_up_speed_max_l16) * 0.020000001f);
        kind = PAL_FRAMES(math_random_int_range(g_spark_second_kind_min[0], g_spark_second_kind_max[0])) & 255;
        alpha = math_random_int_below(255);
        part_spawn_hero_relative(position, velocity, g_spark_second_part_id[0], kind, g_spark_second_scale[0], alpha & 255, 0);
    }
}
