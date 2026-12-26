#include "common.h"
#include "pal_frames.h"
#include "structs/pad.h"
#include "structs/particle.h"
#include "pvars/museum_particle_tester.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/moby.h"

extern void *part_spawn_gravity_fade(void *, void *, int, unsigned int, int, int, int, float, float, float, int);

extern char *museum_tweak_menu_spawn(void *);
extern void MuseumTweakMenuAddItem(void *, void *, void *, int, int, int);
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

/* UpdateMuseumParticleTester_pal, the PAL copy of UpdateMuseumParticleTester: the same C, where the third argument is scaled to 50 Hz
   and the colour is computed in a local before the call, so its first two loads come before the division. */
/* Updates a museum particle test spot: it opens a tweak menu for the particle settings and spawns a particle at random intervals (PAL version). */
void UpdateMuseumParticleTester_pal(Moby *obj) {
    MuseumParticleTesterVars *vars = obj->pvars;
    MuseumParticleBounds *bounds = (MuseumParticleBounds *)vars;
    Particle *particle;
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
        if (vars->cuboid_index != -1 && IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index)) {
            ForceClaimNotice(1, 0x1338, 1);
            if ((((PadDwords *)&g_pad_state)->held_pressed.l & (PAD_L2 | PAD_R2)) == 3) moby_set_state(obj, 2, -1);
        }
        break;
    case 2:
        if (flag_set_first_pending(obj)) {
            vars->child = museum_tweak_menu_spawn(obj);
            MuseumTweakMenuAddItem((void *)vars->child, &vars->velocity_x, g_str_effect_pos_x, 1, -1000, 1000);
            MuseumTweakMenuAddItem((void *)vars->child, &vars->velocity_y, g_str_effect_pos_y, 1, -1000, 1000);
            MuseumTweakMenuAddItem((void *)vars->child, &vars->velocity_z, g_str_effect_pos_z, 1, -1000, 1000);
            MuseumTweakMenuAddItem((void *)vars->child, &vars->start_size, g_str_effect_scale, 0, 1, 1000);
            MuseumTweakMenuAddItem((void *)vars->child, &vars->unk_14, g_str_effect_color_red, 0, 0, 255);
            MuseumTweakMenuAddItem((void *)vars->child, &vars->unk_18, g_str_effect_color_green, 0, 0, 255);
            MuseumTweakMenuAddItem((void *)vars->child, &vars->unk_1C, g_str_effect_color_blue, 0, 0, 255);
            MuseumTweakMenuAddItem((void *)vars->child, &vars->unk_20, g_str_effect_offset, 0, -1000, 1000);
            MuseumTweakMenuAddItem((void *)vars->child, &vars->life, g_str_effect_alpha_a, 0, 0, 127);
            MuseumTweakMenuAddItem((void *)vars->child, &vars->color, g_str_effect_alpha_b, 0, 0, 127);
            MuseumTweakMenuAddItem((void *)vars->child, &vars->unk_2C, g_str_effect_size_a, 1, 0, 1000);
            MuseumTweakMenuAddItem((void *)vars->child, &vars->unk_30, g_str_effect_size_b, 1, 0, 1000);
            MuseumTweakMenuAddItem((void *)vars->child, &vars->end_alpha, g_str_effect_gravity, 1, -1000, 1000);
            MuseumTweakMenuAddItem((void *)vars->child, &vars->unk_40, g_str_effect_particle_type, 0, 0, 103);
            MuseumTweakMenuAddItem((void *)vars->child, &vars->unk_44, g_str_effect_particle_frame, 0, 0, 20);
            MuseumTweakMenuAddItem((void *)vars->child, vars->pad_4C, g_str_effect_angle_a, 3, 0, 1000);
            MuseumTweakMenuAddItem((void *)vars->child, &vars->pad_4C[2], g_str_effect_angle_b, 3, 0, 1000);
        }
        ForceClaimNotice(1, 0, 1);
        if ((void *)vars->child == 0
            || vars->child->oclass != 0x118A
            || (unsigned char)(((char *)(void *)vars->child))[0x20] == 0xFE
            || (unsigned char)(((char *)(void *)vars->child))[0x20] == 0xFD) {
            moby_set_state(obj, 1, -1);
        }
        break;
    }

    if (vars->unk_0C-- == 0.0f) {
        if (bounds->minimum > bounds->maximum) bounds->minimum = bounds->maximum;
        else if (bounds->minimum < 0) bounds->minimum = 0;
        vars->unk_0C = math_random_int_range(bounds->minimum, bounds->maximum);
        color = (vars->unk_1C << 16) | (vars->unk_18 << 8) | vars->unk_14;
        particle = part_spawn_gravity_fade(obj->position, vars, PAL_FRAMES(vars->start_size),
                                 color,
                                 vars->unk_20, vars->life, vars->color,
                                 vars->unk_2C * 210000.0f, vars->unk_30 * 210000.0f,
                                 vars->end_alpha, vars->position_w);
        if (particle) {
            particle->draw_range = 0xFF;
            particle->texture = g_particle_l30_texture_table[vars->unk_40][vars->unk_44];
        }
    }
}
