#include "common.h"
#include "pvars/bobbing_platform.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern void DeleteMoby(void *);
extern int PlayMobySound(int, int, char *);
extern float FastAddRotations(float, float);
extern float FastCos(float);
extern void vec_scale_to_length(float *, float *, float);
extern void FastVecAdd(float *, float *, float *);

/* Makes the object bob out and back along its direction in a smooth wave, restarting its sound each cycle (PAL: 50 Hz step sizes). */
void bobbing_l11_platform_update_pal(Moby *object) {
    float movement[4];
    BobbingPlatformVars *vars = object->pvars;
    if (vars == 0) {
        DeleteMoby(object);
        return;
    }
    switch (object->state) {
    case 0:
        PlayMobySound(0, 0, (char *)object);
        object->state = 2;
        vars->phase = 3.1415927f;
        vars->pause_phase = 0;
        *(VecQuad *)vars->position = *(VecQuad *)object->position;
        /* Continue the first half of the oscillation immediately. */
    case 2:
        vars->pause_phase += 0.059341207f;
        vars->phase = FastAddRotations(vars->phase, 0.059341207f);
        if (vars->pause_phase >= 3.1415927f) {
            object->state = 4;
        } else {
            vec_scale_to_length(movement, object->rot_rows, FastCos(vars->phase) + 1.0f);
            FastVecAdd(object->position, movement, vars->position);
        }
        break;
    case 4:
        vars->pause_phase += 0.031415932f;
        vars->phase = FastAddRotations(vars->phase, 0.031415932f);
        if (vars->pause_phase >= 6.2831855f) {
            PlayMobySound(0, 0, (char *)object);
            object->state = 2;
            vars->phase = 3.1415927f;
            vars->pause_phase = 0;
            *(VecQuad *)object->position = *(VecQuad *)vars->position;
        } else {
            vec_scale_to_length(movement, object->rot_rows, FastCos(vars->phase) + 1.0f);
            FastVecAdd(object->position, movement, vars->position);
        }
        break;
    }
}
