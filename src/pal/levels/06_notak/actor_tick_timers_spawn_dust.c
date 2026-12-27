#include "common.h"
#include "pal_frames.h"
#include "structs/particle.h"
#include "vector_math.h"
#include "game/math.h"

#include "pvars/notak_path_gunner.h"
#include "structs/moby.h"

extern void gfx_update_color_fade_pal(char *, char *);
extern char *SpawnSpinningSparkParticle_pal(char *, float, float, float, int, char *, float, unsigned int, int);

/* Counts down the actor's timers and puffs out a few dust particles each frame (PAL: 50 Hz timings). */
void actor_tick_timers_spawn_dust_pal(Moby *moby)
{
    NotakPathGunnerVars *vars = moby->pvars;
    float velocity[4], position[4];
    int count;
    Particle *first;
    Particle *particle;
    gfx_update_color_fade_pal(moby, &vars->fade);
    if (moby->command) {
        moby->command = 0;
        if (vars->timer < 250)
            vars->timer = PAL_FRAMES(math_random_int_range(480, 600));
    }
    if (fast_dec_word_timer(&vars->attack_delay) && vars->aim_kind != 2)
        fast_dec_word_timer(&vars->timer);
    fast_dec_word_timer(&vars->timer_240);
    if (moby->state_time < 65534) ++moby->state_time;
    if (fast_dec_word_timer(&vars->slow_timer)) vars->speed = vars->normal_speed;
    velocity[0] = 0;
    velocity[2] = -0.05f;
    velocity[3] = 1;
    velocity[1] = 0;
    count = math_random_int_below(16);
    if (math_random_int_below(2)) count = -count;
    qcopy(position, moby->position);
    position[2] -= 0.2f;
    first = SpawnSpinningSparkParticle_pal((char *)position, .1f, 1, .9f, count, (char *)velocity, 315000, 0xDF204080, 0);
    if (first) {
        unsigned char *state;
        first->timer = 7;
        state = first->data;
        first->draw_range = FloatToInt(4) + 0x70;
        *(int *)(state + 4) = 2;
        state[0xA] = 0xDF;
        state[0xB] = ((u8 *)first)[0xA];
    }
    {
        unsigned char *second = SpawnSpinningSparkParticle_pal((char *)position, .1f, 1, .9f, count, (char *)velocity, 315000, 0xDF204080, 0);
        if (second) {
            unsigned char *state = second + 0x20;
            /* Retail reuses the first particle header here. */
            first->timer = 7;
            first->draw_range = FloatToInt(4) + 0x70;
            *(int *)(state + 4) = 2;
            state[0xA] = 0xDF;
            state[0xB] = ((u8 *)first)[0xA];
        }
    }
    particle = SpawnSpinningSparkParticle_pal((char *)position, .05f, 1, .97f, 16, (char *)velocity, 157500, 0x8FFFFFFF, 0);
    if (particle) {
        unsigned char *state;
        state = particle->data;
        particle->draw_range = FloatToInt(4) + 0x70;
        particle->timer = PAL_FRAMES(23);
        particle->spin = math_random_int_below(255);
        *(int *)(state + 4) = 2;
        state[0xA] = 0x8F;
        state[0xB] = ((u8 *)first)[0xA];
    }
}
