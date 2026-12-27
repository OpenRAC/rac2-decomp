#include "common.h"
#include "structs/cuboid.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"
/* linked_effect_spawn_particles_pal, the PAL copy of linked_effect_spawn_particles: the same C, where 1.0f/60.0f becomes
 * 0.020000001f and the last three emitter values take the 50 Hz scale. */
#include "structs/moby.h"
#include "structs/vector.h"

typedef struct { int id[16]; } ParticleIds;

typedef struct {
    /* 0x00 */ u8 pad_00[0x3C];
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u8 pad_40[0x3C];
    /* 0x7C */ f32 unk_7C;
} LinkedEffectSpawnParticlesEntry;

extern Cuboid *g_cuboids_l03 MACRO_ADDR;
extern float g_effect_count_scale __attribute__((sda)), g_effect_lower_bound __attribute__((sda));
extern float g_effect_upper_bound __attribute__((nosda)), g_effect_param_min __attribute__((nosda)), g_effect_param_max __attribute__((nosda));
extern float g_effect_velocity_min __attribute__((sda)), g_effect_velocity_max __attribute__((nosda)), g_effect_spread_min __attribute__((nosda)), g_effect_spread_max __attribute__((nosda));
extern unsigned int g_effect_color_start __attribute__((sda)), g_effect_color_end __attribute__((nosda)), g_effect_flags __attribute__((sda)), g_effect_start_value __attribute__((nosda)), g_effect_end_value __attribute__((nosda));
/* Spawns trails of coloured particles from each of the sixteen linked effect records. (PAL: 50 Hz) */
void linked_effect_spawn_particles_pal(Moby *moby)
{
    float point[4], position[4], velocity[4], params[4];
    int i;
    ParticleIds *ids = moby->pvars;
    for (i = 0; i < 16; i++) {
        int index = ids->id[i];
        char *base = g_cuboids_l03;
        if (index != -1) {
            LinkedEffectSpawnParticlesEntry *entry = (char *)(index * 128 + (unsigned int)base);
            float count = g_effect_count_scale * entry->unk_7C;
            qcopy(point, (u8 *)entry + 0x30);
            point[3] = entry->unk_3C;
            if (fast_bsphere_check(point, 64) == -1) count *= 0.5f;
            while (count > 0) {
                if (count >= 1 || math_random_float_range(0, 1) < count) {
                    unsigned int color;
                    *(VecQuad *)velocity = 0;
                    velocity[0] = math_random_float_range(-0.9f, 0.9f);
                    velocity[1] = math_random_float_range(-0.9f, 0.9f);
                    vec_copy(position, velocity);
                    matrix_mul_vec3(position, position, &g_cuboids_l03[ids->id[i]]);
                    FastVecAdd(position, position, g_cuboids_l03[ids->id[i]].position);
                    {
                        float *p = velocity;
                        {
                            qzero_nc(p);
                        }
                    }
                    {
                        float upper = g_effect_upper_bound;
                        float lower = g_effect_lower_bound;
                        velocity[2] = math_random_float_range(lower, upper) * 0.020000001f;
                    }
                    {
                        float *p = params;
                        {
                            qzero_nc(p);
                        }
                    }
                    params[2] = math_random_float_range(g_effect_param_min, g_effect_param_max) * 0.020000001f;
                    velocity[3] = math_random_float_range(g_effect_velocity_min, g_effect_velocity_max);
                    params[3] = math_random_float_range(g_effect_spread_min, g_effect_spread_max);
                    {
                        float blend = math_random_float_range(0, 1);
                        color = FastTweenColor(g_effect_color_start, g_effect_color_end, blend);
                    }
                    {
                        unsigned int flags = PAL_FRAMES(g_effect_flags);
                        unsigned int start = PAL_FRAMES(g_effect_start_value);
                        unsigned int end = PAL_FRAMES(g_effect_end_value);
                        part_spawn_trail(position, velocity, params, color, color & 0xFFFFFF, flags, start, end, -1);
                    }
                }
                count -= 1;
            }
        }
    }
}
