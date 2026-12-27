#include "common.h"
#include "pal_frames.h"
#include "moby_classes.h"
#include "structs/pad.h"
#include "structs/particle.h"
#include "pvars/museum_particle_tester.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/particles.h"

extern char *museum_tweak_menu_spawn(void *);
extern void MuseumTweakMenuAddItem(void *, void *, void *, int, int, int);
extern unsigned char *g_particle_texture_table_l30[];
extern char g_str_effect_velocity_x[];
extern char g_str_effect_velocity_y[];
extern char g_str_effect_velocity_z[];
extern char g_str_effect_lifespan[];
extern char g_str_effect_color_red[];
extern char g_str_effect_color_green[];
extern char g_str_effect_color_blue[];
extern char g_str_effect_rotation_speed[];
extern char g_str_effect_start_alpha[];
extern char g_str_effect_end_alpha[];
extern char g_str_effect_start_scale[];
extern char g_str_effect_end_scale[];
extern char g_str_effect_gravity[];
extern char g_str_effect_texture_1[];
extern char g_str_effect_texture_2[];
extern char g_str_effect_min_spawn_time[];
extern char g_str_effect_max_spawn_time[];
typedef struct { char pad[0x4c]; short minimum, maximum; } MuseumParticleBounds;

/* UpdateMuseumParticleTester_pal, the PAL copy of UpdateMuseumParticleTester: the same C, where the third argument is scaled to 50 Hz
   and the colour is computed in a local before the call, so its first two loads come before the division. */
/* Updates a museum particle test spot: it opens a tweak menu for the particle settings and spawns a particle at random intervals (PAL version). */
void UpdateMuseumParticleTester_pal(Moby *moby) {
    MuseumParticleTesterVars *vars = moby->pvars;
    MuseumParticleBounds *bounds = (MuseumParticleBounds *)vars;
    Particle *particle;
    int color;

    switch ((unsigned char)(s8)moby->state) {
    case 0:
        if (bounds->maximum < 0) bounds->maximum = 0;
        if (bounds->minimum > bounds->maximum) bounds->minimum = bounds->maximum;
        else if (bounds->minimum < 0) bounds->minimum = 0;
        vars->spawn_timer = math_random_int_range(bounds->minimum, bounds->maximum);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (vars->cuboid_index != -1 && IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index)) {
            ForceClaimNotice(1, 0x1338, 1);
            if ((((PadDwords *)&g_pad_state)->held_pressed.l & (PAD_L2 | PAD_R2)) == 3) moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (moby_enters_state(moby)) {
            vars->child = museum_tweak_menu_spawn(moby);
            MuseumTweakMenuAddItem(vars->child, &vars->velocity_x, g_str_effect_velocity_x, 1, -1000, 1000);
            MuseumTweakMenuAddItem(vars->child, &vars->velocity_y, g_str_effect_velocity_y, 1, -1000, 1000);
            MuseumTweakMenuAddItem(vars->child, &vars->velocity_z, g_str_effect_velocity_z, 1, -1000, 1000);
            MuseumTweakMenuAddItem(vars->child, &vars->lifespan, g_str_effect_lifespan, 0, 1, 1000);
            MuseumTweakMenuAddItem(vars->child, &vars->red, g_str_effect_color_red, 0, 0, 255);
            MuseumTweakMenuAddItem(vars->child, &vars->green, g_str_effect_color_green, 0, 0, 255);
            MuseumTweakMenuAddItem(vars->child, &vars->blue, g_str_effect_color_blue, 0, 0, 255);
            MuseumTweakMenuAddItem(vars->child, &vars->rotation_speed, g_str_effect_rotation_speed, 0, -1000, 1000);
            MuseumTweakMenuAddItem(vars->child, &vars->start_alpha, g_str_effect_start_alpha, 0, 0, 127);
            MuseumTweakMenuAddItem(vars->child, &vars->end_alpha, g_str_effect_end_alpha, 0, 0, 127);
            MuseumTweakMenuAddItem(vars->child, &vars->start_scale, g_str_effect_start_scale, 1, 0, 1000);
            MuseumTweakMenuAddItem(vars->child, &vars->end_scale, g_str_effect_end_scale, 1, 0, 1000);
            MuseumTweakMenuAddItem(vars->child, &vars->gravity, g_str_effect_gravity, 1, -1000, 1000);
            MuseumTweakMenuAddItem(vars->child, &vars->texture_set, g_str_effect_texture_1, 0, 0, 103);
            MuseumTweakMenuAddItem(vars->child, &vars->texture_index, g_str_effect_texture_2, 0, 0, 20);
            MuseumTweakMenuAddItem(vars->child, &vars->min_spawn_time, g_str_effect_min_spawn_time, 3, 0, 1000);
            MuseumTweakMenuAddItem(vars->child, &vars->max_spawn_time, g_str_effect_max_spawn_time, 3, 0, 1000);
        }
        ForceClaimNotice(1, 0, 1);
        if ((void *)vars->child == 0
            || vars->child->oclass != MOBY_CLASS_MUSEUM_TWEAK_MENU
            || (unsigned char)(((char *)vars->child))[0x20] == 0xFE
            || (unsigned char)(((char *)vars->child))[0x20] == 0xFD) {
            moby_set_state(moby, 1, -1);
        }
        break;
    }

    if (vars->spawn_timer-- == 0.0f) {
        if (bounds->minimum > bounds->maximum) bounds->minimum = bounds->maximum;
        else if (bounds->minimum < 0) bounds->minimum = 0;
        vars->spawn_timer = math_random_int_range(bounds->minimum, bounds->maximum);
        color = (vars->blue << 16) | (vars->green << 8) | vars->red;
        particle = part_spawn_gravity_fade(moby->position, vars, PAL_FRAMES(vars->lifespan),
                                 color,
                                 vars->rotation_speed, vars->start_alpha, vars->end_alpha,
                                 vars->start_scale * 210000.0f, vars->end_scale * 210000.0f,
                                 vars->gravity, vars->position_w);
        if (particle) {
            particle->draw_range = 0xFF;
            particle->texture = g_particle_texture_table_l30[vars->texture_set][vars->texture_index];
        }
    }
}
