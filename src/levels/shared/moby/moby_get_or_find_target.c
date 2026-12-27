#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/gameplay.h"

extern Vec3f g_target_point __attribute__((aligned(1)));
extern TargetInfo *moby_get_target_info(u8 *);
extern Moby *SelectBestTargetInCone(void *, void *, float, float, void *, int, int, int, float, float, float, void *, void *);
/* Returns the hero's current target if it is still alive (not in state 0xFD or 0xFE, health
   above 0), otherwise searches a cone for a new one among the listed classes. */
u8 *moby_get_or_find_target(void *origin, void *direction, float cone_angle, float vertical_angle, float range, float vertical_min, float angle_min, void *allow_special)
{
    Vec3f class_list;
    float found_count[4];
    Moby *target = g_hero.lock_target;
    TargetInfo *health;
    if (target != 0 && target->state != 0xfe && target->state != 0xfd) {
        health = moby_get_target_info(target);
        if ((float *)health != 0 && health->health > 0.0f)
            return g_hero.lock_target;
    }
    class_list = g_target_point;
    return SelectBestTargetInCone(origin, direction, cone_angle, vertical_angle, found_count, 0, 0, 0, range, vertical_min, angle_min, allow_special, &class_list);
}
