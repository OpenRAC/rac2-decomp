#include "common.h"
#include "units.h"
/* group_activate_member_along_aim_pal, the PAL copy of group_activate_member_along_aim: the same C with the callees are PAL's
   yeedil_boss_compute_shot_launch_pal and ActivateGroupMemberAt_pal. */
#include "pvars/yeedil_boss.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern void yeedil_boss_compute_shot_launch_pal(char *, char *, char *, float *);
extern u8 *ActivateGroupMemberAt_pal(int, const float *, const float *, float);

/* Finds the group member to activate along the enemy aim and returns it. (PAL) */
u8 *group_activate_member_along_aim_pal(Moby *moby) {
    YeedilBossVars *state = moby->pvars;
    VecQuad origin;
    VecQuad direction;
    float spread;

    spread = DEG(60);
    yeedil_boss_compute_shot_launch_pal(moby, (char *)&origin, (char *)&direction, &spread);
    return ActivateGroupMemberAt_pal(state->group_21C, (float *)&origin, (float *)&direction, spread);
}
