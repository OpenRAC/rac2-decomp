#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/hit_info.h"


extern void vec_set_length_xy(void *, void *, float);
extern int coll_process_hit(void *, int, int, void *, float);
extern int g_collision_hero_owner;

typedef struct S {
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
} S;

/* Hurts everything near a point, using the size and damage kept in a shot's data. */
void shot_damage_around(char *moby, char *vars, char *position) {
    S hit;
    char *shot = vars;
    Moby *owner = moby;
    char *center = position;

    hit.f14 = 0x10000;
    hit.f1C = *(float *)(shot + 0x2C);
    hit.f20 = 1;
    hit.p10 = owner;
    *(VecQuad *)&hit.f0 = *(VecQuad *)shot;
    vec_set_length_xy(&hit, &hit, 1.0f);
    hit.f8 = 1.0f;
    hit.fC = HIT_PUSH_MARK;
    hit.b18 = 3;
    hit.b19 = 2;
    hit.h1A = (u16)owner->oclass;
    coll_process_hit(center, 1, g_collision_hero_owner, &hit, *(float *)(shot + 0x30));
}
