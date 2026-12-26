#include "common.h"
#include "pvars/in.h"
#include "pvars/in_spark.h"
#include "structs/moby.h"

extern double g_fade_in_param_c __attribute__((sda));
extern double g_fade_in_param_b __attribute__((sda));
extern double g_fade_in_param_a __attribute__((sda));
extern double g_fade_in_spark_param_c __attribute__((sda));
extern double g_fade_in_spark_param_b __attribute__((sda));
extern double g_fade_in_spark_param_a __attribute__((sda));

extern void func_3248E0(unsigned char *, int, int);
extern int func_326C70(unsigned char *, int, int);
extern void func_31A718(unsigned char *);
extern void func_333240(void *, void *, void *, void *, int, int, int, int, int, int, int);
extern void func_3F8C68(void *, int, int, int, int, int, int, int, float, float, int, int, int, int);

/* Updates a simple object that waits, then fades in and out while it is active. */
void fade_in_update(Moby *a0) {
    InVars *s1 = a0->pvars;

    switch (a0->state) {
    case 0:
        func_3248E0(a0, 1, -1);
        break;
    case 1:
        if (func_326C70(a0, 0x04010000, 0) != 0 && s1->unk_00 == 0)
            func_3248E0(a0, 2, -1);
        a0->hit_slot = MOBY_NO_HIT;
        break;
    case 2:
        func_333240(a0, &g_fade_in_param_a, &g_fade_in_param_b, &g_fade_in_param_c, 0xFFFF, 0, -1, 0,
                    0xFFFF, 0xFF, 0);
        func_31A718(a0);
        break;
    }
}

/* Updates a simple object like the one before it, and also throws sparks while it is active. */
void fade_in_spark_update(Moby *a0) {
    InSparkVars *s1 = a0->pvars;

    switch (a0->state) {
    case 0:
        func_3248E0(a0, 1, -1);
        break;
    case 1:
        if (func_326C70(a0, 0x04010000, 0) != 0 && s1->unk_00 == 0)
            func_3248E0(a0, 2, -1);
        a0->hit_slot = MOBY_NO_HIT;
        break;
    case 2:
        func_333240(a0, &g_fade_in_spark_param_a, &g_fade_in_spark_param_b, &g_fade_in_spark_param_c, 0xFFFF, 0, -1, 0,
                    0xFFFF, 0xFF, 0);
        func_3F8C68(a0->position, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 0.3f, 20.0f, 1, 1, 0, 0);
        func_31A718(a0);
        break;
    }
}
