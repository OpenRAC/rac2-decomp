#include "common.h"
#include "vector_math.h"
#include "game/particles.h"
#include "game/moby.h"
/* EmitSnivelakBoneParticles_pal, the PAL copy of EmitSnivelakBoneParticles: the same C, where scale math_random_int_range(18, 22); wrap math_random_int_range(10, 15) (((int)({e}) * 5 + 2) / 6); wrap math_random_int_range(10, 15) (((int)({e}) * 5 + 2) / 6); wrap math_random_int_range(18, 22) (((int)({e}) * 5 + 2) / 6); wrap math_random_int_range(20, 24) (((int)({e}) * 5 + 2) / 6); wrap math_random_int_range(20, 24) (((int)({e}) * 5 + 2) / 6). */
#include "structs/vector.h"
extern unsigned int g_frame_l16_counter MACRO_ADDR;

/* Emits two particle layers from five bones, with velocity chosen by bone group. */
void EmitSnivelakBoneParticles_pal(u8 *moby)
{
    float position[4] __attribute__((aligned(16)));
    float velocity[4] __attribute__((aligned(16)));
    float clear[4] __attribute__((aligned(16)));
    int bone, lifetime, size;
    for (bone = 5; bone < 8; bone++) {
        *(VecQuad *)clear = 0;
        clear[2] = -(math_random_float_range(4.5f, 5.5f) * 0.020000001f);
        *(VecQuad *)velocity = *(VecQuad *)clear;
        moby_transform_joint_to_world(moby, bone, position);
        if (g_frame_l16_counter & 1) {
            size = (((int)(math_random_int_range(18, 22)) * 5 + 2) / 6);
            part_spawn_scaling(position, velocity, 0xcf0000ff, 0xcf, size, 180, -10, 1);
        } else {
            size = (((int)(math_random_int_range(20, 24)) * 5 + 2) / 6);
            part_spawn_scaling(position, velocity, 0x6000ffff, 0x80, size, 350, -10, 1);
        }
        lifetime = math_random_int_range(20, 90);
        size = (((int)(math_random_int_range(10, 15)) * 5 + 2) / 6);
        part_spawn_scaling(position, velocity, 0xefff7f4f, 0xff0000, size, lifetime, -lifetime, 1);
    }
    for (bone = 3; bone < 5; bone++) {
        vec_scale_to_length(velocity, moby + 0xc0, -(math_random_float_range(4.5f, 5.5f) * 0.020000001f));
        moby_transform_joint_to_world(moby, bone, position);
        if (g_frame_l16_counter & 1) {
            size = (((int)(math_random_int_range(18, 22)) * 5 + 2) / 6);
            part_spawn_scaling(position, velocity, 0xcf0000ff, 0xcf, size, 50, -10, 1);
        } else {
            size = (((int)(math_random_int_range(20, 24)) * 5 + 2) / 6);
            part_spawn_scaling(position, velocity, 0x6000ffff, 0x80, size, 100, -10, 1);
        }
        lifetime = math_random_int_range(10, 25);
        size = (((int)(math_random_int_range(10, 15)) * 5 + 2) / 6);
        part_spawn_scaling(position, velocity, 0xefff7f4f, 0xff0000, size, lifetime, -lifetime, 1);
    }
}
