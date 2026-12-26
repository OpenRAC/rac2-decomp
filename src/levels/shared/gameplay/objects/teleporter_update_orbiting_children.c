#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "pvars/teleporter.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"

extern float g_teleporter_child_height_offset __attribute__((sda));
extern float g_teleporter_child_yaw_degrees __attribute__((sda));

/* Move the three children from the common orbit and tilt their frames. */
void teleporter_update_orbiting_children(Moby *object)
{
    VecQuad displacement;
    TeleporterVars *state=object->pvars;
    u8 **slot=(u8 **)&state->door_moby;
    int left=2;
    do {
        float distance;
        Moby *child=*slot;
        float height;
        float yaw;
        vec_copy(child->position, object->position);
        height=child->position[2]+g_teleporter_child_height_offset;
        yaw=g_teleporter_child_yaw_degrees*DEG(1);
        child->position[2]=height;
        *(float *)(*slot+0xF4)=yaw;
        distance=state->distance*2.4f-1.2f;
        euler_rotation_basis(*slot+0xC0,*slot+0xF0);
        vec_scale_to_length(&displacement,*slot+0xC0,distance);
        FastVecAdd(*slot+0x10,*slot+0x10,&displacement);
        *(float *)(*slot+0xF4)=state->open_amount*-1.0471977f-0.3490659f;
        euler_rotation_basis(*slot+0xC0,*slot+0xF0);
        slot++;
    } while (--left>=0);
}
