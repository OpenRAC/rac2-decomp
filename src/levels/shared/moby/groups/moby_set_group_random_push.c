#include "common.h"
#include "vector_math.h"
#include "game/moby.h"
/* Run the object's cache-slot list: for every record, hand the slot (offset from the cache
   pointer, read again at each site) to the engine with a random vector. The cache pointer is
   an sda word so each use is the assembler macro form (lui + lw), never hoisted. */


extern short *g_moby_group_lists_l05[];
extern u8 *g_moby_pool_start_l05 __attribute__((sda));

/* Gives every moby in this moby's group that has motion data a new push vector: a random point
   `radius` units from `center`. */
void moby_set_group_random_push(void *moby, void *center, float radius)
{
    unsigned short *member_list = (unsigned short *)g_moby_group_lists_l05[((unsigned char *)moby)[0x21]];
    unsigned short *entry;

    if (member_list != 0) {
        float target_point[4];

        entry = member_list;
        do {
            int member_offset = (*entry & 0x7FFF) << 8;

            if (moby_get_flight_motion(g_moby_pool_start_l05 + member_offset) != 0) {
                float angle_a = math_random_angle();
                float angle_b = math_random_angle();

                vec_build_spherical_offset(target_point, radius, angle_a, angle_b);
                FastVecAdd(target_point, target_point, center);
                follower_set_push_vector(g_moby_pool_start_l05 + member_offset, target_point);
            }
        } while ((short)*entry++ >= 0);
    }
}
