#include "common.h"
#include "moby_classes.h"
#include "structs/pad.h"
#include "structs/moby.h"
#include "pvars/museum_explosion_tester.h"
#include "structs/hero.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/moby.h"


extern char *museum_tweak_menu_spawn(void *);
extern void MuseumTweakMenuAddItem(void *, void *, void *, int, int, int);
extern char g_str_tweak_scale[];
extern char g_str_tweak_moon_rocks[];
extern char g_str_tweak_silvers[];
extern char g_str_tweak_molten_rocks[];
extern char g_str_tweak_clouds[];
extern char g_str_tweak_lines[];
extern char g_str_tweak_red[];
extern char g_str_tweak_green[];
extern char g_str_tweak_blue[];
extern char g_str_tweak_distortion[];
extern char g_str_tweak_shell[];
extern char g_str_tweak_shake_camera[];
char *museum_explosion_spawn(void *, float, int, int, int, int, int, int, int, int, int, int);


/* Updates the explosion tester: opens the tuning menu on a button press and spawns a test explosion every 45 frames. */
void UpdateMuseumExplosionTester_us2(Moby *moby) {
    MuseumExplosionTesterVars *vars = moby->pvars;
    Moby *menu;
    long buttons;
    switch (moby->state) {
    case 0:
        moby->position[3] = 0;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (vars->cuboid_index != -1 && IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index)) {
            ForceClaimNotice(1, 0x1338, 1);
            buttons = ((PadDwords *)&g_pad_state)->held_pressed.l;
            buttons &= 3;
            if (buttons == 3) moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (moby_enters_state(moby)) {
            vars->menu = museum_tweak_menu_spawn(moby);
            MuseumTweakMenuAddItem(vars->menu, &vars->scale, g_str_tweak_scale, 1, 0, 1);
            MuseumTweakMenuAddItem(vars->menu, &vars->moon_rocks, g_str_tweak_moon_rocks, 0, 0, 50);
            MuseumTweakMenuAddItem(vars->menu, &vars->silvers, g_str_tweak_silvers, 0, 0, 50);
            MuseumTweakMenuAddItem(vars->menu, &vars->molten_rocks, g_str_tweak_molten_rocks, 0, 0, 50);
            MuseumTweakMenuAddItem(vars->menu, &vars->clouds, g_str_tweak_clouds, 0, 0, 50);
            MuseumTweakMenuAddItem(vars->menu, &vars->lines, g_str_tweak_lines, 0, 0, 50);
            MuseumTweakMenuAddItem(vars->menu, &vars->red, g_str_tweak_red, 0, 0, 255);
            MuseumTweakMenuAddItem(vars->menu, &vars->green, g_str_tweak_green, 0, 0, 255);
            MuseumTweakMenuAddItem(vars->menu, &vars->blue, g_str_tweak_blue, 0, 0, 255);
            MuseumTweakMenuAddItem(vars->menu, &vars->has_distortion, g_str_tweak_distortion, 0, 0, 1);
            MuseumTweakMenuAddItem(vars->menu, &vars->has_shell, g_str_tweak_shell, 0, 0, 1);
            MuseumTweakMenuAddItem(vars->menu, &vars->shake_camera, g_str_tweak_shake_camera, 0, 0, 1);

        }
        ForceClaimNotice(1, 0, 1);
        menu = (char *)vars->menu;
        if (!menu || menu->oclass != MOBY_CLASS_MUSEUM_TWEAK_MENU || menu->state == MOBY_FREE || menu->state == MOBY_DELETED) {
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    if (moby->position[3] >= 45.0f) {
        int color;
        moby->position[3] = 0;
        color = (vars->blue << 16) | (vars->green << 8) | vars->red;
        vars->explosion = museum_explosion_spawn(moby->position, vars->scale, vars->shake_camera, vars->moon_rocks, vars->silvers, vars->molten_rocks, vars->clouds, vars->lines, vars->has_distortion, vars->has_shell, vars->unk_38, color);
    }
    moby->position[3] += 1.0f;
}
