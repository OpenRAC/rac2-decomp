#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/math.h"

#include "structs/moby.h"
#include "game/moby.h"
#include "game/ui.h"

typedef struct TargetSeekerVars {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u8 pad_40[0x1C];
    /* 0x5C */ u8 mode;
    /* 0x5D */ u8 pad_5D[0x1];
    /* 0x5E */ u8 unk_5E;
} TargetSeekerVars;

/* The private data of the object, as far as this file uses it. */
typedef struct CamMobyVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s16 unk_34;
    /* 0x36 */ s16 unk_36;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
} CamMobyVars;

/* The private data of the object, as far as this file uses it. */
typedef struct TargetSeekerUpdateVars {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u8 pad_40[0x1C];
    /* 0x5C */ u8 unk_5C;
    /* 0x5D */ u8 pad_5D[0x1];
    /* 0x5E */ u8 unk_5E;
} TargetSeekerUpdateVars;

void cam_moby_init_tracking_pal(Moby *obj, int mode, int index, void *target, void *aim, unsigned char tag, float angle) {
    CamMobyVars *vars;
    float target_pos[4];
    obj->collision = 0;
    obj->flags|=MOBY_OWN_MATRIX;
    vars = obj->pvars;
    qcopy(vars, target);
    qcopy(vars->unk_10, aim);
    vars->unk_38 = 0.45f;
    vars->unk_3C = PAL_SPEED(PER_SEC(2));
    vars->unk_40 = 0.5f;
    vars->unk_44 = PAL_SPEED(PER_SEC(DEG(45)));
    vars->unk_48 = angle*PAL_ACCEL(PER_SEC_SQ(1));
    vars->unk_4C = PAL_ACCEL(DEG_PER_SEC(6));
    vars->unk_34 = 150;
    ((char *)vars)[0x5e] = tag;
    ((char *)vars)[0x5d] = mode;
    ((char *)vars)[0x58] = 0;
    ((char *)vars)[0x5c] = 0;
    vars->unk_30 = 0;
    switch (mode) {
        case 2:
        vars->unk_36 = index;
        obj->parts_left = (1<<index)|0x8000;
        ((char *)vars)[0x58] = moby_get_joint_matrix(obj, vars->unk_20, vars->unk_30, index);
        FastVecSub(vars->unk_20, vars->unk_20, obj->position);
        vec_transform_by_object_or_given(obj, vars->unk_20, vars->unk_20, 0);
        break;
        case 0: case 3:
        FastVecScale(vars->unk_20, obj, 0.0009765625f);
        vars->unk_20[3] = obj->bsphere[3]*0.0009765625f;
        FastVecSub(vars->unk_20, vars->unk_20, obj->position);
        vec_transform_by_object_or_given(obj, vars->unk_20, vars->unk_20, 0);
        break;
        case 1:
        vars->unk_36 = index;
        obj->parts_left = (mode<<index)|0x8000;
        moby_get_joint_midpoint(obj, index, target_pos);
        FastVecSub(vars->unk_20, target_pos, obj->position);
        vec_transform_by_object_or_given(obj, vars->unk_20, vars->unk_20, 0);
        break;
    }
}

extern void Fdb046c5d_FUN_00282F20(float, void *, void *);
extern int vec_shorten_by_dot(void *, void *, void *, float, float);
extern char g_coll_hit_normal[];

int target_seeker_update_pal(Moby *obj)
{
    float buf[4];
    float out[4];
    TargetSeekerVars *vars;
    char *scratch;
    unsigned char mode;
    int result;
    int effectHandle;
    int hitResult;

    vars = obj->pvars;
    mode = vars->mode;
    if (mode >= 3)
        return 1;
    if (mode != 0)
        moby_slide_along_hit_points(obj);
    else
        path_apply_move_step(obj);

    hitResult = moby_push_out_of_hit_point(obj);
    if (hitResult == -1)
        return 0;

    scratch = g_coll_hit_normal;
    effectHandle = -1;
    Fdb046c5d_FUN_00282F20(1.0f, scratch, scratch);
    FastVecCross(buf, scratch, vars);
    coll_clamp_movement_vector(obj, (char *)vars + 0x10, buf);
    gravity_get_up_direction(obj->position, out, 1);
    result = vec_shorten_by_dot(vars, scratch, out, vars->unk_38, vars->unk_3C);
    if (result == 0) {
        if (vars->unk_5E != 255 && vars->mode == 0)
            effectHandle = PlayMobySound(vars->unk_5E, 0, obj);
        coll_append_hit_point_index(obj, hitResult, out);
    } else {
        if (vars->unk_5E != 255)
            effectHandle = PlayMobySound(vars->unk_5E, 0, obj);
    }
    if (effectHandle != -1)
        snd_set_voice_offset(effectHandle, (char *)vars + 0x20);
    return 0;
}
