#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "pvars/yeedil_boss.h"
#include "structs/vector.h"

extern void yeedil_boss_compute_shot_launch_pal(char *, char *, char *, float *);
extern char *turret_spawn_from_group_pal(char *, int, VecQuad *, VecQuad *);

/* Launches the group shot from the enemy muzzle toward the hero. (PAL) */
char *yeedil_boss_launch_group_shot_pal(Moby *moby) {
    VecQuad launchPos;
    VecQuad launchVelocity;
    VecQuad *pa = &launchPos;
    VecQuad *pb = &launchVelocity;
    YeedilBossVars *state;
    float aimAngle;

    aimAngle = DEG(45);
    state = moby->pvars;
    yeedil_boss_compute_shot_launch_pal(moby, (char *)pa, (char *)pb, &aimAngle);
    return turret_spawn_from_group_pal(moby, state->group_index, pa, pb);
}
