#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "pvars/trooper.h"
#include "structs/vector.h"
#include "game/particles.h"


extern s32 g_level_frame_count_l09[];

extern float math_random_float_range(char *, float, float);
extern s32 math_random_int_range(s32, s32);
extern void FastVecAdd(void *, void *, char *);

/* Sprays the flame sprites of the trooper's grabbed target (PAL). trooper_draw_flame_sprays_pal, the PAL copy of trooper_draw_flame_sprays: the same C, where 1/60 becomes 1/50 and the random fifth argument of each burst takes the 5/6 scale. Sprays the flame sprites of the object's grabbed target: while the target is the live flame moby it draws two bursts at each of its two hand points. */
void trooper_draw_flame_sprays_pal(Moby *moby)
{
    Vec4 a, b, velocity, zero;
    TrooperVars *vars = moby->pvars;
    Moby *target = vars->torso;
    s32 big, small, target_state;

    if (target != 0 && target->oclass == MOBY_CLASS_MEGACORP_TROOPER_TORSO) {
        target_state = target->state;
        if (target_state != MOBY_FREE) {
            if (target_state != MOBY_DELETED) {
                zero.q = 0;
                zero.f[2] = -(math_random_float_range(target, 1.7f, 3.0f) * PAL_SPEED(PER_SEC(1)));
                velocity.q = (VecQuad)zero.q;
                FastVecAdd(&velocity, &velocity, vars->move.velocity);
                moby_transform_joint_to_world(vars->torso, 5, &a);
                moby_transform_joint_to_world(vars->torso, 6, &b);
                if (g_level_frame_count_l09[0] & 1) {
                    part_spawn_scaling(&a, &velocity, 0xCF0000FF, 0xCF, PAL_FRAMES(math_random_int_range(0x12, 0x16)), 0x28, -10, 1);
                    part_spawn_scaling(&b, &velocity, 0xCF0000FF, 0xCF, PAL_FRAMES(math_random_int_range(0x12, 0x16)), 0x28, -10, 1);
                } else {
                    part_spawn_scaling(&a, &velocity, 0x6000FFFF, 0x80, PAL_FRAMES(math_random_int_range(0x14, 0x18)), 0x50, -10, 1);
                    part_spawn_scaling(&b, &velocity, 0x6000FFFF, 0x80, PAL_FRAMES(math_random_int_range(0x14, 0x18)), 0x50, -10, 1);
                }
                big = math_random_int_range(10, 0x19);
                small = math_random_int_range(10, 15);
                part_spawn_scaling(&a, &velocity, 0xEFFF7F4F, 0xFF0000, PAL_FRAMES(small), big, -big, 1);
                big = math_random_int_range(10, 0x19);
                small = math_random_int_range(10, 15);
                part_spawn_scaling(&b, &velocity, 0xEFFF7F4F, 0xFF0000, PAL_FRAMES(small), big, -big, 1);
            }
        }
    }
}
