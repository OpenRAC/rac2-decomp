#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"
/* tv_screen_find_nearest (188 bytes; levels 01, 12): the nearest object of class 0xFA0 to a
   point, by fast_vec_dist's distance; 0 when none is nearer than 99999. The list start
   is read with the absolute macro (MACRO_ADDR), its end through $gp in the loop. */
/* flags: -O2 -G0 -ffunction-sections -frac2-zero-ti-por */
#include "structs/vector.h"

extern Moby *g_moby_pool_start_l01 MACRO_ADDR;
extern Moby *g_moby_pool_end_l01 __attribute__((sda));

/* Finds the TV Screens object nearest to a point. Returns it, or 0 if none is close enough. */
u8 *tv_screen_find_nearest(float x, float y, float z)
{
    float query_point[4] __attribute__((aligned(16)));
    u8 *closest;
    float nearest_distance;
    u8 *candidate;

    *(VecQuad *)query_point = 0;
    query_point[0] = x; query_point[1] = y; query_point[2] = z;
    nearest_distance = 99999.0f;
    closest = 0;
    for (candidate = g_moby_pool_start_l01; candidate < g_moby_pool_end_l01; candidate += 0x100) {
        if (((Moby *)candidate)->oclass == MOBY_CLASS_TV_SCREENS) {
            float dist = fast_vec_dist(query_point, candidate + 0x10);
            if (dist < nearest_distance) {
                nearest_distance = dist;
                closest = candidate;
            }
        }
    }
    return closest;
}
