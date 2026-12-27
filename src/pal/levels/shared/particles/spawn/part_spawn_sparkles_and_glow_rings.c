#include "common.h"
#include "structs/camera.h"
#include "pal_frames.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/particles.h"

extern void *part_spawn_hero_relative(void *, void *, int, unsigned char, unsigned char, int, float);
extern CameraSystem g_camera_l01;
extern int g_level_frame_count_l01;
extern int g_level_frame_count;
extern float g_sparkle_speed_min_l01 __attribute__((sda));
extern float g_sparkle_speed_max_l01 __attribute__((sda));
extern float g_glow_ring_jitter_min __attribute__((sda));
extern float g_sparkle_jitter_speed_max __attribute__((sda));
extern unsigned char g_sparkle_life_l01 __attribute__((sda));
extern int g_sparkle_particle_sprite __attribute__((sda));
extern int g_sparkle_trail_particle_sprite __attribute__((sda));
extern float g_sparkle_particle_size __attribute__((sda));
extern float g_sparkle_trail_particle_size __attribute__((sda));
extern int g_sparkle_ring_color_start __attribute__((sda));
extern int g_sparkle_ring_color_end __attribute__((sda));
extern float g_sparkle_scale_base __attribute__((sda));
extern float g_sparkle_scale_growth __attribute__((sda));
extern int g_sparkle_fade_param __attribute__((sda));
extern int g_sparkle_fade_sprite __attribute__((sda));

/* part_spawn_sparkles_and_glow_rings_pal, the PAL copy of part_spawn_sparkles_and_glow_rings: the same C, where 1/60 becomes 1/50 and the
   ring phase takes the 50 Hz scale, so its range 255 becomes 212. */
/* Spawns sparkles and four pulsing rings between the moby and camera. */
void part_spawn_sparkles_and_glow_rings_pal(Moby *moby)
{
    float pos[4], velocity[4], jitter[4], ring_position[4], ring_step[4];
    int i, ring_color, random_value;
    int life;
    qcopy(pos, moby->position);
    if (math_random_int_below(4) == 0) {
        vec_random_direction(velocity, g_sparkle_speed_min_l01 * 0.020000001f, g_sparkle_speed_max_l01 * 0.020000001f);
        life = g_sparkle_life_l01;
        random_value = math_random_int_below(255);
        part_spawn_hero_relative(pos, velocity, g_sparkle_particle_sprite, life, random_value & 255, 0, g_sparkle_particle_size);
        for (i = 2; i >= 0; i--) {
            int small_life;
            vec_random_direction(jitter, g_glow_ring_jitter_min * 0.020000001f, g_sparkle_jitter_speed_max * 0.020000001f);
            FastVecAdd(velocity, velocity, jitter);
            small_life = g_sparkle_life_l01;
            random_value = math_random_int_below(255);
            part_spawn_hero_relative(pos, velocity, g_sparkle_trail_particle_sprite, small_life, random_value & 255, 0, g_sparkle_trail_particle_size);
        }
    }
    FastVecSub(ring_position, g_camera_l01.pos, pos);
    vec_scale_to_length(ring_position, ring_position, -0.3f);
    vec_scale_to_length(ring_step, ring_position, 0.1f);
    FastVecAdd(ring_position, ring_position, pos);
    for (i = 0; i < 4; i++) {
        int turn;
        unsigned char ring_spin;
        float t = IntToFloat(212 - PAL_FRAMES((g_level_frame_count + i * 20) & 255));
        ring_color = FastTweenColor(g_sparkle_ring_color_start, g_sparkle_ring_color_end, math_fabs(0.5f - t * (1.0f / 212.0f)));
        turn = *(unsigned char *)&g_level_frame_count_l01;
        if (i & 2)
            turn = turn * 2;
        if (i & 1)
            turn = 255 - turn;
        ring_spin = turn;
        t = IntToFloat(i);
        part_spawn_fading(ring_position, ring_color, ring_spin, g_sparkle_fade_sprite, g_sparkle_fade_param, 2, 0,
          (g_sparkle_scale_base + t * g_sparkle_scale_growth) * (moby->scale / moby->pclass->scale));
        FastVecAdd(ring_position, ring_position, ring_step);
    }
}
