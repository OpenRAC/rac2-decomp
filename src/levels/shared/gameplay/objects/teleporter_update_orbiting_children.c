#include "common.h"
#include "structs/moby.h"
#include "pvars/teleporter.h"

typedef int Quad __attribute__((mode(TI)));
extern float g_teleporter_child_height_offset __attribute__((sda));
extern float g_teleporter_child_yaw_degrees __attribute__((sda));
extern void euler_rotation_basis(void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);

/* Move the three children from the common orbit and tilt their frames. */
void teleporter_update_orbiting_children(Moby *object)
{
    Quad displacement;
    TeleporterVars *state=object->pvars;
    u8 **slot=(u8 **)&state->unk_10[1];
    int left=2;
    do {
        float distance;
        u8 *child=*slot;
        float height;
        float yaw;
        *(Quad *)(child+0x10)=*(Quad *)object->position;
        height=*(float *)(child+0x18)+g_teleporter_child_height_offset;
        yaw=g_teleporter_child_yaw_degrees*0.017453294f;
        *(float *)(child+0x18)=height;
        *(float *)(*slot+0xF4)=yaw;
        distance=state->distance*2.4f-1.2f;
        euler_rotation_basis(*slot+0xC0,*slot+0xF0);
        vec_scale_to_length(&displacement,*slot+0xC0,distance);
        FastVecAdd(*slot+0x10,*slot+0x10,&displacement);
        *(float *)(*slot+0xF4)=state->unk_24*-1.0471977f-0.3490659f;
        euler_rotation_basis(*slot+0xC0,*slot+0xF0);
        slot++;
    } while (--left>=0);
}
