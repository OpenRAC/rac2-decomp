#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "pvars/trooper.h"

typedef int TI128 __attribute__((mode(TI)));
typedef union { TI128 q; float f[4]; } V4;

extern s32 g_frame_l09_counter[];

extern float math_random_float_range(char *, float, float);
extern s32 math_random_int_range(s32, s32);
extern void FastVecAdd(void *, void *, char *);
extern char *part_spawn_scaling(void *, void *, s32, s32, s32, s32, s32, s32);

/* Sprays the flame sprites of the object's grabbed target: while the target is the live flame moby it draws two bursts at each of its two hand points. */
void trooper_draw_flame_sprays(Moby *moby)
{
    V4 hand_a, hand_b, offset, temp;
    TrooperVars *vars = moby->pvars;
    Moby *target = vars->torso;
    s32 big_size, small_size, target_state;

    if (target != 0 && target->oclass == MOBY_CLASS_MEGACORP_TROOPER_TORSO) {
        target_state = target->state;
        if (target_state != 0xFE) {
            if (target_state != 0xFD) {
                temp.q = 0;
                temp.f[2] = -(math_random_float_range(target, 1.7f, 3.0f) * 0.016666668f);
                offset.q = temp.q;
                FastVecAdd(&offset, &offset, vars->move.velocity);
                moby_transform_joint_to_world(vars->torso, 5, &hand_a);
                moby_transform_joint_to_world(vars->torso, 6, &hand_b);
                if (g_frame_l09_counter[0] & 1) {
                    part_spawn_scaling(&hand_a, &offset, 0xCF0000FF, 0xCF, math_random_int_range(0x12, 0x16), 0x28, -10, 1);
                    part_spawn_scaling(&hand_b, &offset, 0xCF0000FF, 0xCF, math_random_int_range(0x12, 0x16), 0x28, -10, 1);
                } else {
                    part_spawn_scaling(&hand_a, &offset, 0x6000FFFF, 0x80, math_random_int_range(0x14, 0x18), 0x50, -10, 1);
                    part_spawn_scaling(&hand_b, &offset, 0x6000FFFF, 0x80, math_random_int_range(0x14, 0x18), 0x50, -10, 1);
                }
                big_size = math_random_int_range(10, 0x19);
                small_size = math_random_int_range(10, 15);
                part_spawn_scaling(&hand_a, &offset, 0xEFFF7F4F, 0xFF0000, small_size, big_size, -big_size, 1);
                big_size = math_random_int_range(10, 0x19);
                small_size = math_random_int_range(10, 15);
                part_spawn_scaling(&hand_b, &offset, 0xEFFF7F4F, 0xFF0000, small_size, big_size, -big_size, 1);
            }
        }
    }
}
