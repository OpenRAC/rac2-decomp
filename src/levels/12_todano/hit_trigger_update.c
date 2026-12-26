#include "common.h"
#include "pvars/hit_trigger.h"
#include "structs/moby.h"

extern double g_hit_trigger_param_a __attribute__((sda));
extern double g_hit_trigger_param_b __attribute__((sda));
extern double g_hit_trigger_param_c __attribute__((sda));
extern void func_3248E0(unsigned char *, int, int);
extern int func_326C70(unsigned char *, int, int);
extern void func_333240(void *, void *, void *, void *, int, int, int, int, int, int, int);
extern int g_hit_trigger_value __attribute__((sda));
extern void func_00364DF8(int, int, void *);
extern void func_00329F80(void *, int, int);
extern void func_314008(void *);

/* Moby class 4871 update. Waits for a hit, then plays its effect and sound. */
void hit_trigger_update(Moby *moby) {
    HitTriggerVars *vars = moby->pvars;

    switch (moby->state) {
    case 0:
        func_3248E0(moby, 1, -1);
        break;
    case 1:
        if (func_326C70(moby, 0x04010000, 0) != 0 && vars->stays_on == 0) {
            func_3248E0(moby, 2, -1);
            func_00364DF8(0, 0, moby);
        }
        moby->hit_slot = MOBY_NO_HIT;
        break;
    case 2:
        func_333240(moby, &g_hit_trigger_param_c, &g_hit_trigger_param_b, &g_hit_trigger_param_a, 0xFFFF, 0, g_hit_trigger_value, 0,
                    0xFFFF, 0xFF, 0);
        func_00329F80(moby, 0x1308, 0);
        func_314008(moby);
        break;
    }
}
