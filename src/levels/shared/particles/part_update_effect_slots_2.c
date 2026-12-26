#include "common.h"

/* A beam of the Lava Gun. */
typedef struct {
    /* 0x000 */ u8 unk_000[0x20];
    /* 0x020 */ f32 points[2][4]; /* positions that follow the level (assumed) */
    /* 0x040 */ u8 unk_040[0x4B0];
    /* 0x4F0 */ f32 scroll_speed[4]; /* only the first two of each are used */
    /* 0x500 */ f32 scroll[4];
    /* 0x510 */ f32 alpha; /* (assumed) */
    /* 0x514 */ s32 used;
    /* 0x518 */ s32 phase; /* enum BeamPhase */
    /* 0x51C */ f32 alpha_speed;
    /* 0x520 */ s32 timer; /* frames left at full alpha */
    /* 0x524 */ u8 unk_524[0xC];
} LavaBeam;

enum BeamPhase {
    BEAM_APPEARS = 0,
    BEAM_FADES = 1,
    BEAM_STAYS = 2
};

#define BEAM_COUNT 10
#define BEAM_MAX_ALPHA 0.5f
#define SCROLL_WRAP 8.0f

extern LavaBeam *g_lava_gun_beam_slots __attribute__((sda));
extern void vec_transform_or_copy(void *out, void *position);
/* KEPT: the pointers stand between the floats, which sets up the arguments in retail's order. */
extern float math_spring_float_to_goal(float *value, float goal, float *speed, float, float, float);
extern int fast_dec_word_timer(int *timer); /* FastDecTimer for a 32-bit timer */

/* Updates the ten beams: the texture scrolls, and each beam appears, stays for a second and fades out. */
void part_l00_update_effect_slots_2(void)
{
    int i, axis;
    LavaBeam *beam;
    float *scroll, *speed, value;

    for (i = 0; i < BEAM_COUNT; i++) {
        beam = (LavaBeam *)(i * sizeof(LavaBeam) + (int)g_lava_gun_beam_slots);
        if (beam->used != 1) {
            continue;
        }
        speed = beam->scroll_speed;
        scroll = beam->scroll;
        for (axis = 0; axis < 2; axis++) {
            vec_transform_or_copy(beam->points[axis], beam->points[axis]);
            value = scroll[axis] + speed[axis];
            scroll[axis] = value;
            if (value <= -SCROLL_WRAP) {
                scroll[axis] = value + SCROLL_WRAP;
            }
        }
        if (beam->phase == BEAM_APPEARS) {
            math_spring_float_to_goal(&beam->alpha, BEAM_MAX_ALPHA, &beam->alpha_speed, 0.002f, 0.0002f, 0.02f);
            if (beam->alpha == BEAM_MAX_ALPHA) {
                beam->phase = BEAM_STAYS;
                beam->timer = 60;
            }
        } else if (beam->phase == BEAM_FADES) {
            math_spring_float_to_goal(&beam->alpha, 0.0f, &beam->alpha_speed, 0.002f, 0.0002f, 0.02f);
            if (beam->alpha == 0.0f) {
                beam->used = 0;
            }
        } else if (fast_dec_word_timer(&beam->timer)) {
            beam->phase = BEAM_FADES;
        }
    }
}
