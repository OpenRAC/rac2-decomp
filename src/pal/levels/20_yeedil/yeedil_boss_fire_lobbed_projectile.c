#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
/* yeedil_boss_fire_lobbed_projectile_pal (1 place), the PAL copy of yeedil_boss_fire_lobbed_projectile with 50 Hz values: the
   per-frame scale 1/6 becomes 1/5 (0x3E4CCCCE, one ulp above 0.2f, written 0.20000002f), the
   drop -1/30 becomes -1/25, the spread 90/180 becomes 75/150 and the projectile's 180 and 600
   frames become 150 and 500. -O2 -G0 -ffunction-sections -frac2-hazard-labels, as v1.01's. */
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/yeedil_boss.h"

extern void yeedil_boss_compute_shot_launch_pal(char *, char *, char *, float *);
extern char *part_create_interpolated_emitter(int, int, void *, void *, void *, int, int, int);

/* Clamps the aim angle's magnitude into [pi/6, pi/4], keeping its sign, then
   launches a projectile along the rotated, flattened offset.  Retail's
   constants are 0x3F490FDC and 0x3F060A93, one ulp above the nearest floats
   to pi/4 and pi/6, so they are written 0.78539825f and 0.52359885f. */
char *yeedil_boss_fire_lobbed_projectile_pal(Moby *moby)
{
    YeedilBossVars *state = moby->pvars;
    float pos[4];
    float vel[4];
    float target_dir[4];
    float aim_angle;
    float angle;

    aim_angle = DEG(45);
    yeedil_boss_compute_shot_launch_pal(moby, (char *)pos, (char *)vel, &aim_angle);
    pos[2] = pos[2] + 1.0f;
    if (aim_angle < 0.0f) {
        if (aim_angle > -DEG(30))
            aim_angle = -DEG(30);
        else if (aim_angle < -DEG(45))
            aim_angle = -DEG(45);
    } else {
        if (aim_angle > DEG(45))
            aim_angle = DEG(45);
        else if (aim_angle < DEG(30))
            aim_angle = DEG(30);
    }
    angle = FastAddRotations(aim_angle, moby->rot[2]);
    vel[0] = FastCos(angle) * PAL_SPEED(PER_SEC(10));
    vel[1] = FastSin(angle) * PAL_SPEED(PER_SEC(10));
    vel[2] = -0.04f;
    if (math_random_int_below(2) != 0) {
        FastVecScale(target_dir, vel, 75.0f);
    } else {
        FastVecScale(target_dir, vel, math_random_float_range(0.4f, 0.6f) * 150.0f);
    }
    FastVecAdd(target_dir, target_dir, pos);
    FastVecSub(target_dir, g_hero.motion.pos, target_dir);
    target_dir[2] = 0.0f;
    vec_scale_to_length(target_dir, target_dir, PAL_SPEED(PER_SEC(10)));
    return part_create_interpolated_emitter((int)moby, 0, pos, vel, target_dir, 0x96, 0x1F4, state->info.attack_damage[1]);
}
