#include "common.h"
#include "structs/camera.h"

extern CameraSystem g_camera_l16;

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
} MobyPushAxisToLinkedNodeP;

/* pushes the two axis values onto the linked node, unless the node is inert or a value is zero */
void moby_push_axis_to_linked_node_jp(float x, float y)
{
    Camera *st = g_camera_l16.current;
    MobyPushAxisToLinkedNodeP *p;

    if (st->id != 0)
        return;
    p = (MobyPushAxisToLinkedNodeP *)((char *)st->state_buf + 0x20);
    if (x != 0.0f)
        p->unk_1C = x;
    if (y != 0.0f)
        p->unk_20 = y;
}
