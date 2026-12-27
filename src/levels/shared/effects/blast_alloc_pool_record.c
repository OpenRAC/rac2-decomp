#include "names.h"
#include "game/math.h"
/* Takes a free record from the 128-byte pool, counts it against its owner, and fills it in one of
 * three ways by kind.
 *
 * A unit of its own for its flags: -fno-gcse keeps the floating zero in one register,
 * -fno-strength-reduce keeps the record offset a copy of the shifted index, and the position copy
 * needs -frac2-qcopy with its barrier.
 */
#include "common.h"
#include "structs/blast_effect.h"
#include "units.h"
#include "structs/vector.h"
#include "vector_math.h"

extern BlastPiece *g_blast_pool_2_l00 __attribute__((sda));

/* Finds an unused particle record in the pool of 320 and fills it with random values for one
   of three smoke or spark kinds. Returns null if the pool or the owner's limit is full. */
BlastPiece *blast_alloc_pool_record(BlastRecord *owner, int kind, Vec4 *position, float angle) {
    Vec4 direction, offset;
    BlastPiece *slot;
    BlastRecord *slotOwner;
    BlastPiece *pool = g_blast_pool_2_l00;
    int displacement;
    int i, oldCount, random;
    float scale;
    float zero = 0.0f;
    i = 0;
    for (; i < BLAST_PIECE_COUNT; i++) {
        /* Set before any test of the iteration, so loop.c hoists it ahead of 90, the
           direction address and 2; the 150 of the rollback tests then goes last. */
        int secondKind = 1;

        slotOwner = pool[i].owner;
        displacement = i * sizeof(BlastPiece);
        if (slotOwner)
            continue;
        switch (kind) {
        case 0:
            oldCount = owner->kind_0_count;
            owner->kind_0_count = oldCount + 1;
            if (oldCount + 1 == 150) {
                owner->kind_0_count = oldCount;
                return 0;
            }
            break;
        case 1:
            oldCount = owner->kind_1_count;
            owner->kind_1_count = oldCount + 1;
            if (oldCount + 1 == 150) {
                owner->kind_1_count = oldCount;
                return 0;
            }
            break;
        }
        slot = (BlastPiece *)((char *)g_blast_pool_2_l00 + displacement);
        slot->owner = owner;
        owner->piece_count++;
        slot->alpha_start = slot->alpha = math_random_int_range(95, 127);
        slot->unk_70 = rand() % 2 + 1;
        slot->kind = kind;
        if (kind == 0) {
            int shade;
            math_apply_axis_rotation_to_quat(slot->direction, owner->side, owner->direction, angle);
            slot->offset_start = zero;
            slot->offset = zero;
            slot->offset_end = zero;
            shade = math_random_int_range(0, 3);
            slot->color_end = ((shade << 16) + (shade << 8)) + shade;
            scale = math_random_float_range(0.15f, 1.25f);
            slot->size = slot->size_start = scale * 0.125f;
            scale = math_random_float_range(0.5f, 1.8f);
            slot->life = slot->timer = 90;
            slot->size_end = scale * 0.7f;
            slot->speed = 0.075f;
            vec_scale_to_length(&direction, slot->owner->direction, 0.1f);
            FastVecAdd(slot->position, slot->owner->position, &direction);
            vec_scale_to_length(&offset, slot->direction, 0.75f);
            FastVecAdd(slot->position, &offset, slot->position);
            slot->spin_end = math_random_signed_float_range(PER_SEC(DEG(180)), PER_SEC(DEG(360)));
            slot->unk_70 = 2;
            slot->kind = 2;
        } else if (kind == secondKind) {
            int shade;
            math_apply_axis_rotation_to_quat(slot->direction, owner->side, owner->direction, math_random_angle());
            slot->offset_start = zero;
            slot->offset = zero;
            slot->offset_end = zero;
            shade = math_random_int_range(0, 13);
            slot->color_end = ((shade << 16) + (shade << 8)) + shade;
            scale = math_random_float_range(0.25f, 0.5f);
            slot->size = slot->size_start = scale;
            slot->size_end = math_random_float_range(1.0f, 1.5f);
            slot->speed = math_random_float_range(PER_SEC(4), PER_SEC(5));
            random = math_random_int_range(100, 120);
            slot->life = slot->timer = random;
            qcopy(slot->position, position);
            slot->unk_70 = 2;
            slot->spin_end = zero;
        } else if (kind == 2) {
            int shade;
            math_apply_axis_rotation_to_quat(slot->direction, owner->side, owner->direction, angle);
            slot->offset_start = zero;
            slot->offset = zero;
            slot->offset_end = zero;
            shade = math_random_int_range(0, 3);
            slot->color_end = ((shade << 16) + (shade << 8)) + shade;
            scale = math_random_float_range(0.15f, 1.25f);
            slot->size = slot->size_start = scale * 0.125f;
            scale = math_random_float_range(0.5f, 1.8f);
            slot->life = slot->timer = 90;
            slot->size_end = scale * 0.7f;
            slot->speed = PER_SEC(12.5f);
            vec_scale_to_length(&direction, slot->owner->direction, 0.1f);
            FastVecAdd(slot->position, slot->owner->position, &direction);
            vec_scale_to_length(&offset, slot->direction, 0.75f);
            FastVecAdd(slot->position, &offset, slot->position);
            slot->spin_end = math_random_signed_float_range(PER_SEC(DEG(180)), PER_SEC(DEG(360)));
            slot->unk_70 = 2;
        }
        slot->color = slot->color_start = 0x103080;
        slot->unk_20 = PER_SEC_SQ(2);
        scale = math_random_signed_float_range(DEG(18), 0.3563381f);
        slot->spin = slot->spin_start = scale;
        slot->angle = math_random_angle();
        slot->state = 0;
        return slot;
    }
    return 0;
}
