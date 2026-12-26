#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct Moby4Vars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ u8 pad_2C[0x4];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 pad_34[0x2C];
    /* 0x60 */ f32 unk_60;
} Moby4Vars;

extern float g_spinning_moby_rot_rate __attribute__((sda));

extern void func_002F2270(void *, void *, float);
extern void func_00322F98(void *, void *, float);
extern void func_002F1FF8(void *, void *, float);
extern void func_00324C28(void *, void *, void *);
extern void func_002F1F70(void *, void *, void *);
extern float func_002F3048(float, float);
extern void func_002EA180(void *, void *);
extern void gfx_draw_beam_effect_passes(int);

/* Rebuilds the record's second frame and folds the resident angle step in. */
void moby_update_spinning_frame_orientation(Moby *moby) {
    float buf[4];
    Moby4Vars *vars = moby->pvars;
    char *mobyPos = moby->position;
    char *frame = &vars->unk_10;

    func_002F2270(buf, (char *)vars + 0x40, 1.0f);
    func_00322F98(buf, buf, vars->unk_30);
    func_002F1FF8(frame, vars, vars->unk_60);
    func_00324C28(frame, frame, buf);
    vars->unk_20 = -vars->unk_10;
    vars->unk_24 = -vars->unk_14;
    vars->unk_28 = -vars->unk_18;
    func_002F1F70(frame, mobyPos, frame);
    func_002F1F70(&vars->unk_20, mobyPos, &vars->unk_20);
    vars->unk_30 =
        func_002F3048(vars->unk_30, g_spinning_moby_rot_rate * 0.000290888245f);
    func_002EA180(gfx_draw_beam_effect_passes, moby);
}
