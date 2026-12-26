#include "common.h"
#include "pvars/banner.h"
#include "structs/moby.h"

extern s32 g_enemy_timer_threshold __attribute__((sda));
extern s32 g_enemy_timer_min __attribute__((sda));
extern s32 g_enemy_timer_max __attribute__((sda));
extern f32 g_enemy_smooth_time __attribute__((sda));
extern f32 g_shot_hit_height __attribute__((sda));
extern f32 g_probe_threshold __attribute__((sda));
extern f32 g_probe_height_range __attribute__((sda));
extern f32 g_probe_height_min __attribute__((sda));
extern f32 g_probe_height_base __attribute__((sda));
extern s32 math_random_int_range(s32, s32);
extern s32 func_00337AD8(s32, s32, f32);
extern s32 coll_cast_object_line(void *, void *, void *, s32, f32, f32, s32, s32, s32);
extern f32 g_fade_burst_intensity_start __attribute__((sda));
extern f32 g_fade_burst_intensity_end[] __attribute__((sda));
extern s32 g_fade_burst_particle_scale __attribute__((sda));
extern f32 g_fade_burst_flare_size __attribute__((sda));
extern f32 math_lerp_float(f32, f32, f32);
extern s32 FloatToInt(f32);
extern void vec_random_direction(void *, f32, f32);
extern int math_random_int_below(int);
extern void matrix_mul_vec3(void *, const void *, const void *);
extern void FastVecAdd(void *, void *, void *);
extern unsigned char g_emitter_offset_vectors[];
extern f32 g_ribbon_emitter_angle_a_deg __attribute__((sda));
extern f32 g_ribbon_emitter_angle_b_deg __attribute__((sda));
extern f32 g_ribbon_emitter_spread_a __attribute__((sda));
extern f32 g_ribbon_emitter_spread_b __attribute__((sda));

/* Gives each of the two ribbon emitters random directions and a random start offset around the object (PAL). */
void ribbon_init_emitters_pal(Moby *moby)
{
    BannerVars *vars = moby->pvars;
    f32 offset[4] __attribute__((aligned(16)));
    s32 i;

    for (i = 0; i < 2; i++) {
        u8 *emitter = (u8 *)vars + i * 0xA0;

        vec_random_direction(emitter + 0x60, g_ribbon_emitter_angle_a_deg * 0.0003490659f, g_ribbon_emitter_angle_b_deg * 0.0003490659f);
        vec_random_direction(emitter + 0x70, g_ribbon_emitter_angle_a_deg * 0.0003490659f, g_ribbon_emitter_angle_b_deg * 0.0003490659f);
        vec_random_direction(emitter + 0x80, g_ribbon_emitter_spread_a, g_ribbon_emitter_spread_b);
        vec_random_direction(emitter + 0x90, g_ribbon_emitter_spread_a, g_ribbon_emitter_spread_b);
        qcopy(vars, vars->position);
        qcopy(vars->unk_0A0, vars->position);
        matrix_mul_vec3(offset, g_emitter_offset_vectors + math_random_int_below(6) * 16, moby->rot_rows);
        FastVecAdd(offset, moby->position, offset);
        qcopy(vars->points, offset);
    }
}
