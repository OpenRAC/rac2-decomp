#include "common.h"
#include "structs/moby.h"
#include "structs/hit_info.h"
#include "vector_math.h"
#include "game/moby.h"

/* Builds a small hit record pointing from a source to an object and delivers it as damage. */
void space_apply_hit_record(Moby *owner, float *source)
{
    HitInfo blk;
    blk.flags = 0x10000;
    blk.has_push = 1;
    blk.strength = 2;
    blk.source = owner;
    blk.source_class = (u16)owner->oclass;
    blk.kind = 0;
    FastVecSub(&blk, owner->position, source);
    vec_scale_to_length(&blk, &blk, 1.0f);
    blk.push.f[3] = HIT_PUSH_MARK;
    blk.damage = 5.0f;
    QueueMobyImpact(owner, &blk);
}
