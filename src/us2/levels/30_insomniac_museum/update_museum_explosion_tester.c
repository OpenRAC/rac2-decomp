#include "common.h"
#include "structs/moby.h"
#include "pvars/museum_explosion_tester.h"
#include "structs/hero.h"



extern int IsPointInCuboid(void *, int);
extern int ForceClaimNotice(int, int, int);
extern void moby_set_state(void *, int, int);
extern int flag_set_first_pending(void *);
extern char *museum_tweak_menu_spawn(void *);
extern void MuseumTweakMenuAddItem(void *, void *, void *, int, int, int);
extern long g_pad_pressed_flags;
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

/* func_L30_00413528 is defined in L30_00413528.c. */

/* func_L30_004135A0 is defined in L30_004135A0-g8.c. */


/* Updates the explosion tester: opens the tuning menu on a button press and spawns a test explosion every 45 frames. */
void UpdateMuseumExplosionTester_us2(Moby *obj) {
    MuseumExplosionTesterVars *st = obj->pvars;
    char *menu;
    long buttons;
    switch (obj->state) {
    case 0:
        *(int *)&obj->position[3] = 0;
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        if (st->cuboid_index != -1 && IsPointInCuboid(&g_hero.motion, st->cuboid_index)) {
            ForceClaimNotice(1, 0x1338, 1);
            buttons = g_pad_pressed_flags;
            buttons &= 3;
            if (buttons == 3) moby_set_state(obj, 2, -1);
        }
        break;
    case 2:
        if (flag_set_first_pending(obj)) {
            st->child_2C = museum_tweak_menu_spawn(obj);
            MuseumTweakMenuAddItem((void *)st->child_2C, &st->unk_04, g_str_tweak_toggle_label, 1, 0, 1);
            MuseumTweakMenuAddItem((void *)st->child_2C, &st->unk_0C, g_str_tweak_value_label_a, 0, 0, 50);
            MuseumTweakMenuAddItem((void *)st->child_2C, &st->unk_10, g_str_tweak_value_label_b, 0, 0, 50);
            MuseumTweakMenuAddItem((void *)st->child_2C, &st->unk_14, g_str_tweak_value_label_c, 0, 0, 50);
            MuseumTweakMenuAddItem((void *)st->child_2C, &st->unk_18, g_str_tweak_value_label_d, 0, 0, 50);
            MuseumTweakMenuAddItem((void *)st->child_2C, &st->unk_1C, g_str_tweak_value_label_e, 0, 0, 50);
            MuseumTweakMenuAddItem((void *)st->child_2C, &st->unk_20, g_str_tweak_color_label_a, 0, 0, 255);
            MuseumTweakMenuAddItem((void *)st->child_2C, &st->unk_24, g_str_tweak_color_label_b, 0, 0, 255);
            MuseumTweakMenuAddItem((void *)st->child_2C, &st->unk_28, g_str_tweak_color_label_c, 0, 0, 255);
            MuseumTweakMenuAddItem((void *)st->child_2C, &st->sound, g_str_tweak_flag_label_a, 0, 0, 1);
            MuseumTweakMenuAddItem((void *)st->child_2C, &st->unk_34, g_str_tweak_flag_label_b, 0, 0, 1);
            MuseumTweakMenuAddItem((void *)st->child_2C, &st->shake, g_str_tweak_flag_label_c, 0, 0, 1);

        }
        ForceClaimNotice(1, 0, 1);
        menu = (char *)st->child_2C;
        if (!menu || *(short *)(menu + 0xAA) != 0x118A || *(unsigned char *)(menu + 0x20) == 0xFE || *(unsigned char *)(menu + 0x20) == 0xFD) {
            moby_set_state(obj, 1, -1);
        }
        break;
    }
    if (obj->position[3] >= 45.0f) {
        int color;
        *(int *)&obj->position[3] = 0;
        color = (st->unk_28 << 16) | (st->unk_24 << 8) | st->unk_20;
        st->child_00 = museum_explosion_spawn(obj->position, st->unk_04, st->shake, st->unk_0C, st->unk_10, st->unk_14, st->unk_18, st->unk_1C, st->sound, st->unk_34, st->unk_38, color);
    }
    obj->position[3] += 1.0f;
}

