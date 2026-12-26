#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct GrelbinPartSpawnVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ u8 pad_08[0x4];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u8 pad_10[0x14];
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ u8 pad_28[0x4];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
} GrelbinPartSpawnVars;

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
    GrelbinPartSpawnVars *vars = moby->pvars;
    int color, alpha, life, type;
    float scale, size;

    while (vars->unk_24 > 1.0f) {
        vars->unk_24 -= 1.0f;
        qcopy(vel, g_particle_effect_template);
        moby_pick_random_point_around(moby, pos);
        if (moby->state == 3 && math_random_int_range(0, 1))
            pos[2] = vars->unk_04;
        else
            vel[2] = vars->unk_0C * 0.5f;
        pos[2] += 6.0f;
        color = FastTweenColor(vars->unk_38, vars->unk_34,
                              math_random_float_range(0.0f, 1.0f));
        alpha = color >> 24;
        life = math_random_int_range(vars->unk_40 / 2, vars->unk_40);
        color &= 0xFFFFFF;
        type = math_random_int_range(0, vars->unk_3C);
        scale = math_random_float_range(0.5f, 1.0f) * vars->unk_30;
        size = math_random_float_range(0.7f, 1.0f);
        part_spawn_size_changing(pos, vel, life, color, type, alpha, 0, scale,
                      vars->unk_30 * size, 0.0033333334f,
                      vars->unk_2C);
    }
}
