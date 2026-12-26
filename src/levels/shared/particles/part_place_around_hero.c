#include "structs/moby.h"
#include "structs/hero.h"
#include "names.h"
#include "vector_math.h"

typedef int Quad __attribute__((mode(TI)));
typedef union {
    Quad q;
    float v[4];
} Vector;


/* One of the things that are put around the hero. */
typedef struct {
    /* 0x00 */ f32 position[4];
    /* 0x10 */ u8 unk_10[0x28];
    /* 0x38 */ s32 place; /* its place in the ring, 60 degrees each */
} RingItem;


/* Puts an item in its place of a ring around the hero, along the three axes of the hero's moby. */
void part_place_around_hero(void *unused, RingItem *item)
{
    Vector offset;
    float radius = 1.2f;
    float angle = IntToFloat(item->place);
    Hero *hero;
    f32 *side, *up, *forward;
    float wave;

    wave = IntToFloat(3);
    wave = 3.1415927f / wave;
    angle *= wave;
    hero = &g_hero;
    side = hero->moby->rot_rows[1];
    wave = FastCos(angle);
    vec_scale_to_length(&offset, side, wave * radius);
    FastVecAdd(item->position, &offset, (&hero->motion));
    up = hero->moby->rot_rows[2];
    wave = FastSin(angle);
    vec_scale_to_length(&offset, up, wave * radius + 2.2f);
    FastVecAdd(item->position, item->position, &offset);
    forward = hero->moby->rot_rows[0];
    wave = FastSin(angle);
    vec_scale_to_length(&offset, forward, wave + wave);
    FastVecAdd(item->position, item->position, &offset);
}
