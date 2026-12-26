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

/* func_US2_L30_00418D30, the USA v2.00 copy of func_L30_004186B0: the same C. */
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

/* func_L30_00413528 is defined in L30_00413528.c. */

/* func_L30_004135A0 is defined in L30_004135A0-g8.c. */

/* func_L30_004153D8 is defined in L30_004153D8.c. */

/* func_L30_004158B0 is defined in L30_004158B0-g8.c. */

/* func_L30_00416A88 is defined in L30_00416A88-g8.c. */

/* func_L30_00416D88 is defined in L30_00416D88-g8.c. */

/* func_L30_00417988 is defined in L30_00417988-g8.c. */


/* Updates the particle tester: opens the tuning menu on a button press and emits a test particle at random intervals. */
void UpdateMuseumParticleTester_us2(Moby *obj) {
    UpdateMuseumParticleTesterVars *st = obj->pvars;
    MuseumParticleBounds *bounds = (MuseumParticleBounds *)st;
    unsigned char *particle;

    switch ((unsigned char)(s8)obj->state) {
    case 0:
        if (bounds->maximum < 0) bounds->maximum = 0;
        if (bounds->minimum > bounds->maximum) bounds->minimum = bounds->maximum;
        else if (bounds->minimum < 0) bounds->minimum = 0;
        st->unk_0C = math_random_int_range(bounds->minimum, bounds->maximum);
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        if (st->cuboid_index != -1 && IsPointInCuboid(&g_hero.motion, st->cuboid_index)) {
            ForceClaimNotice(1, 0x1338, 1);
            if ((g_pad_pressed_flags & 3) == 3) moby_set_state(obj, 2, -1);
        }
        break;
    case 2:
        if (flag_set_first_pending(obj)) {
            st->child = museum_tweak_menu_spawn(obj);
            MuseumTweakMenuAddItem(st->child, (char *)st + 0x00, g_str_effect_pos_x, 1, -1000, 1000);
            MuseumTweakMenuAddItem(st->child, (char *)st + 0x04, g_str_effect_pos_y, 1, -1000, 1000);
            MuseumTweakMenuAddItem(st->child, (char *)st + 0x08, g_str_effect_pos_z, 1, -1000, 1000);
            MuseumTweakMenuAddItem(st->child, &st->start_size, g_str_effect_scale, 0, 1, 1000);
            MuseumTweakMenuAddItem(st->child, &st->unk_14, g_str_effect_color_red, 0, 0, 255);
            MuseumTweakMenuAddItem(st->child, &st->unk_18, g_str_effect_color_green, 0, 0, 255);
            MuseumTweakMenuAddItem(st->child, &st->unk_1C, g_str_effect_color_blue, 0, 0, 255);
            MuseumTweakMenuAddItem(st->child, &st->unk_20, g_str_effect_offset, 0, -1000, 1000);
            MuseumTweakMenuAddItem(st->child, &st->life, g_str_effect_alpha_a, 0, 0, 127);
            MuseumTweakMenuAddItem(st->child, &st->color, g_str_effect_alpha_b, 0, 0, 127);
            MuseumTweakMenuAddItem(st->child, &st->unk_2C, g_str_effect_size_a, 1, 0, 1000);
            MuseumTweakMenuAddItem(st->child, &st->unk_30, g_str_effect_size_b, 1, 0, 1000);
            MuseumTweakMenuAddItem(st->child, &st->end_alpha, g_str_effect_gravity, 1, -1000, 1000);
            MuseumTweakMenuAddItem(st->child, &st->unk_40, g_str_effect_particle_type, 0, 0, 103);
            MuseumTweakMenuAddItem(st->child, &st->unk_44, g_str_effect_particle_frame, 0, 0, 20);
            MuseumTweakMenuAddItem(st->child, (char *)st + 0x4C, g_str_effect_angle_a, 3, 0, 1000);
            MuseumTweakMenuAddItem(st->child, (char *)st + 0x4E, g_str_effect_angle_b, 3, 0, 1000);
        }
        ForceClaimNotice(1, 0, 1);
        if (st->child == 0
            || *(short *)(((char *)st->child) + 0xAA) != 0x118A
            || (unsigned char)(((char *)st->child))[0x20] == 0xFE
            || (unsigned char)(((char *)st->child))[0x20] == 0xFD) {
            moby_set_state(obj, 1, -1);
        }
        break;
    }

    if ((st->unk_0C)-- == 0.0f) {
        if (bounds->minimum > bounds->maximum) bounds->minimum = bounds->maximum;
        else if (bounds->minimum < 0) bounds->minimum = 0;
        st->unk_0C = math_random_int_range(bounds->minimum, bounds->maximum);
        particle = part_spawn_gravity_fade(obj->position, st, st->start_size,
                                 (st->unk_1C << 16) | (st->unk_18 << 8) | st->unk_14,
                                 st->unk_20, st->life, st->color,
                                 st->unk_2C * 210000.0f, st->unk_30 * 210000.0f,
                                 st->end_alpha, st->position_w);
        if (particle) {
            particle[9] = 0xFF;
            particle[2] = g_particle_l30_texture_table[st->unk_40][st->unk_44];
        }
    }
}

/* func_L30_0041B848 is defined in L30_0041B848.c. */
