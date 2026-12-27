#include "include_asm.h"
#include "names.h"

typedef signed int s32;
extern void module_l00_call_handler(void);
extern s32 g_effect_pool_total __attribute__((sda));
extern s32 g_effect_pool_counts[3] __attribute__((sda));
extern s32 g_effect_pools[3][60];
extern s32 g_effect_pool_total __attribute__((sda));
extern s32 g_effect_pool_counts[3] __attribute__((sda));
extern s32 g_effect_pools[3][60];

/* Calls the measured shared helper and reports success. */
s32 mothership_call_helper_return_true_us2(void) {
    module_l00_call_handler();
    return 1;
}
