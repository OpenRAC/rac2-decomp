#include "common.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/particles.h"

/* Retail records have a measured 0x20 stride, with a point/radius prefix.
 * The last eight bytes exist but their fields are not used by this routine. */
typedef struct {
    float position[3];
    float radius;
    int *owner;
    int kind;
    unsigned char unknown18[8];
} Nearby_L11;

extern Nearby_L11 *g_rails_l11;
extern int g_rail_count_l11;

/* Finds the first record, optionally excluding or requiring one owner, whose radius holds the
 * point and whose contact probe lands close to it; reports that contact. */
int FindNearbyRecordContact(void *position, int **owner, float *target, int *contact, float *height, int *kind, int *excluded, int *required)
{
    float local[4] __attribute__((aligned(16)));
    float *here;
    int hit;
    float distance;
    int i;

    vec_copy(local, position);
    here = local;
    for (i = 0; i < g_rail_count_l11; i++) {
        if (excluded && g_rails_l11[i].owner == excluded) continue;
        if (required && g_rails_l11[i].owner != required) continue;
        if (!*g_rails_l11[i].owner) continue;
        if (fast_vec_dist(&g_rails_l11[i], here) > g_rails_l11[i].radius) continue;
        if (find_nearest_path_point(g_rails_l11[i].owner, here, target, &hit, &distance, g_rails_l11[i].kind, 12.0f, 10.0f, 0.0f)) {
            if (vec_distance_xy(here, target) < 1.7f && math_fabs(here[2] - target[2]) < 1.5f) {
                *owner = g_rails_l11[i].owner;
                *contact = hit;
                *height = distance;
                *kind = g_rails_l11[i].kind;
                return 1;
            }
        }
    }
    return 0;
}
