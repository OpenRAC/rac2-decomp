#include "common.h"
#include "pal_frames.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/collision.h"
#include "globals/blast_entry.h"
#include "structs/particles/part_update_owned_effect.h"

#define OWNED_GLOW_COUNT 320


extern OwnedGlow *g_blast_pool_l00 MACRO_ADDR;

/* Updates every effect record owned by an object: fades, moves and spins them, then frees them when they are done (PAL: 50 Hz timings). */
void part_update_owned_effect_pal(char *owner)
{
    Vec4f displacement, axis, velocity;
    BlastEntry *glow;
    Moby *moby;
    char *data;
    float numerator, denominator, progress, first, alpha_drop, curve;
    int i;

    i = 0;
    vec_clear_128(&displacement);
    for (; i < 320; i++) {
        glow = (BlastEntry *)(i * sizeof(BlastEntry) + (unsigned int)g_blast_pool_l00);
        if (glow->owner == owner) {
            numerator = IntToFloat(glow->timer);
            denominator = IntToFloat(glow->duration);
            progress = 1.0f - numerator / denominator;
            if (glow->phase == 0)
                goto interpolate;
            if (glow->phase == 1) {
                first = IntToFloat(glow->alpha_start);
                alpha_drop = IntToFloat(glow->alpha_start);
                curve = math_square(progress);
                glow->alpha = FloatToInt(first - alpha_drop * curve);
                if (glow->kind != 2) {
interpolate:
                    glow->color = FastTweenColor(glow->color_start, glow->color_end, progress);
                    glow->spin = glow->spin_start + (glow->spin_end - glow->spin_start) * progress;
                    glow->camera_speed = glow->camera_speed_start
                                         + (glow->camera_speed_end - glow->camera_speed_start) * progress;
                    glow->size = glow->size_start + (glow->size_end - glow->size_start) * progress;
                    vec_scale_to_length(&displacement, glow->direction, glow->speed * math_ease_out_quad(progress));
                } else {
                    vec_scale_to_length(&displacement, glow->direction, glow->speed);
                }
            }
            gravity_get_up_direction(*(char **)(owner + 0x30) + 0x10, &axis, 1);
            vec_scale_to_length(&velocity, &axis, glow->camera_speed);
            FastVecAdd(glow, glow, &velocity);
            if (glow->kind != 1)
                FastVecAdd(glow, &displacement, glow);
            moby = *(char **)(((u8 *)glow->owner) + 0x30);
            data = moby->pvars;
            glow->angle = FastAddRotations(glow->angle, glow->spin);
            if (moby->state == 2 && *(int *)(data + 0x14) < 32 && glow->kind != 2) {
                glow->phase = 1;
                glow->duration = glow->timer = PAL_FRAMES(math_random_int_range(30, 45));
                glow->size_start = glow->size;
                glow->color_start = glow->color;
                glow->camera_speed_start = glow->camera_speed;
                glow->alpha_start = glow->alpha;
                glow->spin_start = glow->spin;
            }

            if (fast_dec_word_timer(&glow->timer) != 0) {
                if (glow->phase == 0) {
                    glow->phase = 1;
                    if (glow->kind == 1) {
                        glow->duration = 25;
                        glow->timer = 25;
                    } else {
                        glow->duration = PAL_FRAMES(55);
                        glow->timer = PAL_FRAMES(55);
                    }
                } else if (glow->alpha > 0) {
                    glow->phase = 2;
                    glow->alpha--;
                } else {
                    (*(int *)(((u8 *)glow->owner) + 0x38))--;
                    switch (glow->kind) {
                    case 0:
                        (*(int *)(((u8 *)glow->owner) + 0x40))--;
                        break;
                    case 1:
                        (*(int *)(((u8 *)glow->owner) + 0x44))--;
                        break;
                    }
                    glow->owner = 0;
                }
            }
        }
    }
}
