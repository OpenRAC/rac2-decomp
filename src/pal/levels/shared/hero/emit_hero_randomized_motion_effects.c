#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
typedef int Quadword __attribute__((mode(TI)));
typedef union { Quadword q; float f[4]; } Vector;
extern float math_random_float_range(float, float);
extern void FastVecScale(void *, void *, float);
extern void part_spawn_spark_effect_pal(Vector *, void *, float);
extern unsigned char *part_spawn_bubble_pal(Vector *, Vector *, float, float);

/* Joint branches and velocity copy follow RAC1 emit_hero_randomized_motion_effects
 * in overlays/shared/hero_idle_and_animation.c (OpenRAC/rac1-decomp, GPL-3.0). */
/* Emit particles either around the player or alternately from selected joints. */
void EmitHeroRandomizedMotionEffects_pal(int count, int sourceMode, int sparks) {
    Vector position;
    Vector velocity;
    Hero *player;
    Vector *inheritedVelocity;
    int index;
    float size;
    for (index = 0; index < count; ++index) {
        player = &g_hero;
        inheritedVelocity = (Vector *)player->motion.displacement;
        if (sourceMode == 0) {
            position.f[0] = player->motion.pos[0] + math_random_float_range(-0.1f, 0.1f);
            position.f[1] = player->motion.pos[1] + math_random_float_range(-0.1f, 0.1f);
            position.f[2] = player->motion.pos[2] + math_random_float_range(-0.5f, 0.1f);
        } else if (sourceMode == 1) {
            if (!(index & 1))
                moby_transform_joint_to_world(player->moby, 0, (char *)&position);
            else
                moby_transform_joint_to_world(player->moby, 14, (char *)&position);
        } else if (sourceMode == 2) {
            if (!(index & 1))
                moby_transform_joint_to_world(player->moby, 23, (char *)&position);
            else
                moby_transform_joint_to_world(player->moby, 22, (char *)&position);
        }
        qcopy(&velocity, inheritedVelocity);
        if (player->state.current == HERO_STATE_SWIM_IDLE) FastVecScale(&velocity, &velocity, 1.15f);
        else FastVecScale(&velocity, &velocity, 0.7f);
        velocity.f[0] += math_random_float_range(-0.008f, 0.008f);
        velocity.f[1] += math_random_float_range(-0.008f, 0.008f);
        velocity.f[2] += math_random_float_range(-0.020000001f, 0.0f);
        if (sparks) {
            unsigned char *matrix = player->moby->rot_rows;
            size = math_random_float_range(0.7f, 1.1f);
            part_spawn_spark_effect_pal(&position, matrix, player->motion.full_speed * size);
        } else {
            size = math_random_float_range(4200.0f, 7350.0f);
            part_spawn_bubble_pal(&position, &velocity, size, -1.0f);
        }
    }
}

extern int FastDecTimer(short *);
extern float FastAddRotations(float, float);
extern float math_random_signed_float_range(float, float);
extern float math_random_angle(void);
extern float FastCos(float);
extern float FastSin(float);
extern int FloatToInt(float);
extern int math_random_int_range(int, int);
extern void part_spawn_white_flash_pal(Vector *, Vector *, int, float);
extern void vec_build_spherical_offset(float *, float, float, float);
extern unsigned char *part_spawn_scaling(Vector *, Vector *, unsigned int, unsigned int, int, int, int, int);

/* Timer-relative views and copy lifetimes follow RAC1 emit_hero_timed_effects
 * in overlays/shared/hero_idle_and_animation.c (OpenRAC/rac1-decomp, GPL-3.0). */
/* Update two timers that emit falling motes and a burst of colored particles. */
void EmitHeroTimedEffects_pal(void) {
    Vector position, velocity;
    unsigned int color;
    int alpha, index, firstLife, secondLife;
    float angle, speed, fade, firstAngle, secondAngle;
    unsigned char *timer = &g_hero.foot_spark_timer;
    if (FastDecTimer((short *)timer)) {
        unsigned char *base;
        qcopy(&position, timer - 0x49E);
        base = timer - 0x51E;
        angle = FastAddRotations(*(float *)(base + 0x98), 1.5707964897155762f);
        speed = math_random_signed_float_range(0.004f, 0.014f);
        velocity.f[0] = FastCos(angle) * speed;
        velocity.f[1] = FastSin(angle) * speed;
        velocity.f[3] = -0.0032000002f;
        velocity.f[2] = 0.0f;
        part_spawn_white_flash_pal(&position, &velocity, 0, -1.0f);
        *(short *)(base + 0x51E) = math_random_int_range(2, 3);
    }
    if (FastDecTimer((short *)(timer - 2))) {
        fade = (float)(33 - *(int *)(timer - 0x366)) * 0.030303031f;
        if (fade > 1.0f) fade = 1.0f;
        if (fade < 0.0f) fade = 0.0f;
        alpha = FloatToInt(fade * 240.0f);
        if (alpha > 160) alpha = 160;
        if (alpha < 32) alpha = 32;
        color = ((unsigned int)alpha << 24) | 0xC0F0U;
        for (index = 56; index >= 0; --index) {
            firstLife = FloatToInt(math_random_float_range(4200.0f, 7350.0f) * 0.001f);
            secondLife = FloatToInt(math_random_float_range(21000.0f, 31500.001953125f) * 0.001f);
            speed = math_random_float_range(0.0030000003f, 0.011400001f);
            qcopy(&position, timer - 0x49E);
            firstAngle = math_random_angle();
            secondAngle = math_random_angle();
            vec_build_spherical_offset(velocity.f, speed, firstAngle, secondAngle);
            part_spawn_scaling(&position, &velocity, color, 0x70F0, 33, firstLife, secondLife, 1);
        }
        {
            Hero *finalBase = &g_hero;
            finalBase->foot_smoke_timer = math_random_int_range(2, 6);
        }
    }
}
