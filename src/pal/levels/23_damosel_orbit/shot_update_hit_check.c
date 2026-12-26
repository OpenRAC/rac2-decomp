#include "common.h"
#include "structs/hit_info.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/gameplay.h"

extern void QueueMobyImpact(struct Moby *moby, struct HitInfo *request);

/* The private data of the object, as far as this file uses it. */
typedef struct ShotUpdateHitCheckVars {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ f32 unk_1C;
} ShotUpdateHitCheckVars;

typedef struct {
    u8 pad[0x18];
    u8 *f18;
} L23Block;
extern L23Block g_last_ray_hit;
typedef struct {
    float v[4];
} L23Vec __attribute__((aligned(16)));
extern void make_hit_descriptor(float, HitInfo *, u8 *, s32, L23Vec *);
extern void part_start_random_scale_effect(void *, s32, s32);

/* the object's first record is set up against the table entry, then its marker byte is set */
void shot_update_hit_check_pal(Moby *shot, void *ray_start) {
    ShotUpdateHitCheckVars *payload = shot->pvars;
    L23Vec dir;
    HitInfo hit;
    Moby *hit_moby;

    if (CollLine(ray_start, shot->position, 0, shot, 0) == 0) {
        return;
    }
    hit_moby = g_last_ray_hit.f18;
    if (hit_moby != 0) {
        if (hit_moby->oclass == 0x7E5) {
            return;
        }
        vec_scale_to_length(dir.v, (float *)payload, 1.0f);
        make_hit_descriptor(payload->unk_1C, &hit, shot, 0x8B0003, &dir);
        hit.kind = 5;
        hit.strength = 3;
        hit.source_class = (u16)shot->oclass;
        if (g_last_ray_hit.f18 == g_hero.moby) {
            QueueMobyImpact(g_last_ray_hit.f18, &hit);
            actuator_play_pattern(0x2B);
        }
        part_start_random_scale_effect(shot->position, 0xA, 1);
    } else {
        *(VecQuad *)&dir = *(VecQuad *)shot->position;
        part_start_random_scale_effect(&dir, 0xF, 0);
    }
    shot->state = 2;
}
