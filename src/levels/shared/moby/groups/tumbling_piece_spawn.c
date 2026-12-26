#include "common.h"
#include "structs/tumbling_piece.h"
#include "structs/vector.h"
#include "vector_math.h"

/* tumbling_piece_spawn: own unit for -frac2-qcopy -frac2-qcopy-barrier.
 * The tail store order follows sched1 register weight: the stk store is the last use of slot,
 * so it carries the pointer death and goes first; the two t2 stores and the zero store keep
 * source order otherwise, which leaves the 0xC0 zero store for the break jump delay slot. */

/* A -frac2-qcopy unit: the two 16-byte vectors copied into the record are lq/sq pairs. */


extern char g_tumbling_piece_records[];

/* Claims the first free record of the forty-eight 0xD0-byte records at g_tumbling_piece_records, keeps
   the owner and the caller's words in it, and fills it with eighteen drawn values. */
void tumbling_piece_spawn(char *owner, int target, int other, char *pos, char *vel, int flag, int time_a, int time_b, int effect_slot, float scale)
{
    char *records = g_tumbling_piece_records;
    TumblingPiece *record;
    char *pos_out;
    int i;

    for (i = 0; i < 48; i++) {
        record = records + i * 0xD0;
        if (((int)record->owner) != 0)
            continue;
        record->owner = owner;
        pos_out = record->start_offset;
        *(VecQuad *)pos_out = *(VecQuad *)pos;
        *(VecQuad *)record->target_offset = *(VecQuad *)vel;
        record->angle_a[0] = math_random_float_range(-3.14159274f, 3.14159274f);
        record->angle_a[1] = math_random_float_range(-3.14159274f, 3.14159274f);
        record->angle_a[2] = math_random_float_range(-3.14159274f, 3.14159274f);
        record->angle_b[0] = math_random_float_range(-3.14159274f, 3.14159274f);
        record->angle_b[1] = math_random_float_range(-3.14159274f, 3.14159274f);
        record->angle_b[2] = math_random_float_range(-3.14159274f, 3.14159274f);
        record->turn_a[0] = math_random_signed_float_range(0.001f, 0.005f);
        record->turn_a[1] = math_random_signed_float_range(0.001f, 0.005f);
        record->turn_a[2] = math_random_signed_float_range(0.001f, 0.005f);
        record->turn_b[0] = math_random_signed_float_range(0.001f, 0.005f);
        record->turn_b[1] = math_random_signed_float_range(0.001f, 0.005f);
        record->turn_b[2] = math_random_signed_float_range(0.001f, 0.005f);
        record->radius_a[0] = math_random_float_range(3.25f, 4.75f);
        record->radius_a[1] = math_random_float_range(3.25f, 4.75f);
        record->radius_a[2] = math_random_float_range(3.25f, 4.75f);
        record->radius_b[0] = math_random_float_range(3.25f, 4.75f);
        record->radius_b[1] = math_random_float_range(3.25f, 4.75f);
        record->radius_b[2] = math_random_float_range(3.25f, 4.75f);
        vec_clear_128(record);
        vec_clear_128(record->start_wobble);
        *(int *)((char *)record + 0xB0) = other;
        *(int *)((char *)record + 0xB4) = target;
        record->can_hit = flag;
        record->damage = scale;
        record->flight_time = time_a;
        record->time_left = time_a;
        record->linger = time_b;
        record->has_hit = 0;
        *(int *)((char *)record + 0xCC) = effect_slot;
        break;
    }
}
