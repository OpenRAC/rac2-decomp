#include "common.h"
#include "pal_units.h"
#include "structs/moby.h"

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
void pulsing_glow_update_pal(Moby *obj) {
    float v[8];
    PulsingGlowVars *p = obj->pvars;
    float f;
    float sum;
    float one;
    int color;

    if (p == 0) {
        return;
    }
    switch (obj->state) {
    case 0:
        obj->update_dist = 0xFF;
        p->phase_step = PAL_SPEED(DEG(2));
        p->sum = 0;
        obj->state = 1;
        return;
    case 1:
        break;
    default:
        return;
    }
    sum = p->sum + p->phase_step;
    p->sum = sum;
    if (sum >= (2 * PI)) {
        p->sum = sum - (2 * PI);
    }
    one = 1.0f;
    obj->glow_color = ref_L04_00432258_01(0x7F, ref_L04_00432258_00(p->sum) * 0.5235988f + 0.5235988f);
    ref_L04_00432258_02(v, g_pulsing_glow_view_origin, (u8 *)obj + 0x10);
    ref_L04_00432258_04(v, v, one);
    f = ref_L04_00432258_05((u8 *)obj + 0xC0, v);
    if (!(f < 0)) {
        color = (obj->glow_color & 0xFFFFFF) | ((int)(f * 127.0f) << 24);
        ref_L04_00432258_06(&v[4]);
        ref_L04_00432258_07(&v[4], 105000.0f, obj, color, one, -1, 1, 2, 0, 0xC0);
    }
}
