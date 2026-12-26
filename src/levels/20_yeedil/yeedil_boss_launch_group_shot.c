#include "common.h"
#include "structs/moby.h"
#include "pvars/yeedil_boss.h"
#include "structs/vector.h"


extern float g_yeedil_shot_speed __attribute__((sda));

extern int g_yeedil_shot_homing_param __attribute__((sda));

extern void yeedil_boss_compute_shot_launch(char *, char *, char *, float *);

extern char *homing_l20_shot_spawn(char *, char *, char *, char *, int, float, int);

extern void vec_scale_to_length(char *, char *, float);

extern char *turret_spawn_from_group(char *, int, VecQuad *, VecQuad *);

/* Launches the group shot from the enemy muzzle toward the hero. */
char *yeedil_boss_launch_group_shot(Moby *moby) {
    VecQuad launchPos;
    VecQuad launchVelocity;
    VecQuad *pa = &launchPos;
    VecQuad *pb = &launchVelocity;
    YeedilBossVars *state;
    float aimAngle;

    aimAngle = 0.78539824f;
    state = moby->pvars;
    yeedil_boss_compute_shot_launch(moby, (char *)pa, (char *)pb, &aimAngle);
    return turret_spawn_from_group(moby, state->group_index, pa, pb);
}

/* Launches a damaging shot from the enemy muzzle, scaled by its speed and damage settings. */
void yeedil_boss_launch_damage_shot(Moby *moby) {
    YeedilBossVars *state = moby->pvars;
    VecQuad launchPos;
    VecQuad launchVelocity;
    float aimAngle;

    aimAngle = 0.78539824f;
    yeedil_boss_compute_shot_launch(moby, (char *)&launchPos, (char *)&launchVelocity, (float *)&aimAngle);
    vec_scale_to_length((char *)&launchVelocity, (char *)&launchVelocity, g_yeedil_shot_speed * 0.0166666675f);
    homing_l20_shot_spawn(moby, (char *)&launchPos, (char *)&launchVelocity, state->aim.position, g_yeedil_shot_homing_param,
                      (float)state->info.attack_damage[0], (int)state->wall_path);
}
