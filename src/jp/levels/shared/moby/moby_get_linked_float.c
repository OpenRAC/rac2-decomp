#include "common.h"
#include "structs/cuboid.h"
#include "structs/camera.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"

extern void cam_update_zone_control_l16_jp(void);

/* runs the level's one-shot start-up; the caller uses this only for its side effects */
int level_run_startup_jp(void)
{
    cam_update_zone_control_l16_jp();
    return 0;
}
