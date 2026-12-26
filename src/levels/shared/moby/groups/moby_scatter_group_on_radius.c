#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/collision.h"
#include "globals/feltzin_challenge_state.h"
extern unsigned short *g_spawn_list_table[];
extern char *g_feltzin_target_mobys;
extern char *g_feltzin_enemy_table;
extern char *ref_L05_0037CEE0_0 __attribute__((sda));
extern char *ref_L05_0037CEE0_1 __attribute__((sda));
struct CountListCE {
    char pad[0x90];
    int count;
    int pad94, pad98;
    int list[1];
};
extern FeltzinChallengeState g_feltzin_challenge_state;
/* Places every moby in this moby's group at a random point `radius` units from `center`. A point
   that lands inside one of the challenge's listed cuboids is pushed out of it; if it is still
   inside one, the group moby itself is moved to that cuboid's position. */
void moby_scatter_group_on_radius(Moby *moby, void *center, float radius)
{
    float offset[4], local_offset[4], pushed_offset[4];
    int member_index, i, j;
    unsigned short *entry;
    float angle_a, angle_b;
    char *cuboid;
    short entry_value;
    if (!g_spawn_list_table[moby->group])
        return;
    entry = g_spawn_list_table[moby->group];
    do {
        member_index = *entry & 0x7fff;
        angle_a = math_random_angle();
        angle_b = math_random_angle();
        vec_build_spherical_offset(offset, radius, angle_a, angle_b);
        FastVecAdd(g_feltzin_target_mobys + member_index * 256 + 0x10, offset, center);
        for (i = 0; i < g_feltzin_challenge_state.mode; i++) {
            if (coll_is_point_inside_unit_sphere(g_feltzin_target_mobys + member_index * 256 + 0x10, g_feltzin_challenge_state.settings[i])) {
                cuboid = g_feltzin_enemy_table + g_feltzin_challenge_state.settings[i] * 128;
                FastVecSub(local_offset, ref_L05_0037CEE0_0 + member_index * 256 + 0x10, cuboid + 0x30);
                local_offset[3] = 0;
                matrix_mul_vec3(pushed_offset, local_offset, cuboid + 0x40);
                vec_scale_to_length(pushed_offset, pushed_offset, 1.05f);
                matrix_mul_vec3(pushed_offset, pushed_offset, cuboid);
                FastVecAdd(g_feltzin_target_mobys + member_index * 256 + 0x10, pushed_offset, cuboid + 0x30);
                for (j = 0; j < g_feltzin_challenge_state.mode; j++)
                    if (coll_is_point_inside_unit_sphere(g_feltzin_target_mobys + member_index * 256 + 0x10, g_feltzin_challenge_state.settings[j]))
                        qcopy(moby->position, ref_L05_0037CEE0_1 + g_feltzin_challenge_state.settings[j] * 128 + 0x30);
            }
        }
        entry_value = *(short *)entry;
        entry++;
    } while (entry_value >= 0);
}
