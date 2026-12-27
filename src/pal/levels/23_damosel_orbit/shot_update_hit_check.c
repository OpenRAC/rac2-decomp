#include "common.h"
#include "moby_classes.h"
#include "structs/hit_info.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "structs/collision.h"

extern void QueueMobyImpact(struct Moby *moby, struct HitInfo *request);

/* The private data of the object, as far as this file uses it. */
typedef struct ShotUpdateHitCheckVars {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ f32 unk_1C;
} ShotUpdateHitCheckVars;

extern CollisionHit g_collision_hit_l23;
typedef struct {
    float v[4];
} Vec __attribute__((aligned(16)));
extern void make_hit_descriptor(float, HitInfo *, u8 *, s32, Vec *);
extern void part_start_random_scale_effect(void *, s32, s32);

/* the object's first record is set up against the table entry, then its marker byte is set */
void shot_update_hit_check_pal(Moby *shot, void *origin) {
    ShotUpdateHitCheckVars *payload = shot->pvars;
    Vec dir;
    HitInfo hit;
    Moby *hitMoby;

    if (CollLine(origin, shot->position, 0, shot, 0) == 0) {
        return;
    }
    hitMoby = g_collision_hit_l23.moby;
    if (hitMoby != 0) {
        if (hitMoby->oclass == MOBY_CLASS_STATE_MACHINE_ENEMY) {
            return;
        }
        vec_scale_to_length(dir.v, (float *)payload, 1.0f);
        make_hit_descriptor(payload->unk_1C, &hit, shot, 0x8B0003, &dir);
        hit.kind = 5;
        hit.strength = 3;
        hit.source_class = (u16)shot->oclass;
        if (g_collision_hit_l23.moby == g_hero.moby) {
            QueueMobyImpact(g_collision_hit_l23.moby, &hit);
            actuator_play_pattern(0x2B);
        }
        part_start_random_scale_effect(shot->position, 0xA, 1);
    } else {
        vec_copy(&dir, shot->position);
        part_start_random_scale_effect(&dir, 0xF, 0);
    }
    shot->state = 2;
}
