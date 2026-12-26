#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ShotUpdateHitCheckVars {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ f32 unk_1C;
} ShotUpdateHitCheckVars;

typedef int TI16 __attribute__((mode(TI)));
extern void vec_scale_to_length(float *, float *, float);
typedef struct {
    u8 pad[0x18];
    u8 *f18;
} L23Block;
extern L23Block g_last_ray_hit;
typedef struct {
    float v[4];
} L23Vec __attribute__((aligned(16)));
typedef struct {
    u8 pad[0x18];
    u8 b18;
    u8 b19;
    u16 h1A;
    u8 pad1C[0x14];
} L23Hit;
extern s32 CollLine(void *, void *, s32, void *, s32);
extern void make_hit_descriptor(float, L23Hit *, u8 *, s32, L23Vec *);
extern void QueueMobyImpact(u8 *, L23Hit *);
extern int actuator_play_pattern(s32);
extern void part_start_random_scale_effect(void *, s32, s32);

/* the object's first record is set up against the table entry, then its marker byte is set */
void shot_update_hit_check_pal(Moby *shot, void *ray_start) {
    ShotUpdateHitCheckVars *payload = shot->pvars;
    L23Vec dir;
    L23Hit hit;
    u8 *hit_moby;

    if (CollLine(ray_start, shot->position, 0, shot, 0) == 0) {
        return;
    }
    hit_moby = g_last_ray_hit.f18;
    if (hit_moby != 0) {
        if (*(s16 *)(hit_moby + 0xAA) == 0x7E5) {
            return;
        }
        vec_scale_to_length(dir.v, (float *)payload, 1.0f);
        make_hit_descriptor(payload->unk_1C, &hit, shot, 0x8B0003, &dir);
        hit.b18 = 5;
        hit.b19 = 3;
        hit.h1A = (u16)shot->oclass;
        if (g_last_ray_hit.f18 == g_hero.moby) {
            QueueMobyImpact(g_last_ray_hit.f18, &hit);
            actuator_play_pattern(0x2B);
        }
        part_start_random_scale_effect(shot->position, 0xA, 1);
    } else {
        *(TI16 *)&dir = *(TI16 *)shot->position;
        part_start_random_scale_effect(&dir, 0xF, 0);
    }
    shot->state = 2;
}
