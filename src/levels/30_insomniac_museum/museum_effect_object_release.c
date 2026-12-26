#include "common.h"
#include "pvars/part_l16_spawn_explosion_burst.h"
#include "structs/pad.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/museum.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct MuseumEffectVars {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ void *holder;
    /* 0x54 */ u8 pad_54[0x8];
    /* 0x5C */ s32 unk_5C;
} MuseumEffectVars;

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

extern int g_museum_tweak_menu_active __attribute__((sda));
extern PadState g_pad_state;
extern unsigned char g_tweak_item_types[];
extern void *g_tweak_item_ptrs[];
extern int g_tweak_item_ranges[][2];
extern void func_2EDB20(void *, void *);
extern void func_323FB0(void *, int, int);
extern void museum_tweak_menu_draw(char *);
extern int func_326868(void *, int);
extern int func_32B1B0(int, int, int);
extern void func_320FD0(void *, int, int);
extern int func_32C070(void *);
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

extern void VU1_addGSregister(int, int);
extern void gfx_draw_colored_rectangle(int, int, int, int, unsigned long);
extern struct { char pad[0x150]; short x, y; } g_screen_adjust_offsets;
extern void gfx_l05_draw_jittered_billboard_quad(void *, int, float, float, float, float, float, int);

extern void func_42C028(int);
extern void func_316DB8(char *);

/* Restores a saved setting and removes the helper object this object created. */
void museum_effect_object_release(Moby *moby) {
    MuseumEffectVars *vars = moby->pvars;

    func_42C028(3);
    g_hero.pending_item[0] = vars->unk_5C;
    func_316DB8(vars->holder);
}


/* Updates the tuning menu: draws it, moves the cursor, and changes the chosen value with left and right. */
void museum_tweak_menu_update(Moby *moby) {
    int *vars = moby->pvars;
    int step = 0;
    g_museum_tweak_menu_active = 1;
    g_hero.move_lock_timer = 5;
    func_2EDB20(museum_tweak_menu_draw, moby);
    if (((unsigned long long)((PadDwords *)&g_pad_state)->held_pressed.l) & PAD_IN_PRESSED(PAD_TRIANGLE | PAD_SQUARE)) {
        func_316DB8(moby);
        return;
    }
    if (g_pad_state.pressed & PAD_DOWN) {
        func_323FB0(vars, vars[1] - 1, 1);
        if (vars[2] < vars[0] - 15) vars[2]++;
    } else if (g_pad_state.pressed & PAD_UP) {
        func_323FB0(vars, 0, 1);
        if (vars[0] < vars[2]) vars[2]--;
    } else if (g_pad_state.held & PAD_RIGHT) {
        step = (g_pad_state.held & (PAD_L2 | PAD_R2 | PAD_L1 | PAD_R1)) ? 5 : 1;
    } else if (g_pad_state.held & PAD_LEFT) {
        step = (g_pad_state.held & (PAD_L2 | PAD_R2 | PAD_L1 | PAD_R1)) ? -5 : -1;
    }
    if (step && moby->state_time >= 5) {
        moby->state_time = 0;
        switch (g_tweak_item_types[vars[0]]) {
        case 0: {
            int value = *(int *)g_tweak_item_ptrs[vars[0]];
            value += step;
            if (value > g_tweak_item_ranges[vars[0]][1]) value = g_tweak_item_ranges[vars[0]][1];
            else if (value < g_tweak_item_ranges[vars[0]][0]) value = g_tweak_item_ranges[vars[0]][0];
            *(int *)g_tweak_item_ptrs[vars[0]] = value;
            break;
        }
        case 1: {
            float value = *(float *)g_tweak_item_ptrs[vars[0]] + step * 0.01f;
            if (value > g_tweak_item_ranges[vars[0]][1]) value = g_tweak_item_ranges[vars[0]][1];
            else if (value < g_tweak_item_ranges[vars[0]][0]) value = g_tweak_item_ranges[vars[0]][0];
            *(float *)g_tweak_item_ptrs[vars[0]] = value;
            break;
        }
        case 2: {
            unsigned char value = *(unsigned char *)g_tweak_item_ptrs[vars[0]];
            value += step;
            if (value > g_tweak_item_ranges[vars[0]][1]) value = g_tweak_item_ranges[vars[0]][1];
            else if (value < g_tweak_item_ranges[vars[0]][0]) value = g_tweak_item_ranges[vars[0]][0];
            *(unsigned char *)g_tweak_item_ptrs[vars[0]] = value;
            break;
        }
        case 3: {
            short value = *(short *)g_tweak_item_ptrs[vars[0]];
            value += step;
            if (value > g_tweak_item_ranges[vars[0]][1]) value = g_tweak_item_ranges[vars[0]][1];
            else if (value < g_tweak_item_ranges[vars[0]][0]) value = g_tweak_item_ranges[vars[0]][0];
            *(short *)g_tweak_item_ptrs[vars[0]] = value;
            break;
        }
        }
    }
    (moby->state_time)++;
}


