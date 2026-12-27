#include "common.h"
#include "game/camera.h"

extern void cam_swingshot_update(void);

/* prepares the shared object then hands it to the shared starter */
void shared_object_start_with_value_pal(s32 status) {
    cam_swingshot_update();
    cam_aim_at_hero(status);
}
