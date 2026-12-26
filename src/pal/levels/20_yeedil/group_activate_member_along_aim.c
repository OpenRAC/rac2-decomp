#include "names.h"
/* func_PAL_L20_00449750, the PAL copy of func_L20_00443CF0: the same C with the callees are PAL's
   func_PAL_L20_004495C0 and func_PAL_L20_00445B90. */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct YeedilGroupActivateVars {
    /* 0x00 */ u8 pad_00[0x21C];
    /* 0x21C */ s32 group;
} YeedilGroupActivateVars;

typedef int TI128 __attribute__((mode(TI)));

extern void yeedil_boss_compute_shot_launch_pal(char *, char *, char *, float *);
extern u8 *ActivateGroupMemberAt_pal(int, const float *, const float *, float);

/* Finds the group member to activate along the enemy aim and returns it. (PAL) */
u8 *group_activate_member_along_aim_pal(Moby *moby) {
    YeedilGroupActivateVars *state = moby->pvars;
    TI128 origin;
    TI128 direction;
    float spread;

    spread = 1.0471977f;
    yeedil_boss_compute_shot_launch_pal(moby, (char *)&origin, (char *)&direction, &spread);
    return ActivateGroupMemberAt_pal(state->group, (float *)&origin, (float *)&direction, spread);
}
