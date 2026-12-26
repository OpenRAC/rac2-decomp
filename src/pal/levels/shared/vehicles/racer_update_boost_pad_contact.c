#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct RacerResetForRaceVars {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 pad_58[0x34];
    /* 0x8C */ void *child;
    /* 0x90 */ u8 pad_90[0x16];
    /* 0xA6 */ s16 unk_A6;
    /* 0xA8 */ f32 fraction;
    /* 0xAC */ s32 unk_AC;
    /* 0xB0 */ u8 pad_B0[0x60];
    /* 0x110 */ void *route;
    /* 0x114 */ s32 unk_114;
    /* 0x118 */ s32 track;
    /* 0x11C */ s32 unk_11C;
    /* 0x120 */ s32 unk_120;
    /* 0x124 */ s32 unk_124;
    /* 0x128 */ s32 unk_128;
    /* 0x12C */ s32 unk_12C;
    /* 0x130 */ s32 unk_130;
    /* 0x134 */ f32 unk_134;
    /* 0x138 */ s32 unk_138;
    /* 0x13C */ s32 unk_13C;
    /* 0x140 */ s16 unk_140;
    /* 0x142 */ s16 unk_142;
    /* 0x144 */ s32 unk_144;
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ s32 unk_14C;
    /* 0x150 */ s32 unk_150;
    /* 0x154 */ s32 unk_154;
    /* 0x158 */ s32 unk_158;
    /* 0x15C */ s32 unk_15C;
    /* 0x160 */ s32 unk_160;
    /* 0x164 */ u8 pad_164[0x8];
    /* 0x16C */ f32 unk_16C;
    /* 0x170 */ s32 unk_170;
    /* 0x174 */ s32 unk_174;
    /* 0x178 */ s32 unk_178;
    /* 0x17C */ s16 unk_17C;
    /* 0x17E */ s16 unk_17E;
    /* 0x180 */ s32 unk_180;
    /* 0x184 */ u8 pad_184[0x18];
    /* 0x19C */ s32 unk_19C;
    /* 0x1A0 */ s32 unk_1A0;
    /* 0x1A4 */ u8 pad_1A4[0x4];
    /* 0x1A8 */ s32 unk_1A8;
    /* 0x1AC */ s32 unk_1AC;
    /* 0x1B0 */ u8 pad_1B0[0x10];
    /* 0x1C0 */ s32 unk_1C0;
    /* 0x1C4 */ u8 pad_1C4[0x30];
    /* 0x1F4 */ s32 unk_1F4;
    /* 0x1F8 */ f32 unk_1F8;
    /* 0x1FC */ u8 pad_1FC[0x44];
    /* 0x240 */ s32 unk_240;
    /* 0x244 */ s32 unk_244;
    /* 0x248 */ s32 unk_248;
    /* 0x24C */ s32 unk_24C;
} RacerResetForRaceVars;

typedef int Quadword __attribute__((mode(TI)));
extern void FastVecSub(void *, void *, void *);
extern float FastVecDot(void *, void *);
typedef union { Quadword q; float f[4]; } EffectVector;
typedef struct { EffectVector row[4]; } EffectMatrix4;
extern int GetFirstMobyInGroup(unsigned char **, int, int, int);
extern int GetNextMobyInGroup(unsigned char **, unsigned char *, int, int);
extern void FastVecSub(void *, void *, void *);
extern float FastVecDot(void *, void *);
extern void set_identity_matrix(void *);
extern void matrix_from_basis_rows(void *, void *);
extern void transform_vector(void *, void *, void *);
extern float math_fabs(float);
extern int PlayMobySound(int, int, char *);
extern float ApproachValue(float *, float, float);
extern int FastDecTimer(short *);

/* Blend the nearby pressure-surface contact using a full64-byte inverse matrix. */
void racer_update_boost_pad_contact_pal(unsigned char *object, unsigned char *state) {
    EffectVector delta;
    EffectMatrix4 inverse;
    Moby *nearby;
    unsigned char *contact;
    int kind;
    float distance;
    if (*(int *)(state + 0x80) == -1) return;
    GetFirstMobyInGroup(&nearby, *(int *)(state + 0x80), 0, 0);
    while (nearby) {
        kind = nearby->oclass;
        if (kind == 0x474 || kind == 0xCEF) {
            FastVecSub(&delta, nearby->position, object + 0x10);
            distance = FastVecDot(&delta, &delta);
            if (!(20.0f < distance)) {
                set_identity_matrix(&inverse);
                matrix_from_basis_rows(&inverse, nearby->rot_rows);
                transform_vector(&delta, &delta, &inverse);
                if (math_fabs(delta.f[0]) < 2.8f && math_fabs(delta.f[1]) < 1.25f && math_fabs(delta.f[2]) < 1.5f) {
                    contact = nearby->pvars;
                    if (*(short *)(state + 0x140) == 0 && (*(unsigned char **)(state + 0x164))[0x20] != 3)
                        PlayMobySound(0, 0, (char *)nearby);
                    *(unsigned short *)(state + 0x140) = *(unsigned short *)contact;
                }
            }
        }
        GetNextMobyInGroup(&nearby, nearby, 0, 0);
    }
    if (*(short *)(state + 0x140) != 0) {
        *(short *)(state + 0x142) = 1;
        ApproachValue((float *)(state + 0x13C), 0.120000005f, 0.008f);
        if (*(short *)(state + 0x140)) FastDecTimer((short *)(state + 0x140));
    } else {
        *(short *)(state + 0x142) = 0;
        ApproachValue((float *)(state + 0x13C), 0.0f, 0.004f);
    }
}


