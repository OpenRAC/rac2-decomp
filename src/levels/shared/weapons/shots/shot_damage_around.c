#include "common.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "game/math.h"


extern int coll_process_hit(void *, float, int, Moby *, void *);

typedef struct ShotDamageAroundState {
    float f0;
    float f4;
    float f8;
    float fC;
    char *p10;
    int f14;
    signed char b18;
    signed char b19;
    unsigned short h1A;
    float f1C;
    int f20;
} ShotDamageAroundState;

typedef struct {
    /* 0x00 */ u8 pad_00[0x2C];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
} ShotDamageAroundShot;

/* Hurts everything near a point, using the size and damage kept in a shot's data. */
void shot_damage_around(char *moby, char *vars, char *position) {
    ShotDamageAroundState hit;
    ShotDamageAroundShot *shot = vars;
    Moby *owner = moby;
    char *center = position;

    hit.f14 = 0x10000;
    hit.f1C = shot->unk_2C;
    hit.f20 = 1;
    hit.p10 = owner;
    vec_copy(&hit.f0, shot);
    vec_set_length_xy(&hit, &hit, 1.0f);
    hit.f8 = 1.0f;
    hit.fC = HIT_PUSH_MARK;
    hit.b18 = 3;
    hit.b19 = 2;
    hit.h1A = (u16)owner->oclass;
    coll_process_hit(center, shot->unk_30, 1, g_hero.moby, &hit);
}
