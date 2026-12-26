#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdateMuseumParticleTesterVars {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s32 start_size;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 life;
    /* 0x28 */ s32 color;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 end_alpha;
    /* 0x38 */ s32 position_w;
    /* 0x3C */ void *child;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 cuboid_index;
} UpdateMuseumParticleTesterVars;

extern char *museum_tweak_menu_spawn(void *);
extern void MuseumTweakMenuAddItem(void *, void *, void *, int, int, int);
extern long g_pad_pressed_flags;
extern int math_random_int_range(int, int);
extern void moby_set_state(void *, int, int);
extern int IsPointInCuboid(void *, int);
extern int ForceClaimNotice(int, int, int);
extern int flag_set_first_pending(void *);
extern unsigned char *part_spawn_gravity_fade(void *, void *, int, int, int, int, int, float, float, float, int);
extern unsigned char *g_particle_l30_texture_table[];
extern char g_str_effect_pos_x[];
extern char g_str_effect_pos_y[];
extern char g_str_effect_pos_z[];
extern char g_str_effect_scale[];
extern char g_str_effect_color_red[];
extern char g_str_effect_color_green[];
extern char g_str_effect_color_blue[];
extern char g_str_effect_offset[];
extern char g_str_effect_alpha_a[];
extern char g_str_effect_alpha_b[];
extern char g_str_effect_size_a[];
extern char g_str_effect_size_b[];
extern char g_str_effect_gravity[];
extern char g_str_effect_particle_type[];
extern char g_str_effect_particle_frame[];
extern char g_str_effect_angle_a[];
extern char g_str_effect_angle_b[];
typedef struct { char pad[0x4c]; short minimum, maximum; } MuseumParticleBounds;

/* func_PAL_L30_0041DB3C, the PAL copy of func_L30_004186B0: the same C, where the third argument is scaled to 50 Hz
   and the colour is computed in a local before the call, so its first two loads come before the division. */
/* Updates a museum particle test spot: it opens a tweak menu for the particle settings and spawns a particle at random intervals (PAL version). */
void UpdateMuseumParticleTester_pal(Moby *obj) {
    UpdateMuseumParticleTesterVars *vars = obj->pvars;
    MuseumParticleBounds *bounds = (MuseumParticleBounds *)vars;
    unsigned char *particle;
    int color;

    switch ((unsigned char)(s8)obj->state) {
    case 0:
        if (bounds->maximum < 0) bounds->maximum = 0;
        if (bounds->minimum > bounds->maximum) bounds->minimum = bounds->maximum;
        else if (bounds->minimum < 0) bounds->minimum = 0;
        vars->unk_0C = math_random_int_range(bounds->minimum, bounds->maximum);
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        if (vars->cuboid_index != -1 && IsPointInCuboid(&g_hero.motion, vars->cuboid_index)) {
            ForceClaimNotice(1, 0x1338, 1);
            if ((g_pad_pressed_flags & 3) == 3) moby_set_state(obj, 2, -1);
        }
        break;
    case 2:
        if (flag_set_first_pending(obj)) {
            vars->child = museum_tweak_menu_spawn(obj);
            MuseumTweakMenuAddItem(vars->child, (char *)vars + 0x00, g_str_effect_pos_x, 1, -1000, 1000);
            MuseumTweakMenuAddItem(vars->child, (char *)vars + 0x04, g_str_effect_pos_y, 1, -1000, 1000);
            MuseumTweakMenuAddItem(vars->child, (char *)vars + 0x08, g_str_effect_pos_z, 1, -1000, 1000);
            MuseumTweakMenuAddItem(vars->child, &vars->start_size, g_str_effect_scale, 0, 1, 1000);
            MuseumTweakMenuAddItem(vars->child, &vars->unk_14, g_str_effect_color_red, 0, 0, 255);
            MuseumTweakMenuAddItem(vars->child, &vars->unk_18, g_str_effect_color_green, 0, 0, 255);
            MuseumTweakMenuAddItem(vars->child, &vars->unk_1C, g_str_effect_color_blue, 0, 0, 255);
            MuseumTweakMenuAddItem(vars->child, &vars->unk_20, g_str_effect_offset, 0, -1000, 1000);
            MuseumTweakMenuAddItem(vars->child, &vars->life, g_str_effect_alpha_a, 0, 0, 127);
            MuseumTweakMenuAddItem(vars->child, &vars->color, g_str_effect_alpha_b, 0, 0, 127);
            MuseumTweakMenuAddItem(vars->child, &vars->unk_2C, g_str_effect_size_a, 1, 0, 1000);
            MuseumTweakMenuAddItem(vars->child, &vars->unk_30, g_str_effect_size_b, 1, 0, 1000);
            MuseumTweakMenuAddItem(vars->child, &vars->end_alpha, g_str_effect_gravity, 1, -1000, 1000);
            MuseumTweakMenuAddItem(vars->child, &vars->unk_40, g_str_effect_particle_type, 0, 0, 103);
            MuseumTweakMenuAddItem(vars->child, &vars->unk_44, g_str_effect_particle_frame, 0, 0, 20);
            MuseumTweakMenuAddItem(vars->child, (char *)vars + 0x4C, g_str_effect_angle_a, 3, 0, 1000);
            MuseumTweakMenuAddItem(vars->child, (char *)vars + 0x4E, g_str_effect_angle_b, 3, 0, 1000);
        }
        ForceClaimNotice(1, 0, 1);
        if (vars->child == 0
            || *(short *)(((char *)vars->child) + 0xAA) != 0x118A
            || (unsigned char)(((char *)vars->child))[0x20] == 0xFE
            || (unsigned char)(((char *)vars->child))[0x20] == 0xFD) {
            moby_set_state(obj, 1, -1);
        }
        break;
    }

    if ((vars->unk_0C)-- == 0.0f) {
        if (bounds->minimum > bounds->maximum) bounds->minimum = bounds->maximum;
        else if (bounds->minimum < 0) bounds->minimum = 0;
        vars->unk_0C = math_random_int_range(bounds->minimum, bounds->maximum);
        color = (vars->unk_1C << 16) | (vars->unk_18 << 8) | vars->unk_14;
        particle = part_spawn_gravity_fade(obj->position, vars, (vars->start_size * 5 + 2) / 6,
                                 color,
                                 vars->unk_20, vars->life, vars->color,
                                 vars->unk_2C * 210000.0f, vars->unk_30 * 210000.0f,
                                 vars->end_alpha, vars->position_w);
        if (particle) {
            particle[9] = 0xFF;
            particle[2] = g_particle_l30_texture_table[vars->unk_40][vars->unk_44];
        }
    }
}
