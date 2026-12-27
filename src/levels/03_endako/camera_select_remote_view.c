#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "structs/camera.h"
extern Moby *g_moby_pool_start_l03;
typedef struct { char pad[0x30]; float pos[4]; char pad2[0x30]; float rot[4]; } CameraRemoteViewRecord;
extern CameraRemoteViewRecord *g_cuboids_l03;
extern int g_remote_view_index __attribute__((sda));
extern float g_remote_view_angle __attribute__((sda)), g_remote_view_fov __attribute__((sda));
extern CameraSystem g_camera_l03;
typedef struct { int index; int indices[3]; int handles[8]; int current; } SelectState;
extern void moby_copy_position_and_height(void *, void *);
/* Picks which camera anchor to use and outputs its position and a rotation that looks at the target. */
void camera_select_remote_view(Moby *obj, float *pos, float *rot)
{
    float target[4];
    int i;
    SelectState *state = obj->pvars;
    Moby *source = &g_moby_pool_start_l03[state->index];

    if (state->current == -1 || !IsPointInCuboid(source->position, state->handles[state->current])) {
        for(i=0;i<3;i++) {
            if(i == state->current) continue;
            if(state->handles[i] == -1) continue;
            if(IsPointInCuboid(source->position, state->handles[i])) {
                state->current=i;
                break;
            }
        }
    }
    g_remote_view_index = state->current;
    { CameraRemoteViewRecord *base = g_cuboids_l03; int index = state->indices[state->current];
    qcopy(pos,base[index].pos);
    qcopy(rot,base[index].rot); }
    moby_copy_position_and_height(source,target);
    vec_clear_128(rot);
    rot[1]=FastAddRotations(-fast_arc_tan(vec_distance_xy(pos,target),target[2]-pos[2]),g_remote_view_angle*DEG(1));
    rot[2]=fast_arc_tan(target[0]-pos[0],target[1]-pos[1]);
    g_camera_l03.unk_3D4=g_remote_view_fov;
    g_camera_l03.active=1;
    g_camera_l03.mode=0;
}
