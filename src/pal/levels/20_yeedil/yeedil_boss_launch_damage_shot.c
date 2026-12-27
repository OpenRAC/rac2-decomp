#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "pvars/yeedil_boss.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"

/* yeedil_boss_launch_damage_shot_pal, the PAL copy of yeedil_boss_launch_damage_shot: the same C, where the 1/60 step
 * becomes 0.02, the integer argument takes the 50 Hz scale and the created child is returned. */

extern float g_yeedil_shot_speed __attribute__((sda));

extern int g_yeedil_shot_homing_param __attribute__((sda));

extern void yeedil_boss_compute_shot_launch_pal(char *, char *, char *, float *);

extern char *homing_shot_spawn_l20_pal(char *, char *, char *, char *, int, float, int);


/* Launches a damaging shot from the enemy muzzle, scaled by its speed and damage settings. (PAL: 50 Hz timings) */
char *yeedil_boss_launch_damage_shot_pal(Moby *moby) {
    YeedilBossVars *state = moby->pvars;
    VecQuad launchPos;
    VecQuad launchVelocity;
    float aimAngle;

    aimAngle = DEG(45);
    yeedil_boss_compute_shot_launch_pal(moby, (char *)&launchPos, (char *)&launchVelocity, (float *)&aimAngle);
    vec_scale_to_length((char *)&launchVelocity, (char *)&launchVelocity, g_yeedil_shot_speed * PAL_SPEED(PER_SEC(1)));
    return homing_shot_spawn_l20_pal(moby, (char *)&launchPos, (char *)&launchVelocity, state->aim.position, PAL_FRAMES(g_yeedil_shot_homing_param),
                                 (float)state->info.attack_damage[0], (s32)state->wall_path);
}
