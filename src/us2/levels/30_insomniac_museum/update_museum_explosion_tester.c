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
extern char g_str_tweak_toggle_label[];
extern char g_str_tweak_value_label_a[];
extern char g_str_tweak_value_label_b[];
extern char g_str_tweak_value_label_c[];
extern char g_str_tweak_value_label_d[];
extern char g_str_tweak_value_label_e[];
extern char g_str_tweak_color_label_a[];
extern char g_str_tweak_color_label_b[];
extern char g_str_tweak_color_label_c[];
extern char g_str_tweak_flag_label_a[];
extern char g_str_tweak_flag_label_b[];
extern char g_str_tweak_flag_label_c[];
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
        if (flag_set_first_pending(moby)) {
            vars->child_2C = museum_tweak_menu_spawn(moby);
            MuseumTweakMenuAddItem(vars->child_2C, &vars->unk_04, g_str_tweak_toggle_label, 1, 0, 1);
            MuseumTweakMenuAddItem(vars->child_2C, &vars->unk_0C, g_str_tweak_value_label_a, 0, 0, 50);
            MuseumTweakMenuAddItem(vars->child_2C, &vars->unk_10, g_str_tweak_value_label_b, 0, 0, 50);
            MuseumTweakMenuAddItem(vars->child_2C, &vars->unk_14, g_str_tweak_value_label_c, 0, 0, 50);
            MuseumTweakMenuAddItem(vars->child_2C, &vars->unk_18, g_str_tweak_value_label_d, 0, 0, 50);
            MuseumTweakMenuAddItem(vars->child_2C, &vars->unk_1C, g_str_tweak_value_label_e, 0, 0, 50);
            MuseumTweakMenuAddItem(vars->child_2C, &vars->unk_20, g_str_tweak_color_label_a, 0, 0, 255);
            MuseumTweakMenuAddItem(vars->child_2C, &vars->unk_24, g_str_tweak_color_label_b, 0, 0, 255);
            MuseumTweakMenuAddItem(vars->child_2C, &vars->unk_28, g_str_tweak_color_label_c, 0, 0, 255);
            MuseumTweakMenuAddItem(vars->child_2C, &vars->sound, g_str_tweak_flag_label_a, 0, 0, 1);
            MuseumTweakMenuAddItem(vars->child_2C, &vars->unk_34, g_str_tweak_flag_label_b, 0, 0, 1);
            MuseumTweakMenuAddItem(vars->child_2C, &vars->shake, g_str_tweak_flag_label_c, 0, 0, 1);

        }
        ForceClaimNotice(1, 0, 1);
        menu = (char *)vars->child_2C;
        if (!menu || menu->oclass != MOBY_CLASS_MUSEUM_TWEAK_MENU || menu->state == MOBY_FREE || menu->state == MOBY_DELETED) {
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    if (moby->position[3] >= 45.0f) {
        int color;
        moby->position[3] = 0;
        color = (vars->unk_28 << 16) | (vars->unk_24 << 8) | vars->unk_20;
        vars->child_00 = museum_explosion_spawn(moby->position, vars->unk_04, vars->shake, vars->unk_0C, vars->unk_10, vars->unk_14, vars->unk_18, vars->unk_1C, vars->sound, vars->unk_34, vars->unk_38, color);
    }
    moby->position[3] += 1.0f;
}
