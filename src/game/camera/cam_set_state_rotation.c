#include "common.h"
#include "structs/vector.h"

/* The 128-bit integer mode is what reaches retail's lq/sq copies. */

/* The object the copy's destination comes from: a pointer at +0x70 and a state
   short at +0x86.  The layout is measured; the original type is unknown. */
typedef struct {
    unsigned char pad_353C8[0x70];
    int f70_353C8;
    unsigned char pad2_353C8[0x12];
    short f86_353C8;
} ObjectView;

extern ObjectView *g_camera_state_ptr;

extern ObjectView *moby_find_record_by_handle_id(int id);

/* Copies the caller's position into the current object's position slot. */
void cam_set_state_rotation(VecQuad *position)
{
    ObjectView *obj = g_camera_state_ptr;
    ObjectView *target = (obj->f86_353C8 == 5) ? obj : moby_find_record_by_handle_id(5);
    VecQuad *dst = (VecQuad *)(target->f70_353C8 + 0x90);

    *dst = *position;
}
