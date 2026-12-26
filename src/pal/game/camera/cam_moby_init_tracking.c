#include "include_asm.h"


#include "common.h"
#include "structs/moby.h"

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

extern int moby_get_joint_matrix(void *, void *, int, int);
extern void FastVecScale(void *, void *, float);
extern void FastVecSub(void *, void *, void *);
extern void vec_transform_by_object_or_given(void *, void *, void *, int);
extern void moby_get_joint_midpoint(void *, int, void *);

void cam_moby_init_tracking_pal(Moby *obj, int mode, int index, void *a, void *b, unsigned char tag, float angle) {
    CamMobyVars *p;
    float local[4];
    obj->collision = 0;
    obj->flags|=MOBY_OWN_MATRIX;
    p = obj->pvars;
    qcopy(p, a);
    qcopy(p->unk_10, b);
    p->unk_38 = 0.45f;
    p->unk_3C = 0.040000003f;
    p->unk_40 = 0.5f;
    p->unk_44 = 0.015707966f;
    p->unk_48 = angle*0.00040000002f;
    p->unk_4C = 0.0025132746f;
    p->unk_34 = 150;
    ((char *)p)[0x5e] = tag;
    ((char *)p)[0x5d] = mode;
    ((char *)p)[0x58] = 0;
    ((char *)p)[0x5c] = 0;
    p->unk_30 = 0;
    switch (mode) {
        case 2:
        p->unk_36 = index;
        obj->parts_left = (1<<index)|0x8000;
        ((char *)p)[0x58] = moby_get_joint_matrix(obj, p->unk_20, p->unk_30, index);
        FastVecSub(p->unk_20, p->unk_20, obj->position);
        vec_transform_by_object_or_given(obj, p->unk_20, p->unk_20, 0);
        break;
        case 0: case 3:
        FastVecScale(p->unk_20, obj, 0.0009765625f);
        p->unk_20[3] = obj->bsphere[3]*0.0009765625f;
        FastVecSub(p->unk_20, p->unk_20, obj->position);
        vec_transform_by_object_or_given(obj, p->unk_20, p->unk_20, 0);
        break;
        case 1:
        p->unk_36 = index;
        obj->parts_left = (mode<<index)|0x8000;
        moby_get_joint_midpoint(obj, index, local);
        FastVecSub(p->unk_20, local, obj->position);
        vec_transform_by_object_or_given(obj, p->unk_20, p->unk_20, 0);
        break;
    }
}



extern void Fdb046c5d_FUN_002742E8(void *);
extern void Fdb046c5d_FUN_00274128(void *);
extern int Fdb046c5d_FUN_00274500(void *);
extern void Fdb046c5d_FUN_00282F20(float, void *, void *);
extern void Fdb046c5d_FUN_00282DD8(void *, void *, void *);
extern void Fdb046c5d_FUN_00274A88(void *, void *, void *);
extern void Fdb046c5d_FUN_002AFFD8(void *, void *, int);
extern int Fdb046c5d_FUN_00274BA8(void *, void *, void *, float, float);
extern int Fdb046c5d_FUN_002E5CF8(int, int, void *);
extern unsigned int Fdb046c5d_FUN_00274768(void *, int, void *);
extern int Fdb046c5d_FUN_002E5F00(int, void *);
extern char Fdb046c5d_D_001BAFC0[];

int target_seeker_update_pal(Moby *obj)
{
    float buf[4];
    float out[4];
    TargetSeekerUpdateVars *p;
    char *seeker_pos;
    unsigned char k;
    int r;
    int sound_id;
    int target_slot;

    p = obj->pvars;
    k = p->unk_5C;
    if (k >= 3)
        return 1;
    if (k != 0)
        Fdb046c5d_FUN_002742E8(obj);
    else
        Fdb046c5d_FUN_00274128(obj);

    target_slot = Fdb046c5d_FUN_00274500(obj);
    if (target_slot == -1)
        return 0;

    seeker_pos = Fdb046c5d_D_001BAFC0;
    sound_id = -1;
    Fdb046c5d_FUN_00282F20(1.0f, seeker_pos, seeker_pos);
    Fdb046c5d_FUN_00282DD8(buf, seeker_pos, p);
    Fdb046c5d_FUN_00274A88(obj, (char *)p + 0x10, buf);
    Fdb046c5d_FUN_002AFFD8(obj->position, out, 1);
    r = Fdb046c5d_FUN_00274BA8(p, seeker_pos, out, p->unk_38, p->unk_3C);
    if (r == 0) {
        if (p->unk_5E != 255 && p->unk_5C == 0)
            sound_id = Fdb046c5d_FUN_002E5CF8(p->unk_5E, 0, obj);
        Fdb046c5d_FUN_00274768(obj, target_slot, out);
    } else {
        if (p->unk_5E != 255)
            sound_id = Fdb046c5d_FUN_002E5CF8(p->unk_5E, 0, obj);
    }
    if (sound_id != -1)
        Fdb046c5d_FUN_002E5F00(sound_id, (char *)p + 0x20);
    return 0;
}

