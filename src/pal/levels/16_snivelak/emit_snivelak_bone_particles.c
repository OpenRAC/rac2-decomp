#include "common.h"
#include "structs/moby.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/particles.h"
#include "game/moby.h"
/* EmitSnivelakBoneParticles_pal, the PAL copy of EmitSnivelakBoneParticles: the same C, where scale math_random_int_range(18, 22); wrap math_random_int_range(10, 15) PAL_FRAMES({e}); wrap math_random_int_range(10, 15) PAL_FRAMES({e}); wrap math_random_int_range(18, 22) PAL_FRAMES({e}); wrap math_random_int_range(20, 24) PAL_FRAMES({e}); wrap math_random_int_range(20, 24) PAL_FRAMES({e}). */
#include "structs/vector.h"
extern unsigned int g_level_frame_count_l16 MACRO_ADDR;

/* Emits two particle layers from five bones, with velocity chosen by bone group. */
void EmitSnivelakBoneParticles_pal(Moby *moby)
{
    float position[4] __attribute__((aligned(16)));
    float velocity[4] __attribute__((aligned(16)));
    float clear[4] __attribute__((aligned(16)));
    int bone, lifetime, size;
    for (bone = 5; bone < 8; bone++) {
        *(VecQuad *)clear = 0;
        clear[2] = -(math_random_float_range(4.5f, 5.5f) * PAL_SPEED(PER_SEC(1)));
        vec_copy(velocity, clear);
        moby_transform_joint_to_world(moby, bone, position);
        if (g_level_frame_count_l16 & 1) {
            size = PAL_FRAMES(math_random_int_range(18, 22));
            part_spawn_scaling(position, velocity, 0xcf0000ff, 0xcf, size, 180, -10, 1);
        } else {
            size = PAL_FRAMES(math_random_int_range(20, 24));
            part_spawn_scaling(position, velocity, 0x6000ffff, 0x80, size, 350, -10, 1);
        }
        lifetime = math_random_int_range(20, 90);
        size = PAL_FRAMES(math_random_int_range(10, 15));
        part_spawn_scaling(position, velocity, 0xefff7f4f, 0xff0000, size, lifetime, -lifetime, 1);
    }
    for (bone = 3; bone < 5; bone++) {
        vec_scale_to_length(velocity, moby->rot_rows[0], -(math_random_float_range(4.5f, 5.5f) * PAL_SPEED(PER_SEC(1))));
        moby_transform_joint_to_world(moby, bone, position);
        if (g_level_frame_count_l16 & 1) {
            size = PAL_FRAMES(math_random_int_range(18, 22));
            part_spawn_scaling(position, velocity, 0xcf0000ff, 0xcf, size, 50, -10, 1);
        } else {
            size = PAL_FRAMES(math_random_int_range(20, 24));
            part_spawn_scaling(position, velocity, 0x6000ffff, 0x80, size, 100, -10, 1);
        }
        lifetime = math_random_int_range(10, 25);
        size = PAL_FRAMES(math_random_int_range(10, 15));
        part_spawn_scaling(position, velocity, 0xefff7f4f, 0xff0000, size, lifetime, -lifetime, 1);
    }
}
