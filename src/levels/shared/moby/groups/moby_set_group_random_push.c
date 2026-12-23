#include "names.h"
/* Run the object's cache-slot list: for every record, hand the slot (offset from the cache
   pointer, read again at each site) to the engine with a random vector. The cache pointer is
   an sda word so each use is the assembler macro form (lui + lw), never hoisted. */
typedef unsigned char u8;

extern char *moby_get_motion_data(unsigned char *);
extern float math_random_angle(void);
extern void vec_build_spherical_offset(float *, float, float, float);
extern void FastVecAdd(void *, void *, void *);
extern void follower_set_push_vector(void *, float *);

extern short *g_spawn_list_table[];
extern u8 *g_feltzin_target_mobys __attribute__((sda));

/* Gives every moby in this moby's group that has motion data a new push vector: a random point
   `radius` units from `center`. */
void moby_set_group_random_push(void *moby, void *center, float radius)
{
    unsigned short *member_list = (unsigned short *)g_spawn_list_table[((unsigned char *)moby)[0x21]];
    unsigned short *entry;

    if (member_list != 0) {
        float target_point[4];

        entry = member_list;
        do {
            int member_offset = (*entry & 0x7FFF) << 8;

            if (moby_get_motion_data(g_feltzin_target_mobys + member_offset) != 0) {
                float angle_a = math_random_angle();
                float angle_b = math_random_angle();

                vec_build_spherical_offset(target_point, radius, angle_a, angle_b);
                FastVecAdd(target_point, target_point, center);
                follower_set_push_vector(g_feltzin_target_mobys + member_offset, target_point);
            }
        } while ((short)*entry++ >= 0);
    }
}
