#include "common.h"
#include "moby_classes.h"
#include "structs/gs_packet.h"
#include "structs/particle.h"
#include "pvars/part_l16_spawn_explosion_burst.h"
#include "structs/pad.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/museum.h"
#include "vector_math.h"
#include "pvars/museum_explosion_tester.h"
#include "pvars/museum_particle_tester.h"
#include "pvars/museum_tweak_menu.h"
#include "pvars/museum_effect.h"
#include "game/camera.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/render.h"
#include "globals/screen_adjust_offsets.h"

extern void *part_spawn_gravity_fade(void *, void *, int, unsigned int, int, int, int, float, float, float, int);

extern int g_museum_tweak_menu_active __attribute__((sda));
extern unsigned char g_tweak_item_types[];
extern void *g_tweak_item_ptrs[];
extern int g_tweak_item_ranges[][2];
extern void museum_tweak_menu_draw(char *);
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

extern ScreenAdjustOffsets g_screen_adjust_offsets;
extern void gfx_l05_draw_jittered_billboard_quad(void *, int, float, float, float, float, float, int);

/* Restores a saved setting and removes the helper object this object created. */
void museum_effect_object_release(Moby *moby) {
    MuseumEffectVars *vars = moby->pvars;

    cam_set_mode_state(3);
    g_hero.pending_item[0] = vars->saved;
    DeleteMoby(vars->holder);
}

/* Updates the tuning menu: draws it, moves the cursor, and changes the chosen value with left and right. */
void museum_tweak_menu_update(Moby *moby) {
    MuseumTweakMenuVars *vars = moby->pvars;
    int step = 0;
    g_museum_tweak_menu_active = 1;
    g_hero.move_lock_timer = 5;
    gfx_add_draw_callback_first(museum_tweak_menu_draw, moby);
    if (((unsigned long long)((PadDwords *)&g_pad_state)->held_pressed.l) & PAD_IN_PRESSED(PAD_TRIANGLE | PAD_SQUARE)) {
        DeleteMoby(moby);
        return;
    }
    if (g_pad_state.pressed & PAD_DOWN) {
        math_step_int_toward_target(vars, vars->unk_04 - 1, 1);
        if (vars->unk_08 < vars->unk_00 - 15) vars->unk_08++;
    } else if (g_pad_state.pressed & PAD_UP) {
        math_step_int_toward_target(vars, 0, 1);
        if (vars->unk_00 < vars->unk_08) vars->unk_08--;
    } else if (g_pad_state.held & PAD_RIGHT) {
        step = (g_pad_state.held & (PAD_L2 | PAD_R2 | PAD_L1 | PAD_R1)) ? 5 : 1;
    } else if (g_pad_state.held & PAD_LEFT) {
        step = (g_pad_state.held & (PAD_L2 | PAD_R2 | PAD_L1 | PAD_R1)) ? -5 : -1;
    }
    if (step && moby->state_time >= 5) {
        moby->state_time = 0;
        switch (g_tweak_item_types[vars->unk_00]) {
        case 0: {
            int value = *(int *)g_tweak_item_ptrs[vars->unk_00];
            value += step;
            if (value > g_tweak_item_ranges[vars->unk_00][1]) value = g_tweak_item_ranges[vars->unk_00][1];
            else if (value < g_tweak_item_ranges[vars->unk_00][0]) value = g_tweak_item_ranges[vars->unk_00][0];
            *(int *)g_tweak_item_ptrs[vars->unk_00] = value;
            break;
        }
        case 1: {
            float value = *(float *)g_tweak_item_ptrs[vars->unk_00] + step * 0.01f;
            if (value > g_tweak_item_ranges[vars->unk_00][1]) value = g_tweak_item_ranges[vars->unk_00][1];
            else if (value < g_tweak_item_ranges[vars->unk_00][0]) value = g_tweak_item_ranges[vars->unk_00][0];
            *(float *)g_tweak_item_ptrs[vars->unk_00] = value;
            break;
        }
        case 2: {
            unsigned char value = *(unsigned char *)g_tweak_item_ptrs[vars->unk_00];
            value += step;
            if (value > g_tweak_item_ranges[vars->unk_00][1]) value = g_tweak_item_ranges[vars->unk_00][1];
            else if (value < g_tweak_item_ranges[vars->unk_00][0]) value = g_tweak_item_ranges[vars->unk_00][0];
            *(unsigned char *)g_tweak_item_ptrs[vars->unk_00] = value;
            break;
        }
        case 3: {
            short value = *(short *)g_tweak_item_ptrs[vars->unk_00];
            value += step;
            if (value > g_tweak_item_ranges[vars->unk_00][1]) value = g_tweak_item_ranges[vars->unk_00][1];
            else if (value < g_tweak_item_ranges[vars->unk_00][0]) value = g_tweak_item_ranges[vars->unk_00][0];
            *(short *)g_tweak_item_ptrs[vars->unk_00] = value;
            break;
        }
        }
    }
    moby->state_time++;
}

