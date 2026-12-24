#include "structs/particle.h"
#include "vector_math.h"

/* The type's own data, at Particle.data. */
typedef struct {
    f32 velocity[3];
    f32 gravity;
    u8 unk_10[4];
    s16 fade_time; /* it fades out in this many last frames */
    s16 spin_speed; /* only the low byte counts */
    u8 unk_18[4];
    f32 sway_angle;
} FloatingDust;

/* The part of the hero's state that starts at his position. */
typedef struct {
    u8 unk_00[0x80];
    f32 position[4];
    u8 unk_90[0xE0];
    f32 speed; /* 0x170 (assumed) */
} HeroMotion;

extern int g_game_time __attribute__((sda));
extern char g_active_camera[];
extern char g_hero_position[];

extern void vec_transform_or_copy(void *out, void *vector);
extern float math_fast_sin_or_cos_b(float);

/* Updates a floating speck of dust: it slows down, sinks and sways, a hero who moves close by pushes it away, and it
   fades out at the end of its life. */
void part_update_floating_dust(Particle *particle)
{
    FloatingDust *dust;
    float *position = particle->position;
    char *hero_position;
    HeroMotion *hero;
    float push[4];
    float push_origin[4];
    float amount;
    float fade_time;

    dust = (FloatingDust *)particle->data;
    vec_transform_or_copy(position, position);
    FastVecScale(dust->velocity, dust->velocity, 0.9f);
    dust->velocity[2] -= dust->gravity;
    FastVecAdd(position, position, dust->velocity);

    hero_position = g_hero_position;
    if (fast_vec_dist(position, hero_position) < 1.05f) {
        hero = (HeroMotion *)(hero_position - 0x80);
        if (hero->speed != 0) {
            qcopy(push_origin, hero_position);
            FastVecSub(push, position, push_origin);
            amount = math_random_float_range(0.1f, 2.0f);
            vec_scale_to_length(push, push, hero->speed * 0.2f + amount * 0.016666667f * 0.15f);
            particle->spin += (int)(dust->spin_speed * hero->speed * 0.5f);
            FastVecAdd(position, position, push);
        }
    }

    if (g_game_time % 10 == 0) {
        dust->sway_angle = FastAddRotations(dust->sway_angle, 1.0f);
        amount = math_fast_sin_or_cos_b(dust->sway_angle);
        vec_scale_to_length(push, g_active_camera, amount * 0.0075f);
        FastVecAdd(dust->velocity, dust->velocity, push);
    }

    /* Dust with a long fade is darker and more solid. */
    if (dust->fade_time >= 160) {
        if (particle->timer < dust->fade_time) {
            amount = IntToFloat(particle->timer);
            fade_time = IntToFloat(dust->fade_time);
            amount /= fade_time;
            particle->color = (FloatToInt(amount * 128.0f) << 24) | 0x353535;
        } else {
            particle->color = 0x9F353535;
        }
    } else {
        if (particle->timer < dust->fade_time) {
            amount = IntToFloat(particle->timer);
            fade_time = IntToFloat(dust->fade_time);
            amount /= fade_time;
            particle->color = (FloatToInt(amount * 64.0f) << 24) | 0x909090;
        } else {
            particle->color = 0x40909090;
        }
    }
    particle->spin += *(u8 *)&dust->spin_speed;
    if (FastDecTimer(&particle->timer)) {
        part_kill(particle);
    }
}
