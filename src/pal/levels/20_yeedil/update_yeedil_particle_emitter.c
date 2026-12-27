#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "game/math.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/render.h"

#include "pvars/yeedil_particle_emitter.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern float g_glow_trail_drift __attribute__((sda));
extern void *part_spawn_hero_relative(void *, void *, int, u8, u8, int, float);
extern void part_draw_glow_trail(void *);

/* Updates the glowing particle effect (moby class 4802). It fades the effect in while its owner is close, spawns drifting sparks every frame, and removes itself once it has faded out. (PAL: 50 Hz timings) */
void UpdateYeedilParticleEmitter_pal(Moby *moby)
{
    Vec4 pos;
    Vec4 vel;
    YeedilParticleEmitterVars *vars;
    float drift;
    float angle;
    float radius_rand;
    float fade_rand;
    u32 frame_count;
    unsigned long long age;
    int lifetime;
    int random_alpha;
    float speed_rand;
    float size_rand;
    float size_rand2;
    vars = moby->pvars;
    if (fast_dec_word_timer(&vars->burst_delay) != 0)
        goto pathA;
    frame_count = moby->state_time;
    age = frame_count++;
    moby->state_time = frame_count;
    if (age >= 9) {
        if (moby->parent->flags & 1)
            goto pathA;
    }
    if (vec_distance_xy(moby->position,
                      (void *)(moby->parent->position)) > 0.1f) {
pathA:
        ApproachValue(vars, 0.0f, PAL_SPEED(PER_SEC(1)));
        if (vars->start_z == 0.0f) {
            DeleteMoby(moby);
            return;
        }
    } else {
        ApproachValue(vars, 1.0f, PAL_SPEED(PER_SEC(1)));
    }
    drift = g_glow_trail_drift;
    {
        float v = vars->spread + drift * PAL_SPEED(PER_SEC(1));
        vars->spread = v;
        if (v > 1.0f) {
            vars->spread = v - 1.0f;
        } else if (v < -1.0f) {
            vars->spread = v + 1.0f;
        } else {
            goto skip;
        }
    }
skip:
    fade_rand = math_random_float_range(0.1f, 0.3f);
    lifetime = PAL_FRAMES(math_random_int_range(30, 60));
    vel.q = 0;
    speed_rand = math_random_float_range(0.5f, 2.0f);
    vel.f[2] = -speed_rand * PAL_SPEED(PER_SEC(1));
    pos.q = (VecQuad)vel.q;
    radius_rand = math_random_float_range(0.0f, 1.0f);
    angle = math_random_angle();
    vel.f[0] = FastCos(angle) * radius_rand;
    vel.f[1] = FastSin(angle) * radius_rand;
    vel.f[2] = 0.0f;
    size_rand = math_random_float_range(1.0f, 10.0f);
    vel.f[2] = size_rand;
    size_rand2 = math_random_float_range(1.0f, 10.0f);
    if (!(vel.f[2] > size_rand2)) {
        ;
    } else {
        vel.f[2] = size_rand2;
    }
    FastVecAdd(&vel, &vel, moby->position);
    {
        u8 particle_count = lifetime;
        random_alpha = math_random_int_below(255);
        part_spawn_hero_relative(&vel, &pos, 0x60107080, particle_count, random_alpha & 0xFF, 0, fade_rand);
    }
    gfx_add_draw_callback_first(part_draw_glow_trail, moby);
    return;
}