/* Updates the explosion tester: opens the tuning menu on a button press and spawns a test explosion every 45 frames. */
void UpdateMuseumExplosionTester(Moby *moby) {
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
            ForceClaimNotice(1, 0x27E6, 1);
            buttons = ((PadDwords *)&g_pad_state)->held_pressed.l;
            buttons &= 3;
            if (buttons == 3) moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (flag_set_first_pending(moby)) {
            *(char **)(&vars->child_2C) = museum_tweak_menu_spawn(moby);
            MuseumTweakMenuAddItem(*(void **)(&vars->child_2C), &vars->unk_04, g_str_tweak_toggle_label, 1, 0, 1);
            MuseumTweakMenuAddItem(*(void **)(&vars->child_2C), &vars->unk_0C, g_str_tweak_value_label_a, 0, 0, 50);
            MuseumTweakMenuAddItem(*(void **)(&vars->child_2C), &vars->unk_10, g_str_tweak_value_label_b, 0, 0, 50);
            MuseumTweakMenuAddItem(*(void **)(&vars->child_2C), &vars->unk_14, g_str_tweak_value_label_c, 0, 0, 50);
            MuseumTweakMenuAddItem(*(void **)(&vars->child_2C), &vars->unk_18, g_str_tweak_value_label_d, 0, 0, 50);
            MuseumTweakMenuAddItem(*(void **)(&vars->child_2C), &vars->unk_1C, g_str_tweak_value_label_e, 0, 0, 50);
            MuseumTweakMenuAddItem(*(void **)(&vars->child_2C), &vars->unk_20, g_str_tweak_color_label_a, 0, 0, 255);
            MuseumTweakMenuAddItem(*(void **)(&vars->child_2C), &vars->unk_24, g_str_tweak_color_label_b, 0, 0, 255);
            MuseumTweakMenuAddItem(*(void **)(&vars->child_2C), &vars->unk_28, g_str_tweak_color_label_c, 0, 0, 255);
            MuseumTweakMenuAddItem(*(void **)(&vars->child_2C), &vars->sound, g_str_tweak_flag_label_a, 0, 0, 1);
            MuseumTweakMenuAddItem(*(void **)(&vars->child_2C), &vars->unk_34, g_str_tweak_flag_label_b, 0, 0, 1);
            MuseumTweakMenuAddItem(*(void **)(&vars->child_2C), &vars->shake, g_str_tweak_flag_label_c, 0, 0, 1);

        }
        ForceClaimNotice(1, 0, 1);
        menu = *(char **)(&vars->child_2C);
        if (!menu || menu->oclass != 0x118A /* moby class 4490 */ || menu->state == MOBY_FREE || menu->state == MOBY_DELETED) {
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    if (moby->position[3] >= 45.0f) {
        int color;
        moby->position[3] = 0;
        color = (vars->unk_28 << 16) | (vars->unk_24 << 8) | vars->unk_20;
        *(char **)vars = museum_explosion_spawn(moby->position, vars->unk_04, vars->shake, vars->unk_0C, vars->unk_10, vars->unk_14, vars->unk_18, vars->unk_1C, vars->sound, vars->unk_34, vars->unk_38, color);
    }
    moby->position[3] += 1.0f;
}

/* Creates a helper effect object linked to this one and stores it in this object's variables. */
void museum_effect_object_spawn(Moby *moby) {
    MuseumEffectVars *vars = moby->pvars;
    Moby *spawned;

    spawned = CreateMoby(MOBY_CLASS_INFILTRATOR_BALL);
    if (spawned == 0) return;
    moby_init_child_from_parent(spawned, moby);
    euler_rotation_basis(spawned->rot_rows, spawned->rot);
    spawned->flags |= 0x100;
    vars->holder = spawned;
}

/* Updates the particle tester: opens the tuning menu on a button press and emits a test particle at random intervals. */
void UpdateMuseumParticleTester(Moby *moby) {
    MuseumParticleTesterVars *vars = moby->pvars;
    MuseumParticleBounds *bounds = (MuseumParticleBounds *)vars;
    Particle *particle;

    switch ((unsigned char)(s8)moby->state) {
    case 0:
        if (bounds->maximum < 0) bounds->maximum = 0;
        if (bounds->minimum > bounds->maximum) bounds->minimum = bounds->maximum;
        else if (bounds->minimum < 0) bounds->minimum = 0;
        vars->unk_0C = math_random_int_range(bounds->minimum, bounds->maximum);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (vars->cuboid_index != -1 && IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index)) {
            ForceClaimNotice(1, 0x27E6, 1);
            if ((((PadDwords *)&g_pad_state)->held_pressed.l & (PAD_L2 | PAD_R2)) == 3) moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (flag_set_first_pending(moby)) {
            vars->child = museum_tweak_menu_spawn(moby);
            MuseumTweakMenuAddItem(vars->child, &vars->velocity_x, g_str_effect_pos_x, 1, -1000, 1000);
            MuseumTweakMenuAddItem(vars->child, &vars->velocity_y, g_str_effect_pos_y, 1, -1000, 1000);
            MuseumTweakMenuAddItem(vars->child, &vars->velocity_z, g_str_effect_pos_z, 1, -1000, 1000);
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
            MuseumTweakMenuAddItem(vars->child, vars->pad_4C, g_str_effect_angle_a, 3, 0, 1000);
            MuseumTweakMenuAddItem(vars->child, &vars->pad_4C[2], g_str_effect_angle_b, 3, 0, 1000);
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

    if (vars->unk_0C-- == 0.0f) {
        if (bounds->minimum > bounds->maximum) bounds->minimum = bounds->maximum;
        else if (bounds->minimum < 0) bounds->minimum = 0;
        vars->unk_0C = math_random_int_range(bounds->minimum, bounds->maximum);
        particle = part_spawn_gravity_fade(moby->position, vars, vars->start_size,
                                 (vars->unk_1C << 16) | (vars->unk_18 << 8) | vars->unk_14,
                                 vars->unk_20, vars->life, vars->color,
                                 vars->unk_2C * 210000.0f, vars->unk_30 * 210000.0f,
                                 vars->end_alpha, vars->position_w);
        if (particle) {
            particle->draw_range = 0xFF;
            particle->texture = g_particle_l30_texture_table[vars->unk_40][vars->unk_44];
        }
    }
}

/* Draws a screen flash and fades a light near the end of a countdown. */
void museum_draw_countdown_effect(Moby *moby) {
    MuseumVars *vars = moby->pvars;
    if (vars->fade_end - *(short *)vars < 2 && vars->is_fading) {
        if (vars->has_glow) {
            VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_ADD);
            gfx_draw_colored_rectangle(0, g_screen_adjust_offsets.height, 0, g_screen_adjust_offsets.width, (unsigned long)(int)0x80808080);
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

extern void screen_flash_and_glow_draw(char *);

/* Runs the next step once the first check passes, otherwise removes this object. */
void museum_run_follow_up_step(Moby *moby) {
    PartL16SpawnExplosionBurstVars *vars = moby->pvars;

    if (FastDecTimer(vars) == 0) {
        FastDecTimer(&vars->delay);
        gfx_queue_draw_callback((void *)screen_flash_and_glow_draw, moby);
    } else {
        DeleteMoby(moby);
    }
}
