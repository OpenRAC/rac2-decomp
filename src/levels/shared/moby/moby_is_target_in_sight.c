#include "common.h"
#include "structs/moby.h"

extern f32 g_sight_range_near __attribute__((sda));
extern f32 g_sight_arc_near __attribute__((sda));
extern f32 g_sight_range_mid __attribute__((sda));
extern f32 g_sight_arc_mid __attribute__((sda));
extern f32 g_sight_range_far __attribute__((sda));
extern f32 g_sight_arc_far __attribute__((sda));
extern f32 vec_distance_xy(char *, char *);
extern f32 fast_arc_tan(f32, f32);
extern f32 FastDiffRots(f32, f32);

/* Tests whether the target is close enough and inside this object's sight angle. */
s32 moby_is_target_in_sight(Moby *self, char *target) {
    f32 range = g_sight_range_near;
    f32 arc = g_sight_arc_near;
    f32 distance, angle;
    s16 kind = self->oclass;
    if (kind == 0xED4 /* moby class 3796 */) goto special_range;
    if (kind < 0xED5) goto test_target;
    if (kind == MOBY_CLASS_RECEIVER_BOT) goto alternate_range;
    goto test_target;
special_range:
    range = g_sight_range_mid;
    arc = g_sight_arc_mid;
    goto test_target;
alternate_range:
    range = g_sight_range_far;
    arc = g_sight_arc_far;
test_target:
    distance = vec_distance_xy(self->position, target + 0x10);
    angle = fast_arc_tan(*(f32 *)(target + 0x10) - self->position[0],
                         *(f32 *)(target + 0x14) - self->position[1]);
    angle = FastDiffRots(self->rot[2], angle);
    return distance < range && angle < arc;
}