/* func_L30_00413528 is defined in L30_00413528.c. */

/* func_L30_004135A0 is defined in L30_004135A0-g8.c. */


/* Updates the explosion tester: opens the tuning menu on a button press and spawns a test explosion every 45 frames. */
void UpdateMuseumExplosionTester(Moby *moby) {
    char *vars = moby->pvars;
    char *menu;
    long buttons;
    switch (moby->state) {
    case 0:
        *(int *)&moby->position[3] = 0;
        func_320FD0(moby, 1, -1);
        break;
    case 1:
        if (*(int *)(vars + 0x3C) != -1 && func_326868(&g_hero.motion, *(int *)(vars + 0x3C))) {
            func_32B1B0(1, 0x27E6, 1);
            buttons = g_pad_pressed_flags;
            buttons &= 3;
            if (buttons == 3) func_320FD0(moby, 2, -1);
        }
        break;
    case 2:
        if (func_32C070(moby)) {
            *(char **)(vars + 0x2C) = museum_tweak_menu_spawn(moby);
            MuseumTweakMenuAddItem(*(void **)(vars + 0x2C), vars + 4, g_str_tweak_toggle_label, 1, 0, 1);
            MuseumTweakMenuAddItem(*(void **)(vars + 0x2C), vars + 12, g_str_tweak_value_label_a, 0, 0, 50);
            MuseumTweakMenuAddItem(*(void **)(vars + 0x2C), vars + 16, g_str_tweak_value_label_b, 0, 0, 50);
            MuseumTweakMenuAddItem(*(void **)(vars + 0x2C), vars + 20, g_str_tweak_value_label_c, 0, 0, 50);
            MuseumTweakMenuAddItem(*(void **)(vars + 0x2C), vars + 24, g_str_tweak_value_label_d, 0, 0, 50);
            MuseumTweakMenuAddItem(*(void **)(vars + 0x2C), vars + 28, g_str_tweak_value_label_e, 0, 0, 50);
            MuseumTweakMenuAddItem(*(void **)(vars + 0x2C), vars + 32, g_str_tweak_color_label_a, 0, 0, 255);
            MuseumTweakMenuAddItem(*(void **)(vars + 0x2C), vars + 36, g_str_tweak_color_label_b, 0, 0, 255);
            MuseumTweakMenuAddItem(*(void **)(vars + 0x2C), vars + 40, g_str_tweak_color_label_c, 0, 0, 255);
            MuseumTweakMenuAddItem(*(void **)(vars + 0x2C), vars + 48, g_str_tweak_flag_label_a, 0, 0, 1);
            MuseumTweakMenuAddItem(*(void **)(vars + 0x2C), vars + 52, g_str_tweak_flag_label_b, 0, 0, 1);
            MuseumTweakMenuAddItem(*(void **)(vars + 0x2C), vars + 8, g_str_tweak_flag_label_c, 0, 0, 1);

        }
        func_32B1B0(1, 0, 1);
        menu = *(char **)(vars + 0x2C);
        if (!menu || *(short *)(menu + 0xAA) != 0x118A /* moby class 4490 */ || *(unsigned char *)(menu + 0x20) == 0xFE || *(unsigned char *)(menu + 0x20) == 0xFD) {
            func_320FD0(moby, 1, -1);
        }
        break;
    }
    if (moby->position[3] >= 45.0f) {
        int color;
        *(int *)&moby->position[3] = 0;
        color = (*(int *)(vars + 0x28) << 16) | (*(int *)(vars + 0x24) << 8) | *(int *)(vars + 0x20);
        *(char **)vars = museum_explosion_spawn(moby->position, *(float *)(vars + 4), *(int *)(vars + 8), *(int *)(vars + 0xC), *(int *)(vars + 0x10), *(int *)(vars + 0x14), *(int *)(vars + 0x18), *(int *)(vars + 0x1C), *(int *)(vars + 0x30), *(int *)(vars + 0x34), *(int *)(vars + 0x38), color);
    }
    moby->position[3] += 1.0f;
}

/* func_L30_004153D8 is defined in L30_004153D8.c. */

/* func_L30_004158B0 is defined in L30_004158B0-g8.c. */

/* func_L30_00416A88 is defined in L30_00416A88-g8.c. */

/* func_L30_00416D88 is defined in L30_00416D88-g8.c. */

/* func_L30_00417988 is defined in L30_00417988-g8.c. */


extern char *func_316A50(int);
extern void func_32BFF0(void *, void *);
extern void func_2F56B0(void *, void *);

