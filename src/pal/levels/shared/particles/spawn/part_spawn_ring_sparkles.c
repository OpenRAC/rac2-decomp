#include "common.h"
#include "pal_units.h"
#include "structs/moby.h"

#define FLD(base, T, off) (((struct { u8 pad[off]; T v; } *)(base))->v)
extern void ref_L05_004247C8_00(char *, void *);
extern char ref_L05_004247C8_01[];
extern float ref_L05_004247C8_02(void);
extern float ref_L05_004247C8_03(float);
extern float ref_L05_004247C8_04(float);
extern void ref_L05_004247C8_05(float *, float *, char *);
extern void ref_L05_004247C8_06(float *, float *, char *);
extern int ref_L05_004247C8_07(float);
extern void ref_L05_004247C8_08(float *, int, int, int, float, float, float);
extern float ref_L05_004247C8_09(float, float);
extern float ref_L05_004247C8_10(float);

/* Throws 30 sparkles in a ring around the object and winds its angle on (PAL). */
void part_spawn_ring_sparkles_pal(Moby *obj) {
    float v[4];
    char *state;
    int color;
    int grey;
    int i;
    float full;

    full = 128.0f;
    grey = 0x808080;
    state = obj->pvars;
    ref_L05_004247C8_00((u8 *)obj + 0x10, ref_L05_004247C8_01);
    for (i = 29; i >= 0; i--) {
        float angle = ref_L05_004247C8_02();
        v[0] = 0.0f;
        v[1] = ref_L05_004247C8_03(angle);
        v[2] = -ref_L05_004247C8_04(angle);
        ref_L05_004247C8_05(v, v, (u8 *)obj + 0xC0);
        ref_L05_004247C8_06(v, v, (u8 *)obj + 0x10);
        ref_L05_004247C8_08(v, 0x13, (ref_L05_004247C8_07(full) << 24) | grey, 1, 0.25f, 0.1f, ref_L05_004247C8_02());
        {
            float half = 0.5f;
            int alpha = ref_L05_004247C8_07(full * half);
            color = FLD(state, int, 8);
            color &= 0xFFFFFF;
            color |= alpha << 24;
            ref_L05_004247C8_08(v, 0x13, color, 1, half, 0.1f, ref_L05_004247C8_02());
        }
    }
    FLD(state, float, 4) = PAL_SPEED(DEG_PER_SEC(460));
    FLD(state, float, 0) = ref_L05_004247C8_09(FLD(state, float, 0), PAL_SPEED(DEG_PER_SEC(460)));
    ref_L05_004247C8_10(FLD(state, float, 0));
}
