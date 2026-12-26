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
typedef struct DamoselShotVars {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ f32 unk_1C;
} DamoselShotVars;

/* shot_update_hit_check is a unit of its own: it needs the opt-in quadword-copy profile
   (-frac2-qcopy) for the grouped `lq`/`sq` of its else branch, and
   -frac2-no-annulled-wide-stores (docs/build/compiler-notes.md): reorg's search of that branch's
   target then stops at the 16-byte copy, so the `beqz` keeps an empty slot and `$a0 = $sp`
   stays on each path, as retail has it, where it would otherwise take the `$a0` move from
   behind the copy and fill the return test's `beql` slot from the epilogue. */


typedef struct {
    u8 pad[0x18];
    u8 *f18;
} L23Block;

extern L23Block g_last_ray_hit;

/* a 16-byte vector, aligned for the quadword copies */
typedef struct {
    float v[4];
} L23Vec __attribute__((aligned(16)));


extern void make_hit_descriptor(HitInfo *, u8 *, s32, L23Vec *, float);


extern void part_start_random_scale_effect(void *, s32, s32);

/* the object's first record is set up against the table entry, then its marker byte is set */
/* Checks if a shot has hit something. On a hit it damages the target, plays a sound and
   spark, then moves the shot to its next state. */
void shot_update_hit_check(Moby *moby, void *origin) {
    DamoselShotVars *payload = moby->pvars;
    L23Vec dir;
    HitInfo hit;
    u8 *hitMoby;

    if (CollLine(origin, moby->position, 0, moby, 0) == 0) {
        return;
    }
    hitMoby = g_last_ray_hit.f18;
    if (hitMoby != 0) {
        if (*(s16 *)(hitMoby + 0xAA) == 0x7E5 /* moby class 2021 */) {
            return;
        }
        vec_scale_to_length(dir.v, (float *)payload, 1.0f);
        make_hit_descriptor(&hit, moby, 0x8B0003, &dir, payload->unk_1C);
        hit.kind = 5;
        hit.strength = 3;
        hit.source_class = (u16)moby->oclass;
        if (g_last_ray_hit.f18 == g_hero.moby) {
            QueueMobyImpact(g_last_ray_hit.f18, &hit);
            actuator_play_pattern(0x2B);
        }
        part_start_random_scale_effect(moby->position, 0xA, 1);
    } else {
        *(VecQuad *)&dir = *(VecQuad *)moby->position;
        part_start_random_scale_effect(&dir, 0xF, 0);
    }
    moby->state = 2;
}
