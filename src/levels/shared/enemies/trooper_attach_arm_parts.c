#include "common.h"
#include "structs/moby.h"
#include "pvars/trooper.h"

/* Update two linked parts from a valid torso and propagate object state and color. */
extern void moby_copy_joint_transform_to_object(void *, void *, int, int);

extern void moby_copy_color(void *, void *);




typedef struct {
    u8 field00[0x1f0];
    f32 field1F0[4];
    u8 field200[0xe0];
    f32 field2E0;
    u8 field2E4[4];
    f32 field2E8;
} NativeAngleState __attribute__((aligned(16)));

typedef struct {
    u8 field00[0x10];
    f32 field10[4];
    u8 field20[0x48];
    NativeAngleState *field68;
} NativeAngleOwner __attribute__((aligned(16)));

extern void FastVecSub(f32 *output, const f32 *left, const f32 *right);

extern void vec_transform_by_object_or_given(NativeAngleOwner *owner, f32 *output, const f32 *input, s32 mode);

extern f32 fast_arc_tan(f32 x, f32 y);

extern f32 vec_length_xy(const f32 *vector);

extern void FastVecSub(float *, const float *, const float *);

/* validate varstorso classD0E/status then attach two optionalparts, propagate flag/disabled state and original packed-color helper */
/* Attaches the two arm parts to the torso and copies the on or off state to them. */
void trooper_attach_arm_parts(Moby *object)
{
    TrooperVars *vars = object->pvars;
    Moby *torso = vars->torso;
    int i;
    if (!torso || torso->oclass != MOBY_CLASS_MEGACORP_TROOPER_TORSO || torso->state == 0xfe || torso->state == 0xfd)
        return;
    for (i = 0; i < 2; ++i) {
        if (vars->arms[i]) {
            moby_copy_joint_transform_to_object(vars->torso, vars->arms[i], i, i == 1 ? 6 : 0);
            if (object->in_view) {
                vars->arms[i]->flags &= ~1U;
                vars->arms[i]->in_view = 1;
            } else {
                vars->arms[i]->flags |= 1;
                vars->arms[i]->in_view = 0;
            }
            moby_copy_color(object, vars->arms[i]);
        }
    }
}


/* func_L09_003F9708 lives in L09_003F9708-g8.c. */

extern s32 func_33E658(s32 moby);

/* Refreshes the cached 16-bit handle of the state's 0x2DC entry. */
/* Toggles the enemy's cached path handle between empty and the current path. */
s32 path_toggle_handle_cache(Moby *moby)
{
    TrooperVars *vars = moby->pvars;
    short cachedHandle = vars->move.path_goal;

    if (cachedHandle != 0) {
        vars->move.path_goal = 0;
        return 0;
    }
    vars->move.path_goal = func_33E658(vars->path);
    return 1;
}

/* func_L09_003F9970 lives in L09_003F9970.c. */

/* func_L09_003F9A70 is in the sibling -g8 unit. */

/* func_L09_003F9D08 is in the sibling activation unit. */


/* computes a local target direction and stores bounded horizontal and vertical angles through the original math helpers */
/* Turns the object to face its target, with limits on how far it can turn left, right, up and down. */
void moby_turn_toward_target_limited(NativeAngleOwner *owner) {
    f32 direction[4] __attribute__((aligned(16)));
    NativeAngleState *state = owner->field68;
    f32 angle, xy_length;
    FastVecSub(direction, state->field1F0, owner->field10);
    vec_transform_by_object_or_given(owner, direction, direction, 0);
    angle = fast_arc_tan(direction[0], direction[1]);
    state->field2E0 = angle;
    if (0.78539824f < angle) state->field2E0 = 0.78539824f;
    else if (angle < -0.78539824f) state->field2E0 = -0.78539824f;
    xy_length = vec_length_xy(direction);
    angle = -fast_arc_tan(xy_length, direction[2]);
    state->field2E8 = angle;
    if (0.52359885f < angle) state->field2E8 = 0.52359885f;
    else if (angle < -0.52359885f) state->field2E8 = -0.52359885f;
}

/* func_L09_00410200 is in L09_003F9468-dust-g8.c. */

/* func_L09_00410608 lives in L09_00410608-g8.c. */

/* func_L09_00410B40 lives in the sibling small-data unit (L09_003F9468-g8.c). */

/* func_L09_00410BC8 lives in L09_00410BC8-sprites.c. */

/* func_L09_0041A700 lives in the sibling small-data unit (L09_003F9468-g8.c). */
