#include "common.h"
#include "structs/cuboid.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/collision.h"
#include "globals/feltzin_challenge_state.h"
extern unsigned short *g_moby_group_lists_l05[];
extern Moby *g_moby_pool_start_l05;
extern Cuboid *g_spheres_l05;
extern char *ref_L05_0037CEE0_0 __attribute__((sda));
extern char *ref_L05_0037CEE0_1 __attribute__((sda));
struct CountListCE {
    char pad[0x90];
    int count;
    int pad94, pad98;
    int list[1];
};
extern FeltzinChallengeState g_level_challenge_state_l05;
/* Places every moby in this moby's group at a random point `radius` units from `center`. A point
   that lands inside one of the challenge's listed cuboids is pushed out of it; if it is still
   inside one, the group moby itself is moved to that cuboid's position. */
void moby_scatter_group_on_radius(Moby *moby, void *center, float radius)
{
    float offset[4], local_offset[4], pushed_offset[4];
    int member_index, i, j;
    unsigned short *entry;
    float angle_a, angle_b;
    Cuboid *cuboid;
    short entry_value;
    if (!g_moby_group_lists_l05[moby->group])
        return;
    entry = g_moby_group_lists_l05[moby->group];
    do {
        member_index = *entry & 0x7fff;
        angle_a = math_random_angle();
        angle_b = math_random_angle();
        vec_build_spherical_offset(offset, radius, angle_a, angle_b);
        FastVecAdd(g_moby_pool_start_l05[member_index].position, offset, center);
        for (i = 0; i < g_level_challenge_state_l05.mode; i++) {
            if (coll_is_point_inside_unit_sphere(g_moby_pool_start_l05[member_index].position, g_level_challenge_state_l05.settings[i])) {
                cuboid = &g_spheres_l05[g_level_challenge_state_l05.settings[i]];
                FastVecSub(local_offset, ref_L05_0037CEE0_0 + member_index * 256 + 0x10, cuboid->position);
                local_offset[3] = 0;
                matrix_mul_vec3(pushed_offset, local_offset, cuboid->inverse);
                vec_scale_to_length(pushed_offset, pushed_offset, 1.05f);
                matrix_mul_vec3(pushed_offset, pushed_offset, cuboid);
                FastVecAdd(g_moby_pool_start_l05[member_index].position, pushed_offset, cuboid->position);
                for (j = 0; j < g_level_challenge_state_l05.mode; j++)
                    if (coll_is_point_inside_unit_sphere(g_moby_pool_start_l05[member_index].position, g_level_challenge_state_l05.settings[j]))
                        qcopy(moby->position, ref_L05_0037CEE0_1 + g_level_challenge_state_l05.settings[j] * 128 + 0x30);
            }
        }
        entry_value = *(short *)entry;
        entry++;
    } while (entry_value >= 0);
}