/* Creates a helper effect object linked to this one and stores it in this object's variables. */
void museum_effect_object_spawn(Moby *moby) {
    MuseumEffectVars *vars = moby->pvars;
    char *spawned;

    spawned = func_316A50(0xB28 /* moby class 2856 */);
    if (spawned == 0) return;
    func_32BFF0(spawned, moby);
    func_2F56B0(spawned + 0xC0, spawned + 0xF0);
    *(u16 *)(spawned + 0x34) |= 0x100;
    vars->holder = spawned;
}


/* Updates the particle tester: opens the tuning menu on a button press and emits a test particle at random intervals. */
void UpdateMuseumParticleTester(Moby *moby) {
    UpdateMuseumParticleTesterVars *vars = moby->pvars;
    MuseumParticleBounds *bounds = (MuseumParticleBounds *)vars;
    unsigned char *particle;

    switch ((unsigned char)(s8)moby->state) {
    case 0:
        if (bounds->maximum < 0) bounds->maximum = 0;
        if (bounds->minimum > bounds->maximum) bounds->minimum = bounds->maximum;
        else if (bounds->minimum < 0) bounds->minimum = 0;
        vars->unk_0C = math_random_int_range(bounds->minimum, bounds->maximum);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (vars->cuboid_index != -1 && IsPointInCuboid(&g_hero.motion, vars->cuboid_index)) {
            ForceClaimNotice(1, 0x27E6, 1);
            if ((g_pad_pressed_flags & 3) == 3) moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (flag_set_first_pending(moby)) {
            vars->child = museum_tweak_menu_spawn(moby);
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
            || *(short *)(((char *)vars->child) + 0xAA) != 0x118A /* moby class 4490 */
            || (unsigned char)(((char *)vars->child))[0x20] == 0xFE
            || (unsigned char)(((char *)vars->child))[0x20] == 0xFD) {
            moby_set_state(moby, 1, -1);
        }
        break;
    }

    if ((vars->unk_0C)-- == 0.0f) {
        if (bounds->minimum > bounds->maximum) bounds->minimum = bounds->maximum;
        else if (bounds->minimum < 0) bounds->minimum = 0;
        vars->unk_0C = math_random_int_range(bounds->minimum, bounds->maximum);
        particle = part_spawn_gravity_fade(moby->position, vars, vars->start_size,
                                 (vars->unk_1C << 16) | (vars->unk_18 << 8) | vars->unk_14,
                                 vars->unk_20, vars->life, vars->color,
                                 vars->unk_2C * 210000.0f, vars->unk_30 * 210000.0f,
                                 vars->end_alpha, vars->position_w);
        if (particle) {
            particle[9] = 0xFF;
            particle[2] = g_particle_l30_texture_table[vars->unk_40][vars->unk_44];
        }
    }
}

/* Draws a screen flash and fades a light near the end of a countdown. */
void museum_draw_countdown_effect(Moby *moby) {
    MuseumVars *vars = moby->pvars;
    if (vars->fade_end - *(short *)vars < 2 && vars->is_fading) {
        if (vars->has_glow) {
            VU1_addGSregister(0x42, 0x48);
            gfx_draw_colored_rectangle(0, g_screen_adjust_offsets.y, 0, g_screen_adjust_offsets.x, (unsigned long)(int)0x80808080);
        }
    }
    if (vars->has_light) {
        if (vars->fade_end - *(short *)vars < 10) {
            float blend = (vars->fade_end - *(short *)vars) * 0.1f;
            gfx_l05_draw_jittered_billboard_quad(moby->position, 0x3C, vars->start_size + (vars->end_size - vars->start_size) * blend, 0.5f, 0.0f, 0.0f, 0.0f, 0);
        } else if ((unsigned short)(*(unsigned short *)vars - 0x2E) < 4) {
            float blend = (*(short *)vars - 0x2D) * 0.1f;
            gfx_l05_draw_jittered_billboard_quad(moby->position, 0x3C, vars->start_size + (vars->end_size - vars->start_size) * blend, 0.5f, 0.0f, 0.0f, 0.0f, 0);
        }
    }
}

extern int func_2F4B08(char *);
extern void func_2EDD78(void *, char *);
extern void screen_flash_and_glow_draw(char *);

/* Runs the next step once the first check passes, otherwise removes this object. */
void museum_run_follow_up_step(Moby *moby) {
    PartL16SpawnExplosionBurstVars *vars = moby->pvars;

    if (func_2F4B08(vars) == 0) {
        func_2F4B08(&vars->delay);
        func_2EDD78((void *)screen_flash_and_glow_draw, moby);
    } else {
        func_316DB8(moby);
    }
}

/* func_L30_0041B848 is defined in L30_0041B848.c. */
