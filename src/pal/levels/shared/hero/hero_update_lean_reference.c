#include "include_asm.h"

#include "common.h"
#include "structs/hero.h"
typedef int Quadword __attribute__((mode(TI)));
extern void transform_vector(void *a, void *b, void *c);
extern void FastVecScale(void *a, void *b, float value);
extern void hero_apply_reference_tilt_rotation(void *a, void *b, int c, float p, float q, float r);
extern void FastVecSub(void *a, void *b, void *c);
extern void FastVecAdd(void *a, void *b, void *c);
typedef struct {
    int a;
    int b;
    float c;
    float d;
} Vec4;
typedef struct {
    u8 pad000[0x80];
    u8 area080[0x218 - 0x80];
    short h218;
    u8 pad21a[0x2a0 - 0x21a];
    Quadword q2A0;
    u8 pad2b0[0x2c0 - 0x2b0];
    u8 area2C0[0x31c - 0x2c0];
    float f31C;
    u8 pad320[0x34e - 0x320];
    short h34E;
    u8 pad350[0x22c3 - 0x350];
    u8 b22C3;
} ResidentState;

/* initialises three 16-byte records, folds a resident 32-byte quad into the first of them, then for the stored mode 2 runs a four-argument fallback and for mode 1 with a short or low field re-copies the resident quad; finally scales and copies the two remaining records through three more calls */
void hero_update_lean_reference_pal(void)
{
    u8 scratch[64];
    Vec4 A, B, C;
    float hi = 0.050400004f;
    float lo = 0.43200004f;

    *(Quadword *)&A = 0;
    *(Quadword *)&B = 0;
    *(Quadword *)&C = 0;

    A.c = 1.0f;
    B.c = 0.8f;
    C.c = 0.8f;

    transform_vector(&B, &B, ((ResidentState *)&g_hero));

    *(Quadword *)&A = *(Quadword *)(Quadword *)g_hero.ground_normal;
    if (g_hero.gravity_mode == HERO_GRAVITY_TOWARD_REFERENCE_POINT) {
        FastVecScale(&A, g_hero.gravity_dir, -1.0f);
    }

    if (g_hero.gravity_mode == HERO_GRAVITY_OPPOSITE_GROUND_NORMAL && (g_hero.air_frames < 8 || g_hero.ground_distance < 1.0f))
        *(Quadword *)&A = *(Quadword *)(Quadword *)g_hero.ground_normal;

    if (g_hero.air_frames != 0 && g_hero.ground_tilt_timer != 0) {
        lo = 0.0014400001f;
        hi = lo;
    }

    hero_apply_reference_tilt_rotation(&A, scratch, 0, hi, lo, 0.0f);

    if (g_hero.gravity_mode == HERO_GRAVITY_OPPOSITE_GROUND_NORMAL && g_hero.air_frames != 0) {
        transform_vector(&C, &C, scratch);
        FastVecSub(g_hero.motion.pos, g_hero.motion.pos, &C);
        FastVecAdd(g_hero.motion.pos, g_hero.motion.pos, &B);
    }
}


