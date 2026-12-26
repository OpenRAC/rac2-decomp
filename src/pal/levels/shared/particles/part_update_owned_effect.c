#include "common.h"
#include "pal_frames.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/collision.h"
#include "globals/blast_entry.h"

extern BlastEntry *g_blast_l00_pool MACRO_ADDR;

/* Updates every effect record owned by an object: fades, moves and spins them, then frees them when they are done (PAL: 50 Hz timings). */
void part_update_owned_effect_pal(char *owner)
{
    Vec4f displacement, axis, velocity;
    BlastEntry *record;
    Moby *object;
    char *data;
    float numerator, denominator, fraction, first, second, curve;
    int i;

    i = 0;
    vec_clear_128(&displacement);
    for (; i < 320; i++) {
        record = (BlastEntry *)(i * sizeof(BlastEntry) + (unsigned int)g_blast_l00_pool);
        if (record->owner == owner) {
            numerator = IntToFloat(record->timer);
            denominator = IntToFloat(record->duration);
            fraction = 1.0f - numerator / denominator;
            if (record->phase == 0)
                goto interpolate;
            if (record->phase == 1) {
                first = IntToFloat(record->alpha_start);
                second = IntToFloat(record->alpha_start);
                curve = math_square(fraction);
                record->alpha = FloatToInt(first - second * curve);
                if (record->kind != 2) {
interpolate:
                    record->color = FastTweenColor(record->color_start, record->color_end, fraction);
                    record->spin = record->spin_start + (record->spin_end - record->spin_start) * fraction;
                    record->camera_speed = record->camera_speed_start + (record->camera_speed_end - record->camera_speed_start) * fraction;
                    record->size = record->size_start + (record->size_end - record->size_start) * fraction;
                    vec_scale_to_length(&displacement, record->direction, record->speed * math_ease_out_quad(fraction));
                } else {
                    vec_scale_to_length(&displacement, record->direction, record->speed);
                }
            }
            gravity_get_up_direction(*(char **)(owner + 0x30) + 0x10, &axis, 1);
            vec_scale_to_length(&velocity, &axis, record->camera_speed);
            FastVecAdd(record, record, &velocity);
            if (record->kind != 1)
                FastVecAdd(record, &displacement, record);
            object = *(char **)(record->owner + 0x30);
            data = object->pvars;
            record->angle = FastAddRotations(record->angle, record->spin);
            if (object->state == 2 && *(int *)(data + 0x14) < 32 && record->kind != 2) {
                record->phase = 1;
                record->duration = record->timer = PAL_FRAMES(math_random_int_range(30, 45));
                record->size_start = record->size;
                record->color_start = record->color;
                record->camera_speed_start = record->camera_speed;
                record->alpha_start = record->alpha;
                record->spin_start = record->spin;
            }
            if (fast_dec_word_timer(&record->timer) != 0) {
                if (record->phase == 0) {
                    record->phase = 1;
                    if (record->kind == 1) {
                        record->duration = 25;
                        record->timer = 25;
                    } else {
                        record->duration = 46;
                        record->timer = 46;
                    }
                } else if (record->alpha > 0) {
                    record->phase = 2;
                    record->alpha--;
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
