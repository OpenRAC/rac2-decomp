/* blast_update_pool_records_pal, the PAL copy of blast_update_pool_records: the same C, where the frame
   counts 30, 55 and 38 become 25, 46 and 32 and the random duration is scaled for 50 Hz.
   -fno-rerun-loop-opt: the scale's divisor 6 stays in the loop. The first loop pass rejects
   it (threshold 60 * life 3 < 183 insns); a second pass would hoist it into a saved register. */
#include "common.h"
#include "pal_frames.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "structs/blast_effect.h"

typedef struct {
    Vec4f position, direction;
    float unused20, scale, spinStart, spin, spinEnd, phase;
    float offsetStart, offset, offsetEnd, sizeStart, size, sizeEnd;
    int unused50, remaining, duration, initialCount, count;
    int colorStart, color, colorEnd, unused70, state, kind;
    char *owner;
} Effect;
extern BlastPiece *g_blast_pool_2_l00 MACRO_ADDR;

/* Ages the blast pool records that belong to one owner: it moves and fades them, and frees each one when its time runs out (PAL: 50 Hz counts). */
void blast_update_pool_records_pal(BlastRecord *owner)
{
    Vec4f displacement, velocity;
    Effect *record;
    Moby *object;
    char *data;
    float numerator, denominator, fraction, first, second, curve;
    int i;

    i = 0;
    vec_clear_128(&displacement);
    for (; i < BLAST_PIECE_COUNT; i++) {
        record = (BlastPiece *)(i * sizeof(BlastPiece) + (unsigned int)g_blast_pool_2_l00);
        if (record->owner == owner) {
            numerator = IntToFloat(record->remaining);
            denominator = IntToFloat(record->duration);
            fraction = 1.0f - numerator / denominator;
            if (record->state == 0)
                goto interpolate;
            if (record->state == 1) {
                first = IntToFloat(record->initialCount);
                second = IntToFloat(record->initialCount);
                curve = math_square(fraction);
                record->count = FloatToInt(first - second * curve);
                if (record->kind != 2) {
interpolate:
                    record->color = FastTweenColor(record->colorStart, record->colorEnd, fraction);
                    record->spin = record->spinStart + (record->spinEnd - record->spinStart) * fraction;
                    record->offset = record->offsetStart + (record->offsetEnd - record->offsetStart) * fraction;
                    record->size = record->sizeStart + (record->sizeEnd - record->sizeStart) * fraction;
                    vec_scale_to_length(&displacement, &record->direction, record->scale * math_ease_out_quad(fraction));
                } else {
                    vec_scale_to_length(&displacement, &record->direction, record->scale);
                }
            }
            vec_scale_to_length(&velocity, record->owner, record->offset);
            FastVecAdd(record, record, &velocity);
            if (record->kind != 1)
                FastVecAdd(record, &displacement, record);
            object = *(char **)(record->owner + 0x30);
            data = object->pvars;
            record->phase = FastAddRotations(record->phase, record->spin);
            if (object->state == 2 && *(int *)(data + 0x14) < 32 && record->kind != 2) {
                record->state = 1;
                record->duration = record->remaining = PAL_FRAMES(math_random_int_range(30, 45));
                record->sizeStart = record->size;
                record->colorStart = record->color;
                record->offsetStart = record->offset;
                record->initialCount = record->count;
                record->spinStart = record->spin;
            }
            if (fast_dec_word_timer(&record->remaining) != 0) {
                if (record->state == 0) {
                    record->state = 1;
                    if (record->kind == 1) {
                        record->duration = 25;
                        record->remaining = 25;
                    } else {
                        record->duration = 46;
                        record->remaining = 46;
                    }
                } else if (record->count > 0) {
                    record->state = 2;
                    record->count--;
                } else {
                    (*(int *)(record->owner + 0x38))--;
                    switch (record->kind) {
                    case 0:
                        (*(int *)(record->owner + 0x40))--;
                        break;
                    case 1:
                        (*(int *)(record->owner + 0x44))--;
                        break;
                    }
                    record->owner = 0;
                }
            }
        }
next:;
    }
}
