#include "common.h"
#include "structs/camera.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/math.h"

s32 route_check_points(u32 a0, u8 *first, u8 *second);
s32 route_check_object_points(u8 *, u8 *, u8 *);

/* While the object is active, keeps turning its two spin angles (PAL: 50 Hz steps). */
void moby_spin_angles_update_pal(Moby *moby) {
    if (moby->in_view == 0)
        return;
    moby->rot[1] = FastAddRotations(moby->rot[1],
                                        0.12566373f);
    moby->rot[2] = FastAddRotations(moby->rot[2],
                                        0.055850547f);
}
