#include "common.h"
#include "units.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/particles.h"
#include "game/math.h"


typedef struct {
    /* 0x000 */ u8 pad_000[0x98];
    /* 0x098 */ f32 unk_098;
    /* 0x09C */ u8 pad_09C[0x482];
    /* 0x51E */ s16 unk_51E;
} EmitHeroTimedEffectsBase;

/* Timer-relative views and copy lifetimes follow RAC1 emit_hero_timed_effects
 * in overlays/shared/hero_idle_and_animation.c (OpenRAC/rac1-decomp, GPL-3.0). */
/* Update two timers that emit falling motes and a burst of colored particles. */
void EmitHeroTimedEffects(void) {
    Vec4 position, velocity;
    unsigned int color;
    int alpha, index, firstLife, secondLife;
    float angle, speed, fade, firstAngle, secondAngle;
    unsigned char *timer = &g_hero.foot_spark_timer;
    if (FastDecTimer((short *)timer)) {
        EmitHeroTimedEffectsBase *base;
        qcopy(&position, timer - 0x49E);
        base = timer - 0x51E;
        angle = FastAddRotations(base->unk_098, DEG(90));
        speed = math_random_signed_float_range(0.0033333336f, PER_SEC_SQ(42));
        velocity.f[0] = FastCos(angle) * speed;
        velocity.f[1] = FastSin(angle) * speed;
        velocity.f[3] = -PER_SEC_SQ(8);
        velocity.f[2] = 0.0f;
        part_spawn_white_flash(&position, &velocity, 0, -1.0f);
        base->unk_51E = math_random_int_range(2, 3);
    }
    if (FastDecTimer((short *)(timer - 2))) {
        fade = (float)(40 - *(int *)(timer - 0x366)) * 0.025f;
        if (fade > 1.0f) fade = 1.0f;
        if (fade < 0.0f) fade = 0.0f;
        alpha = FloatToInt(fade * 240.0f);
        if (alpha > 160) alpha = 160;
        if (alpha < 32) alpha = 32;
        color = ((unsigned int)alpha << 24) | 0xC0F0;
        for (index = 56; index >= 0; --index) {
            firstLife = FloatToInt(math_random_float_range(4200.0f, 7350.0f) * 0.001f);
            secondLife = FloatToInt(math_random_float_range(21000.0f, 31500.002f) * 0.001f);
            speed = math_random_float_range(PER_SEC(0.15f), PER_SEC(0.57f));
            qcopy(&position, timer - 0x49E);
            firstAngle = math_random_angle();
            secondAngle = math_random_angle();
            vec_build_spherical_offset(velocity.f, speed, firstAngle, secondAngle);
            part_spawn_scaling(&position, &velocity, color, 0x70F0, 40, firstLife, secondLife, 1);
        }
        g_hero.foot_smoke_timer = math_random_int_range(3, 7);
    }
}
