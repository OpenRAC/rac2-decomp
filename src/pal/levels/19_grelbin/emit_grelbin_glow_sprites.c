#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"

/* EmitGrelbinGlowSprites_pal, the PAL copy of EmitGrelbinGlowSprites: the same C, where 0.016666668f becomes
   0.020000001f and the fade 255 - x over 255 becomes 212 - PAL_FRAMES(x) over 212. The scale makes
   the loop too long for loop.c to hoist its constants, so the floats stay literals in the loop and
   the 20 is a local set before it, which lets i * spacing still reduce to a counter. */
#include "moby_classes.h"
#include "structs/moby.h"

extern CameraSystem g_camera_l19;
extern float g_group_release_speed_min_a[] SDATA(D_L19_001B1ECC);
extern float g_group_release_speed_max_a[] SDATA(D_L19_001B1ED0);
extern float g_group_release_speed_min_b[] SDATA(D_L19_001B1ED4);
extern float g_group_release_speed_max_b[] SDATA(D_L19_001B1ED8);
extern u8 g_group_release_glow_alpha[] SDATA(D_L19_001B1EDC);
extern int g_group_release_particle_type_a[] SDATA(D_L19_001B1EE0);
extern int g_group_release_particle_type_b[] SDATA(D_L19_001B1EE4);
extern float g_group_release_particle_scale_a[] SDATA(D_L19_001B1EE8);
extern float g_group_release_particle_scale_b[] SDATA(D_L19_001B1EEC);
extern u32 g_group_release_color_start[] SDATA(D_L19_001B1EF0);
extern u32 g_group_release_color_end[] SDATA(D_L19_001B1EF4);
extern int g_group_release_fade_param_a[] SDATA(D_L19_001B1EFC);
extern int g_group_release_fade_param_b[] SDATA(D_L19_001B1F00);
extern int g_level_frame_count_l19[] __attribute__((sda));
extern void *part_spawn_hero_relative(void *, void *, int, unsigned char, unsigned char, int, float);
extern unsigned char *part_spawn_fading(void *, int, unsigned char, int, int, int, int, float);

/* Spawns the flickering glow sprites of a pickup object, and sometimes sparks, trailing toward the player (PAL: 50 Hz timings). */
void EmitGrelbinGlowSprites_pal(Moby *moby)
{
    float origin[4] __attribute__((aligned(16)));
    float velocity[4] __attribute__((aligned(16)));
    float jitter[4] __attribute__((aligned(16)));
    float point[4] __attribute__((aligned(16)));
    float step[4] __attribute__((aligned(16)));
    int i, color, alpha, spacing;

    if (moby->oclass == MOBY_CLASS_BREAKABLE_PICKUP_SPAWNER) {
        vec_scale_to_length(point, moby->rot_rows[2], 1.5f);
        FastVecAdd(origin, moby->position, point);
    } else {
        moby_transform_joint_to_world(moby, 0, origin);
    }
    if (!math_random_int_below(4)) {
        vec_random_direction(velocity, g_group_release_speed_min_a[0] * PAL_SPEED(PER_SEC(1)), g_group_release_speed_max_a[0] * PAL_SPEED(PER_SEC(1)));
        {
            int glow_alpha = g_group_release_glow_alpha[0];
            part_spawn_hero_relative(origin, velocity, g_group_release_particle_type_a[0], glow_alpha, math_random_int_below(255), 0,
                          g_group_release_particle_scale_a[0]);
        }
        for (i = 2; i >= 0; i--) {
            vec_random_direction(jitter, g_group_release_speed_min_b[0] * PAL_SPEED(PER_SEC(1)), g_group_release_speed_max_b[0] * PAL_SPEED(PER_SEC(1)));
            FastVecAdd(velocity, velocity, jitter);
            {
                int glow_alpha = g_group_release_glow_alpha[0];
                part_spawn_hero_relative(origin, velocity, g_group_release_particle_type_b[0], glow_alpha, math_random_int_below(255), 0,
                              g_group_release_particle_scale_b[0]);
            }
        }
    }
    FastVecSub(point, g_camera_l19.pos, origin);
    vec_scale_to_length(point, point, -0.3f);
    vec_scale_to_length(step, point, 0.1f);
    FastVecAdd(point, point, origin);
    spacing = 20;
    for (i = 0; i < 4; i++) {
        color = FastTweenColor(g_group_release_color_start[0], g_group_release_color_end[0],
                              math_fabs(0.5f - IntToFloat(212 - PAL_FRAMES((g_level_frame_count_l19[0] + i * spacing) & 255)) * (1.0f / 212.0f)));
        alpha = *(u8 *)g_level_frame_count_l19;
        if (i & 2)
            alpha *= 2;
        if (i & 1)
            alpha = 255 - alpha;
        part_spawn_fading(point, color, alpha, g_group_release_fade_param_b[0], g_group_release_fade_param_a[0], 2, 0,
                      (IntToFloat(i) + 3.0f) * (moby->scale / moby->pclass->scale));
        FastVecAdd(point, point, step);
    }
}
