#include "structs/particle.h"
#include "structs/particles/falling_spark.h"
#include "vector_math.h"

/* The parts of the hero that this file reads. */
typedef struct {
    u8 unk_00[0x80];
    /* 0x0080 */ f32 x;
    /* 0x0084 */ f32 y;
    u8 unk_88[0x88];
    /* 0x0110 */ f32 velocity_x;
    /* 0x0114 */ f32 velocity_y;
    u8 unk_118[0x218];
    /* 0x0330 */ f32 water_z; /* the surface of the water the hero is in */
    u8 unk_334[0x712];
    /* 0x0A46 */ s16 drop_timer;
    u8 unk_A48[0x1A7C];
    /* 0x24C4 */ f32 unk_24C4;
} HeroState;

extern char g_hero_state[];
extern Particle *part_spawn_spark_2(void *position, void *velocity, int mode, int frames);

/* Now and then throws up a drop of water near the hero, which moves with the hero. It is done after more than wait
   frames; the next wait is up to max_head_start frames shorter. */
void part_emit_hero_trail_spark(int max_head_start, int wait)
{
    HeroState *hero = (HeroState *)g_hero_state;
    float position[4];
    float velocity[4];
    float angle;
    float speed;
    int frames;

    hero->drop_timer++;
    if (wait < hero->drop_timer) {
        position[0] = hero->x + math_random_float_range(-0.15f, 0.15f) + hero->velocity_x * 8.0f;
        position[1] = hero->y + math_random_float_range(-0.15f, 0.15f) + hero->velocity_y * 8.0f;
        position[2] = hero->water_z + 0.1f;
        angle = math_random_angle();
        speed = math_random_float_range(0.0f, 3.0f * (1.0f / 60.0f));
        velocity[0] = math_fast_sin_or_cos_a(angle) * speed + hero->velocity_x * 0.75f;
        velocity[1] = math_fast_sin_or_cos_b(angle) * speed + hero->velocity_y * 0.75f;
        velocity[2] = math_random_float_range(3.0f * (1.0f / 60.0f), 6.5f * (1.0f / 60.0f));
        frames = math_random_int_range(90, 120);
        if (hero->unk_24C4 < 0.25f) {
            part_spawn_spark_2(position, velocity, DROP_RINGS_ON_HERO_WATER, frames);
        } else {
            part_spawn_spark_2(position, velocity, DROP_RINGS_ON_WATER, frames);
        }
        ((HeroState *)g_hero_state)->drop_timer = math_random_int_below(max_head_start);
    }
}
