#include "structs/moby.h"
#include "names.h"
#include "vector_math.h"

/* What makes the glows and counts them. */
typedef struct {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ Moby *moby;
    /* 0x34 */ u8 unk_34[4];
    /* 0x38 */ s32 glow_count; /* of all kinds */
    /* 0x3C */ u8 unk_3C[4];
    /* 0x40 */ s32 drifting_count;
    /* 0x44 */ s32 staying_count;
} GlowOwner;

/* The parts of the moby's own data that this file reads. */
typedef struct {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ s32 timer; /* (assumed) */
} GlowMobyVars;

/* One glow. Each value goes from its start to its end over the phase that the glow is in. */
typedef struct {
    /* 0x00 */ f32 position[4];
    /* 0x10 */ f32 direction[4];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 speed;
    /* 0x28 */ f32 spin_start; /* radians per frame */
    /* 0x2C */ f32 spin;
    /* 0x30 */ f32 spin_end;
    /* 0x34 */ f32 angle;
    /* 0x38 */ f32 camera_speed_start; /* along the view */
    /* 0x3C */ f32 camera_speed;
    /* 0x40 */ f32 camera_speed_end;
    /* 0x44 */ f32 size_start;
    /* 0x48 */ f32 size;
    /* 0x4C */ f32 size_end;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 timer;
    /* 0x58 */ s32 duration; /* what the timer started with */
    /* 0x5C */ s32 alpha_start;
    /* 0x60 */ s32 alpha;
    /* 0x64 */ s32 color_start;
    /* 0x68 */ s32 color;
    /* 0x6C */ s32 color_end;
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ s32 phase; /* enum GlowPhase */
    /* 0x78 */ s32 kind; /* enum GlowKind */
    /* 0x7C */ GlowOwner *owner; /* 0: the record is free */
} OwnedGlow;

enum GlowPhase {
    GLOW_APPEARS = 0,
    GLOW_FADES = 1,
    GLOW_ENDS = 2 /* its alpha goes down by 1 a frame */
};

enum GlowKind {
    GLOW_DRIFTS = 0,
    GLOW_STAYS = 1, /* only the movement along the view counts */
    GLOW_KEEPS_LOOK = 2 /* in GLOW_FADES only its alpha changes */
};

#define OWNED_GLOW_COUNT 320

extern OwnedGlow *g_blast_l00_pool MACRO_ADDR;
extern float math_square(float value);
extern float math_ease_out_quad(float value);
extern int fast_dec_word_timer(void *timer); /* FastDecTimer for a 32-bit timer */
extern void gravity_get_up_direction(void *position, void *out, int);

/* Updates every glow of one owner: its colour, size and spin change and it moves. A glow that has faded out is freed.
   When the owner's moby is near the end of its state 2, all but GLOW_KEEPS_LOOK start to fade. */
void part_update_owned_effect(GlowOwner *owner)
{
    float step[4], view[4], camera_step[4];
    OwnedGlow *glow;
    Moby *moby;
    GlowMobyVars *vars;
    float timer, duration, progress, alpha_start, alpha_drop, curve;
    int i;

    i = 0;
    vec_clear_128(step);
    for (; i < OWNED_GLOW_COUNT; i++) {
        glow = (OwnedGlow *)(i * sizeof(OwnedGlow) + (unsigned int)g_blast_l00_pool);
        if (glow->owner == owner) {
            timer = IntToFloat(glow->timer);
            duration = IntToFloat(glow->duration);
            progress = 1.0f - timer / duration;
            /* KEPT: the jump into the next block; other forms compile to other branches. */
            if (glow->phase == GLOW_APPEARS) {
                goto interpolate;
            }
            if (glow->phase == GLOW_FADES) {
                alpha_start = IntToFloat(glow->alpha_start);
                alpha_drop = IntToFloat(glow->alpha_start);
                curve = math_square(progress);
                glow->alpha = FloatToInt(alpha_start - alpha_drop * curve);
                if (glow->kind != GLOW_KEEPS_LOOK) {
interpolate:
                    glow->color = FastTweenColor(glow->color_start, glow->color_end, progress);
                    glow->spin = glow->spin_start + (glow->spin_end - glow->spin_start) * progress;
                    glow->camera_speed = glow->camera_speed_start
                                         + (glow->camera_speed_end - glow->camera_speed_start) * progress;
                    glow->size = glow->size_start + (glow->size_end - glow->size_start) * progress;
                    vec_scale_to_length(step, glow->direction, glow->speed * math_ease_out_quad(progress));
                } else {
                    vec_scale_to_length(step, glow->direction, glow->speed);
                }
            }

            gravity_get_up_direction(owner->moby->position, view, 1);
            vec_scale_to_length(camera_step, view, glow->camera_speed);
            FastVecAdd(glow, glow, camera_step);
            if (glow->kind != GLOW_STAYS) {
                FastVecAdd(glow, step, glow);
            }

            moby = glow->owner->moby;
            vars = moby->pvars;
            glow->angle = FastAddRotations(glow->angle, glow->spin);
            if ((moby->state == 2) && (vars->timer < 38) && (glow->kind != GLOW_KEEPS_LOOK)) {
                glow->phase = GLOW_FADES;
                glow->duration = glow->timer = math_random_int_range(30, 45);
                glow->size_start = glow->size;
                glow->color_start = glow->color;
                glow->camera_speed_start = glow->camera_speed;
                glow->alpha_start = glow->alpha;
                glow->spin_start = glow->spin;
            }

            if (fast_dec_word_timer(&glow->timer) != 0) {
                if (glow->phase == GLOW_APPEARS) {
                    glow->phase = GLOW_FADES;
                    if (glow->kind == GLOW_STAYS) {
                        glow->duration = 30;
                        glow->timer = 30;
                    } else {
                        glow->duration = 55;
                        glow->timer = 55;
                    }
                } else if (glow->alpha > 0) {
                    glow->phase = GLOW_ENDS;
                    glow->alpha--;
                } else {
                    glow->owner->glow_count--;
                    switch (glow->kind) {
                    case GLOW_DRIFTS:
                        glow->owner->drifting_count--;
                        break;
                    case GLOW_STAYS:
                        glow->owner->staying_count--;
                        break;
                    }
                    glow->owner = 0;
                }
            }
        }
    }
}
