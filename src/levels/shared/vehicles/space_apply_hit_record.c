#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "structs/hit_info.h"

extern void FastVecSub(float *out, const float *a, const float *b);
extern void vec_scale_to_length(float *out, const float *a, float s);
extern void QueueMobyImpact(void *obj, void *block);

/* Builds a small hit record pointing from a source to an object and delivers it as damage. */
void space_apply_hit_record(Moby *owner, float *source)
{
    u8 blk[0x30];
    *(int *)(blk + 0x14) = 0x10000;
    *(int *)(blk + 0x20) = 1;
    blk[0x19] = 2;
    *(u8 **)(blk + 0x10) = owner;
    *(u16 *)(blk + 0x1A) = (u16)owner->oclass;
    blk[0x18] = 0;
    FastVecSub((float *)blk, owner->position, source);
    vec_scale_to_length((float *)blk, (float *)blk, 1.0f);
    *(float *)(blk + 0xC) = HIT_PUSH_MARK;
    *(float *)(blk + 0x1C) = 5.0f;
    QueueMobyImpact(owner, blk);
}
