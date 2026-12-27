#include "common.h"
#include "structs/blast_effect.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"

extern BlastPiece *g_blast_pool_2_l00 MACRO_ADDR;

/* Updates every particle record that belongs to the owner. Colour, size and spin change over
   its life, it moves, and it is freed when its time runs out. */
void blast_update_pool_records(BlastRecord *owner)
{
    Vec4f displacement, velocity;
    BlastPiece *record;
    Moby *object;
    char *data;
    float numerator, denominator, fraction, first, second, curve;
    int i;

    i = 0;
    vec_clear_128(&displacement);
    for (; i < BLAST_PIECE_COUNT; i++) {
        record = (BlastPiece *)(i * sizeof(BlastPiece) + (unsigned int)g_blast_pool_2_l00);
        if (record->owner == owner) {
            numerator = IntToFloat(record->timer);
            denominator = IntToFloat(record->life);
            fraction = 1.0f - numerator / denominator;
            if (record->state == 0)
                goto interpolate;
            if (record->state == 1) {
                first = IntToFloat(record->alpha_start);
                second = IntToFloat(record->alpha_start);
                curve = math_square(fraction);
                record->alpha = FloatToInt(first - second * curve);
                if (record->kind != 2) {
interpolate:
                    record->color = FastTweenColor(record->color_start, record->color_end, fraction);
                    record->spin = record->spin_start + (record->spin_end - record->spin_start) * fraction;
                    record->offset = record->offset_start + (record->offset_end - record->offset_start) * fraction;
                    record->size = record->size_start + (record->size_end - record->size_start) * fraction;
                    vec_scale_to_length(&displacement, &record->direction, record->speed * math_ease_out_quad(fraction));
                } else {
                    vec_scale_to_length(&displacement, &record->direction, record->speed);
                }
            }
            vec_scale_to_length(&velocity, record->owner, record->offset);
            FastVecAdd(record, record, &velocity);
            if (record->kind != 1)
                FastVecAdd(record, &displacement, record);
            object = record->owner->owner;
            data = object->pvars;
            record->angle = FastAddRotations(record->angle, record->spin);
            if (object->state == 2 && *(int *)(data + 0x14) < 38 && record->kind != 2) {
                record->state = 1;
                record->life = record->timer = math_random_int_range(30, 45);
                record->size_start = record->size;
                record->color_start = record->color;
                record->offset_start = record->offset;
                record->alpha_start = record->alpha;
                record->spin_start = record->spin;
            }
            if (fast_dec_word_timer(&record->timer) != 0) {
                if (record->state == 0) {
                    record->state = 1;
                    if (record->kind == 1) {
                        record->life = 30;
                        record->timer = 30;
                    } else {
                        record->life = 55;
                        record->timer = 55;
                    }
                } else if (record->alpha > 0) {
                    record->state = 2;
                    record->alpha--;
                } else {
                    record->owner->piece_count--;
                    switch (record->kind) {
                    case 0:
                        record->owner->kind_0_count--;
                        break;
                    case 1:
                        record->owner->kind_1_count--;
                        break;
                    }
                    record->owner = 0;
                }
            }
        }
next:;
    }
}
