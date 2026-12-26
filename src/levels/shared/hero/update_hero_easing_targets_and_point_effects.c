#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
/* Related hero layout and control flow adapted from OpenRAC/rac1-decomp
 * src/overlays/shared/hero_idle_and_animation.c (GPL-3.0). */

typedef int Quadword __attribute__((mode(TI)));
typedef struct {
    unsigned char pad0[0x320];
    float f320;
    float f324;
    unsigned char pad328[0x44];
    float f36C;
    unsigned char pad370[0x60];
    float f3D0;
    float f3D4;
    unsigned char pad3d8[0x44];
    float f41C;
    unsigned char pad420[0x60];
    float f480;
    unsigned char pad484[0xac];
    float f530;
} PointEffectJoints;
extern PointEffectJoints g_hero_item_attach_records;
extern int hero_is_in_special_kind_or_mode(void);
extern float math_fabs(float);
extern float fast_arc_tan(float, float);
extern float fast_subtract_rotations(float, float);
extern void hero_set_level_clock_and_bytes(short, unsigned char, unsigned char, unsigned char, float, float);
extern float math_random_float_range(float, float);
extern void part_spawn_spark_effect(void *, void *, float);

/* Drive articulated offsets and emit the active pair of joint effects. */
/* Swings the hero arms and body parts as the hero moves, and makes small effects at the hands when needed. */
void UpdateHeroEasingTargetsAndPointEffects(void)
{
    Quadword position;
    unsigned char *matrix;
    float left, right, draw;
    int index;

    if ((int)g_hero.items[1].moby) {
        g_hero_item_attach_records.f36C = 0.01f;
        g_hero_item_attach_records.f41C = 0.01f;
    }
    if (hero_is_in_special_kind_or_mode())
        return;
    if ((math_fabs(g_hero.foot_height[0]) > 0.015f ||
         math_fabs(g_hero.foot_height[1]) > 0.015f ||
         math_fabs(g_hero.foot_pitch[0]) > 0.01745329424738884f ||
         math_fabs(g_hero.foot_pitch[1]) > 0.01745329424738884f ||
         math_fabs(g_hero.foot_roll[0]) > 0.01745329424738884f ||
         math_fabs(g_hero.foot_roll[1]) > 0.01745329424738884f) &&
        g_hero.magnet_mode != 1) {
        g_hero_item_attach_records.f324 = -g_hero.foot_pitch[0];
        g_hero_item_attach_records.f3D4 = -g_hero.foot_pitch[1];
        left = fast_arc_tan(0.2f, g_hero.foot_height[0]) * 1.2f;
        right = -fast_arc_tan(0.2f, g_hero.foot_height[1]) * 1.2f;
        if (left > 0.785398244857788f)
            left = 0.785398244857788f;
        if (left < -0.174532949924469f)
            left = -0.174532949924469f;
        if (right > 0.174532949924469f)
            right = 0.174532949924469f;
        if (right < -0.785398244857788f)
            right = -0.785398244857788f;
        g_hero_item_attach_records.f480 = left;
        g_hero_item_attach_records.f530 = right;
        g_hero_item_attach_records.f320 = -fast_subtract_rotations(g_hero.foot_roll[0], -left);
        g_hero_item_attach_records.f3D0 = -fast_subtract_rotations(g_hero.foot_roll[1], -right);
    }
    if (!((unsigned short)g_hero.items[6].dust_flags & 0x80)) {
        if (g_hero.state.current == HERO_STATE_STOP)
            hero_set_level_clock_and_bytes(1, 2, 1, 0, 0.021f, 0.002f);
        if (g_hero.state.control_mode == HERO_MODE_JUMP && g_hero.frames_since_landing && g_hero.frames_since_landing < 12)
            hero_set_level_clock_and_bytes(1, 2, 0, 1, 0.016f, 0.002f);
        if (g_hero.items[6].dust_frames > 0 && g_hero.items[6].dust_count) {
            matrix = 0;
            if ((unsigned short)g_hero.items[6].dust_flags & 1)
                matrix = g_hero.moby->rot_rows;
            --g_hero.items[6].dust_frames;
            moby_transform_joint_to_world((char *)g_hero.moby, 22, (char *)&position);
            for (index = 0; index < g_hero.items[6].dust_count; ++index) {
                draw = math_random_float_range(-g_hero.items[6].dust_size_range, g_hero.items[6].dust_size_range);
                part_spawn_spark_effect(&position, matrix, g_hero.items[6].dust_size + draw);
            }
            moby_transform_joint_to_world((char *)g_hero.moby, 23, (char *)&position);
            for (index = 0; index < g_hero.items[6].dust_count; ++index) {
                draw = math_random_float_range(-g_hero.items[6].dust_size_range, g_hero.items[6].dust_size_range);
                part_spawn_spark_effect(&position, matrix, g_hero.items[6].dust_size + draw);
            }
        }
    } else {
        g_hero.items[6].dust_frames = 0;
    }
}
