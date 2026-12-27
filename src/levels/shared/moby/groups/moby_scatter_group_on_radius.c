#include "common.h"
#include "structs/cuboid.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/collision.h"
#include "structs/space_mission.h"
extern unsigned short *g_moby_group_lists_l05[];
extern Moby *g_moby_pool_start_l05;
extern Cuboid *g_spheres_l05;
extern char *g_moby_pool_start __attribute__((sda));
extern char *g_spheres __attribute__((sda));
struct CountListCE {
    char pad[0x90];
    int count;
    int pad94, pad98;
    int list[1];
};
extern SpaceMissionState g_space_mission_state_l05;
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
        for (i = 0; i < g_space_mission_state_l05.hazard_count; i++) {
            if (coll_is_point_inside_unit_sphere(g_moby_pool_start_l05[member_index].position, g_space_mission_state_l05.hazard_spheres[i])) {
                cuboid = &g_spheres_l05[g_space_mission_state_l05.hazard_spheres[i]];
                FastVecSub(local_offset, g_moby_pool_start + member_index * 256 + 0x10, cuboid->position);
                local_offset[3] = 0;
                matrix_mul_vec3(pushed_offset, local_offset, cuboid->inverse);
                vec_scale_to_length(pushed_offset, pushed_offset, 1.05f);
                matrix_mul_vec3(pushed_offset, pushed_offset, cuboid);
                FastVecAdd(g_moby_pool_start_l05[member_index].position, pushed_offset, cuboid->position);
                for (j = 0; j < g_space_mission_state_l05.hazard_count; j++)
                    if (coll_is_point_inside_unit_sphere(g_moby_pool_start_l05[member_index].position, g_space_mission_state_l05.hazard_spheres[j]))
                        qcopy(moby->position, g_spheres + g_space_mission_state_l05.hazard_spheres[j] * 128 + 0x30);
            }
        }
        entry_value = *(short *)entry;
        entry++;
    } while (entry_value >= 0);
}
