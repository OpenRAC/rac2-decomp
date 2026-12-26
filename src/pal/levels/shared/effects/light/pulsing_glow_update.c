#include "include_asm.h"

#include "common.h"
#include "pvars/pulsing_glow.h"
#define FLD(base, T, off) (((struct { u8 pad[off]; T v; } *)(base))->v)
extern float ref_L04_00432258_00(float);
extern int ref_L04_00432258_01(int, float);
extern void ref_L04_00432258_02(float *, char *, char *);
extern char g_pulsing_glow_view_origin[];
extern void ref_L04_00432258_04(float *, float *, float);
extern float ref_L04_00432258_05(char *, float *);
extern void ref_L04_00432258_06(float *);
extern void ref_L04_00432258_07(float *, float, char *, int, float, int, int, int, int, int);

/* Pulsing glow marker: spins a phase stored in its record, derives a pulsing alpha from it and, while the distance test passes, spawns a 0xC0-tick light effect with that colour. */
void pulsing_glow_update_pal(char *obj) {
    float v[8];
    PulsingGlowVars *p = FLD(obj, float *, 0x68);
    float f;
    float sum;
    float one;
    int color;

    if (p == 0) {
        return;
    }
    switch (FLD(obj, u8, 0x20)) {
    case 0:
        FLD(obj, u8, 0x30) = 0xFF;
        p->phase_step = 0.04188791f;
        p->sum = 0;
        FLD(obj, u8, 0x20) = 1;
        return;
    case 1:
        break;
    default:
        return;
    }
    sum = p->sum + p->phase_step;
    p->sum = sum;
    if (sum >= 6.2831855f) {
        p->sum = sum - 6.2831855f;
    }
    one = 1.0f;
    FLD(obj, int, 0x78) = ref_L04_00432258_01(0x7F, ref_L04_00432258_00(p->sum) * 0.5235987901687622f + 0.5235987901687622f);
    ref_L04_00432258_02(v, g_pulsing_glow_view_origin, obj + 0x10);
    ref_L04_00432258_04(v, v, one);
    f = ref_L04_00432258_05(obj + 0xC0, v);
    if (!(f < 0)) {
        color = (FLD(obj, int, 0x78) & 0xFFFFFF) | ((int)(f * 127.0f) << 24);
        ref_L04_00432258_06(&v[4]);
        ref_L04_00432258_07(&v[4], 105000.0f, obj, color, one, -1, 1, 2, 0, 0xC0);
    }
}

