#include "common.h"
#include "units.h"
#include "moby_classes.h"
#include "pvars/trooper.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/particles.h"


extern s32 g_level_frame_count_l12[];

extern float math_random_float_range(char *, float, float);
extern s32 math_random_int_range(s32, s32);
extern void FastVecAdd(void *, void *, char *);

/* Sprays the flame sprites of the object's grabbed target: while the target is the live flame moby it draws two bursts at each of its two hand points. */
void guard_spray_flame_sprites_l12(Moby *moby)
{
    Vec4 hand_a, hand_b, origin, offset;
    TrooperVars *vars = moby->pvars;
    Moby *partner = vars->torso;
    s32 big_size, small_size, partner_state;

    if (partner != 0 && partner->oclass == MOBY_CLASS_TROOPER_TORSO) {
        partner_state = partner->state;
        if (partner_state != MOBY_FREE) {
            if (partner_state != MOBY_DELETED) {
                offset.q = 0;
                offset.f[2] = -(math_random_float_range(partner, 1.7f, 3.0f) * PER_SEC(1));
                origin.q = (VecQuad)offset.q;
                FastVecAdd(&origin, &origin, vars->move.velocity);
                moby_transform_joint_to_world(vars->torso, 5, &hand_a);
                moby_transform_joint_to_world(vars->torso, 6, &hand_b);
                if (g_level_frame_count_l12[0] & 1) {
                    part_spawn_scaling(&hand_a, &origin, 0xCF0000FF, 0xCF, math_random_int_range(0x12, 0x16), 0x28, -10, 1);
                    part_spawn_scaling(&hand_b, &origin, 0xCF0000FF, 0xCF, math_random_int_range(0x12, 0x16), 0x28, -10, 1);
                } else {
                    part_spawn_scaling(&hand_a, &origin, 0x6000FFFF, 0x80, math_random_int_range(0x14, 0x18), 0x50, -10, 1);
                    part_spawn_scaling(&hand_b, &origin, 0x6000FFFF, 0x80, math_random_int_range(0x14, 0x18), 0x50, -10, 1);
                }
                big_size = math_random_int_range(10, 0x19);
                small_size = math_random_int_range(10, 15);
                part_spawn_scaling(&hand_a, &origin, 0xEFFF7F4F, 0xFF0000, small_size, big_size, -big_size, 1);
                big_size = math_random_int_range(10, 0x19);
                small_size = math_random_int_range(10, 15);
                part_spawn_scaling(&hand_b, &origin, 0xEFFF7F4F, 0xFF0000, small_size, big_size, -big_size, 1);
            }
        }
    }
}
