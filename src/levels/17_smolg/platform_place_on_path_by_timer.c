#include "common.h"
#include "pvars/triggered_anchor_mover.h"
#include "structs/moby.h"

extern float g_anchor_move_seconds __attribute__((sda));

extern void FastVecSub(float *, float *, float *);

extern void FastVecAdd(float *, float *, float *);

extern void FastVecScale(float *, float *, float);

extern float FastCos(float);

extern float IntToFloat(s32);

extern s32 FloatToInt(float);

/* Scales the sub-object's angle by pi, takes the frame it names and measures the object's
   own height against the frame's, writing the difference into the sub-object. */
void platform_place_on_path_by_timer(char *object_in, char *path_in, char *old_position_in)
{
    f32 delta[4];
    f32 wave;
    f32 value;
    f32 ease;
    f32 fraction;
    s32 index;
    s32 truncated;
    char *path = path_in;
    Moby *moby = object_in;
    TriggeredAnchorMoverVars *vars;
    char *old_position = old_position_in;

    vars = moby->pvars;
    value = vars->angle;
    value = value * 3.1415929f;
    value = value / (g_anchor_move_seconds * 60.0f);
    wave = FastCos(value);
    ease = 1.0f - wave;
    ease = ease * 0.5f;
    wave = IntToFloat(*(s32 *)path - 1);
    value = wave * ease;
    truncated = FloatToInt(value);
    index = truncated;
    fraction = IntToFloat(*(s32 *)path - 1) * ease - IntToFloat(index);
    if (index == *(s32 *)path - 1) {
        qcopy(moby->position, path + (index * 16 + 0x10));
    } else {
        FastVecSub(delta, (f32 *)(path + (index * 16 + 0x20)), (f32 *)(path + (index * 16 + 0x10)));
        FastVecScale(delta, delta, fraction);
        FastVecAdd(moby->position, delta, (f32 *)(path + (index * 16 + 0x10)));
    }
    vars->height_offset = moby->position[2] - *(f32 *)(old_position + 8);
}
