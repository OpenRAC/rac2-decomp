#include "structs/moby.h"
#include "vector_math.h"

typedef int Quad __attribute__((mode(TI)));
typedef union {
    Quad q;
    float v[4];
} Vector;

/* The parts of the hero that this file reads. */
typedef struct {
    u8 unk_00[0x80];
    /* 0x80 */ f32 position[4];
    u8 unk_90[0x2200];
    /* 0x2290 */ Moby *moby;
} HeroState;

/* One of the things that are put around the hero. */
typedef struct {
    /* 0x00 */ f32 position[4];
    /* 0x10 */ u8 unk_10[0x28];
    /* 0x38 */ s32 place; /* its place in the ring, 60 degrees each */
} RingItem;

extern HeroState g_hero_state[] __attribute__((nosda));

/* Puts an item in its place of a ring around the hero, along the three axes of the hero's moby. */
void part_place_near_camera(void *unused, RingItem *item)
{
    Vector offset;
    float radius = 1.2f;
    float angle = IntToFloat(item->place);
    HeroState *hero;
    f32 *side, *up, *forward;
    float wave;

    wave = IntToFloat(3);
    wave = 3.1415927f / wave;
    angle *= wave;
    hero = g_hero_state;
    side = hero->moby->rot_rows[1];
    wave = math_fast_sin_or_cos_a(angle);
    vec_scale_to_length(&offset, side, wave * radius);
    FastVecAdd(item->position, &offset, hero->position);
    up = hero->moby->rot_rows[2];
    wave = math_fast_sin_or_cos_b(angle);
    vec_scale_to_length(&offset, up, wave * radius + 2.2f);
    FastVecAdd(item->position, item->position, &offset);
    forward = hero->moby->rot_rows[0];
    wave = math_fast_sin_or_cos_b(angle);
    vec_scale_to_length(&offset, forward, wave + wave);
    FastVecAdd(item->position, item->position, &offset);
}
