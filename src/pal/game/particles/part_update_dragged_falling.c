#include "common.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"
#include "game/moby.h"
#include "pal_units.h"
#include "structs/particles/burst_ember.h"

typedef struct {
    /* 0x00 */ f32 velocity[4];
    /* 0x10 */ u8 unk_10[2];
    /* 0x12 */ u8 spin_speed;
    /* 0x13 */ u8 unk_13;
    /* 0x14 */ f32 size_step; /* used twice each frame */
    /* 0x18 */ u8 unk_18[4];
    /* 0x1C */ s32 alpha_step; /* each frame, after its timer */
} DraggedFalling;

/* part_update_dragged_falling_pal, the PAL copy of part_update_dragged_falling: the same C, where the 0.003f
   fall becomes 0.0043200003f (scaled by 36/25) and the decay above 1.0f is scaled by 1.2f. */
void part_update_dragged_falling_pal(Particle *particle)
{
    DraggedFalling *motion = (DraggedFalling *)particle->data;
    float speed;
    float value;

    particle->spin += motion->spin_speed;
    FastVecAdd(particle->position, particle->position, motion);
    motion->velocity[2] -= PAL_ACCEL(0.003f);
    speed = vec_length_xy(motion);
    value = (speed * 0.97f - 1.0f) * 1.2f + 1.0f;
    value = value / speed;
    motion->velocity[0] *= value;
    motion->velocity[1] *= value;
    if (!FastDecTimer(&particle->timer)) {
        value = particle->size + motion->size_step * 2.0f;
        particle->size = value;
        if (value < 15000.0f) {
            particle->size = 15000.0f;
        }
    } else {
        if (color_decrease_alpha(&particle->color, motion->alpha_step)) {
            particle->size = 0;
            part_kill(particle);
        }
    }
}
