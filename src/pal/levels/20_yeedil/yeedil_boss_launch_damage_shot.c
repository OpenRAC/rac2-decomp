#include "common.h"
#include "pvars/yeedil_boss.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* func_PAL_L20_00449B08, the PAL copy of func_L20_00444088: the same C, where the 1/60 step
 * becomes 0.02, the integer argument takes the 50 Hz scale and the created child is returned. */

extern float g_yeedil_shot_speed __attribute__((sda));

extern int g_yeedil_shot_homing_param __attribute__((sda));

extern void yeedil_boss_compute_shot_launch_pal(char *, char *, char *, float *);

extern char *homing_l20_shot_spawn_pal(char *, char *, char *, char *, int, float, int);

extern void vec_scale_to_length(char *, char *, float);

/* Launches a damaging shot from the enemy muzzle, scaled by its speed and damage settings. (PAL: 50 Hz timings) */
char *yeedil_boss_launch_damage_shot_pal(Moby *moby) {
    YeedilBossVars *state = moby->pvars;
    VecQuad position;
    VecQuad velocity;
    float aim_angle;

    aim_angle = 0.78539824f;
    yeedil_boss_compute_shot_launch_pal(moby, (char *)&position, (char *)&velocity, (float *)&aim_angle);
    vec_scale_to_length((char *)&velocity, (char *)&velocity, g_yeedil_shot_speed * 0.020000001f);
    return homing_l20_shot_spawn_pal(moby, (char *)&position, (char *)&velocity, state->aim.position, (g_yeedil_shot_homing_param * 5 + 2) / 6,
                                 (float)state->info.attack_damage[0], (s32)state->wall_path);
}
