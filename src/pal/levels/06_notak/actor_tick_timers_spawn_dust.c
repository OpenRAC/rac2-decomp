#include "common.h"
#include "structs/particle.h"
#include "vector_math.h"
#include "game/math.h"

#include "pvars/notak_path_gunner.h"
#include "structs/moby.h"

extern void gfx_update_color_fade_pal(char *, char *);
extern char *part_spawn_spinning_spark_pal(char *, float, float, float, int, char *, float, unsigned int, int);

/* func_L06_0041FC58 is matched in its own unit, src/levels/06_notak/actor_find_path_area_point.c (-frac2-qcopy -frac2-qcopy-barrier). */

/* Counts down the actor's timers and puffs out a few dust particles each frame (PAL: 50 Hz timings). */
void actor_tick_timers_spawn_dust_pal(Moby *obj)
{
    NotakPathGunnerVars *data = obj->pvars;
    float velocity[4], position[4];
    int count;
    unsigned char *first;
    Particle *particle;
    gfx_update_color_fade_pal(obj, (char *)data + 0x50);
    if (obj->command) {
        obj->command = 0;
        if (data->timer < 250)
            data->timer = ((s32)(math_random_int_range(480, 600)) * 5 + 2) / 6;
    }
    if (fast_dec_word_timer(&data->attack_delay) && data->aim_kind != 2)
        fast_dec_word_timer(&data->timer);
    fast_dec_word_timer(&data->timer_240);
    if (obj->state_time < 65534) ++obj->state_time;
    if (fast_dec_word_timer(&data->slow_timer)) data->speed = data->normal_speed;
    velocity[0] = 0;
    velocity[2] = -0.05f;
    velocity[3] = 1;
    velocity[1] = 0;
    count = math_random_int_below(16);
    if (math_random_int_below(2)) count = -count;
    qcopy(position, obj->position);
    position[2] -= 0.2f;
    first = part_spawn_spinning_spark_pal((char *)position, .1f, 1, .9f, count, (char *)velocity, 315000, 0xDF204080, 0);
    if (first) {
        unsigned char *state;
        *(short *)(first + 0xA) = 7;
        state = first + 0x20;
        first[9] = FloatToInt(4) + 0x70;
        *(int *)(state + 4) = 2;
        state[0xA] = 0xDF;
        state[0xB] = first[0xA];
    }
    {
        unsigned char *second = part_spawn_spinning_spark_pal((char *)position, .1f, 1, .9f, count, (char *)velocity, 315000, 0xDF204080, 0);
        if (second) {
            unsigned char *state = second + 0x20;
            /* Retail reuses the first particle header here. */
            *(short *)(first + 0xA) = 7;
            first[9] = FloatToInt(4) + 0x70;
            *(int *)(state + 4) = 2;
            state[0xA] = 0xDF;
            state[0xB] = first[0xA];
        }
    }
    particle = part_spawn_spinning_spark_pal((char *)position, .05f, 1, .97f, 16, (char *)velocity, 157500, 0x8FFFFFFF, 0);
    if (particle) {
        unsigned char *state;
        state = particle->data;
        particle->draw_range = FloatToInt(4) + 0x70;
        particle->timer = 19;
        particle->spin = math_random_int_below(255);
        *(int *)(state + 4) = 2;
        state[0xA] = 0x8F;
        state[0xB] = first[0xA];
    }
}

