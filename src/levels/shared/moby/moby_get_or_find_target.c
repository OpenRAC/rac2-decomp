#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
extern Vec3f g_target_point __attribute__((aligned(1)));
extern float *moby_get_private_value_0(u8 *);
extern u8 *SelectBestTargetInCone(void *, void *, float, float, float, float, float, void *, int, int, int, void *, void *);
/* Returns the hero's current target if it is still alive (not in state 0xFD or 0xFE, health
   above 0), otherwise searches a cone for a new one among the listed classes. */
u8 *moby_get_or_find_target(void *origin, void *direction, float cone_angle, float vertical_angle, float range, float vertical_min, float angle_min, void *allow_special)
{
    Vec3f class_list;
    float found_count[4];
    Hero *hero = &g_hero;
    Moby *target = hero->lock_target;
    float *health;
    if (target != 0 && (target->state) != 0xfe && (target->state) != 0xfd) {
        health = moby_get_private_value_0(target);
        if (health != 0 && *health > 0.0f)
            return hero->lock_target;
    }
    class_list = g_target_point;
    return SelectBestTargetInCone(origin, direction, cone_angle, vertical_angle, range, vertical_min, angle_min, found_count, 0, 0, 0, allow_special, &class_list);
}
