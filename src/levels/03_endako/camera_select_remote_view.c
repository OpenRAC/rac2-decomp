#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
extern char *g_moby_record_base;
typedef struct { char pad[0x30]; float pos[4]; char pad2[0x30]; float rot[4]; } Record;
extern Record *g_linked_effect_records;
extern int g_remote_view_index __attribute__((sda));
extern float g_remote_view_angle __attribute__((sda)), g_remote_view_fov __attribute__((sda));
typedef struct { char pad[0x3d4]; float f; char pad2[0x10]; char b0,b1; } AimState;
extern AimState g_hero_l03_state_alias;
typedef struct { int index; int indices[3]; int handles[8]; int current; } SelectState;
extern void moby_copy_position_and_height(void *, void *);
/* Picks which camera anchor to use and outputs its position and a rotation that looks at the target. */
void camera_select_remote_view(Moby *obj, float *pos, float *rot)
{
    float target[4];
    int i;
    SelectState *state = obj->pvars;
    Moby *source = g_moby_record_base + state->index * 0x100;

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
    { Record *base = g_linked_effect_records; int index = state->indices[state->current];
    qcopy(pos,base[index].pos);
    qcopy(rot,base[index].rot); }
    moby_copy_position_and_height(source,target);
    vec_clear_128(rot);
    rot[1]=FastAddRotations(-fast_arc_tan(vec_distance_xy(pos,target),target[2]-pos[2]),g_remote_view_angle*0.017453294f);
    rot[2]=fast_arc_tan(target[0]-pos[0],target[1]-pos[1]);
    g_hero_l03_state_alias.f=g_remote_view_fov;
    g_hero_l03_state_alias.b1=1;
    g_hero_l03_state_alias.b0=0;
}
