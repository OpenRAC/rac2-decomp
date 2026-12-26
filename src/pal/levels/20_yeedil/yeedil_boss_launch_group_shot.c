#include "common.h"
#include "structs/moby.h"
#include "pvars/yeedil_boss.h"

typedef int TI128 __attribute__((mode(TI)));
extern void yeedil_boss_compute_shot_launch_pal(char *, char *, char *, float *);
extern char *turret_spawn_from_group_pal(char *, int, TI128 *, TI128 *);

/* Launches the group shot from the enemy muzzle toward the hero. (PAL) */
char *yeedil_boss_launch_group_shot_pal(Moby *moby) {
    TI128 launch_pos;
    TI128 launch_velocity;
    TI128 *pa = &launch_pos;
    TI128 *pb = &launch_velocity;
    YeedilBossVars *state;
    float aim_angle;

    aim_angle = 0.78539824f;
    state = moby->pvars;
    yeedil_boss_compute_shot_launch_pal(moby, (char *)pa, (char *)pb, &aim_angle);
    return turret_spawn_from_group_pal(moby, state->group_index, pa, pb);
}
