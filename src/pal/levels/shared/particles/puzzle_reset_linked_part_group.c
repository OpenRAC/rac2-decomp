#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct PuzzleResetLinkedPartGroupVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 pad_0C[0x104];
    /* 0x110 */ s32 unk_110;
    /* 0x114 */ s32 unk_114;
    /* 0x118 */ s32 unk_118;
    /* 0x11C */ s32 unk_11C;
    /* 0x120 */ u8 pad_120[0x10];
    /* 0x130 */ s32 unk_130;
} PuzzleResetLinkedPartGroupVars;

typedef struct L02ListObj {
    char pad0[0x34];
    unsigned short f34;
    char pad1[0x32];
    void *f68;
} L02ListObj;
typedef struct L02ListSub {
    char pad0[4];
    int f04;
    int f08;
    char pad1[8];
    int f14;
    int f18;
    L02ListObj *f1C;
} L02ListSub;
typedef struct L02TurnSub {
    char pad0[0x0C];
    float f0C;
    float f10;
    int f14;
    void *f18;
} L02TurnSub;
typedef struct L02TurnObj {
    char pad0[0x10];
    char pad1[0x58];
    L02TurnSub *f68;
} L02TurnObj;
typedef struct L02SpinSub {
    char pad0[4];
    float f04;
    int f08;
    float f0C;
    void *f10;
} L02SpinSub;
typedef struct L02SpinObj {
    char pad0[0x10];
    char pad1[0x58];
    L02SpinSub *f68;
} L02SpinObj;

/* Measured pointer-list starts are accessed without guessing their capacities. */
void puzzle_reset_linked_part_group_pal(Moby *moby)
{
    PuzzleResetLinkedPartGroupVars *parent = moby->pvars;
    L02ListObj **list;
    L02TurnObj **turn;
    L02SpinObj **spin;
    int i;
    int j;

    (parent->unk_130) = 0x3C;
    i = 0;
    if ((parent->unk_118) > 0) {
        list = (L02ListObj **)((char *)parent + 0xC0);
        do {
            L02ListObj *obj = list[i];
            L02ListSub *sub = obj->f68;

            sub->f04 = 0;
            sub->f14 = sub->f18;
            sub->f08 = 0;
            if (sub->f1C != 0)
                sub->f1C->f34 |= 0x41;
            list[i]->f34 &= 0xFFBE;
        } while (++i < (parent->unk_118));
    }
    j = 0;
    if ((parent->unk_110) > 0) {
        turn = (L02TurnObj **)((char *)parent + 0x20);
        do {
            L02TurnObj *obj = turn[j];
            L02TurnSub *sub = obj->f68;
            float angle;

            sub->f14 = 0;
            (parent->unk_11C) = 0;
            angle = (float)(parent->unk_08) * (0.020000001f);
            sub->f0C = -1.0f;
            sub->f10 = angle;
            qcopy((char *)turn[j] + 0x10, (char *)sub->f18 + 0x10);
        } while (++j < (parent->unk_110));
    }
    j = 0;
    if ((parent->unk_114) > 0) {
        spin = (L02SpinObj **)((char *)parent + 0x70);
        do {
            L02SpinObj *obj = spin[j];
            L02SpinSub *sub = obj->f68;

            sub->f08 = 0;
            sub->f04 = 0.040000003f;
            sub->f0C = -1.0f;
            qcopy((char *)spin[j] + 0x10, (char *)sub->f10 + 0x10);
        } while (++j < (parent->unk_114));
    }
}
