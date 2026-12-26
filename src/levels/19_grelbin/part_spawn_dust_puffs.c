#include "common.h"
#include "pvars/rise_slam.h"
#include "structs/moby.h"

extern float math_random_float_range(float, float);
extern u8 g_particle_effect_template[] MACRO_ADDR;
extern void moby_pick_random_point_around(void *, void *);
extern int math_random_int_range(int, int);
extern int FastTweenColor(int, int, float);
extern char *part_spawn_size_changing(void *, void *, int, int, int, int, int, float, float, float, int);

/* Makes puffs of dust around the object as its dust counter fills up. */
void part_spawn_dust_puffs(Moby *moby)
{
    float pos[4] __attribute__((aligned(16)));
    float vel[4] __attribute__((aligned(16)));
    RiseSlamVars *vars = moby->pvars;
    int color, alpha, life, type;
    float scale, size;

    while (vars->burst_amount > 1.0f) {
        vars->burst_amount -= 1.0f;
        qcopy(vel, g_particle_effect_template);
        moby_pick_random_point_around(moby, pos);
        if (moby->state == 3 && math_random_int_range(0, 1))
            pos[2] = vars->effect_z;
        else
            vel[2] = *(f32 *)&vars->velocity * 0.5f;
        pos[2] += 6.0f;
        color = FastTweenColor((s32)vars->color_start, (s32)vars->color_end,
                              math_random_float_range(0.0f, 1.0f));
        alpha = color >> 24;
        life = math_random_int_range(vars->burst_life / 2, vars->burst_life);
        color &= 0xFFFFFF;
        type = math_random_int_range(0, vars->last_kind);
        scale = math_random_float_range(0.5f, 1.0f) * vars->spread;
        size = math_random_float_range(0.7f, 1.0f);
        part_spawn_size_changing(pos, vel, life, color, type, alpha, 0, scale,
                      vars->spread * size, 0.0033333334f,
                      vars->burst_kinds);
    }
}
