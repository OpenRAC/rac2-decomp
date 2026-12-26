#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct JobaGfxDraw5Vars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 pad_14[0x4];
    /* 0x18 */ f32 unk_18;
} JobaGfxDraw5Vars;

/* Defined in L11_004618C0-g8.c. */

/* func_L11_0046D660 is in L11_004618C0-f7-g8.c. */

extern void gfx_draw_billboard_quad(void *a0, int a1, unsigned int a2, int a3, float f12, float f13,
                          float f14);

extern float math_random_angle(void);

extern int FloatToInt(float f12);

/* Emits two coloured passes over each 16-byte entry. */
void gfx_draw_orbiting_sparks(Moby *moby) {
    JobaGfxDraw5Vars *vars = moby->pvars;
    float baseSize = 0.2f;
    float scaledSize;
    unsigned int colorA, colorB;
    int i;
    float randomAngle;

    colorA = 0x106060;
    colorB = 0x808080;
    colorA |= FloatToInt(vars->unk_18 * 63.0f) << 24;
    colorB |= FloatToInt(vars->unk_18 * 128.0f) << 24;
    for (i = 0; i < vars->unk_10; i++) {
        randomAngle = math_random_angle();
        gfx_draw_billboard_quad((char *)vars + 0x20 + i * 0x10, 0x31, colorA, 1, 0.2f, 0.08f, randomAngle);
        scaledSize = baseSize * 0.4f;
        randomAngle = math_random_angle();
        gfx_draw_billboard_quad((char *)vars + 0x20 + i * 0x10, 0x31, colorB, 1, scaledSize, 0.08f, randomAngle);
    }
}

/* func_L11_004702F0 is in L11_004618C0-state-g8.c ($gp height-control reads). */

/* Wakes a moby from its first state and makes it visible and active. */
void moby_wake_from_idle(Moby *moby) {
    unsigned short flags;

    if (moby->state != 0)
        return;
    flags = moby->flags;
    moby->state = 1;
    moby->flags = flags | 0x41;
}

/* func_L11_00472E10 lives in L11_00472E10-g8.c. */

/* Defined in L11_00474920-g8.c. */

/* func_L11_0047A310 is in L11_004618C0-group-g8.c ($gp moby table reads). */

extern char *r1_D_L08_00167680;

/* rac1-decomp src/overlays/shared/vendor_002D3DF8.c: func_L08_00315068 */
/* Sets a flag byte in a shared table used by the overlay code. */
void overlay_set_shared_flag(void) {
    r1_D_L08_00167680[0x88] = 1;
}

extern void func_803004A8(void *);
extern void func_80300D98(void *, void *);
extern void func_80301000(void *, void *);

/* Fills a moby's effect data blocks with default values and resets it. */
void moby_init_effect_blocks(unsigned char *moby) {
    unsigned char buf[0x40];
    unsigned char *innerBlock;

    *(int *)(*(unsigned char **)(moby + 0x70) + 0xC0) = 4;
    innerBlock = *(unsigned char **)(moby + 0x70) + 0x30;
    *(float *)(innerBlock + 0x20) = 0.05f;
    *(float *)(innerBlock + 0x24) = 0.3f;
    *(float *)(innerBlock + 0x28) = 1.0f;
    *(unsigned short *)(innerBlock + 0x2C) = 1;
    func_803004A8(innerBlock);
    {
        unsigned char *outerBlock = *(unsigned char **)(moby + 0x70);

        *(float *)(outerBlock + 0x10) = 0.3f;
        *(float *)(outerBlock + 0x14) = 0.3f;
        *(float *)(outerBlock + 0x18) = 1.0f;
        *(unsigned short *)(outerBlock + 0x1C) = 1;
        func_803004A8(outerBlock);
    }
    func_80300D98(buf, moby + 0x40);
    func_80301000(moby, buf);
    *(unsigned short *)(moby + 0x7E) = 0;
}