/* func_PAL_L04_00406D90, the PAL copy of func_L04_004029D8: the same C, where the rates become
   per-50 Hz-frame values (0.3691667f to 0.443f, 0.0116667f to 0.014f, 0.0333333f to 0.04f), the
   timer's 60.0f becomes the scaled (x * 300.0f + 2.0f) * 0.16666667f, and func_002A05A8 becomes
   func_PAL_002A0F68. */
extern float IntToFloat(int);
extern char *g_route_path_table[];
extern void anim_sample_key_track(void *, void *, void *, void *, float, float);
extern void func_PAL_002A0F68(void *);
extern void func_002A0F48(void *a0);
extern float func_002A7878_range(float, float) __asm__("func_002A7878");
extern int FloatToInt(float);
extern void *moby_spawn_at_parent_pose(unsigned char *a0, void *a1, float f12);

void racer_reset_for_race_pal(Moby *moby) {
    RacerResetForRaceVars *vars = moby->pvars;
    float rank_step;
    unsigned char *route;
    ((unsigned char *)vars)[0xA2] = ((unsigned char *)vars)[0x9C];
    *(Quadword *)moby->position = *(Quadword *)((unsigned char *)vars + 0xB0);
    *(Quadword *)moby->rot = *(Quadword *)((unsigned char *)vars + 0xC0);
    ((unsigned char *)vars)[0xA0] = 0;
    rank_step = IntToFloat(((unsigned char *)vars)[0xA2]-1);
    vars->unk_134 = 0.44300002f - rank_step * 0.014f - (1.0f - (float)vars->unk_1A8*0.1f)*0.040000003f;
    vars->unk_138=0;
    vars->unk_158=0;
    vars->unk_13C=0;
    vars->unk_142=0;
    vars->unk_140=0;
    vars->unk_160=0;
    vars->unk_24C=0;
    if (vars->unk_54==-1) vars->route=g_route_path_table[vars->unk_50];
    else vars->route=g_route_path_table[vars->unk_54];
    vars->fraction=5.0f;
    vars->unk_1F8=1.0f;
    vars->unk_AC=0;
    vars->unk_114=0;
    vars->track=0;
    vars->unk_128=0;
    vars->unk_12C=0;
    vars->unk_130=0;
    vars->unk_244=0;
    vars->unk_1F4=0;
    vars->unk_144=0;
    ((unsigned char *)vars)[0xA4]=0; ((unsigned char *)vars)[0xA5]=0; vars->unk_A6=0;
    vars->unk_154=0;
    vars->unk_150=0;
    vars->unk_148=0;
    vars->unk_178=0;
    vars->unk_248=0;
    vars->unk_14C=0;
    vars->unk_15C=0;
    ((unsigned char *)vars)[0xA1]=0;
    qzero((unsigned char *)vars+0xD0); qzero((unsigned char *)vars+0xE0); qzero((unsigned char *)vars+0x100);
    route=vars->route;
    anim_sample_key_track(route,&vars->unk_114,&vars->track,(unsigned char *)vars+0xF0,vars->fraction,*(float *)(route+0x1C));
    vars->unk_16C=func_002A7878_range(-1.5f,1.5f);
    vars->unk_174=FloatToInt((func_002A7878_range(3.0f,6.0f)*300.0f + 2.0f) * 0.16666667f);
    vars->unk_170=0;
    moby->collision=moby->pclass->collision;
    moby->flags=(moby->flags&~(MOBY_HIDDEN | MOBY_NO_ANIM))|0x1400;
    if (!vars->child) {
        vars->child=moby_spawn_at_parent_pose(moby,(void *)MOBY_CLASS_ENEMY_HOVERBIKE_RACER,0.25f);
        if (!vars->child) goto done;
    }
    {
    Moby *child=vars->child;
    child->flags&=~(MOBY_HIDDEN | MOBY_NO_ANIM);
    }
    *(Quadword *)(((unsigned char *)vars->child)+0x10)=*(Quadword *)moby->position;
    *(Quadword *)(((unsigned char *)vars->child)+0xF0)=*(Quadword *)moby->rot;
    (((unsigned char *)vars->child))[0x30]=0;
    func_PAL_002A0F68(vars->child);
    func_002A0F48(vars->child);
done:
    vars->unk_17E=0; vars->unk_17C=-1;
    vars->unk_180=0; moby->state=2;
    vars->unk_120=-1;
    vars->unk_240=vars->unk_1C0=vars->unk_124=
    vars->unk_11C=vars->unk_1AC=vars->unk_1A0=vars->unk_19C=0;
}
