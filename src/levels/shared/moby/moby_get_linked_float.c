#include "common.h"
#include "structs/cuboid.h"
#include "structs/camera.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"

/* steers the object along the ground normal the terrain query returns */
/* moby_tilt_to_ground_slope uses its dedicated compiler profile. */

/* Read and return the float at linked offset 0x 34 through the pointer stored at owner+0x 68. */
float moby_get_linked_float(Moby *owner)
{
    const unsigned char *linked = owner->pvars;
    return *(const float *)(linked + 0x34);
}

/* moby_is_spot_free_of_blockers uses its dedicated compiler profile. */

/* bouncing_debris_update_l16 uses its dedicated compiler profile. */

/* bouncing_debris_create uses its dedicated compiler profile. */

/* copies the 16-byte record the object's two indices pick out of the chosen table into dst */

extern CameraSystem g_camera_l16;

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
} MobyPushAxisToLinkedNodeP;

/* pushes the two axis values onto the linked node, unless the node is inert or a value is zero */
void moby_push_axis_to_linked_node(float x, float y)
{
    Camera *st = g_camera_l16.current;
    MobyPushAxisToLinkedNodeP *p;

    if (st->id != 0)
        return;
    p = (char *)st->state_buf + 0x20;
    if (x != 0.0f)
        p->unk_1C = x;
    if (y != 0.0f)
        p->unk_20 = y;
}

extern void cam_update_zone_control_l16(void);

/* runs the level's one-shot start-up; the caller uses this only for its side effects */
int level_run_startup(void)
{
    cam_update_zone_control_l16();
    return 0;
}
