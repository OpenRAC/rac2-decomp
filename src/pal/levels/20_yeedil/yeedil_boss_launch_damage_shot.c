#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct YeedilBossPalVars {
    /* 0x00 */ u8 pad_00[0x35];
    /* 0x35 */ u8 unk_35;
    /* 0x36 */ u8 pad_36[0x1DA];
    /* 0x210 */ s32 unk_210;
} YeedilBossPalVars;

/* func_PAL_L20_00449B08, the PAL copy of func_L20_00444088: the same C, where the 1/60 step
 * becomes 0.02, the integer argument takes the 50 Hz scale and the created child is returned. */

typedef int TI128 __attribute__((mode(TI)));

extern float g_yeedil_shot_speed __attribute__((sda));

extern int g_yeedil_shot_homing_param __attribute__((sda));

extern void yeedil_boss_compute_shot_launch_pal(char *, char *, char *, float *);

extern char *homing_l20_shot_spawn_pal(char *, char *, char *, char *, int, float, int);

extern void vec_scale_to_length(char *, char *, float);

/* Launches a damaging shot from the enemy muzzle, scaled by its speed and damage settings. (PAL: 50 Hz timings) */
char *yeedil_boss_launch_damage_shot_pal(Moby *moby) {
    YeedilBossPalVars *state = moby->pvars;
    TI128 position;
    TI128 velocity;
    float aim_angle;

    aim_angle = 0.78539824f;
    yeedil_boss_compute_shot_launch_pal(moby, (char *)&position, (char *)&velocity, (float *)&aim_angle);
    vec_scale_to_length((char *)&velocity, (char *)&velocity, g_yeedil_shot_speed * 0.020000001f);
    return homing_l20_shot_spawn_pal(moby, (char *)&position, (char *)&velocity, (char *)state + 0x1F0, (g_yeedil_shot_homing_param * 5 + 2) / 6,
                                 (float)state->unk_35, state->unk_210);
}
