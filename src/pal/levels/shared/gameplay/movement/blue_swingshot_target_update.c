#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/math.h"

s32 route_check_points(u32 moby, u8 *first, u8 *second);
s32 route_check_object_points(u8 *, u8 *, u8 *);

/* Updates the Blue Swingshot Target. Once active, it turns two of its rotation values toward their goals. (PAL: 50 Hz turn rates) */
void blue_swingshot_target_update_pal(Moby *moby) {
    if (moby->in_view == 0)
        return;
    moby->rot[1] = FastAddRotations(moby->rot[1],
                                        PAL_SPEED(PER_SEC(DEG(360))));
    moby->rot[2] = FastAddRotations(moby->rot[2],
                                        0.055850547f);
}
